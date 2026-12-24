#include "pitch_detector.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {
constexpr float kFloor = 1.0e-9f;
constexpr float kMinFrequency = 70.0f;
constexpr float kMaxFrequency = 1000.0f;
constexpr float kYinThreshold = 0.15f;
}

PitchEstimate PitchDetector::analyze(const float* samples, uint32_t count, int32_t rate) {
    return analyzeWithThreshold(samples, count, rate, kYinThreshold);
}

PitchEstimate PitchDetector::analyzeWithThreshold(
    const float* samples, uint32_t count, int32_t rate, float threshold) {
    PitchEstimate result;
    if (samples == nullptr || rate <= 0 || count < 512 ||
        !std::isfinite(threshold) || threshold <= 0.0f || threshold >= 1.0f) return result;

    float mean = 0.0f;
    for (uint32_t i = 0; i < count; ++i) {
        if (!std::isfinite(samples[i])) return result;
        mean += samples[i];
    }
    mean /= static_cast<float>(count);

    float energy = 0.0f;
    for (uint32_t i = 0; i < count; ++i) {
        const float value = samples[i] - mean;
        energy += value * value;
    }
    result.windowRms = std::sqrt(energy / static_cast<float>(count));
    if (energy / static_cast<float>(count) < 1.0e-7f) return result;

    const int minLag = std::max(2, static_cast<int>(rate / kMaxFrequency));
    const int maxLag = std::min(static_cast<int>(count / 2) - 2, static_cast<int>(rate / kMinFrequency));
    if (maxLag <= minLag + 1) return result;

    const uint32_t overlap = count - static_cast<uint32_t>(maxLag + 1);
    std::vector<float> difference(static_cast<size_t>(maxLag + 2), 0.0f);
    std::vector<float> normalizedDifference(static_cast<size_t>(maxLag + 2), 1.0f);

    for (int lag = 1; lag <= maxLag + 1; ++lag) {
        float sum = 0.0f;
        for (uint32_t i = 0; i < overlap; ++i) {
            const float a = samples[i] - mean;
            const float b = samples[i + static_cast<uint32_t>(lag)] - mean;
            const float delta = a - b;
            sum += delta * delta;
        }
        difference[static_cast<size_t>(lag)] = sum;
    }

    float cumulative = 0.0f;
    for (int lag = 1; lag <= maxLag + 1; ++lag) {
        cumulative += difference[static_cast<size_t>(lag)];
        normalizedDifference[static_cast<size_t>(lag)] =
            cumulative > kFloor
                ? difference[static_cast<size_t>(lag)] * static_cast<float>(lag) / cumulative
                : 1.0f;
    }

    int selectedLag = 0;
    for (int lag = minLag; lag <= maxLag; ++lag) {
        if (normalizedDifference[static_cast<size_t>(lag)] < threshold) {
            selectedLag = lag;
            while (selectedLag < maxLag &&
                   normalizedDifference[static_cast<size_t>(selectedLag + 1)] <
                   normalizedDifference[static_cast<size_t>(selectedLag)]) {
                ++selectedLag;
            }
            break;
        }
    }

    if (selectedLag == 0) {
        float best = 1.0f;
        for (int lag = minLag; lag <= maxLag; ++lag) {
            const float value = normalizedDifference[static_cast<size_t>(lag)];
            if (value < best) {
                best = value;
                selectedLag = lag;
            }
        }
        result.candidateScore = std::clamp(1.0f - best, 0.0f, 1.0f);
        // A rejected candidate is not a detected pitch and must not expose confidence.
        result.confidence = 0.0f;
        return result;
    }

    const float left = normalizedDifference[static_cast<size_t>(selectedLag - 1)];
    const float center = normalizedDifference[static_cast<size_t>(selectedLag)];
    const float right = normalizedDifference[static_cast<size_t>(selectedLag + 1)];
    const float denominator = left - 2.0f * center + right;
    const float adjustment = std::abs(denominator) > kFloor
        ? 0.5f * (left - right) / denominator
        : 0.0f;
    const float refinedLag = static_cast<float>(selectedLag) + adjustment;

    result.f0Hz = static_cast<float>(rate) / refinedLag;
    const float midi = 69.0f + 12.0f * std::log2(result.f0Hz / 440.0f);
    result.cents = (midi - std::round(midi)) * 100.0f;
    result.confidence = std::clamp(1.0f - center, 0.0f, 1.0f);
    result.candidateScore = result.confidence;
    return result;
}
