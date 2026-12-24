# Estado do projeto

Atualizado em 2026-12-24.

## Concluído
- Repositório, estrutura documental e decisões arquiteturais publicados.
- Android definido como primeira plataforma, com expansão futura preparada.
- Esqueleto Gradle do aplicativo Android com Kotlin e Jetpack Compose.
- Integração nativa C++/Oboe com captura mono, baixa latência solicitada e buffer circular.
- Ponte JNI e apresentação inicial de F0, nota, cents, confiança, RMS, pico e clipping.
- Conversão frequência/nota isolada e testes unitários iniciais.
- Workflow GitHub Actions para compilação debug.

## Pendente de validação
- A execução do workflow CI ainda não foi confirmada.
- Compilação local não executada neste ambiente por ausência de Gradle e Android SDK.
- Testes em aparelho físico ainda não realizados.
- Precisão, estabilidade, latência, consumo e comportamento em microfones diferentes ainda não medidos.

## Próxima etapa
Obter uma compilação debug aprovada; corrigir eventuais falhas de build; depois validar captura e sinais sintéticos. Somente após esses resultados solicitar teste físico de microfone e voz.
