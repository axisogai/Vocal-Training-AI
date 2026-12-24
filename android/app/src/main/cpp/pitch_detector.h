#pragma once

#include <cstdint>

struct PitchEstimate {
    float f0Hz = 0.0f;
    float cents = 0.0f;
    float confidence = 0.0f;
    float candidateScore = 0.0f;
    // Mean-removed RMS of the exact input window analyzed by YIN (full-scale = 1.0).
    float windowRms = 0.0f;
};

class PitchDetector final {
public:
    static PitchEstimate analyze(const float* samples, uint32_t count, int32_t sampleRate);
    // Experimental threshold entry point; production callers continue using analyze().
    static PitchEstimate analyzeWithThreshold(
        const float* samples, uint32_t count, int32_t sampleRate, float threshold);
};
