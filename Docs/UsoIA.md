# Rascunho — seção "Uso de ferramentas de IA" (D25)

Rascunho para a seção que vai **no final do PDF**. Ajustar o texto antes de entregar.

## Texto proposto

Usamos o Claude (Anthropic), pelo aplicativo Claude Code, como assistente durante o trabalho. O uso foi:

- **Leitura do enunciado e planejamento.** A IA listou os entregáveis de cada seção e propôs as decisões técnicas. Cada decisão foi registrada em `Docs/Decisoes.md` e aprovada ou ajustada pelo grupo antes da implementação. Exemplos de ajustes nossos: incluir a Parte 2 e pôr esta seção no próprio relatório.
- **Geração de código.** A IA escreveu a maior parte do código em C++ (funções especiais, distribuições, MLE, Bayes conjugado, LRT, leitura dos dados e geração de tabelas) e o script de figuras em Python. Todo o código gerado foi revisado pelo grupo.
- **Verificação.** A IA escreveu testes unitários (73 verificações) que conferem as funções especiais com valores conhecidos, recuperam parâmetros de dados sintéticos e comparam fórmulas fechadas com cálculos diretos. Exemplo: o W do LRT pela fórmula fechada coincide com −2 log Λ calculado pelas log-verossimilhanças.
- **Análise exploratória.** A IA levantou as evidências que mudaram o plano inicial e as apresentou com estatísticas para o grupo decidir: sentinelas, RTT bimodal, teto de plano no throughput e sobredispersão da perda. A EDA também mostrou que uma premissa inicial estava errada: o server07 não é homogêneo. Isso foi registrado em `Docs/Decisoes.md`.

O que **não** delegamos: a escolha final dos modelos, dos clientes e das priores, a interpretação dos resultados e a redação final. As derivações pedidas ("Mostre que") foram conferidas à mão.

## Registro (preencher)

| data | o que a IA fez | o que o grupo revisou ou mudou |
|---|---|---|
| 2026-12-16 | Leitura do enunciado; `Decisoes.md` D01–D26 | Aprovou D03–D26; ajustou D25 e respondeu às perguntas da seção 0 |
| 2026-12-16 | Implementação C++ e testes; figuras; evidência dos dados (seção 2.1) | (a preencher: revisão do código, confirmação de D12/D13) |
| 2026-12-16 | Relatório inicial em LaTeX, comparação com o enunciado, lista de ressalvas | (a preencher: revisão do texto — ver R5 em `Docs/ComparacaoEnunciado.md`) |
