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

## Métrica experimental da janela YIN
- `window_rms`: RMS linear (amplitude normalizada; 1.0 = full scale) calculado após remoção da média, sobre exatamente a janela entregue ao detector YIN.
- `rms_dbfs`: RMS em dBFS do callback de captura; representa outro intervalo temporal e não deve ser comparado diretamente com `window_rms`.
- `candidate_score`: pontuação YIN do melhor candidato quando não há cruzamento do limiar; em quadros aceitos, é igual à confiança calculada no mínimo selecionado. Valor entre 0 e 1; zero também pode significar ausência de candidato válido.
- `candidate_score` e `window_rms` são exportados nos diagnósticos JSON/CSV para investigar rejeições com energia elevada; essas métricas não alteram a aceitação de pitch nem a interface.
- Esta instrumentação permanece experimental até validação em dispositivo; não deve ser usada isoladamente como limiar de voz.

## Regras
Não converter silêncio em nota. Confidence não equivale à pontuação musical. Preservar timestamps originais para sincronização e comparação.
