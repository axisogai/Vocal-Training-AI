# ADR-002 — Estratégia de processamento de áudio

**Status:** aprovado.

Adotar processamento híbrido, priorizando análise local em tempo real. Captura Android via Oboe/AAudio e processamento em blocos com buffer circular. Operações pesadas, I/O e rede ficam fora do callback. Metas de latência serão medidas em aparelhos reais e não tratadas como garantias.
