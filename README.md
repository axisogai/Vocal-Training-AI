# Vocal Training AI

Plataforma inteligente de treinamento, análise e desenvolvimento vocal.

## Diretrizes
- Primeira plataforma: Android; Windows e iOS em etapas futuras.
- Processamento híbrido, priorizando análise local em tempo real.
- Android: Kotlin/Jetpack Compose; núcleo de áudio C++/Oboe.
- IA especializada para análise vocal e IA generativa para orientação.
- Gravações privadas por padrão; uso em treinamento somente com autorização.

## Estrutura
- `android/`: aplicativo Android.
- `audio-engine/`: motor de áudio independente da interface.
- `ai-models/`: treinamento, avaliação e inferência de modelos.
- `backend/`: APIs e serviços em nuvem.
- `docs/`: especificações e decisões técnicas.
- `development/prints/`: capturas de tela e evidências de testes.
- `development/materials/`: pesquisas, referências, datasets e licenças.
- `development/prototypes/`: experimentos.
- `tests/`: testes e validação.
- `tools/`: ferramentas auxiliares.

Estado: repositório inicial de planejamento; nenhum módulo de produção implementado.

## Engenharia — próximos documentos
- Estado atual: `docs/PROJECT_STATUS.md`
- Arquitetura e contratos: `docs/architecture/`
- Decisões arquiteturais (ADRs): `docs/architecture/decisions/`
- Protótipo 01: `docs/prototypes/PROTOTYPE-01-ANDROID-AUDIO.md`
- Plano de testes de áudio: `docs/testing/audio/AUDIO_TEST_PLAN.md`

O primeiro protótipo valida captura e análise de pitch. Classificação de técnicas vocais e avaliação completa ficam para fases posteriores.
