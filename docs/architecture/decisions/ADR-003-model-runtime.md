# ADR-003 — Runtime de modelos

**Status:** decisão de arquitetura aprovada; runtime final pendente de benchmark.

Treinar e avaliar modelos com Python/PyTorch. Manter adaptador de inferência para comparar ONNX Runtime e ExecuTorch. Não fixar fornecedor de IA na primeira versão; modelos e provedores devem ser substituíveis sem alterar o domínio.
