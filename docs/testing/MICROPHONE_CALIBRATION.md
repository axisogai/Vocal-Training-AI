# Especificação — calibração de microfone e ambiente

## Objetivo

Preparar uma calibração assistida antes da análise vocal para caracterizar o caminho de captura e o ruído ambiente. A calibração não deve alterar automaticamente a voz, prometer precisão absoluta ou substituir a validação do algoritmo com gravações reais.

## Princípios

- Executar localmente no Android; não enviar áudio para a nuvem.
- Pedir permissão de microfone e explicar o que será medido.
- Não gravar nem persistir o áudio de calibração por padrão; processar blocos em memória e descartá-los.
- Não aplicar ganho automático agressivo, gate, compressão ou cancelamento de ruído que possa distorcer pitch, vibrato ou dinâmica.
- Usar a mesma configuração de captura na calibração e na sessão, sempre que possível.
- Identificar o perfil por dispositivo, rota de entrada e configuração; invalidá-lo quando a rota ou parâmetros mudarem.
- Apresentar avisos compreensíveis e permitir continuar quando a qualidade for utilizável, sem esconder limitações.

## Fluxo assistido

1. **Inspeção da entrada**: registrar dispositivo/rota de entrada disponível, taxa de amostragem, formato, canais, tamanho do buffer e modo de desempenho solicitado. Preferir mono para análise de pitch quando suportado.
2. **Ruído ambiente**: solicitar alguns segundos de silêncio e estimar RMS, pico, ruído de fundo e variação temporal. Detectar fala, música ou ruídos transitórios que invalidem a amostra.
3. **Teste de nível**: pedir ao usuário que fale ou cante confortavelmente uma nota sustentada, sem forçar a voz. Medir RMS, pico, clipping e estabilidade do sinal.
4. **Orientação**: indicar se o nível está muito baixo, adequado ou próximo de clipping; sugerir aproximar/afastar o microfone ou reduzir ruído externo. Não alterar ganho sem suporte explícito e verificável da rota.
5. **Confirmação**: salvar apenas os parâmetros e métricas agregadas do perfil, com opção de refazer ou ignorar a calibração.

## Métricas a coletar

- Taxa de amostragem e formato efetivamente usados.
- Canal/rota de entrada e tamanho do burst/buffer.
- RMS médio e percentis do ruído ambiente.
- Pico máximo, proporção de amostras próximas ao limite e eventos de clipping.
- RMS e pico durante o teste de voz.
- Presença de sinal, silêncio e variação de nível.
- Timestamp e versão do algoritmo/configuração para expiração e comparação.

Não interpretar RMS como volume acústico absoluto em dB SPL sem calibração física do microfone. Não inferir distância ou qualidade do microfone apenas pelo nível digital.

## Regras de decisão iniciais

Os limites numéricos devem ser calibrados com dispositivos reais antes de se tornarem critérios rígidos. Nesta etapa, usar classificação relativa e explicável:

- **Sem sinal**: energia próxima ao piso digital durante o teste de voz.
- **Ruído elevado**: ruído de fundo reduz a separação entre voz e ambiente.
- **Nível baixo**: sinal vocal detectado, mas com margem pequena em relação ao ruído.
- **Clipping**: amostras saturadas ou repetidamente próximas ao limite digital.
- **Utilizável**: sinal detectável, sem clipping relevante e com separação suficiente para iniciar a análise experimental.
- **Inconclusivo**: amostra contaminada por fala, música ou ruído transitório; repetir a medição.

Essas classes são orientativas; não devem ser apresentadas como garantia de precisão de F0.

## Latência e desempenho

A calibração de nível não mede latência ponta a ponta. Medir separadamente:
- timestamp de captura, quando disponível;
- tempo de processamento por bloco;
- atraso entre captura e atualização visual;
- underruns/xruns, carga de CPU e bateria em sessões controladas.

Sem loopback físico ou referência externa, não afirmar latência acústica absoluta. Registrar método e incerteza de cada medição.

## Testes e critérios de aceite

- Silêncio digital, ruído estável e ruído transitório.
- Sinal vocal fraco, adequado e próximo de clipping.
- Troca entre microfone integrado, USB e Bluetooth quando disponíveis.
- Mudança de taxa de amostragem, rota, orientação e ciclo de vida do app.
- Recalibração quando a entrada mudar; não reutilizar perfil incompatível.
- Verificar que a calibração não altera artificialmente pitch, vibrato, ataques ou dinâmica.
- Verificar que o áudio temporário é descartado e que somente métricas agregadas são persistidas.
- Testar em aparelhos físicos antes de definir thresholds universais.

## Fora do escopo desta etapa

- Medição certificada de dB SPL.
- Correção automática de resposta em frequência do microfone.
- Cancelamento de ruído ou remoção de reverberação.
- Garantia de latência Bluetooth.
- Ajuste de ganho que dependa de controles não expostos pela API/rota.

## Estado

Especificação documental. A implementação deve começar após a validação física básica da captura e deve ser conduzida com testes por rota/dispositivo. Os thresholds permanecem provisórios até haver dados de aparelhos reais.
