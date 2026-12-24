# Checklist de validação em aparelho Android

## Objetivo
Validar a captura de voz e a estimativa inicial de frequência fundamental (F0) em condições reais. Este roteiro complementa os testes automatizados; não substitui avaliação acústica especializada.

## Preparação e instalação
- [ ] Abrir a [execução CI #66 aprovada](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51622600515).
- [ ] Na seção **Artifacts**, baixar `vocal-training-ai-debug`.
- [ ] Extrair o ZIP e instalar `app-debug.apk`.
- [ ] Registrar modelo do aparelho, versão Android, versão/build do app e rota de microfone utilizada (integrado ou externo).
- [ ] Fazer o teste em ambiente relativamente silencioso, com o aparelho em posição e distância constantes.
- [ ] Conceder permissão de microfone quando solicitada.

> O APK é uma compilação de depuração. A CI aprovada confirma testes automatizados e compilação, mas não valida a precisão da análise com voz real.

## Testes funcionais
- [ ] O app abre sem falhar.
- [ ] A solicitação e concessão da permissão de microfone funcionam.
- [ ] A análise inicia e apresenta dados.
- [ ] A análise para sem congelar a interface.
- [ ] É possível iniciar uma nova sessão após parar a anterior.
- [ ] Ao alternar para outro app e retornar, o estado permanece coerente e não há captura órfã.
- [ ] Negar a permissão não causa encerramento inesperado; o app informa como habilitá-la.
- [ ] Bloquear/desbloquear a tela e retornar ao app não deixa a captura em estado inconsistente.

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
- Modelo do aparelho, versão Android e build do app.
- Etapa do teste e comportamento observado.
- Nota aproximada pretendida, se conhecida (notação por letras, ex.: A3, C4, F#4).
- Tipo de emissão: sustentada, vibrato, glissando, pausa ou ataque.
- Duração e frequência da ocorrência.
- Se ocorreu uma vez ou repetidamente e se desapareceu ao reiniciar a análise.

Se possível, enviar gravação de tela e áudio de referência feitos pelo próprio usuário. O envio de áudio é opcional; não compartilhar gravações de terceiros sem autorização. Não incluir áudio privado em issues públicas do repositório.

## Critério de conclusão
A etapa só pode ser considerada validada após:
- funcionamento estável de início/parada e ciclo de vida;
- ausência de falhas recorrentes de oitava ou perda de detecção em notas sustentadas;
- comportamento coerente em vibrato e glissando;
- registro dos problemas restantes e decisão explícita sobre os limites conhecidos.

A aprovação do CI, isoladamente, não atende a estes critérios.
