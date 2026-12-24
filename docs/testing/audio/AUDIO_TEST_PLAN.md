# Plano de testes de áudio

## Testes sintéticos
- Senoides em frequências conhecidas, cobrindo a faixa de detecção.
- Sinais com segundo e terceiro harmônicos em diferentes amplitudes.
- Glissandos ascendentes e descendentes.
- Vibrato controlado em torno de uma frequência central.
- Silêncio digital, ruído branco/rosa e clipping.
- Mudanças de amplitude, ataques e decaimentos.
- Sinais curtos e frequências próximas aos limites de detecção.

## Testes de voz
- Vozes graves e agudas.
- Notas sustentadas e transições.
- Vibrato natural e straight tone.
- Consoantes, respirações e pausas.
- Ambientes silenciosos e ruidosos.
- Microfone integrado e microfone externo compatível.

## Métricas
Erro de F0 em Hz/cents, taxa de detecção válida, falsos positivos em silêncio, estabilidade temporal, latência ponta a ponta, underruns, CPU e consumo de bateria.

## Critério
Registrar dispositivo, versão do sistema, microfone, taxa de amostragem, configuração e versão do algoritmo. Não aprovar com base apenas em inspeção visual ou em senoides isoladas.
