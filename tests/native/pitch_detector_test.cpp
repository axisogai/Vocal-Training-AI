#include "pitch_detector.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

namespace {
constexpr int kSampleRate = 48000;
constexpr float kPi = 3.14159265358979323846f;

std::vector<float> sine(float frequency, int sampleRate = kSampleRate, int count = 2048) {
    std::vector<float> samples(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        samples[static_cast<size_t>(i)] =
            0.7f * std::sin(2.0f * kPi * frequency * static_cast<float>(i) /
                            static_cast<float>(sampleRate));
    }
    return samples;
}

void checkFrequency(float expectedHz) {
    const auto samples = sine(expectedHz);
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    if (result.f0Hz <= 0.0f || std::abs(result.f0Hz - expectedHz) > 2.0f) {
        std::cerr << "Expected " << expectedHz << " Hz, got " << result.f0Hz << " Hz\n";
        std::abort();
    }
    assert(result.confidence >= 0.55f);
}

void checkFrequencyAtRate(float expectedHz, int sampleRate) {
    const auto samples = sine(expectedHz, sampleRate, 4096);
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), sampleRate);
    if (result.f0Hz <= 0.0f || std::abs(result.f0Hz - expectedHz) > 2.0f) {
        std::cerr << "At " << sampleRate << " Hz sample rate, expected "
                  << expectedHz << " Hz, got " << result.f0Hz << " Hz\n";
        std::abort();
    }
    assert(result.confidence >= 0.55f);
}

