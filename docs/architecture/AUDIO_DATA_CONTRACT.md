# Contrato de dados de áudio e análise

## Princípios
Todos os eventos usam relógio monotônico da sessão, unidade explícita, origem e versão do algoritmo. Valores desconhecidos devem ser nulos/indeterminados, nunca inventados.

## AudioFrame
- session_id
- timestamp_ns
- sample_rate_hz
- channel_count
- frame_count
- pcm_format
- samples (buffer de áudio; não duplicar em logs)

## PitchEstimate
- timestamp_ns
- f0_hz
- midi_note (opcional)
- cents_deviation
- confidence (0..1)
- voiced_probability (0..1)
- algorithm_id e algorithm_version

## QualityMetrics
- rms_dbfs
- peak_dbfs
- clipping_detected
- noise_estimate_dbfs
- input_latency_ms (quando mensurável)

## Regras
Não converter silêncio em nota. Confidence não equivale à pontuação musical. Preservar timestamps originais para sincronização e comparação.
