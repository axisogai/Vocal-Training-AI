#include "audio_engine.h"
#include "pitch_detector.h"

#include <algorithm>
#include <cmath>
#include <chrono>

namespace {
constexpr float kFloor = 1.0e-6f;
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
    if (input_ || worker_.joinable()) stop();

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
    callbackCount_.store(0);
    framesCaptured_.store(0);
    framesDropped_.store(0);
    analysisCount_.store(0);
    lastAnalysisMicros_.store(0);
    maxAnalysisMicros_.store(0);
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
        confidence_.load(), candidateScore_.load(), windowRms_.load(), sampleRate_.load(),
        channelCount_.load(), clipping_.load(), running_.load(),
        callbackCount_.load(), framesCaptured_.load(), framesDropped_.load(),
        analysisCount_.load(), lastAnalysisMicros_.load(), maxAnalysisMicros_.load()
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
    uint64_t acceptedFrames = 0;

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

        if (write + acceptedFrames - read < kRingSize) {
            ring_[(write + acceptedFrames) % kRingSize] = mono;
            ++acceptedFrames;
        }
    }

    const float rms = std::sqrt(sumSquares / static_cast<float>(numFrames));
    rmsDbfs_.store(toDb(rms), std::memory_order_relaxed);
    peakDbfs_.store(toDb(peak), std::memory_order_relaxed);
    clipping_.store(clipped, std::memory_order_relaxed);

    // When the consumer falls behind, drop input instead of overwriting unread samples.
    callbackCount_.fetch_add(1, std::memory_order_relaxed);
    framesCaptured_.fetch_add(acceptedFrames, std::memory_order_relaxed);
    framesDropped_.fetch_add(static_cast<uint64_t>(numFrames) - acceptedFrames, std::memory_order_relaxed);
    writeIndex_.store(write + acceptedFrames, std::memory_order_release);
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
    const auto started = std::chrono::steady_clock::now();
    const auto estimate = PitchDetector::analyze(samples, count, rate);
    const auto finished = std::chrono::steady_clock::now();
    const auto elapsed = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(finished - started).count());

    f0Hz_.store(estimate.f0Hz);
    cents_.store(estimate.cents);
    confidence_.store(estimate.confidence);
    candidateScore_.store(estimate.candidateScore);
    windowRms_.store(estimate.windowRms);
    lastAnalysisMicros_.store(elapsed, std::memory_order_relaxed);
    uint64_t previousMax = maxAnalysisMicros_.load(std::memory_order_relaxed);
    while (elapsed > previousMax &&
           !maxAnalysisMicros_.compare_exchange_weak(previousMax, elapsed, std::memory_order_relaxed)) {}
    analysisCount_.fetch_add(1, std::memory_order_relaxed);
}
