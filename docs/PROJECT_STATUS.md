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
- Testes nativos automatizados com senoides e silêncio.
- Testes unitários Kotlin e workflow GitHub Actions.

## Validação atual
- Testes nativos sintéticos: aprovados no CI.
- Testes unitários Kotlin: aprovados no CI.
- Build do APK: em execução no workflow mais recente; ainda não declarar aprovado.
- Teste em aparelho físico: pendente.
- Precisão com voz real, latência, consumo, estabilidade e compatibilidade entre microfones: ainda não medidos.

## Próxima etapa
Concluir e inspecionar o APK gerado pelo CI. Depois, validar captura em dispositivo físico e ampliar a bateria de testes com harmônicos, vibrato, glissando, ruído e silêncio.
