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

void checkWindowTelemetry() {
    auto voiced = sine(220.0f, kSampleRate, 4096);
    const auto voicedResult = PitchDetector::analyze(
        voiced.data(), static_cast<uint32_t>(voiced.size()), kSampleRate);
    assert(voicedResult.f0Hz > 0.0f);
    assert(std::abs(voicedResult.candidateScore - voicedResult.confidence) < 1.0e-6f);

    float mean = 0.0f;
    for (float sample : voiced) mean += sample;
    mean /= static_cast<float>(voiced.size());
    float energy = 0.0f;
    for (float sample : voiced) {
        const float centered = sample - mean;
        energy += centered * centered;
    }
    const float expectedRms = std::sqrt(energy / static_cast<float>(voiced.size()));
    assert(std::abs(voicedResult.windowRms - expectedRms) < 1.0e-6f);

    std::vector<float> noise(4096);
    uint32_t state = 0x12345678u;
    for (float& sample : noise) {
        state = state * 1664525u + 1013904223u;
        const float unit = static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                           static_cast<float>(0x01000000u);
        sample = (unit * 2.0f - 1.0f) * 0.25f;
    }
    const auto noiseResult = PitchDetector::analyze(
        noise.data(), static_cast<uint32_t>(noise.size()), kSampleRate);
    assert(std::isfinite(noiseResult.windowRms) && noiseResult.windowRms > 0.0f);
    assert(std::isfinite(noiseResult.candidateScore));
    assert(noiseResult.candidateScore >= 0.0f && noiseResult.candidateScore <= 1.0f);
    if (noiseResult.f0Hz > 0.0f) {
        assert(std::abs(noiseResult.candidateScore - noiseResult.confidence) < 1.0e-6f);
    } else {
        assert(noiseResult.confidence == 0.0f);
    }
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

void checkLowVoiceWindowCharacterization() {
    // Diagnostic-only matrix: do not change production thresholds based on synthetic data.
    // It characterizes low fundamentals across window lengths, vocal amplitudes and noise.
    constexpr float frequencies[] = {65.4064f, 73.4162f, 82.4069f, 98.0f, 130.8128f};
    constexpr float amplitudes[] = {0.015f, 0.03f, 0.06f};
    constexpr float noiseAmplitudes[] = {0.0f, 0.005f, 0.015f};
    constexpr uint32_t windowSizes[] = {2048, 4096, 6144};

    std::cout << "LOW_VOICE_MATRIX frequency_hz amplitude noise window f0 score rms\n";
    for (const uint32_t count : windowSizes) {
        for (const float frequency : frequencies) {
            for (const float amplitude : amplitudes) {
                for (const float noiseAmplitude : noiseAmplitudes) {
                    std::vector<float> samples(count);
                    uint32_t state = 0x6D2B79F5u;
                    float phase = 0.0f;
                    for (uint32_t i = 0; i < count; ++i) {
                        const float time = static_cast<float>(i) /
                                           static_cast<float>(kSampleRate);
                        const float voiced =
                            amplitude * std::sin(phase) +
                            amplitude * 0.45f * std::sin(2.0f * phase + 0.2f) +
                            amplitude * 0.20f * std::sin(3.0f * phase + 0.5f);
                        state = state * 1664525u + 1013904223u;
                        const float unit =
                            static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                            static_cast<float>(0x01000000u);
                        const float noise = (unit * 2.0f - 1.0f) * noiseAmplitude;
                        samples[i] = voiced + noise;
                        phase += 2.0f * kPi * frequency /
                                 static_cast<float>(kSampleRate);
                        (void)time;
                    }

                    const auto result = PitchDetector::analyze(
                        samples.data(), count, kSampleRate);
                    assert(std::isfinite(result.windowRms));
                    assert(std::isfinite(result.candidateScore));
                    assert(result.candidateScore >= 0.0f &&
                           result.candidateScore <= 1.0f);
                    if (frequency >= 70.0f && result.f0Hz > 0.0f) {
                        // Any accepted candidate must remain near the true fundamental.
                        if (std::abs(result.f0Hz - frequency) > frequency * 0.10f) {
                            std::cerr << "Low-voice matrix octave/period error: expected "
                                      << frequency << " Hz, got " << result.f0Hz << " Hz\n";
                            std::abort();
                        }
                    }
                    std::cout << frequency << ' ' << amplitude << ' '
                              << noiseAmplitude << ' ' << count << ' '
                              << result.f0Hz << ' ' << result.candidateScore << ' '
                              << result.windowRms << '\n';
                }
            }
        }
    }
}


void checkLowFrequencyBoundary() {
    constexpr uint32_t count = 6144;
    for (const float frequency : {73.4162f, 82.4069f, 98.0f, 130.8128f}) {
        std::vector<float> samples(count);
        float phase = 0.0f;
        for (uint32_t i = 0; i < count; ++i) {
            samples[i] =
                0.03f * std::sin(phase) +
                0.0135f * std::sin(2.0f * phase + 0.2f) +
                0.006f * std::sin(3.0f * phase + 0.5f);
            phase += 2.0f * kPi * frequency / static_cast<float>(kSampleRate);
        }
        const auto result = PitchDetector::analyze(
            samples.data(), count, kSampleRate);
        if (result.f0Hz <= 0.0f ||
            std::abs(result.f0Hz - frequency) > frequency * 0.05f) {
            std::cerr << "Low-frequency voiced tone expected " << frequency
                      << " Hz, got " << result.f0Hz << " Hz; score="
                      << result.candidateScore << " rms=" << result.windowRms << '\n';
            std::abort();
        }
    }

    // C2 is below the nominal 70 Hz search boundary, but interpolation can
    // still recover it. Preserve the observed behavior as a regression check.
    std::vector<float> belowFloor(count);
    float phase = 0.0f;
    constexpr float c2Hz = 65.4064f;
    for (uint32_t i = 0; i < count; ++i) {
        belowFloor[i] = 0.03f * std::sin(phase);
        phase += 2.0f * kPi * c2Hz / static_cast<float>(kSampleRate);
    }
    const auto belowFloorResult = PitchDetector::analyze(
        belowFloor.data(), count, kSampleRate);
    if (belowFloorResult.f0Hz <= 0.0f ||
        std::abs(belowFloorResult.f0Hz - c2Hz) > c2Hz * 0.05f) {
        std::cerr << "C2 boundary characterization expected " << c2Hz
                  << " Hz, got " << belowFloorResult.f0Hz << " Hz; score="
                  << belowFloorResult.candidateScore << '\n';
        std::abort();
    }
}


void checkHighEnergyVocalInstabilityCharacterization() {
    constexpr float frequencies[] = {82.4069f, 98.0f, 130.8128f, 196.0f};
    constexpr float vibratoDepths[] = {0.02f, 0.05f, 0.10f};
    constexpr float noiseAmplitudes[] = {0.0f, 0.04f, 0.08f};
    constexpr uint32_t count = 4096;
    std::cout << "HIGH_ENERGY_VOCAL_MATRIX frequency vibrato noise f0 score rms\\n";
    for (float frequency : frequencies) {
        for (float depth : vibratoDepths) {
            for (float noiseAmplitude : noiseAmplitudes) {
                std::vector<float> samples(count);
                uint32_t state = 0x31415926u;
                float phase = 0.0f;
                for (uint32_t i = 0; i < count; ++i) {
                    const float t = static_cast<float>(i) / static_cast<float>(kSampleRate);
                    const float instantaneous = frequency *
                        (1.0f + depth * std::sin(2.0f * kPi * 5.5f * t));
                    phase += 2.0f * kPi * instantaneous / static_cast<float>(kSampleRate);
                    state = state * 1664525u + 1013904223u;
                    const float unit = static_cast<float>((state >> 8) & 0x00FFFFFFu) /
                                       static_cast<float>(0x01000000u);
                    const float noise = (unit * 2.0f - 1.0f) * noiseAmplitude;
                    samples[i] = 0.24f * std::sin(phase) +
                                 0.12f * std::sin(2.0f * phase + 0.2f) +
                                 0.06f * std::sin(3.0f * phase + 0.5f) + noise;
                }
                const auto result = PitchDetector::analyze(samples.data(), count, kSampleRate);
                assert(std::isfinite(result.windowRms));
                assert(std::isfinite(result.candidateScore));
                assert(result.candidateScore >= 0.0f && result.candidateScore <= 1.0f);
                assert(result.windowRms > 0.10f);
                if (result.f0Hz > 0.0f) {
                    assert(std::abs(result.f0Hz - frequency) <= frequency * 0.25f);
                    assert(std::abs(result.candidateScore - result.confidence) < 1.0e-6f);
                } else {
                    assert(result.confidence == 0.0f);
                }
                std::cout << frequency << ' ' << depth << ' ' << noiseAmplitude << ' '
                          << result.f0Hz << ' ' << result.candidateScore << ' '
                          << result.windowRms << '\\n';
            }
        }
    }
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
    checkWindowTelemetry();
    checkNoiseDoesNotLookHighlyConfident();
    checkLowVoiceWindowCharacterization();
    checkLowFrequencyBoundary();
    checkHighEnergyVocalInstabilityCharacterization();

    std::vector<float> silence(4096, 0.0f);
    const auto silentResult = PitchDetector::analyze(
        silence.data(), static_cast<uint32_t>(silence.size()), kSampleRate);
    assert(silentResult.f0Hz == 0.0f);
    assert(silentResult.confidence == 0.0f);

    std::cout << "Pitch detector synthetic tests passed\n";
    return 0;
}
