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
- Backup anterior à mudança de notação: `backup/before-letter-note-notation-20261224`.

## Validação automatizada
- CI #56: aprovado no commit `bce0cf2`; testes nativos, testes Kotlin, compilação Android e APK publicados.
- CI #57: aprovado no commit `812e2be`; testes nativos, testes Kotlin, compilação Android e APK publicados.
- CI #58: aprovada; execução documental no commit `4077161`.
- CI #59: aprovada; atualização do README no commit `14e3b32`.
- CI #60: aprovada; atualização do roadmap no commit `ff7884c`; job `build` concluído com sucesso.
- CI #55 falhou nos testes Kotlin porque foi executado no commit intermediário que alterou a implementação antes da atualização dos testes. A execução seguinte #56, com implementação e testes alinhados, passou integralmente.
- CI #60: https://github.com/axisogai/Vocal-Training-AI/actions/runs/51619812339
- CI #59: https://github.com/axisogai/Vocal-Training-AI/actions/runs/51619806256
- CI #58: https://github.com/axisogai/Vocal-Training-AI/actions/runs/51619771310
- CI #57: https://github.com/axisogai/Vocal-Training-AI/actions/runs/51618489377
- CI #56: https://github.com/axisogai/Vocal-Training-AI/actions/runs/51618467164

## Validação ainda pendente
- Instalação e execução do APK em aparelho físico.
- Precisão e estabilidade com voz real.
- Comportamento com vibrato natural, glissando, ataques, decaimentos, ruído e clipping.
- Latência ponta a ponta, underruns, CPU e consumo de bateria.
- Compatibilidade entre microfones e dispositivos.

## Trabalho documental adicional
- Especificação da calibração assistida publicada em `docs/testing/MICROPHONE_CALIBRATION.md`; define fluxo, métricas, privacidade, limites e critérios de teste. A implementação permanece condicionada à validação física básica.

## Próxima etapa
1. Instalar o APK da CI #60 (ou de uma execução aprovada posterior) e validar permissão do microfone, início/fim da captura e retorno do app do segundo plano.
2. Registrar notas sustentadas em região confortável grave, média e aguda, sem forçar a voz.
3. Verificar saltos de oitava, perda de detecção, oscilação excessiva e travamentos.
4. Verificar se o vibrato natural é preservado e se as transições de pitch respondem sem atraso perceptível.
5. Com os resultados físicos, ajustar o estimador e a suavização temporal com base em evidências.
6. Depois da validação básica, implementar calibração assistida de ambiente/microfone e medições de latência.

## Observação
A aprovação do CI comprova os testes automatizados e a compilação, mas não comprova ainda a qualidade da análise vocal em condições reais. O APK é de depuração, não uma versão de produção ou publicação na Play Store.
