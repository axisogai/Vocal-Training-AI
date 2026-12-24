# Plano de testes de áudio

## Testes sintéticos
- Senoides em frequências conhecidas.
- Glissandos ascendentes/descendentes.
- Vibrato controlado.
- Silêncio, ruído e clipping.
- Mudanças de amplitude e sinais com harmônicos.

## Testes de voz
- Vozes graves e agudas.
- Notas sustentadas e transições.
- Vibrato natural.
- Consoantes, respirações e pausas.
- Ambientes silenciosos e ruidosos.

## Métricas
Erro de F0 em Hz/cents, taxa de detecção válida, falsos positivos em silêncio, latência ponta a ponta, underruns, CPU e consumo.

## Critério
Registrar dispositivo, versão do sistema, microfone, taxa de amostragem, configuração e versão do algoritmo. Não aprovar com base apenas em inspeção visual.
