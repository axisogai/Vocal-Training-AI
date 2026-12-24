# Audio Engine

## Objetivo
Captura e análise contínua com latência previsível, sem acoplar o motor à interface Android.

## Tecnologia inicial
C++ e Oboe, usando AAudio quando disponível. Kotlin/Compose controla sessão, permissões, configuração e visualização.

## Requisitos
- Seleção e inspeção do dispositivo de entrada.
- Taxa de amostragem e formato explícitos.
- Buffer circular e processamento por blocos.
- Detecção de clipping, silêncio e ruído.
- Medição de latência e underruns.
- Gestão segura do ciclo de vida e encerramento da captura.

## Restrições do callback
O callback deve ser curto, previsível e sem alocação desnecessária. Não fazer chamadas de rede, acesso a arquivos, locks demorados ou inferência pesada no callback.

## Metas experimentais
Captura 5–15 ms; análise inicial 15–30 ms; atualização visual 20–40 ms; resposta visual total alvo até 50 ms. São metas a medir, não garantias universais.
