"""Converte as tabelas do C++ (out/tables/*.csv) em fragmentos LaTeX para o relatório.

Só seleciona linhas/colunas e formata números; nenhuma estatística é calculada aqui (D04).
Uso: python3 report/make_tables.py out/tables report/generated
"""

import csv
import math
import os
import re
import sys

SRC, DST = (sys.argv[1], sys.argv[2]) if len(sys.argv) > 2 else ("out/tables", "report/generated")

VARS = ["dl_throughput", "ul_throughput", "rtt_dl", "rtt_ul", "loss"]
PRIOR = {"fraca (n0=1)": "fraca", "informativa (n0=n treino)": "informativa", "uniforme Beta(1,1)": "uniforme"}
PARAM = {"μ (ms)": r"$\mu$ (ms)", "μ de ln y": r"$\mu_{\ln}$", "β (1/Mbps)": r"$\beta$ (1/Mbps)", "p": r"$p$"}
SYMBOL = {
    "mu": r"\mu", "sigma2": r"\sigma^2", "mu_log": r"\mu_{\ln}", "sigma2_log": r"\sigma^2_{\ln}", "k": "k",
    "beta": r"\beta", "lambda": r"\lambda", "n": "n_t", "p": "p", "a": "a", "b": "b", "mu0": r"\mu_0",
    "tau0^2": r"\tau_0^2", "a0": "a_0", "b0": "b_0", "mu_n": r"\mu_n", "tau_n^2": r"\tau_n^2", "a_n": "a_n",
    "b_n": "b_n",
}


