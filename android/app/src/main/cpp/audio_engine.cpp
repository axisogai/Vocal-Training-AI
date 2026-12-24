#include "audio_engine.h"

#include <algorithm>
#include <cmath>
#include <chrono>

namespace {
constexpr float kFloor = 1.0e-6f;
constexpr float kMinFrequency = 70.0f;
constexpr float kMaxFrequency = 1000.0f;
constexpr float kTwoPi = 6.28318530718f;

float toDb(float value) {
    return 20.0f * std::log10(std::max(value, kFloor));
}
}

AudioEngine::AudioEngine() : ring_(kRingSize, 0.0f) {}

AudioEngine::~AudioEngine() {
    stop();
}

bool AudioEngine::start() {
    if (running_.load()) return true;

    oboe::AudioStreamBuilder builder;
    builder.setDirection(oboe::Direction::Input)
        ->setPerformanceMode(oboe::PerformanceMode::LowLatency)
        ->setSharingMode(oboe::SharingMode::Shared)
        ->setFormat(oboe::AudioFormat::Float)
        ->setChannelCount(oboe::ChannelCount::Mono)
        ->setSampleRate(48000)
        ->setDataCallback(this)
        ->setErrorCallback(this);

    const auto result = builder.openStream(input_);
    if (result != oboe::Result::OK || !input_) return false;

    sampleRate_.store(input_->getSampleRate());
    channelCount_.store(input_->getChannelCount());
    writeIndex_.store(0);
    readIndex_.store(0);
    running_.store(true);

    worker_ = std::thread(&AudioEngine::analysisLoop, this);
    const auto startResult = input_->requestStart();
    if (startResult != oboe::Result::OK) {
        stop();
        return false;
    }
    return true;
}

void AudioEngine::stop() {
    if (input_) {
        input_->requestStop();
        input_->close();
        input_.reset();
    }
    running_.store(false);
    if (worker_.joinable()) worker_.join();
}

AudioEngine::Snapshot AudioEngine::snapshot() const {
    return {
        rmsDbfs_.load(), peakDbfs_.load(), f0Hz_.load(), cents_.load(),
        confidence_.load(), sampleRate_.load(), channelCount_.load(),
        clipping_.load(), running_.load()
    };
}

oboe::DataCallbackResult AudioEngine::onAudioReady(
    oboe::AudioStream* stream, void* audioData, int32_t numFrames) {
    const auto* input = static_cast<const float*>(audioData);
    const int32_t channels = stream->getChannelCount();
    if (channels <= 0 || numFrames <= 0) return oboe::DataCallbackResult::Continue;

    float sumSquares = 0.0f;
    float peak = 0.0f;
    bool clipped = false;
    const uint64_t write = writeIndex_.load(std::memory_order_relaxed);
    const uint64_t read = readIndex_.load(std::memory_order_acquire);

    for (int32_t frame = 0; frame < numFrames; ++frame) {
        float mono = 0.0f;
        for (int32_t channel = 0; channel < channels; ++channel) {
            mono += input[frame * channels + channel];
        }
        mono /= static_cast<float>(channels);
        const float magnitude = std::abs(mono);
        sumSquares += mono * mono;
        peak = std::max(peak, magnitude);
        clipped = clipped || magnitude >= 0.999f;

        const uint64_t index = write + static_cast<uint64_t>(frame);
        if (index - read < kRingSize) {
            ring_[index % kRingSize] = mono;
        }
    }

    const float rms = std::sqrt(sumSquares / static_cast<float>(numFrames));
    rmsDbfs_.store(toDb(rms), std::memory_order_relaxed);
    peakDbfs_.store(toDb(peak), std::memory_order_relaxed);
    clipping_.store(clipped, std::memory_order_relaxed);

    const uint64_t nextWrite = write + static_cast<uint64_t>(numFrames);
    const uint64_t safeWrite = std::max(nextWrite, read + static_cast<uint64_t>(kRingSize));
    writeIndex_.store(std::min(nextWrite, safeWrite), std::memory_order_release);
    return oboe::DataCallbackResult::Continue;
}

void AudioEngine::onErrorAfterClose(oboe::AudioStream*, oboe::Result) {
    running_.store(false);
}

void AudioEngine::analysisLoop() {
    std::vector<float> window(kWindowSize);
    while (running_.load()) {
        const uint64_t write = writeIndex_.load(std::memory_order_acquire);
        uint64_t read = readIndex_.load(std::memory_order_relaxed);
        if (write - read < kWindowSize) {
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            continue;
        }

        const uint64_t start = write - kWindowSize;
        for (uint32_t i = 0; i < kWindowSize; ++i) {
            window[i] = ring_[(start + i) % kRingSize];
        }
        readIndex_.store(write, std::memory_order_release);
        analyzeWindow(window.data(), kWindowSize, sampleRate_.load());
    }
}

void AudioEngine::analyzeWindow(const float* samples, uint32_t count, int32_t rate) {
    if (rate <= 0 || count < 512) return;

    float mean = 0.0f;
    for (uint32_t i = 0; i < count; ++i) mean += samples[i];
    mean /= static_cast<float>(count);

    float energy = 0.0f;
    for (uint32_t i = 0; i < count; ++i) {
        const float value = samples[i] - mean;
        energy += value * value;
    }
    if (energy / static_cast<float>(count) < 1.0e-7f) {
        f0Hz_.store(0.0f);
        confidence_.store(0.0f);
        return;
    }

    const int minLag = std::max(2, static_cast<int>(rate / kMaxFrequency));
    const int maxLag = std::min(static_cast<int>(count / 2), static_cast<int>(rate / kMinFrequency));
    float bestCorrelation = 0.0f;
    int bestLag = 0;

    for (int lag = minLag; lag <= maxLag; ++lag) {
        float correlation = 0.0f;
        float leftEnergy = 0.0f;
        float rightEnergy = 0.0f;
        for (uint32_t i = 0; i < count - static_cast<uint32_t>(lag); ++i) {
            const float a = samples[i] - mean;
            const float b = samples[i + static_cast<uint32_t>(lag)] - mean;
            correlation += a * b;
            leftEnergy += a * a;
            rightEnergy += b * b;
        }
        const float denominator = std::sqrt(leftEnergy * rightEnergy) + kFloor;
        correlation /= denominator;
        if (correlation > bestCorrelation) {
            bestCorrelation = correlation;
            bestLag = lag;
        }
    }

    if (bestLag == 0 || bestCorrelation < 0.55f) {
        f0Hz_.store(0.0f);
        confidence_.store(std::max(0.0f, bestCorrelation));
        return;
    }

    const float frequency = static_cast<float>(rate) / static_cast<float>(bestLag);
    const float midi = 69.0f + 12.0f * std::log2(frequency / 440.0f);
    const float nearestMidi = std::round(midi);
    f0Hz_.store(frequency);
    cents_.store((midi - nearestMidi) * 100.0f);
    confidence_.store(std::clamp(bestCorrelation, 0.0f, 1.0f));
}
