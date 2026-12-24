# Protótipo 01 — Captura e análise de áudio Android

## Objetivo
Validar captura estável, calibração e estimativa de pitch em tempo real antes de implementar avaliação vocal completa.

## Implementação inicial publicada
- Aplicativo Kotlin/Jetpack Compose.
- Captura nativa C++ via Oboe, solicitando modo de baixa latência.
- Buffer circular SPSC e thread de análise separada do callback.
- Métricas RMS, pico e clipping.
- Estimativa experimental de F0 por autocorrelação normalizada.
- Conversão de F0 para nome de nota e desvio em cents.
- Indicador de confiança experimental.
- Testes unitários iniciais da conversão de frequência.

## Limitações conhecidas
O estimador atual é uma primeira linha de base, não um detector vocal de qualidade de produção. Ainda pode apresentar erros de oitava, instabilidade em harmônicos, ruído e transições. A confiança atual é correlação do sinal, não uma probabilidade calibrada de acerto. O valor de cents é relativo à nota MIDI mais próxima.

## Próximas etapas
1. Compilar via CI e corrigir falhas.
2. Adicionar testes de sinais sintéticos ao núcleo de análise.
3. Medir erro em cents, falsos positivos em silêncio e latência.
4. Comparar autocorrelação com YIN/MPM e selecionar por benchmark.
5. Implementar suavização temporal sem esconder transições reais.
6. Testar em aparelho físico, microfone integrado e ambiente ruidoso.

## Aceitação
- Sem bloqueio da UI ou callback.
- Testes com sinais sintéticos conhecidos.
- Testes com vozes reais em diferentes registros.
- Latência, CPU, bateria e underruns registrados.
- Comportamento documentado em mais de um dispositivo.
