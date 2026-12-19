# COE241_M_LAB_NDT_Analysis

Trabalho final de COE241 (Estatística e Modelos Probabilísticos, COPPE/UFRJ): análise dos testes de velocidade M-Lab NDT com estatística descritiva, máxima verossimilhança, inferência bayesiana conjugada (Parte 1) e teste da razão de verossimilhanças (Parte 2).

Grupo: Abraão Gomes e Nycolas Silva.

Toda a estatística está implementada em C++ puro, sem bibliotecas numéricas: funções especiais, distribuições, MLE, Bayes conjugado e LRT. O Python só desenha as figuras a partir das séries que o C++ exporta. As decisões técnicas e a evidência que as sustenta estão em [Docs/Decisoes.md](Docs/Decisoes.md).

## Requisitos

- Compilador C++20 (testado com Apple clang 21) e `make`.
- Python 3 só para as figuras. `make plots` cria um `.venv` local e instala o matplotlib de `plots/requirements.txt`.
- Para o PDF: [tectonic](https://tectonic-typesetting.github.io/) (`brew install tectonic`), ou o Overleaf com `report/` e `out/figures/`.

## Como rodar

```bash
make            # compila o programa e os testes
make test       # 73 verificações das funções especiais, distribuições, MLE, Bayes e LRT
make run        # gera as tabelas em out/tables e as séries em out/series
make plots      # gera as figuras em out/figures
make report     # gera report/AbraaoGomes_NycolasSilva.pdf
```

`make all-results` faz os três últimos passos em sequência. Para outro par de clientes ou outro servidor:

```bash
./build/ndt_analysis --clientA client13 --clientB client11 --server server07
```

## Estrutura

| Pasta | Conteúdo |
|---|---|
| `src/special` | digamma, trigamma, gama e beta incompletas, quantil da Normal, χ²₁ |
| `src/dist` | Normal, Lognormal, Gamma, Weibull, Beta-prime escalada, Binomial, Beta-Binomial |
| `src/stats` | resumo descritivo, quantis (tipo 7), boxplot, histograma (Freedman–Diaconis), KS |
| `src/mle` | estimadores de máxima verossimilhança, log-verossimilhança e AIC |
| `src/bayes` | Normal–Normal, Gama–Gama e Beta–Binomial: posterior e preditiva |
| `src/lrt` | LRT Gamma (k comum) e Normal (σ² conhecida) |
| `src/io` | leitura do CSV, tratamento das sentinelas, escrita de tabelas e séries |
| `src/pipeline` | etapas do relatório: EDA, MLE, Bayes, LRT |
| `tests` | testes unitários |
| `plots` | script de figuras (só desenha) |
| `report` | relatório em LaTeX, tabelas geradas (`generated/`) e PDF |
| `data` | `ndt_tests_corrigido.csv` (dados da disciplina) |
| `out` | resultados gerados: `tables` (CSV + Markdown), `series` e `figures` |
