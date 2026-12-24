# Estado do projeto

Atualizado em 2026-12-24.

## Concluído
- Repositório, estrutura documental e decisões arquiteturais publicados.
- Android definido como primeira plataforma, com expansão futura preparada.
- Aplicativo Android em Kotlin e Jetpack Compose.
- Captura nativa C++/Oboe em mono, solicitando modo de baixa latência.
- Buffer circular SPSC e análise em thread separada do callback de áudio.
- Métricas de nível RMS, pico e clipping.
- Estimador inicial de frequência fundamental baseado em YIN, com conversão para nota e cents.
- Exibição das notas usando notação internacional por letras: C, C#, D, D#, E, F, F#, G, G#, A, A#, B, seguida da oitava (ex.: A4, C#4). Não usar nomes por extenso em português na leitura principal.
- Testes nativos automatizados com senoides, sinais harmônicos, silêncio, envelope de amplitude, ataques, decaimentos, clipping, vibrato e ruído determinístico.
- Testes unitários Kotlin para notas naturais, sustenidos, oitavas e frequências inválidas.
- Workflow GitHub Actions e checklist de validação em aparelho físico em `docs/testing/DEVICE_VALIDATION_CHECKLIST.md`.
- Especificação da calibração assistida publicada em `docs/testing/MICROPHONE_CALIBRATION.md`.
- Checklist físico atualizado para instalar o artefato da CI #66.
- Backup anterior à mudança de notação: `backup/before-letter-note-notation-20261224`.
- Backup anterior ao registro das CI #65–66: `backup/before-ci-65-66-status-20261224`.

## Validação automatizada
- CI #56: aprovada no commit `bce0cf2`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #57: aprovada no commit `812e2be`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #58: aprovada; documentação no commit `4077161`.
- CI #59: aprovada; README no commit `14e3b32`.
- CI #60: aprovada; roadmap no commit `ff7884c`.
- CI #61: aprovada no commit `303a6ab`.
- CI #62: aprovada no commit `b4094b6`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #63: aprovada no commit `9471e26`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #64: aprovada no commit `1a4dea2`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #65: aprovada no commit `b258d47`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #66: aprovada no commit `d4446df`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #55 falhou nos testes Kotlin em um commit intermediário, antes da atualização dos testes; a CI #56, com implementação e testes alinhados, passou integralmente.
- [CI #66](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51622600515) · [CI #65](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51622381467) · [CI #64](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51621701161)
- [CI #63](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51621695135) · [CI #62](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51621681860)
- [CI #61](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51620562976) · [CI #60](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51619812339) · [CI #59](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51619806256)

## Validação ainda pendente
- Instalação e execução do APK em aparelho físico.
- Precisão e estabilidade com voz real.
- Comportamento com vibrato natural, glissando, ataques, decaimentos, ruído e clipping.
- Latência ponta a ponta, underruns, CPU e consumo de bateria.
- Compatibilidade entre microfones e dispositivos.

## Próxima etapa
1. Instalar o APK da CI #66 e validar permissão do microfone, início/fim da captura e retorno do app do segundo plano.
2. Registrar notas sustentadas em regiões confortáveis grave, média e aguda, sem forçar a voz.
3. Verificar saltos de oitava, perda de detecção, oscilação excessiva e travamentos.
4. Verificar se o vibrato natural é preservado e se as transições de pitch respondem sem atraso perceptível.
5. Com os resultados físicos, ajustar o estimador e a suavização temporal com base em evidências.
6. Depois da validação básica, implementar calibração assistida de ambiente/microfone e medições de latência.

## Observação
A aprovação do CI comprova os testes automatizados e a compilação, mas não comprova ainda a qualidade da análise vocal em condições reais. O APK é de depuração, não uma versão de produção ou publicação na Play Store.
