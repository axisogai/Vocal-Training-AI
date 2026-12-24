# Checklist de validação em aparelho Android

## Objetivo
Validar a captura de voz e a estimativa inicial de frequência fundamental (F0) em condições reais. Este roteiro complementa os testes automatizados; não substitui avaliação acústica especializada.

## Preparação
- [ ] Baixar o artefato `vocal-training-ai-debug.zip` da execução CI #47.
- [ ] Extrair e instalar `app-debug.apk`.
- [ ] Registrar modelo do aparelho, versão Android, versão do app e microfone utilizado.
- [ ] Fazer o teste em ambiente relativamente silencioso.
- [ ] Posicionar o aparelho a uma distância confortável e constante.
- [ ] Conceder permissão de microfone somente quando solicitada.

## Testes funcionais
- [ ] O app abre sem falhar.
- [ ] A solicitação e concessão da permissão de microfone funcionam.
- [ ] A análise inicia e apresenta dados.
- [ ] A análise para sem congelar a interface.
- [ ] É possível iniciar uma nova sessão após parar a anterior.
- [ ] Ao alternar para outro app e retornar, o estado permanece coerente e não há captura órfã.
- [ ] Negar a permissão não causa encerramento inesperado; o app informa como habilitá-la.

## Testes vocais
Não force extensão, volume ou duração. Use notas confortáveis e interrompa se houver desconforto.

- [ ] Sustentar uma nota confortável na região grave por 3–5 segundos.
- [ ] Repetir na região média.
- [ ] Repetir na região aguda confortável.
- [ ] Fazer uma nota com vibrato natural, sem exagerar.
- [ ] Fazer um deslize suave entre duas notas confortáveis (glissando).
- [ ] Fazer pequenas pausas e retomar a emissão.
- [ ] Repetir em volume baixo e moderado, sem gritar.

## O que observar
- Saltos repentinos de oitava ou identificação de nota incoerente.
- Nota que desaparece enquanto a voz continua estável.
- Oscilação excessiva em uma nota sustentada sem vibrato.
- Vibrato natural indevidamente achatado ou interpretado como falha.
- Atraso perceptível entre cantar e atualizar a nota.
- Travamentos, aquecimento anormal ou encerramento inesperado.

## Registro de cada ocorrência
Anotar:
- Etapa do teste e comportamento observado.
- Nota aproximada pretendida, se conhecida.
- Se a emissão era sustentada, vibrato, glissando ou pausa.
- Duração e frequência da ocorrência.
- Se ocorreu uma vez ou repetidamente.
- Se o problema desapareceu ao reiniciar a análise.

Se possível, enviar uma gravação de tela e uma gravação de áudio de referência feitas com consentimento. Não compartilhar gravações de terceiros sem autorização.

## Critério de conclusão
A etapa só pode ser considerada validada após:
- funcionamento estável de início/parada e ciclo de vida;
- ausência de falhas recorrentes de oitava ou perda de detecção em notas sustentadas;
- comportamento coerente em vibrato e glissando;
- registro dos problemas restantes e decisão explícita sobre os limites conhecidos.

A aprovação do CI, isoladamente, não atende a estes critérios.
