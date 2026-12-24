# Vocal Training AI

Aplicativo inteligente de treinamento, análise e desenvolvimento vocal.

## Diretrizes
- Primeira plataforma: Android; Windows e iOS em etapas futuras.
- Processamento híbrido, priorizando análise local em tempo real.
- Android: Kotlin + Jetpack Compose; núcleo de áudio C++/Oboe.
- IA especializada para análise vocal e IA generativa para orientação.
- Gravações privadas por padrão; uso em treinamento somente com autorização.
- Notas exibidas em notação internacional por letras (C, C#, D, D#, E, F, F#, G, G#, A, A#, B) com número da oitava, por exemplo A4 e C#4.

## Estrutura
- `android/app/`: aplicativo Android e protótipo de áudio.
- `android/app/src/main/cpp/`: motor de áudio nativo e integração Oboe/JNI.
- `docs/`: especificações, decisões, protótipos e testes.
- `development/prints/`: capturas de tela e evidências de testes.
- `development/materials/`: pesquisas, referências, datasets e licenças.
- `audio-engine/`, `ai-models/`, `backend/`: módulos planejados para extração conforme evolução.

## Estado atual
O Protótipo 01 contém captura nativa Oboe, métricas RMS/pico/clipping, estimativa experimental de frequência fundamental baseada em YIN e exibição de nota/cents. As notas aparecem por letras (ex.: A4), não por nomes por extenso. Testes nativos e Kotlin, compilação Android e publicação de APK debug passaram na CI #68.

A validação em aparelho físico ainda está pendente. A aprovação da CI não comprova precisão com voz real, latência percebida ou comportamento em diferentes microfones.

## Documentos
- [Estado do projeto](docs/PROJECT_STATUS.md)
- [Especificação mestre](docs/project/MASTER_SPECIFICATION.md)
- [Roadmap](docs/project/ROADMAP.md)
- [Arquitetura](docs/architecture/SYSTEM_ARCHITECTURE.md)
- [Protótipo 01](docs/prototypes/PROTOTYPE-01-ANDROID-AUDIO.md)
- [Checklist de validação em aparelho](docs/testing/DEVICE_VALIDATION_CHECKLIST.md)
- [Plano de testes de áudio](docs/testing/audio/AUDIO_TEST_PLAN.md)
- [Política de datasets](docs/ai/DATASET_POLICY.md)
