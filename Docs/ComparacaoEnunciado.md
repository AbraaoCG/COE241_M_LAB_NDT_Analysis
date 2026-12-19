# Comparação item a item: relatório × enunciado

Relatório: `report/AbraaoGomes_NycolasSilva.pdf` (versão de 2026-12-19, com a parte algébrica enxugada, 27 páginas).
Enunciado: `projeto_completo.pdf` (10 páginas) e o texto da atividade.

**Legenda:**
- ✅ atendido
- ⚠️ atendido com desvio ou ressalva (ver a seção "Ressalvas")
- ❌ pendente

## Entrega (texto da atividade)

| Item | Onde | Status | Observação |
|---|---|---|---|
| PDF único `nome_participantes_grupo.pdf` | `AbraaoGomes_NycolasSilva.pdf` | ✅ | |
| Link para o código no relatório | caixa da pág. 1 e Seção 8 | ⚠️ | O link aponta para o repositório, mas a `main` ainda só tem o commit inicial; o código está na branch `pipeline-analise` (R1) |
| Prazo 20/12/2026 23:59 | — | ❌ | Upload a fazer pelo grupo |

## 1–2. Objetivo e dados

| Item | Onde | Status | Observação |
|---|---|---|---|
| Análise e interpretação em todas as etapas | comentários após cada tabela e figura; Seções 5 e 7 | ✅ | |
| Dataset `ndt_tests_tratado.csv` | Seção 2.1 | ⚠️ | Usamos `ndt_tests_corrigido.csv`, o arquivo recebido; o relatório diz isso |
| Variáveis e unidades (bps, s, %) | Tabela 1 | ✅ | Convertidas para Mbps e ms |

## 3.1 EDA

| Item | Onde | Status | Observação |
|---|---|---|---|
| Média, mediana, variância, desvio e quantis selecionados | Tabelas 3–7 | ✅ | 6 quantis nas tabelas; os 9 quantis, mínimo e máximo ficam em `out/tables` |
| Justificar a escolha dos quantis | Seção 3.1, "Por que estes quantis" | ✅ | Cauda baixa no throughput; cauda alta no RTT e na perda |
| Estatísticas por variável, para cada cliente e cada servidor | Tabelas 3–7 (13 clientes + 7 servidores) | ✅ | Com todos os dados |
| Tabelas de resumo e comentário das diferenças entre clientes e entre servidores | Seção 3.2 | ✅ | |
| Escolher dois clientes (ou cliente + servidor) distintos ou interessantes | Seção 3.3, Tabela 8 | ✅ | client13 × client01; client11 avaliado e descartado |
| Histograma, boxplot e scatter (par de variáveis relevante) | Figuras 2–8 | ✅ | Gráficos do subconjunto cliente × server07 (R2); dois scatters: thr × RTT e thr × perda |
| Analisar e comentar as distribuições | Seção 3.4 | ✅ | |
| Modelo candidato para as cinco variáveis | Seção 3.5 | ✅ | Modelo sugerido + alternativas, com justificativa estatística |

## 3.2 MLE

| Item | Onde | Status | Observação |
|---|---|---|---|
| Definir o estimador θ̂_MLE de cada modelo | Seção 4.1, "Estimadores" | ✅ | Forma fechada ou equação de score; numérico na Beta-Binomial |
| Apresentar os valores numéricos | Tabela 9 | ✅ | Mais AIC, ΔAIC e KS |
| Histograma + densidade/massa ajustada | Figuras 9–18 (painel superior esquerdo) | ✅ | Na perda, massa por bin |
| QQ plot | Figuras 9–18 | ✅ | Um por modelo |

## 3.3 Inferência bayesiana

| Item | Onde | Status | Observação |
|---|---|---|---|
| Prior para cada modelo, com hiperparâmetros justificados | Seção 4.2, "Priors"; Tabela 12 | ✅ | Fraca (n0 = 1), informativa (n0 = n) e uniforme (perda) |
| Modelo da likelihood | Seção 4.2, tabela "Modelos, priors, posteriors e preditivas" | ✅ | |
| Parâmetros da posterior | Tabelas 12 e 13 | ✅ | |
| Divisão treino/teste (70/30) | Tabela 11 | ✅ | Divisão temporal |
| Preditiva: equação e E[R_novo \| r] | Seção 4.2, tabela "Modelos, priors, posteriors e preditivas" | ✅ | Normal (eq. 6), Beta-prime escalada (eq. 23) e Beta-Binomial (eq. 12) na tabela; Lognormal logo abaixo |
| E e Var da preditiva × média e variância do teste | Tabela 14, Figuras 19–20 | ✅ | Mais o IP 95% e a cobertura |
| E[θ \| r] × θ̂_MLE e efeito da prior | Tabela 13, "MLE × Bayes e o efeito da prior" | ✅ | |

## 4. Modelos sugeridos

