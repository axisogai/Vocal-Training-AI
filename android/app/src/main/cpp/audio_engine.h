#pragma once

#include <atomic>
#include <cstdint>
#include <memory>
#include <thread>
#include <vector>
#include <oboe/Oboe.h>

class AudioEngine final : public oboe::AudioStreamDataCallback,
                          public oboe::AudioStreamErrorCallback {
public:
    struct Snapshot {
        float rmsDbfs;
        float peakDbfs;
        float f0Hz;
        float cents;
        float confidence;
        int32_t sampleRate;
        int32_t channelCount;
        bool clipping;
        bool running;
    };

    AudioEngine();
    ~AudioEngine() override;

    bool start();
    void stop();
    Snapshot snapshot() const;

    oboe::DataCallbackResult onAudioReady(
        oboe::AudioStream* stream, void* audioData, int32_t numFrames) override;
    void onErrorAfterClose(oboe::AudioStream* stream, oboe::Result error) override;

private:
    static constexpr uint32_t kRingSize = 32768;
    static constexpr uint32_t kWindowSize = 2048;

    void analysisLoop();
    void analyzeWindow(const float* samples, uint32_t count, int32_t sampleRate);

    std::shared_ptr<oboe::AudioStream> input_;
    std::atomic<bool> running_{false};
    std::atomic<uint64_t> writeIndex_{0};
    std::atomic<uint64_t> readIndex_{0};
    std::vector<float> ring_;
    std::thread worker_;

    std::atomic<float> rmsDbfs_{-120.0f};
    std::atomic<float> peakDbfs_{0.0f};
    std::atomic<float> f0Hz_{0.0f};
    std::atomic<float> cents_{0.0f};
    std::atomic<float> confidence_{0.0f};
    std::atomic<int32_t> sampleRate_{0};
    std::atomic<int32_t> channelCount_{0};
    std::atomic<bool> clipping_{false};
};
