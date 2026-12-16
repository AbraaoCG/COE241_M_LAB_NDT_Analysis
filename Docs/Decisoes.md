# Decisões Técnicas — Projeto COE241 (M-Lab NDT)

> Registro das decisões técnicas do projeto. Regra: **nada é implementado sem a decisão estar ✅**.
> Cada decisão tem contexto, opções, recomendação e o que foi decidido. Ao mudar uma decisão, editar aqui e registrar no Histórico (seção 6).

**Legenda:** ✅ decidido · 🟡 proposta aguardando aprovação · ⏳ critério proposto, decisão final depois da EDA

## 0. Entrega (fatos do enunciado)

- Grupo: Abraão Gomes e Nycolas Silva. PDF único: **`AbraaoGomes_NycolasSilva.pdf`**.
- Prazo: **20/12/2026, 23:59**. A entrega inclui a **Parte 1 e a Parte 2** (teste de hipótese, seção 6).
- O relatório deve conter o link para o código (repositório público: https://github.com/AbraaoCG/COE241_M_LAB_NDT_Analysis) e uma seção sobre uso de ferramentas de IA (seções 5 e 6.3 do enunciado; ver D25).
- Arquivo de dados: o enunciado chama de `ndt_tests_tratado.csv`; recebemos `ndt_tests_corrigido.csv` (ver D06).

## 1. Mapa do enunciado → entregáveis

| Seção | O que entregar |
|---|---|
| 5.2 Descrição do Dataset | variáveis, unidades, período e pré-processamento: sentinelas (D07) e restrição ao server07, com tabela e figura por grupo de servidor, apresentada como mudança decidida após a EDA (D13) |
| 3.1 EDA | média, mediana, variância, desvio, quantis (justificados) por variável × cliente e × servidor; tabelas + comentários; escolher 2 clientes (ou cliente + servidor); histograma, boxplot, scatter; modelo candidato para as 5 variáveis |
| 3.2 MLE | θ̂_MLE de cada modelo (fórmula + valor); histograma + densidade ajustada; QQ plot |
| 3.3 Bayes | prior (justificada), likelihood, posterior; split 70/30; preditiva (fórmula, E, Var) × média/variância do teste; média da posterior × MLE e efeito da prior |
| 4.1–4.3 | modelos sugeridos: Normal–Normal (RTT), Beta–Binomial (perda), Gama–Gama (throughput) |
| 6 | escolher 2 clientes ou 2 servidores; LRT Gamma (throughput) e LRT Normal (RTT): verossimilhanças sob H0/H1, derivar W, W_obs, χ²₁ crítico, decisão |

## 2. Fatos do dataset

Levantamento inicial feito com um script descartável; **todos os números abaixo e da seção 2.1 são reproduzidos pelo C++** (`make run`) nas tabelas `out/tables/preprocessamento`, `eda_*` e `evidencia_*`.

- 7087 linhas, 8 colunas: `timestamp, download_throughput_bps, rtt_download_sec, upload_throughput_bps, rtt_upload_sec, packet_loss_percent, client, server`.
- Período: 2025-08-01 a 2025-08-30 (UTC). O arquivo **não** está em ordem temporal; há 11 timestamps repetidos.
- 13 clientes (461 a 664 testes cada) e 7 servidores; o `server07` concentra 3746 testes (53%).
- Valores ausentes codificados como sentinela: `-1` (e `-0.001` no RTT de download) em 7 linhas — 5 sem download/RTT down/perda e 2 sem upload/RTT up.
- **Throughput** com tetos de plano visíveis: ~100 Mbps (client05, client08), ~600 Mbps (client13) e ~930 Mbps (gigabit; máximo 933 Mbps). Muita massa encostada no teto.
- **RTT** em dois grupos de servidores: 01/02/03/07 "perto" (mediana ~5–15 ms) e 04/05/06 "longe" (~118 ms; ~225 ms para client10 e client12). Exceções: client11 e client13 têm RTT de ~8–15 ms para todos. → O RTT de um cliente somando todos os servidores é **bimodal**.
- **Achado da EDA (corrige a premissa original de D13):** mesmo só no server07, 14–21% dos testes de 11 dos 13 clientes têm RTT de download > 50 ms, com a mesma "assinatura" dos servidores longe (ver 2.1-B).
- **Resolução do RTT:** 42.4% dos RTTs de download vêm em ms inteiros (só 1.06% no upload). Isso gera empates e infla a estatística KS (ver I07).
- **Perda** em percentual, de 0 a 22.4%; 20.8% de zeros; mediana 0.19%; média 1.90%. Clientes com perda alta: client05 (mediana 8.3%), client13 (5.5%), client08 (3.3%).
- Ambiente: Apple clang 21 (C++20 ok) e `make`. **Não** há cmake, gnuplot, LaTeX, pandoc nem R; Python 3 sem numpy/matplotlib (o `.venv` do D04 instala o matplotlib); Homebrew disponível.

## 2.1 Evidência dos dados por trás das propostas

Para cada proposta que veio dos dados: o que foi medido, o que os números mostram e por que isso leva à proposta.

**A. Sentinelas → descartar por variável (D07).**
- *O que foi medido:* valores negativos por coluna e quais colunas faltam juntas na mesma linha (`preprocessamento`).
- *O que mostram:* só 7 linhas têm negativos, em dois padrões fixos: download + RTT down + perda juntos (5 linhas) e upload + RTT up juntos (2 linhas). Throughput, RTT e perda negativos são fisicamente impossíveis, e o padrão acompanha a **direção do teste** (a perda é medida no download).
- *Por que leva à proposta:* é um marcador de "teste daquela direção falhou", não uma medição. Descartar só a variável preserva a outra direção da mesma linha; a perda é de 0.07% dos dados por variável.

**B. RTT bimodal → modelar cliente × server07 (D13).**
- *O que foi medido:* mediana do RTT de download por servidor e por cliente × servidor (`evidencia_rtt_servidores`, `evidencia_rtt_matriz`), e média × mediana por cliente (`evidencia_rtt_clientes`).
- *O que mostram:*
  - Servidores 01/02/03/07 têm mediana de 9–11 ms; os 04/05/06, de 118–119 ms. Para 11 clientes, o q0.01 do RTT nos servidores longe fica entre 113 e 216 ms.
  - Somando todos os servidores, 20–27% dos testes de cada cliente caem no grupo longe. A média vira refém dessa mistura: no client01, a média é 44.9 ms e a mediana 11.0 ms (4×). Uma Normal ajustada aí põe massa justamente no vale entre os dois modos, onde quase não há dados.
- *Correção encontrada na EDA:* mesmo só no server07, 14–21% dos testes de 11 clientes têm RTT de download > 50 ms (`evidencia_rtt_clientes`).
  - Esses testes têm throughput mediano de ~170 Mbps, contra ~900 Mbps nos demais testes dos mesmos clientes gigabit. É a mesma assinatura dos servidores longe (throughput mediano de ~169 Mbps nos 04/05/06).
  - A fração depende da hora: 2.7–8.3% entre 03h e 09h UTC e 16–26% entre 11h e 23h UTC (`evidencia_rtt_server07_hora`).
  - O RTT de upload não tem esse modo: 1 teste do server07 passa de 50 ms no upload, contra 582 no download.
  - Só client11 (0%) e client13 (0.6%) são unimodais no server07.
- *Por que ainda leva à proposta:* restringir ao server07 elimina a parte explícita da mistura (os servidores longe) e controla o servidor na comparação do LRT. A parte restante (~18% de testes com assinatura de longe) **não** foi removida (D09: filtrar pela própria resposta seria escolher os dados para caber no modelo). Ela entra no relatório como limitação e como explicação para o mau ajuste.

**C. Teto de plano → Weibull como alternativa ao Gamma (D16).**
- *O que foi medido:* no server07, por cliente: q0.99, máximo, fração de testes a menos de 5% do teto e assimetria amostral g1 (`evidencia_throughput`).
- *O que mostram:*
  - Os clientes gigabit têm q0.99 de 926–933 Mbps e máximo no máximo 2 Mbps acima disso; 48–66% dos downloads ficam acima de 0.95·q0.99.
  - O client13 tem 99.1% dos downloads entre 570 e 601 Mbps (teto de ~600 Mbps).
  - A assimetria amostral é **negativa** em 11 de 13 clientes, tanto no download quanto no upload. No client13: g1 = −13.1 no download.
- *Por que leva à proposta:* a Gamma tem assimetria 2/√k, **sempre positiva**; o MLE do client13 dá 2/√179 = +0.149 contra −13.1 observado. A Weibull tem assimetria negativa quando k > 3.6; no client13, k̂ = 103.3 dá −1.08.
- *Confirmação no ajuste:* no client13 (download), o AIC da Weibull é 2347.8 contra 3387.9 da Gamma (ΔAIC = 1040).

**D. n_t fixo e sobredispersão → Beta-Binomial + sensibilidade em n_t (D15).**
- *O que foi medido:* fração de x_t = 0 após arredondar com cada n_t, e o índice de dispersão Var(x_t) / [n_t p̂(1−p̂)] (`evidencia_perda`).
- *O que mostram:*
  - *Arredondamento:* com n_t = 1000, x_t = round(1000·f) vira 0 sempre que a perda for < 0.05%. Os zeros vão de 20.8% (reais) para 39.5%; no client01, de 51.2% para 72.4%.
  - *Sobredispersão:* sob a Binomial com p único, o índice deveria ser ≈ 1. O observado é 63.9 no conjunto todo, 55.0 no client01 e 3.25 no client13.
- *Por que leva à proposta:* a Beta-Binomial deixa p variar entre testes, com Var = n p(1−p)[1 + (n−1)ρ], e absorve exatamente esse excesso.
- *Confirmação nos resultados:*
  - A Beta-Binomial ganha no AIC por 384 (client13) e 3404 (client01).
  - A preditiva baseada em p único cobre só 74.5% dos dados de teste do client13 no IP95 nominal (22.4% com n_t = 10000).
  - Com n_t = 100, o arredondamento apaga a sobredispersão do client13: a Beta-Binomial degenera em Binomial (â = 6.5×10⁶).
  - O desvio da posterior de p cai como 1/√n_t com os **mesmos** dados: 4.5×10⁻⁴ com n_t = 1000 e 1.4×10⁻⁴ com n_t = 10000. É certeza fabricada pelo n_t.

## 3. Resumo das decisões

| ID | Tema | Recomendação | Status |
|---|---|---|---|
| D01 | Linguagem | C++ (padrão C++20) | ✅ |
| D02 | Modelos | sugeridos na seção 4 + 1–2 alternativas cada, com justificativa | ✅ |
| D03 | Implementação própria × lib | estatística toda em C++ puro; funções especiais escritas por nós e testadas; Boost.Math só como plano B | ✅ |
| D04 | Gráficos | C++ calcula e exporta as séries; Python + matplotlib só desenha | ✅ |
| D05 | Build e estrutura | Makefile + estrutura de pastas | ✅ |
| D06 | Dataset no repo | copiar para `data/`, manter o nome | ✅ |
| D07 | Ausentes | descartar por variável (não a linha inteira) | ✅ |
| D08 | Unidades | Mbps, ms; perda em % (tabelas) e fração (modelo) | ✅ |
| D09 | Outliers | manter todos | ✅ |
| D10 | Quantis | {0.01, 0.05, 0.10, 0.25, 0.50, 0.75, 0.90, 0.95, 0.99}, interpolação linear | ✅ |
| D11 | Variância | n−1 nas tabelas; n (MLE) nos modelos | ✅ |
| D12 | Entidades escolhidas | client13 (A) × client01 (B), reaproveitados na Parte 2 | ✅ |
| D13 | Agregação para modelar | cliente × server07; no relatório, tratamento de dados decidido após a EDA | ✅ |
| D14 | RTT | Normal (sugerido) + Lognormal + Gamma | ✅ |
| D15 | Perda | Binomial n_t = 1000 (sugerido) + Beta-Binomial; sensibilidade em n_t | ✅ |
| D16 | Throughput | Gamma (sugerido) + Lognormal + Weibull | ✅ |
| D17 | Comparar modelos | log-verossimilhança, AIC, KS e QQ | ✅ |
| D18 | Bayes nas alternativas | só Lognormal (reaproveita o 4.1); demais só MLE | ✅ |
| D19 | Priors | fraca (1 pseudo-observação) + sensibilidade informativa | ✅ |
| D20 | Treino/teste | 70/30 temporal | ✅ |
| D21 | Plug-ins σ², k | estimados só no treino na 3.3 | ✅ |
| D22 | LRT: variáveis | download principal; upload como complemento | ✅ |
| D23 | LRT: k e σ² | k̂ de A∪B; σ̂² combinada dentro dos grupos | ✅ |
| D24 | Relatório | Overleaf (LaTeX) | ✅ |
| D25 | Registro de IA | seção no final do PDF (código revisado pelo grupo); `Docs/UsoIA.md` como rascunho | ✅ |
| D26 | Idioma | identificadores em inglês; saídas e gráficos em pt-BR | ✅ |

## 4. Decisões detalhadas

### D01 — Linguagem ✅

C++ (decisão do grupo). Proposta complementar: padrão **C++20**, compilado com `clang++ -std=c++20 -O2 -Wall -Wextra`.

### D02 — Modelos ✅

Usar os modelos sugeridos na seção 4 do enunciado, com um parágrafo curto justificando cada um, e testar 1–2 modelos alternativos por sugestão (4.1, 4.2, 4.3), comparando. As alternativas estão em D14–D16.

### D03 — Implementação própria × bibliotecas ✅

**Pergunta:** dá para implementar os modelos sem lib?

**Resposta curta:** sim, toda a parte estatística cabe em C++ puro. A biblioteca padrão já resolve o que seria mais difícil (`std::lgamma`, `std::tgamma`, `std::erf`, `std::erfc`). Faltam 4 funções especiais clássicas, de 30–60 linhas cada, que escrevemos e testamos. O único ponto em que uma ferramenta pronta compensa de verdade é o **desenho dos gráficos** (D04).

| Componente | Onde | Sem lib? | Dificuldade |
|---|---|---|---|
| Média, variância, quantis, boxplot (Q1, Q3, IQR, bigodes) | 3.1 | fórmulas diretas | baixa |
| MLE Normal, Lognormal, Binomial | 3.2 | forma fechada | baixa |
| MLE Gamma (k, β) | 3.2, 4.3, 6.1 | Newton 1-D em $\ln k - \psi(k) = \ln\bar y - \overline{\ln y}$; precisa de digamma ψ e trigamma ψ′ | média |
| MLE Weibull | alternativa | Newton 1-D na forma | média |
| MLE Beta-Binomial (α, β) | alternativa | otimização 2-D (Newton com ψ, ψ′ ou Nelder–Mead) | média |
| Quantis teóricos para o QQ — Normal/Lognormal | 3.2 | inversa da Normal Φ⁻¹ (algoritmo de Acklam ou AS241) | média |
| Quantis teóricos — Gamma | 3.2 | gama incompleta regularizada P(a, x) (série + fração contínua) + inversão por Newton/bisseção | média |
| Quantis — Weibull | alternativa | fórmula fechada | baixa |
| Quantis — Binomial/Beta-Binomial | 3.2, 3.3 | soma acumulada da pmf via `lgamma` | baixa |
| Posteriors e preditivas conjugadas | 3.3 | fórmulas fechadas (já estão no enunciado) | baixa |
| Densidade Beta-prime, função Beta | 4.2, 4.3 | via `lgamma` | baixa |
| p-valor do χ²₁ | 6 | $P(\chi^2_1 > w) = \mathrm{erfc}(\sqrt{w/2})$, direto da `<cmath>` | baixa |
| Divisão treino/teste | 3.3 | ordenação por tempo (ou `std::mt19937`, se aleatória) | baixa |
| **Gráficos** (histograma, boxplot, scatter, QQ) | 3.1, 3.2 | possível escrevendo SVG à mão, mas é infraestrutura, não estatística | **alta** |

**Recomendação:**

1. Implementar toda a estatística em C++ só com a biblioteca padrão.
2. Isolar as funções especiais num módulo `special` (ψ, ψ′, P(a, x), Φ⁻¹ e, se precisar, a beta incompleta $I_x(a,b)$). Cada uma com testes contra valores conhecidos: ψ(1) = −0.5772156649, P(1, x) = 1 − e^{−x}, Φ⁻¹(0.975) = 1.959964, $I_x(1,1) = x$.
3. Plano B: se alguma função especial der problema de precisão ou de tempo, trocar **só ela** por Boost.Math (header-only, `brew install boost`). Com a interface isolada, a troca fica local.
4. Gráficos com ferramenta pronta (D04).

### D04 — Gráficos ✅

Opções:

- **(a) Python + matplotlib só para desenhar.** O C++ calcula e exporta as séries prontas em CSV: contagens dos bins, curva da densidade ajustada, pares do QQ e estatísticas do boxplot (desenhado com `ax.bxp`, a partir das estatísticas do C++). O script apenas plota; nenhuma conta estatística em Python. Requer um venv com matplotlib.
- **(b) gnuplot** (`brew install gnuplot`): o C++ gera `.dat` e `.gp`. Sem Python, mas boxplot e QQ dão mais trabalho e o visual é mais datado.
- **(c) SVG escrito pelo C++**: zero dependências, mas eixos, ticks e legendas à mão custam dias, e o prazo é de 4 dias.

**Recomendação:** (a).

### D05 — Build e estrutura do repositório ✅

`make` (não há cmake instalado). `make` compila, `make test` roda os testes, `make run` gera todas as tabelas em `out/` e `make plots` gera as figuras.

```
COE241_M_LAB_NDT_Analysis/
├── Docs/            Decisoes.md, UsoIA.md
├── data/            ndt_tests_corrigido.csv
├── src/
│   ├── io/          leitura do CSV e limpeza
│   ├── special/     ψ, ψ′, gama/beta incompletas, Φ⁻¹
│   ├── dist/        pdf, cdf e quantil de cada distribuição
│   ├── stats/       descritivas e quantis
│   ├── mle/         estimadores de máxima verossimilhança
│   ├── bayes/       posteriors e preditivas conjugadas
│   ├── lrt/         testes da Parte 2
│   └── main.cpp     pipeline completo → out/
├── tests/           testes unitários
├── plots/           scripts de desenho (se D04 = a)
├── out/             tabelas e figuras geradas
└── Makefile
```

### D06 — Dataset no repositório ✅

Copiar `ndt_tests_corrigido.csv` (844 KB) para `data/`, mantendo o nome. No relatório, registrar que o enunciado chama o arquivo de `ndt_tests_tratado.csv` e que usamos a versão corrigida fornecida.

### D07 — Valores ausentes ✅

Tratar valor negativo como ausente **por variável**: o valor sai só da análise daquela variável, e a linha continua valendo para as outras. No scatter, usar só pares com os dois valores presentes.

Alternativa: descartar a linha inteira (7 de 7087 linhas, 0.1%). O efeito é desprezível nos dois casos; por variável perde menos dado.

### D08 — Unidades ✅

- Throughput em **Mbps** (÷10⁶), RTT em **ms** (×10³).
- Perda em **%** nas tabelas e em **fração** (÷100) no modelo Beta–Binomial.
- Motivo: leitura humana e escala numérica melhor (taxa β da Gamma em 1/Mbps, e não ~10⁻⁹ 1/bps).
- Nenhuma inferência muda: a forma k é invariante à escala, β apenas se reescala, o W do LRT Gamma depende só de razões de médias e o W do LRT Normal é adimensional.

### D09 — Outliers ✅

Manter todos. As caudas (RTT alto, perda alta, throughput baixo) são justamente o fenômeno de interesse em desempenho de rede. Medidas robustas (mediana, IQR) aparecem ao lado das clássicas.

### D10 — Quantis ✅

Conjunto: {0.01, 0.05, 0.10, 0.25, 0.50, 0.75, 0.90, 0.95, 0.99}.

Justificativa para o relatório:

- RTT e perda: a cauda ruim é a **superior** → 0.90, 0.95 e 0.99 (p99 de latência é métrica padrão de serviço).
- Throughput: a cauda ruim é a **inferior** → 0.01, 0.05 e 0.10 (os piores testes, que o usuário sente).
- Quartis para o boxplot e o IQR.

Método: interpolação linear entre estatísticas de ordem (tipo 7 de Hyndman–Fan, padrão do R e do NumPy). Com os dados ordenados $x_{(0)} \le \dots \le x_{(n-1)}$ e $h = (n-1)p$:

$$Q(p) = x_{(\lfloor h\rfloor)} + (h - \lfloor h\rfloor)\,\big(x_{(\lfloor h\rfloor+1)} - x_{(\lfloor h\rfloor)}\big)$$

Ressalva para o relatório: com ~500 testes por cliente, o quantil 0.99 se apoia em ~5 observações.

### D11 — Variância ✅

Tabelas descritivas: variância amostral com n−1. Modelos: variância MLE com n (o enunciado pede σ̂²_MLE no modelo Normal–Normal). Deixar a diferença explícita no relatório.

### D12 — Entidades escolhidas ✅ (aprovado pelo grupo após a EDA)

- A 3.1 aceita dois clientes **ou** cliente + servidor; a Parte 2 exige dois clientes **ou** dois servidores.
- **Aprovado:** escolher **dois clientes** já na 3.1 e reaproveitar o par na Parte 2.
- Critérios aprovados: comportamento contrastante nas três variáveis, n suficiente e justificativa visível nas tabelas da EDA.
- **Decidido: client13 (A) × client01 (B)**, contra o server07 (`eda_resumo_clientes_server07`). Escolhido pelos critérios acima e aprovado pelo grupo:

| | client13 (A) | client01 (B) |
|---|---|---|
| n | 325 | 254 |
| throughput down: mediana / q0.10 (Mbps) | 594.2 / 589.8 (teto estável de ~600) | 901.8 / 174.1 (gigabit, cauda baixa) |
| throughput up, mediana (Mbps) | 298.4 | 885.7 |
| RTT down: mediana / q0.90 (ms) | 14.0 / 15.0 (unimodal) | 5.46 / 116.8 (bimodal) |
| perda: média / % zeros | 4.85% / 0.3% | 0.34% / 51.2% |

- O contraste aparece nas três variáveis. O client01 traz de propósito o caso difícil (modo "longe" dentro do server07, perda quase toda zero), o que alimenta a discussão de limitações.
- **Alternativa avaliada e desaconselhada: client13 × client11.** O client11 é unimodal no RTT do server07, mas o throughput dele cai em 22/08 em todos os servidores e não volta. No server07, o download vai de ~735 Mbps (21/08) para ~142 Mbps (22/08 em diante); o upload, de ~395 para ~65 Mbps. Como a divisão 70/30 corta em 24/08, o teste inteiro fica no regime novo. Rodando o pipeline com esse par, a cobertura do IP95 da preditiva é 0% no throughput (download e upload) e na perda (n_t = 1000). Isso é mudança de regime, não erro de modelo, e inviabiliza a comparação da 3.3. Já client13 e client01 são estáveis no mês: as medianas semanais de download ficam em 594–596 Mbps (client13) e 897–908 Mbps (client01, a partir de 08/08; antes disso ele só tem 3 testes no server07).
- Para trocar o par mesmo assim: `./build/ndt_analysis --clientA client13 --clientB <cliente>` e `make plots`.

### D13 — Nível de agregação para modelar ✅ (aprovado pelo grupo após a EDA)

**Problema:** o RTT de um cliente sobre todos os servidores é bimodal (servidores perto ~10 ms e longe ~118–228 ms), e o throughput também cai nos servidores longe. Nenhum modelo unimodal ajusta bem essa mistura.

**Correção pós-EDA:** a opção (b) **não** deixa os dados homogêneos para 11 dos 13 clientes. 14–21% dos testes deles no server07 têm a assinatura de "longe" (RTT de download > 50 ms, throughput de ~170 Mbps), com padrão por hora do dia (seção 2.1-B). A opção (b) continua recomendada por eliminar os servidores longe e controlar o servidor no LRT, mas o mau ajuste do client01 deve ser discutido como limitação.

Opções:

- **(a)** Modelar o cliente com todos os servidores e discutir o mau ajuste como limitação.
- **(b)** Modelar o cliente **só contra o server07** (249 a 343 testes por cliente). Dados mais homogêneos, e na Parte 2 a comparação entre clientes fica controlada pelo servidor.
- **(c)** Separar servidores perto/longe.

**Recomendação:** (b) para a modelagem e os testes, mantendo a EDA por cliente e por servidor com todos os dados, como o enunciado pede.

**Decidido (grupo, 2026-12-16):** opção (b).

**Como entra no relatório:**
- **Onde:** na seção 2, Descrição do Dataset, como parte do pré-processamento (tratamento dos dados).
- **Deixar explícito:** é uma **mudança em relação à proposta do enunciado**, que é analisar cada cliente com todos os seus testes, e foi feita **depois da exploração dos dados**.
- **Evidência:** a tabela `tratamento_grupos_servidor` e a figura `tratamento_grupos_servidor.png`. Para cada cliente do par, elas comparam os servidores perto (01–03), longe (04–06), o server07 e todos juntos. O mesmo cliente muda de comportamento conforme o servidor: no client01, RTT mediano de 11 ms em 01–03, 117–120 ms em 04–06 e 5.5 ms no server07.
- **Conclusão:** fixar um servidor dá dados mais homogêneos e faz a diferença entre os clientes não depender da mistura de servidores de cada um. O server07 foi escolhido por ter 53% dos testes e ser "perto" para os 13 clientes.
- **Limitação a citar:** ~20% dos testes do client01 no server07 ainda têm a assinatura de "longe" (seção 2.1-B), e as conclusões valem para cliente × server07, não para o cliente em geral.

### D14 — RTT: Normal (sugerido) + alternativas ✅

- **Principal (4.1):** Normal(μ, σ²), com σ² = σ̂²_MLE conhecida e prior Normal em μ.
  - Justificativa: é o modelo de locação mais simples, é conjugado (posterior e preditiva fechadas), o TCL o sustenta para médias e é o mesmo modelo do LRT 6.2.
  - Limitação esperada: o RTT é positivo, assimétrico à direita e tem piso (atraso de propagação); o QQ deve desviar na cauda superior.
- **Alternativa 1 — Lognormal:** ln RTT ~ Normal.
  - MLE em forma fechada.
  - O Bayes é o **mesmo** Normal–Normal aplicado a ln r (custo quase zero).
  - Preditiva na escala original: $E[R_\text{novo}\mid r] = e^{\mu_n + (\sigma^2+\tau_n^2)/2}$.
- **Alternativa 2 — Gamma (k, β):** reaproveita toda a máquina do throughput (MLE de k, conjugada em β).

### D15 — Perda: Binomial com n_t fixo (sugerido) + alternativas ✅

- **Principal (4.2):** $x_t = \mathrm{round}(n_t \cdot f_t)$ com $n_t = 1000$ e $f_t$ em fração; Binomial(n_t, p) com prior Beta(a₀, b₀).
  - Justificativa: perda é proporção de pacotes; a Binomial é o modelo gerador natural de "pacotes perdidos em n enviados", e a Beta é a conjugada.
- **Problemas a discutir** (números dos dados agregados):
  - *Arredondamento:* com n_t = 1000, 39.5% das observações viram x_t = 0, contra 20.8% de zeros reais (com n_t = 100 seriam 56.4%; com n_t = 10000, 26.9%).
  - *Sobredispersão:* um único p para todos os testes prevê desvio-padrão da fração de $\sqrt{0.019 \times 0.981/1000} \approx 0.43$ ponto percentual; o observado é 3.45. É ~8× maior no desvio, ~64× na variância.
  - *Falsa certeza:* com n_tot ≈ 200 × 1000 = 2×10⁵ "pacotes" no treino, a posterior de p fica estreitíssima e qualquer prior vira irrelevante. Isso é consequência do n_t artificial, não de informação real.
- **Alternativa 1 — Beta-Binomial como modelo de observação:** $p_t \sim \mathrm{Beta}(\alpha,\beta)$ varia de teste para teste, o que absorve a sobredispersão e o excesso de zeros. MLE numérico 2-D. Não há conjugada simples para (α, β), então a comparação é só por MLE/AIC/QQ.
- **Alternativa 2 (opcional) — modelo com barreira em zero:**
  - "teve perda?" ~ Bernoulli(π), com Beta conjugada em π;
  - "quanto perdeu, dado que > 0" ~ Beta ou Lognormal.
- **Sensibilidade:** repetir o modelo principal com n_t ∈ {100, 1000, 10000} (barato e alimenta a discussão).

### D16 — Throughput: Gamma (sugerido) + alternativas ✅

- **Principal (4.3):** Gamma(k, β), com k = k̂_MLE fixo e prior Gamma(a₀, b₀) em β; preditiva Beta-prime escalada.
  - Justificativa: variável positiva e assimétrica, forma flexível, conjugada na taxa, e é o modelo do LRT 6.1.
  - Limitação esperada: os tetos de plano (100/600/930 Mbps) empilham dados perto do teto, com **assimetria à esquerda** em vários clientes. A Gamma, assimétrica à direita, tende a ajustar mal.
- **Alternativa 1 — Lognormal:** MLE em forma fechada; Bayes pelo mesmo Normal–Normal em ln y.
- **Alternativa 2 — Weibull (k, λ):** MLE por Newton 1-D.
  - Com forma k > 3.6 a Weibull fica assimétrica à esquerda, o que pode acomodar o empilhamento no teto.
  - Se quisermos Bayes: com k fixo, $\theta = \lambda^k$ tem conjugada Inversa-Gamma, e a posterior é $\mathrm{IG}(a_0 + n,\ b_0 + \sum y_i^k)$.

### D17 — Critério de comparação entre modelos ✅

- **Ajuste (MLE):**
  - log-verossimilhança máxima ℓ̂;
  - AIC = 2p − 2ℓ̂, onde p é o número de parâmetros;
  - estatística KS $D = \sup|F_n - F|$;
  - QQ plot.
  - Tudo na escala original: a densidade da Lognormal inclui o jacobiano 1/y, para o AIC ser comparável.
  - Na perda, que é discreta (Binomial × Beta-Binomial): ℓ̂ e AIC sobre os mesmos x_t.
- **Previsão (Bayes):** E e Var da preditiva × média e variância do teste (exigido). Complemento: cobertura do intervalo preditivo de 95% no teste.

### D18 — Bayes também nas alternativas? ✅

- **Recomendação:** Bayes completo só para os modelos sugeridos + Lognormal (que reaproveita o código do 4.1). As demais alternativas ficam em MLE + QQ + AIC.
- Se sobrar tempo: Weibull com k fixo (Inversa-Gamma) e a barreira em zero.

### D19 — Priors ✅

Parametrizar cada prior por **(m₀, n₀)**: m₀ é a média a priori e n₀ o peso em "pseudo-observações". Isso deixa os hiperparâmetros interpretáveis e fáceis de justificar.

| Modelo | Hiperparâmetros em função de (m₀, n₀) |
|---|---|
| Normal–Normal | $\mu_0 = m_0$, $\tau_0^2 = \sigma^2/n_0$ |
| Gama–Gama (taxa β) | $a_0 = n_0 k$, $b_0 = n_0 m_0$ (a prior "vale" n₀ observações de média m₀) |
| Beta–Binomial | $a_0 + b_0 = n_0 n_t$ e $a_0/(a_0+b_0) = m_0$; ou simplesmente Beta(1, 1) uniforme |

- **Prior principal — fracamente informativa:** n₀ = 1, com m₀ = média dos **outros** clientes (conhecimento externo ao cliente analisado, sem reusar os mesmos dados).
- **Sensibilidade, para mostrar o efeito da prior** (pedido em "MLE vs Bayes"): prior informativa com n₀ da ordem de n_treino; mostrar o encolhimento da média posterior em direção a m₀.
- Fato a explorar no texto: com n_treino ≈ 175–240 (se D13 = b), a prior fraca quase não move nada, e a média posterior ≈ MLE.

### D20 — Divisão treino/teste ✅

- 70/30 **temporal:** por entidade, ordenar por timestamp; os primeiros 70% são treino e os últimos 30%, teste (aprox. 01–21/08 × 22–30/08).
- Motivo: o enunciado fala em "período de teste" e "previsão", e o split temporal é honesto com não-estacionariedade (que vira assunto da discussão).
- Alternativa: aleatório com semente fixa.

### D21 — Que dados alimentam os plug-ins ✅

- **3.2:** MLE no subconjunto completo da entidade (diagnóstico de ajuste).
- **3.3:** σ̂² (Normal), k̂ (Gamma) e θ̂_MLE da comparação MLE × Bayes recalculados **só no treino**, para o teste nunca vazar no modelo.

### D22 — LRT: quais variáveis ✅

O enunciado exige um teste de throughput e um de RTT. **Recomendação:** download como resultado principal e upload como complemento (a fórmula é fechada, então o custo é quase zero).

### D23 — LRT: estimativa de k e σ² ✅

- **k (6.1):** k̂_MLE no conjunto A∪B. O modelo assume k comum; estimar k separado por grupo contradiz a hipótese.
- **σ² (6.2):** variância MLE **combinada dentro dos grupos**:

  $$\hat\sigma^2 = \frac{\sum_A (y-\bar y_A)^2 + \sum_B (y-\bar y_B)^2}{n_A+n_B}$$

  Ela é válida sob H0 e sob H1. A alternativa, a variância total de A∪B, infla σ² quando as médias diferem e tira poder do teste.
- **Dados:** amostras completas de A e B (sem split). α = 0.05, crítico $\chi^2_{1;\,0.95} = 3.841$, e reportar também o p-valor.
- **Discussão:** o W do 6.2 é o Z² do teste z de duas médias. Com n ~ 300 por grupo, diferenças pequenas já dão significância (significância estatística × prática).

### D24 — Ferramenta do relatório ✅

Não há LaTeX local. **Recomendação:** Overleaf (LaTeX online, mesmo estilo do enunciado, exporta PDF). Alternativa: Google Docs → PDF.

### D25 — Registro do uso de IA ✅

**Decidido (ajustado pelo grupo):** a seção de uso de IA vai **no final do PDF entregue**, não apenas num `.md` à parte. Premissa declarada no texto: **todo código gerado com ajuda de IA foi revisado pelo grupo**.

`Docs/UsoIA.md` serve só de rascunho de apoio (data, o que a IA fez, o que revisamos) para escrever essa seção. Este `Decisoes.md` também serve de evidência.

### D26 — Idioma ✅

Identificadores e nomes de arquivo do código em inglês; comentários, tabelas de saída e rótulos de gráfico em pt-BR (o relatório é em pt-BR).

## 4.1 Escolhas feitas durante a implementação 🟡 (revisar)

Detalhes que as decisões aprovadas não fixavam. Todos são fáceis de mudar.

| ID | Escolha | Motivo |
|---|---|---|
| I01 | Dispersões: throughput down × RTT down (eixo x em log) e throughput down × perda | O RTT explica a queda de throughput (modo "longe"); perda × throughput é a outra relação pedida implicitamente pela 3.1 |
| I02 | Limiar "longe" = 50 ms (servidor e teste) | Cai no vale entre os modos: medianas de 9–11 ms (perto) × 118–119 ms (longe) por servidor; q0.01 nos servidores longe ≥ 113 ms nos 11 clientes afetados, e q0.99 de client11/13 ≤ 22.2 ms |
| I03 | Histogramas: Freedman–Diaconis, no máximo 60 bins; perda em bins de pacotes inteiros | Regra padrão robusta a caudas; o teto evita bins vazios demais |
| I04 | Figuras de Bayes só com a prior fraca; tabelas trazem fraca, informativa e (na perda) uniforme | A prior fraca é a "padrão"; a informativa serve para mostrar o efeito da prior (3.3) |
| I05 | Preditiva da perda com n* = n_t; sensibilidade também na preditiva (n_t = 100 e 10000) | Mostra que o n_t muda a largura do IP95 com os mesmos dados |
| I06 | p-valor exibido como "< 1e-16" quando underflow | Abaixo disso o double não distingue |
| I07 | KS só como medida descritiva para comparar modelos, sem p-valor | 42.4% dos RTTs de download são ms inteiros (empates), e os parâmetros foram estimados nos mesmos dados; o p-valor tabelado do KS não vale nesses casos |
| I08 | Média a priori = média dos **outros** clientes no mesmo servidor, calculada em todo o período | Informação externa ao cliente; não usa o teste do próprio cliente |
| I09 | Tabelas do relatório geradas por `report/make_tables.py` a partir dos CSVs do C++ | Só seleciona colunas e formata números, sem calcular estatística; evita erro de digitação |
| I10 | PDF compilado localmente com o tectonic (`make report`); o mesmo `.tex` compila no Overleaf (D24) | O grupo pediu para gerar localmente |

## 5. Plano de execução proposto (prazo 20/12)

1. Infra: Makefile, leitura do CSV, limpeza (D05–D08).
2. EDA: tabelas por cliente/servidor + gráficos (D10, D11); fechar D12 e D13.
3. Funções especiais + testes; MLE dos modelos principais + histograma/QQ.
4. Bayes dos modelos principais (posterior, preditiva, treino/teste).
5. Parte 2: os dois LRTs.
6. Alternativas (D14–D16) e comparação (D17).
7. Relatório.

As alternativas (passo 6) vêm depois de tudo que é obrigatório, para não comprometer o prazo.

## 6. Histórico

- 2026-12-16 — Documento criado. D01 e D02 decididos pelo grupo; demais em proposta.
- 2026-12-16 — Grupo aprovou D03–D26; D25 ajustada (seção de IA no final do PDF). Respondidas as perguntas da seção 0 (Parte 2 incluída, integrantes, repo público). D12 e D13 seguem ⏳ até a EDA.
- 2026-12-16 — Pipeline implementado (C++ + figuras). Adicionada a seção 2.1 com a evidência estatística de D07, D13, D15 e D16. A EDA corrigiu a premissa de D13 (server07 também tem ~18% de testes com assinatura de "longe" em 11 clientes). D12 preenchida com client13 × client01 pelos critérios aprovados; D12 e D13 passam a 🟡 para confirmação do grupo.
- 2026-12-16 — Grupo aprovou D12 (client13 × client01) e D13 (cliente × server07). D13 vai para o relatório como tratamento de dados decidido após a EDA, com tabela e figura por grupo de servidor.
- 2026-12-16 — Relatório inicial gerado (`report/AbraaoGomes_NycolasSilva.pdf`, Partes 1 e 2 + seção de IA). Comparação item a item com o enunciado em `Docs/ComparacaoEnunciado.md`, com as ressalvas R1–R7. A R3 (σ² e k do treino × da Seção 3.2) aguarda decisão do grupo.
