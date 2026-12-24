#include "pitch_detector.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

namespace {
std::vector<float> sine(float frequency, int sampleRate = 48000, int count = 2048) {
    std::vector<float> samples(static_cast<size_t>(count));
    constexpr float pi = 3.14159265358979323846f;
    for (int i = 0; i < count; ++i) {
        samples[static_cast<size_t>(i)] = 0.7f * std::sin(2.0f * pi * frequency * static_cast<float>(i) / static_cast<float>(sampleRate));
    }
    return samples;
}

void checkFrequency(float expectedHz) {
    const auto samples = sine(expectedHz);
    const auto result = PitchDetector::analyze(samples.data(), static_cast<uint32_t>(samples.size()), 48000);
    if (result.f0Hz <= 0.0f || std::abs(result.f0Hz - expectedHz) > 2.0f) {
        std::cerr << "Expected " << expectedHz << " Hz, got " << result.f0Hz << " Hz\n";
        std::abort();
    }
    assert(result.confidence >= 0.55f);
}
}

void checkHarmonicFrequency(float expectedHz) {
    constexpr int sampleRate = 48000;
    constexpr int count = 2048;
    constexpr float pi = 3.14159265358979323846f;
    std::vector<float> samples(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(sampleRate);
        samples[static_cast<size_t>(i)] =
            0.70f * std::sin(2.0f * pi * expectedHz * t) +
            0.35f * std::sin(4.0f * pi * expectedHz * t) +
            0.20f * std::sin(6.0f * pi * expectedHz * t);
    }
    const auto result = PitchDetector::analyze(samples.data(), static_cast<uint32_t>(samples.size()), sampleRate);
    if (result.f0Hz <= 0.0f || std::abs(result.f0Hz - expectedHz) > 3.0f) {
        std::cerr << "Expected harmonic fundamental " << expectedHz << " Hz, got " << result.f0Hz << " Hz\\n";
        std::abort();
    }
}

int main() {
    checkFrequency(110.0f);
    checkFrequency(220.0f);
    checkFrequency(261.6256f);
    checkFrequency(440.0f);
    checkFrequency(880.0f);
    checkFrequency(1000.0f);\n    checkFrequency(70.0f);\n    checkHarmonicFrequency(220.0f);

    std::vector<float> silence(4096, 0.0f);
    const auto silentResult = PitchDetector::analyze(silence.data(), static_cast<uint32_t>(silence.size()), 48000);
    assert(silentResult.f0Hz == 0.0f);
    assert(silentResult.confidence == 0.0f);

    std::cout << "Pitch detector synthetic tests passed\n";
    return 0;
}