| Item | Onde | Status | Observação |
|---|---|---|---|
| 4.1 Normal–Normal com σ² = σ̂²_MLE **da Seção 3.2** | Seção 4.2, "Parâmetros fixos" | ⚠️ | Usamos σ̂²_MLE do **treino**, não o valor da 3.2, que usa todos os dados (R3) |
| 4.2 n_t fixo; apresentar n_t ou n_tot na seção bayesiana | Seção 4.2 (n_t = 1000; n_tot = 227 000 e 177 000) | ✅ | Mais a sensibilidade a n_t |
| 4.2 preditiva Beta-Binomial (eq. 12–15) | Seção 4.2 | ✅ | n⋆ = n_t |
| 4.3 Gama–Gama com k = k̂_MLE **da Seção 3.2** | Seção 4.2, "Parâmetros fixos" | ⚠️ | Mesmo desvio da 4.1 (R3) |
| 4.3 preditiva Beta-prime (eq. 23–25) | Seção 4.2 | ✅ | |

## 5. Estrutura do relatório (Parte 1)

| Item | Onde | Status |
|---|---|---|
| Introdução: objetivo, análises, hipóteses iniciais | Seção 1 | ✅ |
| Descrição do dataset: variáveis, unidades, intervalo, pré-processamento | Seção 2 | ✅ |
| EDA: estatísticas, quantis, gráficos, justificativa do modelo | Seção 3 | ✅ |
| Modelagem: MLE (parametrização, θ̂, diagnóstico) e Bayes (prior, θ_n, preditiva com fórmula, E e Var) | Seção 4 | ✅ |
| Discussão e conclusão: interpretação, MLE × Bayes, previsão × teste, limitações | Seção 5 | ✅ |
| Uso de IA e link para o código | Seção 8 (única, no final, D25) | ✅ |

## 6. Parte 2 — Teste de hipótese

| Item | Onde | Status | Observação |
|---|---|---|---|
| Dois clientes ou dois servidores distintos ou interessantes | Seção 6.1 | ✅ | O mesmo par da Parte 1 |
| Dois LRTs: throughput e RTT | Seções 6.2 e 6.3 | ✅ | Download como principal; upload como complemento |
| Justificar a escolha com a EDA | Seção 6.1 | ✅ | |
| Definir H0 e H1 e o que cada parâmetro representa | Seção 6.1, Tabela 15 | ✅ | A = client13, B = client01; β_g e μ_g, parâmetro comum, lógica do LRT |
| 6.1 itens 1–2: verossimilhança sob H0 e H1 | Seção 6.2, itens 1–2 | ✅ | L₀ e L₁ explícitos, depois ℓ₀ e ℓ₁ e seus máximos |
| 6.1 item 3: "Mostre que" −2 log Λ = 2k[…] | Seção 6.2, item 3 | ✅ | Derivação completa |
| 6.1 item 4: Ȳ_A, Ȳ_B, Ȳ, k̂, W_obs, χ²₁ crítico, decisão | Seção 6.2, item 4; Tabela 16 | ⚠️ | k̂ = MLE na amostra combinada A∪B; o enunciado não diz de qual amostra (R4) |
| 6.2 itens 1–2 | Seção 6.3, itens 1–2 | ✅ | L₀ e L₁ explícitos, depois ℓ₀ e ℓ₁ e seus máximos |
| 6.2 item 3: "Mostre que" W = (1/σ²)(n_A n_B/n)(Ȳ_A − Ȳ_B)² | Seção 6.3, item 3 | ✅ | Derivação completa |
| 6.2 item 4: valores, quantil crítico, decisão | Seção 6.3, item 4; Tabela 16 | ⚠️ | σ² = variância combinada dentro dos grupos (MLE sob H1) (R4) |
| 6.3: teste, discussão e conclusão com limitações, IA + link | Seções 6, 7 e 8 | ✅ | |

## Além do enunciado

- Alternativas a cada modelo sugerido, comparadas por AIC e KS.
- Sensibilidade da perda a n_t.
- Prior informativa e prior uniforme.
- LRT de upload como complemento.
- Bayes também para a Lognormal.
- Seção de tratamento dos dados com a restrição ao server07.

## Ressalvas do relatório (decidir ou corrigir antes da entrega)

| # | Ressalva | O que fazer |
|---|---|---|
| R1 | A `main` do GitHub só tem o commit inicial; o código está na branch `pipeline-analise` | Fazer merge na `main` antes da entrega |
| R2 | Os gráficos do par, o MLE, o Bayes e o LRT usam só cliente × server07; o enunciado não pede essa restrição | Já aprovado (D13) e explicado na Seção 2.3. Nada a fazer |
| R3 | σ² e k da likelihood bayesiana vêm do **treino**; o enunciado diz "obtido na Seção 3.2" (todos os dados) | Decidir: manter (evita usar o teste na posterior) ou trocar pelo valor da 3.2 (letra do enunciado). A troca é uma linha no código |
| R4 | No LRT, o enunciado não diz de qual amostra vêm k e σ²; usamos k por MLE em A∪B e σ² combinado dentro dos grupos | Manter e justificar (já está no texto) |
| R5 | A Seção 8 diz que o texto "foi revisado pelo grupo" | **Só é verdade depois da revisão de vocês**: revisar antes de entregar |
| R6 | 27 páginas, muitas de figuras e tabelas | Se houver limite de páginas, as figuras de MLE e o Apêndice podem ser reduzidos |
| R7 | No Overleaf, as figuras são lidas de `../out/figures` | Subir `report/` e `out/figures/` mantendo as pastas, ou compilar localmente com `make report` |
