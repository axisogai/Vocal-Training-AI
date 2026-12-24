# Arquitetura do sistema

## Camadas
- **Android UI:** Kotlin + Jetpack Compose; apresentação e interação.
- **Audio Engine:** C++ com Oboe/AAudio; captura, buffers e processamento de baixa latência.
- **Vocal Analysis Engine:** módulos desacoplados para F0, onset, ritmo, estabilidade e análise técnica.
- **Model Runtime:** camada abstrata para ONNX Runtime ou ExecuTorch; escolha após benchmark.
- **Domain/Core:** contratos e lógica musical independentes da interface.
- **Storage/Backend:** Room/SQLite local inicialmente; serviços remotos serão definidos conforme necessidade.

## Pipeline
Microfone → callback de áudio → buffer circular → quadros/janelas → características → estimadores especializados → métricas com timestamp e confiança → UI/relatórios.

## Regras
Não executar inferência pesada, rede, I/O ou logging bloqueante no callback de áudio. Toda saída analítica deve identificar versão do algoritmo/modelo, timestamp, unidade e confiança. Interfaces entre módulos devem ser versionadas.
