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
- Notas exibidas em notação internacional por letras e oitava (ex.: A4, C#4), sem nomes por extenso na leitura principal.
- Testes nativos automatizados com senoides, sinais harmônicos, silêncio, envelope, ataques, decaimentos, clipping, vibrato e ruído determinístico.
- Testes unitários Kotlin para notas naturais, sustenidos, oitavas e frequências inválidas.
- Workflow GitHub Actions, checklist físico e especificação de calibração assistida publicados.
- Backups documentados em `backup/` antes de mudanças relevantes.

## Validação automatizada
- CI #56 a #80: execuções aprovadas em seus respectivos commits.
- CI #67: commit `98d3ed4`; testes nativos, Kotlin, compilação Android e APK publicados.
- CI #68: commit `d13b94f`; testes nativos, Kotlin, compilação Android e APK publicados.
- [CI #68 — APK debug](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51623129078)
- [CI #67](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51623101018)
- [CI #66](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51622600515)
- CI #73: commit `b05aec8`; cobertura de frequências em 44,1, 48 e 96 kHz — aprovada.
- CI #74: commit `abd4e3e`; entradas inválidas, sinal constante e buffer mínimo — aprovada.
- CI #75: commit `a09051e`; teste de sinal constante e buffer mínimo — aprovada.
- CI #76: commit `376cb74`; rejeição de amostras não finitas (`NaN`/infinito) no detector — aprovada.
- CI #77–#79: tentativas intermediárias de correção de formatação dos testes — falharam; os problemas foram corrigidos e a CI #80 passou.
- CI #80: commit `eebe4aa`; fonte dos testes normalizada e diagnósticos corrigidos — aprovada.
- [CI #76 — APK debug atualizado](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51631361895)
- [CI #80](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51631445481)

## Validação documental recente
- CI #69: commit `d01ecc6`; sincronização do README com o artefato da CI #68 — aprovada.
- CI #70: commit `24f1040`; registro das CI #67 e #68 no estado do projeto — aprovada.
- CI #71: commit `c495975`; checklist físico apontando para o APK da CI #68 — aprovada.
- As três execuções alteraram apenas documentação; não geraram uma nova versão funcional do aplicativo.

## Validação ainda pendente
- Instalação e execução do APK da CI #76 em aparelho físico.
- Precisão e estabilidade com voz real.
- Comportamento com vibrato natural, glissando, ataques, decaimentos, ruído e clipping.
- Latência ponta a ponta, underruns, CPU e consumo de bateria.
- Compatibilidade entre microfones e dispositivos.

## Próxima etapa
1. Instalar o APK da CI #76 e validar permissão do microfone, início/fim da captura e retorno do app do segundo plano.
2. Registrar notas sustentadas em regiões confortáveis grave, média e aguda, sem forçar a voz.
3. Verificar saltos de oitava, perda de detecção, oscilação excessiva e travamentos.
4. Verificar se o vibrato natural é preservado e se as transições de pitch respondem sem atraso perceptível.
5. Ajustar o estimador e a suavização temporal somente com base nos resultados físicos.
6. Após a validação básica, implementar calibração assistida e medições de latência.

## Observação
A aprovação do CI comprova testes automatizados e compilação, mas não comprova a qualidade da análise vocal em condições reais. O APK é de depuração, não uma versão de produção ou publicação na Play Store.
