#include "pitch_detector.h"

#include <algorithm>
#include <cmath>

namespace {
constexpr float kFloor = 1.0e-6f;
constexpr float kMinFrequency = 70.0f;
constexpr float kMaxFrequency = 1000.0f;
constexpr float kMinimumConfidence = 0.55f;
}

PitchEstimate PitchDetector::analyze(const float* samples, uint32_t count, int32_t rate) {
    PitchEstimate result;
    if (samples == nullptr || rate <= 0 || count < 512) return result;

    float mean = 0.0f;
    for (uint32_t i = 0; i < count; ++i) mean += samples[i];
    mean /= static_cast<float>(count);

    float energy = 0.0f;
    for (uint32_t i = 0; i < count; ++i) {
        const float value = samples[i] - mean;
        energy += value * value;
    }
    if (energy / static_cast<float>(count) < 1.0e-7f) return result;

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
        correlation /= std::sqrt(leftEnergy * rightEnergy) + kFloor;
        if (correlation > bestCorrelation) {
            bestCorrelation = correlation;
            bestLag = lag;
        }
    }

    result.confidence = std::clamp(bestCorrelation, 0.0f, 1.0f);
    if (bestLag == 0 || bestCorrelation < kMinimumConfidence) return result;

    result.f0Hz = static_cast<float>(rate) / static_cast<float>(bestLag);
    const float midi = 69.0f + 12.0f * std::log2(result.f0Hz / 440.0f);
    result.cents = (midi - std::round(midi)) * 100.0f;
    return result;
}
