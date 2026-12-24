# Protótipo 01 — Captura e análise de áudio Android

## Objetivo
Validar captura estável, calibração e estimativa de pitch em tempo real antes de implementar avaliação vocal completa.

## Implementação publicada
- Aplicativo Kotlin/Jetpack Compose.
- Captura nativa C++ via Oboe, solicitando modo de baixa latência.
- Buffer circular SPSC e thread de análise separada do callback.
- Métricas RMS, pico e clipping.
- Estimativa experimental de F0 baseada em YIN, executada fora do callback de áudio.
- Conversão de F0 para nome de nota e desvio em cents.
- Indicador de confiança experimental.
- Testes nativos com sinais sintéticos e testes unitários Kotlin.

## Limitações conhecidas
Este é um protótipo técnico, não um detector vocal de produção. O estimador pode falhar em sinais ruidosos, transientes, registros fora da faixa configurada, harmônicos dominantes e mudanças rápidas de nota. A confiança atual deriva do valor de diferença normalizada do YIN; não é uma probabilidade calibrada de acerto. O valor de cents é relativo à nota MIDI mais próxima. Ainda não há suavização temporal ou avaliação de vibrato.

## Próximas etapas
1. Concluir compilação Android via CI e inspecionar o APK.
2. Expandir testes sintéticos para sinais harmônicos, vibrato, glissando, ruído e clipping.
3. Medir erro em cents, falsos positivos em silêncio e taxa de detecção válida.
4. Comparar YIN com MPM e outras variantes por benchmark.
5. Implementar suavização temporal com baixa latência sem ocultar transições reais.
6. Testar em aparelho físico, microfone integrado e ambiente ruidoso.

## Aceitação
- Sem bloqueio da UI ou callback de áudio.
- Testes com sinais sintéticos conhecidos e vozes reais em diferentes registros.
- Latência, CPU, bateria e underruns registrados.
- Comportamento documentado em mais de um dispositivo.
