# Roadmap

## Fase 0 — Fundação
- [x] Definir Android como primeira plataforma.
- [x] Definir processamento híbrido e motor independente da UI.
- [x] Documentar arquitetura, contratos e política de dados.
- [x] Estabelecer CI e estrutura Android compilável.

## Fase 1 — Protótipo de áudio
- [x] Captura inicial de microfone com Oboe.
- [x] Bufferização e análise fora do callback de áudio.
- [x] Métricas iniciais de nível RMS, pico e clipping.
- [x] Estimativa experimental de F0 e conversão para nota/cents.
- [x] Exibição em tempo real da nota com notação por letras (ex.: A4, C#4).
- [x] Testes sintéticos iniciais de pitch, vibrato, ruído, clipping, ataques e decaimentos.
- [x] Especificação da calibração assistida de ambiente/microfone (`docs/testing/MICROPHONE_CALIBRATION.md`).
- [ ] Implementar calibração assistida após validação física básica.
- [ ] Medição de latência ponta a ponta, underruns, CPU e bateria em aparelhos reais.
- [ ] Validação de estabilidade e precisão com voz real.
- [ ] Gravação e reprodução.
- [ ] Testes em diferentes aparelhos e microfones.

## Fase 2 — Treinamento vocal
- [ ] Referência melódica e comparação com a voz.
- [ ] Métricas de afinação, ritmo e sustentação.
- [ ] Exercícios e feedback contextual.

## Fase 3 — Inteligência vocal
- [ ] Classificação temporal de técnicas/registros.
- [ ] Avaliação especializada e calibração de confiança.
- [ ] Relatórios e acompanhamento de evolução.

## Fase 4 — Conteúdo e expansão
- [ ] Letras sincronizadas, partituras/OMR e separação de stems.
- [ ] Backend opcional, sincronização e biblioteca de conteúdo.
- [ ] Avaliar Windows e iOS após estabilizar Android.

## Critério para avançar
A Fase 1 só será considerada validada após os testes em aparelho físico. A aprovação da CI comprova compilação e testes automatizados, não a qualidade da análise vocal em uso real.
