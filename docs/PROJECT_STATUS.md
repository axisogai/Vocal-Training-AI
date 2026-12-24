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
- Testes unitários Kotlin, incluindo conversão para notação por letras, sustenidos e frequências inválidas.
- Workflow GitHub Actions.
- Checklist de validação em aparelho físico criado em `docs/testing/DEVICE_VALIDATION_CHECKLIST.md`.

## Validação automatizada
- Workflow GitHub Actions #54: aprovado para o commit documental anterior.
- Execução #54: https://github.com/axisogai/Vocal-Training-AI/actions/runs/51617687787
- O workflow #54 confirmou testes nativos C++/YIN, testes Kotlin, compilação Android e publicação do artefato.
- Alteração de notação por letras está em uma nova execução de CI; não considerar validada até a conclusão desse workflow.
- Backup anterior à alteração: `backup/before-letter-note-notation-20261224`.

## Validação ainda pendente
- Instalação e execução do APK em aparelho físico.
- Precisão e estabilidade com voz real.
- Comportamento com vibrato natural, glissando, ataques, decaimentos, ruído e clipping.
- Latência ponta a ponta, underruns, CPU e consumo de bateria.
- Compatibilidade entre microfones e dispositivos.

## Próxima etapa
1. Confirmar CI da notação por letras.
2. Após CI aprovado, instalar o APK atualizado em aparelho Android real.
3. Validar permissão do microfone, início/fim da captura e retorno do app do segundo plano.
4. Registrar notas sustentadas em região confortável grave, média e aguda, sem forçar a voz.
5. Verificar saltos de oitava, perda de detecção, oscilação excessiva e travamentos.
6. Verificar se o vibrato natural é preservado e se as transições de pitch respondem sem atraso perceptível.
7. Com os resultados físicos, ajustar o estimador e a suavização temporal com base em evidências.

## Observação
A aprovação do CI comprova os testes automatizados e a compilação, mas não comprova ainda a qualidade da análise vocal em condições reais. O APK é de depuração, não uma versão de produção ou publicação na Play Store.
