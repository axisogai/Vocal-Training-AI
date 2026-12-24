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
- Testes nativos automatizados com senoides, sinais harmônicos, silêncio, envelope de amplitude, clipping, vibrato e ruído determinístico.
- Testes unitários Kotlin e workflow GitHub Actions.
- Checklist de validação em aparelho físico criado em `docs/testing/DEVICE_VALIDATION_CHECKLIST.md`.

## Validação automatizada
- Workflow GitHub Actions #51: aprovado.
- Commit validado: `996780cca812f419fdb5df1b55bce6c61bcae9bd` na branch `main`.
- Testes nativos C++/YIN: aprovados, incluindo os novos cenários sintéticos.
- Testes unitários Kotlin: aprovados.
- Compilação Android: aprovada.
- Artefato `vocal-training-ai-debug.zip` publicado pelo workflow.
- Execução: https://github.com/axisogai/Vocal-Training-AI/actions/runs/51616361441

## Validação ainda pendente
- Instalação e execução do APK em aparelho físico.
- Precisão e estabilidade com voz real.
- Comportamento com vibrato natural, glissando, ataques, decaimentos, ruído e clipping.
- Latência ponta a ponta, underruns, CPU e consumo de bateria.
- Compatibilidade entre microfones e dispositivos.

## Próxima etapa
1. Validar o APK em aparelho Android real, incluindo permissão do microfone, início/fim da captura e retorno do app do segundo plano.
2. Registrar notas sustentadas em região confortável grave, média e aguda, sem forçar a voz.
3. Verificar saltos de oitava, perda de detecção, oscilação excessiva e travamentos.
4. Verificar se o vibrato natural é preservado e se as transições de pitch respondem sem atraso perceptível.
5. Com os resultados físicos, ajustar o estimador e a suavização temporal com base em evidências.
6. Ampliar a bateria automatizada para ataques, decaimentos e glissandos com critérios compatíveis com sinais de pitch variável.

## Observação
A aprovação do CI comprova os testes automatizados e a compilação, mas não comprova ainda a qualidade da análise vocal em condições reais. O APK atual é de depuração, não uma versão de produção ou publicação na Play Store.