def read(name):
    with open(os.path.join(SRC, name + ".csv"), newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def tex(s):
    """Escapa texto comum para LaTeX."""
    for a, b in [("\\", r"\textbackslash{}"), ("&", r"\&"), ("%", r"\%"), ("#", r"\#"), ("_", r"\_"),
                 ("–", "--"), ("×", r"$\times$"), ("H0", r"$H_0$")]:
        s = s.replace(a, b)
    return s


def num(s, sig=4):
    """Número com `sig` algarismos significativos e ponto decimal; inteiros sem casas decimais."""
    try:
        v = float(s)
    except (TypeError, ValueError):
        if isinstance(s, str) and s.startswith("<"):
            m = re.match(r"<\s*1e-?(\d+)", s)
            return rf"$<10^{{-{m.group(1)}}}$" if m else tex(s)
        return tex(s)
    if math.isnan(v):
        return "--"
    if v == 0:
        return "0"
    if v < 0:
        inner = num(-v, sig)
        return "$-" + inner[1:] if inner.startswith("$") else "$-$" + inner
    a = abs(v)
    if a >= 1e7 or a < 1e-4:
        m, e = f"{v:.{sig - 1}e}".split("e")
        return rf"${m}\times10^{{{int(e)}}}$"
    if v == round(v):
        return f"{v:.0f}"
    dec = max(0, sig - 1 - math.floor(math.log10(a)))
    return f"{v:.{dec}f}"


def params(s, sig=4):
    """'mu=13.43; sigma2=54.3 (escala log)' -> '$\\mu=13.43$, $\\sigma^2=54.3$'."""
    out = []
    for part in s.replace(" (escala log)", "").split(";"):
        name, _, val = part.strip().partition("=")
        out.append(f"${SYMBOL.get(name, name)}={num(val, sig).strip('$')}$")
    return ", ".join(out)


def var_short(v):
    m = re.match(r"Perda \(pacotes perdidos em n_t=(\d+)\)", v)
    if m:
        return f"Perda ($n_t={m.group(1)}$)"
    return {
        "Throughput de download (Mbps)": "Thr. down", "Throughput de upload (Mbps)": "Thr. up",
        "RTT de download (ms)": "RTT down", "RTT de upload (ms)": "RTT up", "Perda de pacotes (%)": "Perda",
    }.get(v, tex(v))


def model_short(m):
    for key, short in [("Lognormal", "Lognormal"), ("Normal–Normal", "Normal--Normal"), ("Gama–Gama", "Gama--Gama"),
                       ("Beta–Binomial", "Beta--Binomial")]:
        if m.startswith(key):
            k = re.search(r"k=([\d.]+)", m)
            return short + (f" ($k={num(k.group(1))}$)" if k else "")
    return tex(m)


def is_main(r):
    """Modelos sugeridos no enunciado, com n_t = 1000 na perda."""
    m, v = r["modelo"], r["variável"]
    if m.startswith("Lognormal"):
        return False
    return "n_t=" not in v or "n_t=1000)" in v


def table(name, cols, rows, align=None, rules=(), size=r"\footnotesize"):
    align = align or "l" + "r" * (len(cols) - 1)
    lines = [size, r"\setlength{\tabcolsep}{3.5pt}", rf"\begin{{tabular}}{{{align}}}", r"\toprule",
             " & ".join(cols) + r" \\", r"\midrule"]
    for i, r in enumerate(rows):
        if i in rules:
            lines.append(r"\midrule")
        lines.append(" & ".join(r) + r" \\")
    lines += [r"\bottomrule", r"\end{tabular}"]
    with open(os.path.join(DST, name + ".tex"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def client_rules(rows, key="cliente"):
    """Índices onde o cliente muda, para separar blocos com \\midrule."""
    return {i for i in range(1, len(rows)) if rows[i][key] != rows[i - 1][key]}


def bold_if(cond, cells):
    return [rf"\textbf{{{c}}}" if cond and not c.startswith("$") else c for c in cells]


def main():
    os.makedirs(DST, exist_ok=True)
    pair = [r["cliente"] for r in read("bayes_divisao_treino_teste")]

    # Descritivas por cliente e por servidor, todas as observações (3.1).
    qs = ["q0.01", "q0.05", "q0.10", "q0.90", "q0.95", "q0.99"]
    for v in VARS:
        rows = []
        for t, key in [("cliente", "cliente"), ("servidor", "servidor")]:
            for r in read(f"eda_{t}_{v}"):
                rows.append([r[key], num(r["n"]), num(r["média"]), num(r["mediana"]), num(r["variância"]),
                             num(r["desvio"])] + [num(r[q]) for q in qs])
        n_clients = len(read(f"eda_cliente_{v}"))
        table(f"desc_{v}", ["", "$n$", "média", "mediana", "variância", "desvio"] + [f"$q_{{{q[1:]}}}$" for q in qs],
              rows, rules={n_clients})

    # Resumo contra o servidor de modelagem, com o par destacado (D12).
    rows = []
    for r in read("eda_resumo_clientes_server07"):
        cells = [r["cliente"], num(r["n"]), num(r["throughput down mediana (Mbps)"]), num(r["throughput down q0.10"]),
                 num(r["throughput up mediana"]), num(r["RTT down mediana (ms)"]), num(r["RTT down q0.90"]),
                 num(r["perda média (%)"]), num(r["perda = 0 (%)"], 3)]
        rows.append(bold_if(r["cliente"] in pair, cells))
    table("resumo07", ["cliente", "$n$", r"\shortstack{thr. down\\mediana}", r"\shortstack{thr. down\\$q_{0.10}$}",
                       r"\shortstack{thr. up\\mediana}", r"\shortstack{RTT down\\mediana}",
                       r"\shortstack{RTT down\\$q_{0.90}$}", r"\shortstack{perda\\média (\%)}",
                       r"\shortstack{perda = 0\\(\% testes)}"], rows)

    # Tratamento dos dados (D13).
    src = read("tratamento_grupos_servidor")
    rows = []
    for r in src:
        g = r["grupo"]
        label = f"{g} ({r['servidores']})" if g in ("perto", "longe") else ("todos" if g == "todos" else g)
        rows.append([r["cliente"], tex(label), num(r["n"]), tex(r["n por servidor"]), num(r["RTT down mediana (ms)"]),
                     num(r["RTT down média (ms)"]), num(r["throughput down mediana (Mbps)"]),
                     num(r["throughput down média (Mbps)"]), num(r["perda média (%)"])])
    table("tratamento", ["cliente", "grupo de servidores", "$n$", r"\shortstack{$n$ por\\servidor}",
                         r"\shortstack{RTT down\\mediana (ms)}", r"\shortstack{RTT down\\média (ms)}",
                         r"\shortstack{thr. down\\mediana (Mbps)}", r"\shortstack{thr. down\\média (Mbps)}",
                         r"\shortstack{perda\\média (\%)}"], rows, align="llrrrrrrr", rules=client_rules(src))

    # Divisão treino/teste (3.3).
    rows = [[r["cliente"], num(r["n treino"]), num(r["n teste"]), r["início treino"][:16], r["fim treino"][:16],
             r["início teste"][:16], r["fim teste"][:16]] for r in read("bayes_divisao_treino_teste")]
    table("split", ["cliente", "$n$ treino", "$n$ teste", "início treino", "fim treino", "início teste", "fim teste"],
          rows, align="lrrllll")

    # MLE (3.2).
    src = read("mle_ajustes")
    rows = [[r["cliente"], var_short(r["variável"]), tex(r["modelo"]), params(r["parâmetros (MLE)"]),
             num(r["logL"], 6), num(r["AIC"], 6), num(r["ΔAIC"], 4), num(r["KS D"], 3)] for r in src]
    table("mle", ["cliente", "variável", "modelo", r"$\hat\theta_{\mathrm{MLE}}$", r"$\ell(\hat\theta)$", "AIC",
                  r"$\Delta$AIC", "KS $D$"], rows, align="lllrrrrr", rules=client_rules(src))

    src = read("mle_perda_sensibilidade_nt")
    rows = [[r["cliente"], num(r["n_t"]), num(r["p Binomial"]), num(r["AIC Binomial"], 6),
             num(r["a Beta-Binomial"]), num(r["b Beta-Binomial"]), num(r["AIC Beta-Binomial"], 6),
             num(r["AIC Bin − AIC BB"], 5)] for r in src]
    table("mle_nt", ["cliente", "$n_t$", r"$\hat p$ (Binomial)", "AIC Binomial", r"$\hat a$", r"$\hat b$",
                     "AIC Beta-Bin.", "AIC Bin. $-$ AIC BB"], rows, rules=client_rules(src))

    # Bayes (3.3): posterior, hiperparâmetros e preditiva.
    post = read("bayes_posterior")
    for part, keep in [("main", is_main), ("extra", lambda r: not is_main(r))]:
        sel = [r for r in post if keep(r)]
        rows = [[r["cliente"], var_short(r["variável"]), model_short(r["modelo"]), PRIOR.get(r["prior"], r["prior"]),
                 PARAM.get(r["parâmetro"], tex(r["parâmetro"])), num(r["MLE (treino)"]), num(r["E[θ|r]"]),
                 num(r["DP[θ|r]"]), num(r["diferença E[θ|r] vs MLE (%)"], 3)] for r in sel]
        table(f"bayes_post_{part}", ["cliente", "variável", "modelo", "prior", "parâmetro",
                                     r"$\hat\theta_{\mathrm{MLE}}$ (treino)", r"$E[\theta\mid r]$",
                                     r"$DP[\theta\mid r]$", r"dif. (\%)"], rows, align="lllllrrrr",
              rules=client_rules(sel))
        if part == "main":
            rows = [[r["cliente"], var_short(r["variável"]), PRIOR.get(r["prior"], r["prior"]),
                     params(r["hiperparâmetros da prior"], 5), params(r["hiperparâmetros da posterior"], 5)]
                    for r in sel]
            table("bayes_hyper", ["cliente", "variável", "prior", "hiperparâmetros da prior",
                                  "hiperparâmetros da posterior"], rows, align="lllll", rules=client_rules(sel))

    pred = read("bayes_preditiva")
    for part, keep in [("main", is_main), ("extra", lambda r: not is_main(r))]:
        sel = [r for r in pred if keep(r)]
        rows = [[r["cliente"], var_short(r["variável"]), model_short(r["modelo"]), PRIOR.get(r["prior"], r["prior"]),
                 num(r["E[Y_novo|r]"]), num(r["Var[Y_novo|r]"]), num(r["média teste"]), num(r["variância teste"]),
                 f"[{num(r['IP95 inf'])}, {num(r['IP95 sup'])}]", num(r["cobertura IP95 no teste (%)"], 3)]
                for r in sel]
        table(f"bayes_pred_{part}", ["cliente", "variável", "modelo", "prior", r"$E[Y_{\mathrm{novo}}\mid r]$",
                                     r"$\mathrm{Var}[Y_{\mathrm{novo}}\mid r]$", "média teste", "var. teste",
                                     r"IP 95\%", r"cobertura (\%)"], rows, align="llllrrrrrr",
              rules=client_rules(sel))

    # LRT (Parte 2).
    rows = []
    for r in read("lrt"):
        rows.append([var_short(r["variável"]), num(r["n_A"]), num(r["n_B"]), num(r["Ȳ_A"], 5), num(r["Ȳ_B"], 5),
                     num(r["Ȳ (A∪B)"], 5), num(r["plug-in (k ou σ²)"], 5), num(r["W (fórmula)"], 5),
                     num(r["W = −2 log Λ (via logL)"], 5), num(r["p-valor"], 3), tex(r["decisão"])])
    table("lrt", ["variável", "$n_A$", "$n_B$", r"$\bar Y_A$", r"$\bar Y_B$", r"$\bar Y$", r"$k$ ou $\sigma^2$",
                  r"$W_{\mathrm{obs}}$", r"$-2\log\Lambda$ (via $\ell$)", "p-valor", "decisão"], rows,
          align="lrrrrrrrrrl", rules={2})


if __name__ == "__main__":
    main()
