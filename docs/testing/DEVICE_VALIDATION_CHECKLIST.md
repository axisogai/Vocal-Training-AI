# Checklist de validação em aparelho Android

## Objetivo
Validar a captura de voz e a estimativa inicial de frequência fundamental (F0) em condições reais. Este roteiro complementa os testes automatizados; não substitui avaliação acústica especializada.

## Preparação e instalação
- [ ] Abrir a [execução CI #76 aprovada](https://github.com/axisogai/Vocal-Training-AI/actions/runs/51631361895).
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
- [ ] O contador de amostras do relatório aumenta durante a análise.
- [ ] Após parar, os botões **Exportar JSON** e **Exportar CSV** ficam disponíveis.
- [ ] Salvar os dois formatos pelo seletor de arquivos do Android e confirmar que os arquivos podem ser anexados/abertos.
- [ ] Confirmar que o relatório contém versão do app, modelo do aparelho, versão Android, horário/duração da sessão e amostras de métricas.
- [ ] Confirmar que os relatórios não contêm áudio, transcrição ou gravação de voz.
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

## Exportação do diagnóstico
O app coleta uma amostra aproximadamente a cada 100 ms enquanto a análise está ativa. O relatório local inclui frequência (Hz), nota em letras e oitava, cents, confiança, RMS/pico, clipping, taxa de amostragem, contadores de callback/amostras descartadas e quantidade/tempo de execução das análises. O tempo de análise é o tempo gasto pelo detector em cada janela; não representa, isoladamente, a latência ponta a ponta percebida pelo cantor.

1. Inicie a análise e execute os testes vocais acima.
2. Pare a análise.
3. Em **Relatório de diagnóstico**, toque em **Exportar JSON** e salve o arquivo.
4. Repita com **Exportar CSV**.
5. Anexe pelo menos o JSON nesta conversa. O CSV é uma alternativa legível em planilhas.
6. Revise os arquivos antes de compartilhar. Os dados são numéricos e metadados técnicos; nenhum áudio é armazenado ou enviado automaticamente.

## O que observar
- Saltos repentinos de oitava ou identificação de nota incoerente.
- Nota que desaparece enquanto a voz continua estável.
- Oscilação excessiva em uma nota sustentada sem vibrato.
- Vibrato natural indevidamente achatado ou interpretado como falha.
- Atraso perceptível entre cantar e atualizar a nota.
- Travamentos, aquecimento anormal ou encerramento inesperado.

## Registro de cada ocorrência
Anotar modelo do aparelho, versão Android e build; etapa e comportamento observado; nota aproximada (ex.: A3, C4, F#4); tipo de emissão; duração/frequência; e se o problema se repete após reiniciar a análise.

Se possível, enviar gravação de tela e áudio de referência feitos pelo próprio usuário. O envio de áudio é opcional. Não compartilhar gravações de terceiros sem autorização nem incluir áudio privado em issues públicas.

## Critério de conclusão
A etapa só pode ser considerada validada após funcionamento estável de início/parada e ciclo de vida, ausência de falhas recorrentes em notas sustentadas, comportamento coerente em vibrato/glissando e registro dos problemas restantes.

A aprovação do CI, isoladamente, não atende a estes critérios.
