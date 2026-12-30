# Vocal diagnostic analysis — 2026-12-27

## Source and scope

Analysis of the user-provided `vocal-diagnostics.json` exported on 2026-12-27.
- App: `com.axisogai.vocaltrainingai`, version `0.1.0`, version code 1.
- Device: Xiaomi 2412DPC0AG, Android 17 / API 37.
- Session: 170.095 s; 100 ms diagnostic sampling interval.
- Audio recording was not included. This report analyzes telemetry only and cannot identify phonetic or acoustic causes with certainty.

## Capture integrity

- 1,660 diagnostic samples.
- 48 kHz, mono throughout.
- 0 dropped frames.
- 0 clipping samples.
- Maximum observed analysis duration: 11.891 ms.
- One final sample reports `running=false`, consistent with capture having stopped.

The capture path appears operational; there is no telemetry evidence of dropped audio frames or clipping.

## Pitch acceptance

- Accepted pitch samples: 546 / 1,660 (32.89%).
- Rejected samples: 1,114 / 1,660 (67.11%).
- Accepted `candidate_score`: min 0.850219, median 0.9093, mean 0.9140.
- Rejected `candidate_score`: max 0.849052, median 0.5750, mean 0.5634.
- No rejected sample reached 0.85; all accepted samples were at or above the configured acceptance boundary.

This confirms consistent application of the current score boundary. It does not prove that the boundary is optimal for singing.

## High-energy rejections

Rejected samples by exact YIN-window RMS:
- `window_rms >= 0.05`: 1,058.
- `window_rms >= 0.10`: 547.
- `window_rms >= 0.15`: 217.
- `window_rms >= 0.20`: 51.
- `window_rms >= 0.25`: 6.

Among rejected samples with `window_rms >= 0.15`, 104 had a candidate score >= 0.75 and 62 had a score >= 0.80. The highest such rejected score was 0.849052 at 30.152 s with window RMS 0.1951.

Therefore, rejected samples cannot all be classified as silence or low-level input. Some energetic windows contain a periodicity/candidate score just below the current boundary; others are substantially below it.

## Variation over time

Accepted rate in successive 10-second bins varied substantially:
- 0–10 s: 64.3%.
- 10–20 s: 27.8%.
- 20–30 s: 27.8%.
- 30–40 s: 24.7%.
- 40–50 s: 51.0%.
- 50–60 s: 22.7%.
- 60–70 s: 11.2%.
- 70–80 s: 43.3%.
- 80–90 s: 20.4%.
- 90–100 s: 55.1%.
- 100–110 s: 52.6%.
- 110–120 s: 19.4%.
- 120–130 s: 12.2%.
- 130–140 s: 43.9%.
- 140–150 s: 44.9%.
- 150–160 s: 30.9%.
- 160–170 s: 7.1%.

The strong temporal variation suggests that the result depends on the signal content within each segment rather than a uniform capture failure. Without raw audio, attacks, consonants, transitions, breath/noise, register changes, and irregular vocal periodicity cannot be separated.

## Comparison with earlier device diagnostic

The prior PR #2 diagnostic recorded 1,058 samples with 62.48% accepted. This new session has 32.89% accepted. These sessions are not controlled repetitions and may contain different vocal material, so the rate difference is not evidence of a regression by itself. The new telemetry nevertheless confirms many energetic rejected windows and provides exact-window RMS plus candidate scores for investigation.

## Engineering decision

1. Do not lower the YIN threshold based on this report alone.
2. Keep the current production acceptance behavior unchanged.
3. Next investigate the detector's local-minimum/periodicity behavior on synthetic signals with controlled jitter, breath/noise admixture, vibrato, attacks, and transitions.
4. Add deterministic native tests before considering any detector behavior change.
5. If another device recording is requested, use a controlled sequence of sustained vowels and glides with clear segment boundaries. Raw audio remains opt-in and was not collected in this session.

This report is diagnostic evidence only; it does not claim a root cause or validate a new detection threshold.
