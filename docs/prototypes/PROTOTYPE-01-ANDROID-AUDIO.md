# Protótipo 01 — Captura e análise de áudio Android

## Objetivo
Validar captura estável, calibração e estimativa de pitch em tempo real antes de implementar avaliação vocal completa.

## Escopo
1. Permissão e captura de microfone.
2. Diagnóstico de taxa de amostragem, clipping, ruído e silêncio.
3. Buffer circular e quadros com timestamp.
4. Estimativa F0 e conversão para nota MIDI/cents.
5. Indicador visual e gráfico temporal.
6. Gravação e reprodução de amostra.

## Fora de escopo
Classificação de técnicas vocais, separação de stems, avaliação completa e IA generativa.

## Aceitação
- Sem bloqueio da UI ou callback.
- Testes com sinais sintéticos conhecidos.
- Testes com vozes reais em diferentes registros.
- Latência, CPU, bateria e underruns registrados.
- Comportamento documentado em mais de um dispositivo.