void checkHarmonicFrequency(float expectedHz) {
    constexpr int count = 2048;
    std::vector<float> samples(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(kSampleRate);
        samples[static_cast<size_t>(i)] =
            0.70f * std::sin(2.0f * kPi * expectedHz * t) +
            0.35f * std::sin(4.0f * kPi * expectedHz * t) +
            0.20f * std::sin(6.0f * kPi * expectedHz * t);
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    if (result.f0Hz <= 0.0f || std::abs(result.f0Hz - expectedHz) > 3.0f) {
        std::cerr << "Expected harmonic fundamental " << expectedHz
                  << " Hz, got " << result.f0Hz << " Hz\n";
        std::abort();
    }
}

void checkAmplitudeEnvelope() {
    constexpr int count = 4096;
    std::vector<float> samples(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(count);
        const float envelope = 0.15f + 0.85f * t;
        samples[static_cast<size_t>(i)] =
            envelope * std::sin(2.0f * kPi * 220.0f *
                                static_cast<float>(i) / static_cast<float>(kSampleRate));
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(result.f0Hz > 0.0f);
    assert(std::abs(result.f0Hz - 220.0f) < 4.0f);
}

void checkAttackAndDecay() {
    constexpr int count = 4096;
    std::vector<float> samples(static_cast<size_t>(count));
    float phase = 0.0f;
    for (int i = 0; i < count; ++i) {
        const float position = static_cast<float>(i) / static_cast<float>(count);
        float envelope = 1.0f;
        if (position < 0.12f) {
            envelope = 0.0f;
        } else if (position < 0.30f) {
            envelope = (position - 0.12f) / 0.18f;
        } else if (position > 0.72f) {
            envelope = std::max(0.0f, 1.0f - (position - 0.72f) / 0.28f);
        }
        samples[static_cast<size_t>(i)] = envelope * 0.7f * std::sin(phase);
        phase += 2.0f * kPi * 220.0f / static_cast<float>(kSampleRate);
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(result.f0Hz > 0.0f);
    assert(std::abs(result.f0Hz - 220.0f) < 5.0f);
    assert(result.confidence >= 0.55f);
}

void checkClippedTone() {
    auto samples = sine(220.0f, kSampleRate, 4096);
    for (float& sample : samples) {
        sample = std::clamp(sample * 2.0f, -0.45f, 0.45f);
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(result.f0Hz > 0.0f);
    assert(std::abs(result.f0Hz - 220.0f) < 4.0f);
}

void checkVibratoWindow() {
    constexpr int count = 4096;
    constexpr float centerHz = 220.0f;
    constexpr float vibratoDepth = 0.02f;
    constexpr float vibratoRateHz = 5.0f;
    std::vector<float> samples(static_cast<size_t>(count));
    float phase = 0.0f;
    for (int i = 0; i < count; ++i) {
        const float time = static_cast<float>(i) / static_cast<float>(kSampleRate);
        const float instantaneousHz = centerHz *
            (1.0f + vibratoDepth * std::sin(2.0f * kPi * vibratoRateHz * time));
        samples[static_cast<size_t>(i)] = 0.7f * std::sin(phase);
        phase += 2.0f * kPi * instantaneousHz / static_cast<float>(kSampleRate);
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(result.f0Hz > 0.0f);
    // A single analysis frame should remain near the vibrato's central pitch.
    assert(std::abs(result.f0Hz - centerHz) < 8.0f);
}


void checkDcOffsetAndLowAmplitude() {
    constexpr int count = 4096;
    constexpr float expectedHz = 220.0f;
    constexpr float amplitude = 0.18f;
    constexpr float dcOffset = 0.30f;
    std::vector<float> samples(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        samples[static_cast<size_t>(i)] = dcOffset + amplitude *
            std::sin(2.0f * kPi * expectedHz * static_cast<float>(i) /
                     static_cast<float>(kSampleRate));
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(result.f0Hz > 0.0f);
    assert(std::abs(result.f0Hz - expectedHz) < 3.0f);
    assert(result.confidence >= 0.55f);
}

void checkInvalidInputReturnsNoPitch() {
    const auto nullResult = PitchDetector::analyze(nullptr, 4096, kSampleRate);
    assert(nullResult.f0Hz == 0.0f);
    assert(nullResult.confidence == 0.0f);

    const auto shortSamples = sine(220.0f, kSampleRate, 256);
    const auto shortResult = PitchDetector::analyze(
        shortSamples.data(), static_cast<uint32_t>(shortSamples.size()), kSampleRate);
    assert(shortResult.f0Hz == 0.0f);

    const auto samples = sine(220.0f, kSampleRate, 4096);
    const auto invalidRateResult = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), 0);
    assert(invalidRateResult.f0Hz == 0.0f);
}


void checkNonFiniteInputReturnsNoPitch() {
    auto samples = sine(220.0f, kSampleRate, 4096);
    samples[100] = std::numeric_limits<float>::quiet_NaN();
    const auto nanResult = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(nanResult.f0Hz == 0.0f);
    assert(nanResult.confidence == 0.0f);

    samples[100] = std::numeric_limits<float>::infinity();
    const auto infinityResult = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(infinityResult.f0Hz == 0.0f);
    assert(infinityResult.confidence == 0.0f);
}

void checkConstantSignalReturnsNoPitch() {
    constexpr int count = 4096;
    std::vector<float> samples(static_cast<size_t>(count), 0.35f);
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(result.f0Hz == 0.0f);
    assert(result.confidence == 0.0f);
}

void checkMinimumSupportedBuffer() {
    constexpr int count = 512;
    const auto samples = sine(220.0f, kSampleRate, count);
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    assert(result.f0Hz > 0.0f);
    assert(std::abs(result.f0Hz - 220.0f) < 5.0f);
}


void checkVowelLikeWeakFundamental() {
    // A voiced vowel can have stronger upper harmonics than its fundamental.
    constexpr int count = 4096;
    constexpr float fundamental = 220.0f;
    std::vector<float> samples(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(kSampleRate);
        samples[static_cast<size_t>(i)] =
            0.10f * std::sin(2.0f * kPi * fundamental * t) +
            0.62f * std::sin(4.0f * kPi * fundamental * t + 0.2f) +
            0.42f * std::sin(6.0f * kPi * fundamental * t + 0.5f) +
            0.24f * std::sin(8.0f * kPi * fundamental * t + 0.8f);
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    if (result.f0Hz <= 0.0f || std::abs(result.f0Hz - fundamental) > 5.0f) {
        std::cerr << "Weak-fundamental vowel expected " << fundamental
                  << " Hz, got " << result.f0Hz << " Hz\n";
        std::abort();
    }
}

void checkNoisyVoicedVowel() {
    constexpr int count = 4096;
    constexpr float fundamental = 196.0f;
    std::vector<float> samples(static_cast<size_t>(count));
    uint32_t state = 0xA341316Cu;
    for (int i = 0; i < count; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(kSampleRate);
        state = state * 1664525u + 1013904223u;
        const float noise = (static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                             static_cast<float>(0x01000000u) - 0.5f) * 0.10f;
        const float voiced =
            0.35f * std::sin(2.0f * kPi * fundamental * t) +
            0.30f * std::sin(4.0f * kPi * fundamental * t + 0.3f) +
            0.18f * std::sin(6.0f * kPi * fundamental * t + 0.6f);
        samples[static_cast<size_t>(i)] = voiced + noise;
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    if (result.f0Hz <= 0.0f || std::abs(result.f0Hz - fundamental) > 5.0f) {
        std::cerr << "Noisy voiced vowel expected " << fundamental
                  << " Hz, got " << result.f0Hz << " Hz\n";
        std::abort();
    }
}

void checkShortGlissandoWindow() {
    // A 42.7 ms analysis frame may straddle a sung pitch transition.
    constexpr int count = 2048;
    constexpr float startHz = 180.0f;
    constexpr float endHz = 240.0f;
    std::vector<float> samples(static_cast<size_t>(count));
    float phase = 0.0f;
    for (int i = 0; i < count; ++i) {
        const float progress = static_cast<float>(i) / static_cast<float>(count - 1);
        const float frequency = startHz + (endHz - startHz) * progress;
        samples[static_cast<size_t>(i)] = 0.65f * std::sin(phase);
        phase += 2.0f * kPi * frequency / static_cast<float>(kSampleRate);
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    // Either a plausible pitch in the sweep or a rejection is safer than an octave error.
    if (result.f0Hz > 0.0f &&
        (result.f0Hz < startHz * 0.90f || result.f0Hz > endHz * 1.10f)) {
        std::cerr << "Glissando produced implausible pitch " << result.f0Hz << " Hz\n";
        std::abort();
    }
}


void checkThresholdSweepDiagnostics() {
    constexpr int count = 4096;
    constexpr float expectedHz = 196.0f;
    std::vector<float> voiced(static_cast<size_t>(count));
    uint32_t state = 0xA341316Cu;
    for (int i = 0; i < count; ++i) {
        const float time = static_cast<float>(i) / static_cast<float>(kSampleRate);
        state = state * 1664525u + 1013904223u;
        const float noise = (static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                             static_cast<float>(0x01000000u) - 0.5f) * 0.10f;
        voiced[static_cast<size_t>(i)] =
            0.35f * std::sin(2.0f * kPi * expectedHz * time) +
            0.30f * std::sin(4.0f * kPi * expectedHz * time + 0.3f) +
            0.18f * std::sin(6.0f * kPi * expectedHz * time + 0.6f) + noise;
    }

    std::vector<float> noiseOnly(static_cast<size_t>(count));
    for (float& sample : noiseOnly) {
        state = state * 1664525u + 1013904223u;
        const float unit = static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                           static_cast<float>(0x01000000u);
        sample = (unit * 2.0f - 1.0f) * 0.25f;
    }

    for (const float threshold : {0.10f, 0.15f, 0.20f, 0.25f}) {
        const auto voiceResult = PitchDetector::analyzeWithThreshold(
            voiced.data(), static_cast<uint32_t>(voiced.size()), kSampleRate, threshold);
        const auto noiseResult = PitchDetector::analyzeWithThreshold(
            noiseOnly.data(), static_cast<uint32_t>(noiseOnly.size()), kSampleRate, threshold);
        const bool voiceCorrect = voiceResult.f0Hz > 0.0f &&
            std::abs(voiceResult.f0Hz - expectedHz) < 5.0f;
        const bool noiseAccepted = noiseResult.f0Hz > 0.0f;
        std::cout << "YIN threshold=" << threshold
                  << " voiced_correct=" << voiceCorrect
                  << " noise_accepted=" << noiseAccepted
                  << " rejected_candidate_score=" << noiseResult.candidateScore
                  << " rejected_confidence=" << noiseResult.confidence << "\n";
        assert(voiceCorrect);
        assert(std::abs(voiceResult.candidateScore - voiceResult.confidence) < 1.0e-6f);
        assert(!noiseAccepted);
        assert(noiseResult.confidence == 0.0f);
        assert(std::isfinite(noiseResult.candidateScore));
        assert(noiseResult.candidateScore >= 0.0f && noiseResult.candidateScore <= 1.0f);
    }

    const auto invalidLow = PitchDetector::analyzeWithThreshold(
        voiced.data(), static_cast<uint32_t>(voiced.size()), kSampleRate, 0.0f);
    const auto invalidHigh = PitchDetector::analyzeWithThreshold(
        voiced.data(), static_cast<uint32_t>(voiced.size()), kSampleRate, 1.0f);
    assert(invalidLow.f0Hz == 0.0f && invalidLow.confidence == 0.0f);
    assert(invalidHigh.f0Hz == 0.0f && invalidHigh.confidence == 0.0f);
}

void checkThresholdSweepAcrossNoiseLevels() {
    constexpr int count = 4096;
    constexpr float expectedHz = 196.0f;
    constexpr float thresholds[] = {0.10f, 0.15f, 0.20f, 0.25f};
    constexpr float noiseAmplitudes[] = {0.05f, 0.15f, 0.30f, 0.50f, 0.75f};

    for (const float noiseAmplitude : noiseAmplitudes) {
        std::vector<float> samples(static_cast<size_t>(count));
        uint32_t state = 0xC8013EA4u;
        for (int i = 0; i < count; ++i) {
            const float time = static_cast<float>(i) / static_cast<float>(kSampleRate);
            state = state * 1664525u + 1013904223u;
            const float unit = static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                               static_cast<float>(0x01000000u);
            const float noise = (unit * 2.0f - 1.0f) * noiseAmplitude;
            const float voiced =
                0.35f * std::sin(2.0f * kPi * expectedHz * time) +
                0.30f * std::sin(4.0f * kPi * expectedHz * time + 0.3f) +
                0.18f * std::sin(6.0f * kPi * expectedHz * time + 0.6f);
            samples[static_cast<size_t>(i)] = voiced + noise;
        }

        for (const float threshold : thresholds) {
            const auto result = PitchDetector::analyzeWithThreshold(
                samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate, threshold);
            const bool correct = result.f0Hz > 0.0f &&
                std::abs(result.f0Hz - expectedHz) < 5.0f;
            const bool accepted = result.f0Hz > 0.0f;
            std::cout << "YIN noise_amplitude=" << noiseAmplitude
                      << " threshold=" << threshold
                      << " voiced_correct=" << correct
                      << " pitch_accepted=" << accepted
                      << " f0_hz=" << result.f0Hz
                      << " confidence=" << result.confidence
                      << " candidate_score=" << result.candidateScore << "\n";

            const bool expectedAccepted =
                (noiseAmplitude <= 0.15f) ||
                (noiseAmplitude == 0.30f && threshold >= 0.20f);
            assert(accepted == expectedAccepted);
            if (expectedAccepted) {
                assert(correct);
                assert(std::abs(result.f0Hz - expectedHz) < 5.0f);
            } else {
                assert(result.f0Hz == 0.0f);
                assert(result.confidence == 0.0f);
            }
        }
    }
}

void checkNoiseOnlyThresholdSweep() {
    constexpr int count = 4096;
    constexpr float thresholds[] = {0.10f, 0.15f, 0.20f, 0.25f};
    constexpr float amplitudes[] = {0.05f, 0.15f, 0.30f, 0.50f, 0.75f};
    constexpr uint32_t seeds[] = {
        0x12345678u, 0xA341316Cu, 0xC8013EA4u, 0xAD90777Du,
        0x7E95761Eu, 0xD1B54A35u, 0x94D049BBu, 0x369DEA0Fu
    };

    for (const float amplitude : amplitudes) {
        for (const float threshold : thresholds) {
            int accepted = 0;
            float highestConfidence = 0.0f;
            for (uint32_t seed : seeds) {
                std::vector<float> samples(static_cast<size_t>(count));
                uint32_t state = seed;
                for (float& sample : samples) {
                    state = state * 1664525u + 1013904223u;
                    const float unit = static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                                       static_cast<float>(0x01000000u);
                    sample = (unit * 2.0f - 1.0f) * amplitude;
                }
                const auto result = PitchDetector::analyzeWithThreshold(
                    samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate, threshold);
                if (result.f0Hz > 0.0f) {
                    ++accepted;
                    highestConfidence = std::max(highestConfidence, result.confidence);
                } else {
                    assert(result.confidence == 0.0f);
                }
            }
            std::cout << "YIN noise_only_amplitude=" << amplitude
                      << " threshold=" << threshold
                      << " false_pitch_accepts=" << accepted
                      << " seeds=8"
                      << " highest_confidence=" << highestConfidence << "\n";
            assert(accepted == 0);
        }
    }
}

void checkWindowRmsMeasurement() {
    constexpr int count = 4096;
    constexpr float amplitude = 0.5f;
    constexpr float dcOffset = 0.2f;
    std::vector<float> samples(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        samples[static_cast<size_t>(i)] = dcOffset + amplitude *
            std::sin(2.0f * kPi * 220.0f * static_cast<float>(i) /
                     static_cast<float>(kSampleRate));
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    const float expectedRms = amplitude / std::sqrt(2.0f);
    assert(result.f0Hz > 0.0f);
    assert(std::abs(result.windowRms - expectedRms) < 0.002f);
    std::cout << "YIN window_rms=" << result.windowRms
              << " expected=" << expectedRms << "\n";
}

void checkNoiseDoesNotLookHighlyConfident() {
    constexpr int count = 4096;
    std::vector<float> samples(static_cast<size_t>(count));
    uint32_t state = 0x12345678u;
    for (float& sample : samples) {
        state = state * 1664525u + 1013904223u;
        const float unit = static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                           static_cast<float>(0x01000000u);
        sample = (unit * 2.0f - 1.0f) * 0.25f;
    }
    const auto result = PitchDetector::analyze(
        samples.data(), static_cast<uint32_t>(samples.size()), kSampleRate);
    // Noise may yield a candidate period, but must not look like a reliable voiced frame.
    assert(result.confidence < 0.55f);
}
}

int main() {
    checkFrequency(110.0f);
    checkFrequency(220.0f);
    checkFrequency(261.6256f);
    checkFrequency(440.0f);
    checkFrequency(880.0f);
    checkFrequency(1000.0f);
    checkFrequency(70.0f);
    // Verify pitch estimation across common Android input sample rates.
    for (const int rate : {44100, 48000, 96000}) {
        checkFrequencyAtRate(110.0f, rate);
        checkFrequencyAtRate(220.0f, rate);
        checkFrequencyAtRate(440.0f, rate);
    }
    checkHarmonicFrequency(220.0f);
    checkAmplitudeEnvelope();
    checkAttackAndDecay();
    checkClippedTone();
    checkDcOffsetAndLowAmplitude();
    checkInvalidInputReturnsNoPitch();
    checkConstantSignalReturnsNoPitch();
    checkNonFiniteInputReturnsNoPitch();
    checkMinimumSupportedBuffer();
    checkVibratoWindow();
    checkVowelLikeWeakFundamental();
    checkNoisyVoicedVowel();
    checkShortGlissandoWindow();
    checkThresholdSweepDiagnostics();
    checkThresholdSweepAcrossNoiseLevels();
    checkNoiseOnlyThresholdSweep();
    checkWindowRmsMeasurement();
    checkNoiseDoesNotLookHighlyConfident();

    std::vector<float> silence(4096, 0.0f);
    const auto silentResult = PitchDetector::analyze(
        silence.data(), static_cast<uint32_t>(silence.size()), kSampleRate);
    assert(silentResult.f0Hz == 0.0f);
    assert(silentResult.confidence == 0.0f);

    std::cout << "Pitch detector synthetic tests passed\n";
    return 0;
}
