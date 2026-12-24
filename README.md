# Vocal Training AI

Aplicativo inteligente de treinamento, análise e desenvolvimento vocal.

## Diretrizes
- Primeira plataforma: Android; Windows e iOS em etapas futuras.
- Processamento híbrido, priorizando análise local em tempo real.
- Android: Kotlin + Jetpack Compose; núcleo de áudio C++/Oboe.
- IA especializada para análise vocal e IA generativa para orientação.
- Gravações privadas por padrão; uso em treinamento somente com autorização.

## Estrutura
- `android/app/`: aplicativo Android e protótipo de áudio.
- `android/app/src/main/cpp/`: motor de áudio nativo e integração Oboe/JNI.
- `docs/`: especificações, decisões, protótipos e testes.
- `development/prints/`: capturas de tela e evidências de testes.
- `development/materials/`: pesquisas, referências, datasets e licenças.
- `audio-engine/`, `ai-models/`, `backend/`: módulos planejados para extração conforme evolução.

## Estado atual
A base Android do Protótipo 01 foi adicionada: captura nativa Oboe, métricas de nível, estimativa experimental de F0, apresentação em Compose e testes unitários de conversão de frequência em nota. A compilação CI e os testes em dispositivo ainda estão pendentes; não considerar o protótipo validado.

## Documentos
- [Estado do projeto](docs/PROJECT_STATUS.md)
- [Especificação mestre](docs/project/MASTER_SPECIFICATION.md)
- [Arquitetura](docs/architecture/SYSTEM_ARCHITECTURE.md)
- [Protótipo 01](docs/prototypes/PROTOTYPE-01-ANDROID-AUDIO.md)
- [Plano de testes de áudio](docs/testing/audio/AUDIO_TEST_PLAN.md)
- [Política de datasets](docs/ai/DATASET_POLICY.md)
