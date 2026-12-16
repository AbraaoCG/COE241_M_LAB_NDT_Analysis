"""Desenha as figuras do relatório a partir das séries exportadas pelo C++ (D04).

Nenhuma estatística é calculada aqui: bins, densidades, quantis do QQ e
estatísticas do boxplot vêm prontos de out/series. Uso:
    python plots/make_plots.py out
"""

import csv
import glob
import math
import os
import sys

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402
from matplotlib.patches import Patch  # noqa: E402

VARS = {
    "dl_throughput": ("Throughput de download", "Mbps"),
    "ul_throughput": ("Throughput de upload", "Mbps"),
    "rtt_dl": ("RTT de download", "ms"),
    "rtt_ul": ("RTT de upload", "ms"),
    "loss": ("Perda de pacotes", "%"),
}
COLORS = ["#1f77b4", "#d62728", "#2ca02c", "#9467bd", "#ff7f0e"]
# Nome do arquivo da preditiva -> legenda.
PRED_NAMES = {"Normal": "Normal–Normal", "Lognormal": "Lognormal", "BetaPrimeescalada": "Gama–Gama (Beta-prime)"}


def read_csv(path):
    """Lê um CSV em dicionário de colunas; números viram float (vazio -> nan)."""
    with open(path, newline="", encoding="utf-8") as f:
        rows = list(csv.reader(f))
    header, body = rows[0], rows[1:]
    cols = {h: [] for h in header}
    for r in body:
        for h, v in zip(header, r):
            try:
                cols[h].append(float(v) if v != "" else math.nan)
            except ValueError:
                cols[h].append(v)
    return cols


def bars(ax, h, color, label=None, alpha=0.45):
    widths = [r - l for l, r in zip(h["left"], h["right"])]
    ax.bar(h["left"], h["density"], width=widths, align="edge", color=color, alpha=alpha,
           edgecolor="white", linewidth=0.3, label=label)


def clients_from(series_dir):
    files = glob.glob(os.path.join(series_dir, "eda", "pontos__*.csv"))
    return sorted(os.path.basename(f)[len("pontos__"):-4] for f in files)


def save(fig, out_dir, name):
    fig.tight_layout()
    fig.savefig(os.path.join(out_dir, name), dpi=150)
    plt.close(fig)


# ------------------------------------------------------------------ 3.1 EDA
def plot_eda(series, figs, clients):
    for var, (label, unit) in VARS.items():
        fig, axes = plt.subplots(1, len(clients), figsize=(5.2 * len(clients), 3.6))
        for ax, c, color in zip(axes, clients, COLORS):
            bars(ax, read_csv(os.path.join(series, "eda", f"hist__{c}__{var}.csv")), color, alpha=0.7)
            ax.set_title(f"{c}")
            ax.set_xlabel(f"{label} ({unit})")
            ax.set_ylabel("densidade")
        fig.suptitle(f"Histograma — {label}")
        save(fig, figs, f"eda_hist__{var}.png")

    fig, axes = plt.subplots(2, 3, figsize=(11, 7))
    axes = axes.ravel()
    axes[-1].axis("off")
    for ax, (var, (label, unit)) in zip(axes, VARS.items()):
        box = read_csv(os.path.join(series, "eda", f"box__{var}.csv"))
        fl = read_csv(os.path.join(series, "eda", f"box_fliers__{var}.csv"))
        stats = []
        for i, c in enumerate(box["cliente"]):
            stats.append({
                "label": c, "whislo": box["whislo"][i], "q1": box["q1"][i], "med": box["med"][i],
                "q3": box["q3"][i], "whishi": box["whishi"][i], "mean": box["mean"][i],
                "fliers": [v for cc, v in zip(fl.get("cliente", []), fl.get("valor", [])) if cc == c],
            })
        ax.bxp(stats, showmeans=True, flierprops={"markersize": 2, "alpha": 0.5})
        ax.set_title(label, fontsize=10)
        ax.set_ylabel(unit)
    fig.suptitle("Boxplots (bigodes a 1.5·IQR; triângulo = média)")
    save(fig, figs, "eda_boxplots.png")

    fig, axes = plt.subplots(1, 2, figsize=(11, 4.2))
    for c, color in zip(clients, COLORS):
        p = read_csv(os.path.join(series, "eda", f"pontos__{c}.csv"))
        axes[0].scatter(p["rtt_dl"], p["dl_throughput"], s=8, alpha=0.5, color=color, label=c)
        axes[1].scatter(p["loss"], p["dl_throughput"], s=8, alpha=0.5, color=color, label=c)
    axes[0].set_xlabel("RTT de download (ms)")
    axes[0].set_xscale("log")
    axes[1].set_xlabel("Perda de pacotes (%)")
    for ax in axes:
        ax.set_ylabel("Throughput de download (Mbps)")
        ax.legend()
    fig.suptitle("Dispersão: throughput × RTT e throughput × perda")
    save(fig, figs, "eda_scatter.png")


# ------------------------------------------------------------------ evidências
def plot_evidence(series, tables, figs, clients):
    fig, axes = plt.subplots(1, len(clients), figsize=(5.2 * len(clients), 3.6))
    for ax, c in zip(axes, clients):
        h = read_csv(os.path.join(series, "evidence", f"rtt_grupos__{c}.csv"))
        widths = [r - l for l, r in zip(h["left"], h["right"])]
        ax.bar(h["left"], h["count_perto"], width=widths, align="edge", color=COLORS[0], alpha=0.7,
               label="servidores perto")
        ax.bar(h["left"], h["count_longe"], width=widths, align="edge", bottom=h["count_perto"],
               color=COLORS[1], alpha=0.7, label="servidores longe")
        ax.set_title(f"{c} — todos os servidores")
        ax.set_xlabel("RTT de download (ms)")
        ax.set_ylabel("contagem")
        ax.legend()
    save(fig, figs, "evidencia_rtt_grupos.png")

    m = read_csv(os.path.join(tables, "evidencia_rtt_matriz.csv"))
    servers = [h for h in m if h != "cliente"]
    grid = [[m[s][i] for s in servers] for i in range(len(m["cliente"]))]
    fig, ax = plt.subplots(figsize=(7.5, 6))
    im = ax.imshow([[math.log10(v) for v in row] for row in grid], cmap="viridis", aspect="auto")
    for i, row in enumerate(grid):
        for j, v in enumerate(row):
            ax.text(j, i, f"{v:.0f}", ha="center", va="center", color="white", fontsize=8)
    ax.set_xticks(range(len(servers)), servers, rotation=45)
    ax.set_yticks(range(len(m["cliente"])), m["cliente"])
    cb = fig.colorbar(im, ax=ax)
    cb.set_label("log10(mediana do RTT de download em ms)")
    ax.set_title("Mediana do RTT de download (ms), cliente × servidor")
    save(fig, figs, "evidencia_rtt_matriz.png")


# ------------------------------------------------------------------ tratamento dos dados (D13)
def group_label(group, members):
    if group == "todos":
        return "todos os\nservidores"
    if group in ("perto", "longe"):
        return f"{group}\n({members})"
    return group  # o próprio servidor de modelagem


def plot_treatment(series, figs, clients):
    """Mesmo cliente em grupos de servidores diferentes: justifica fixar o servidor."""
    fig, axes = plt.subplots(1, 2, figsize=(11, 4.4))
    width = len(clients) + 1
    for ax, var in zip(axes, ["rtt_dl", "dl_throughput"]):
        label, unit = VARS[var]
        box = read_csv(os.path.join(series, "eda", f"grupos__{var}.csv"))
        fl = read_csv(os.path.join(series, "eda", f"grupos_fliers__{var}.csv"))
        groups = list(dict.fromkeys(box["grupo"]))
        members = {g: m for g, m in zip(box["grupo"], box["servidores"])}
        stats, positions, colors = [], [], []
        for i, (c, g) in enumerate(zip(box["cliente"], box["grupo"])):
            s = {k: box[k][i] for k in ("whislo", "q1", "med", "q3", "whishi", "mean")}
            s["fliers"] = [v for cc, gg, v in zip(fl["cliente"], fl["grupo"], fl["valor"]) if cc == c and gg == g]
            stats.append(s)
            positions.append(groups.index(g) * width + clients.index(c))
            colors.append(COLORS[clients.index(c)])
        bp = ax.bxp(stats, positions=positions, widths=0.8, patch_artist=True, showmeans=True,
                    medianprops={"color": "black"}, flierprops={"markersize": 2.5, "alpha": 0.5},
                    meanprops={"markerfacecolor": "white", "markeredgecolor": "black", "markersize": 5})
        for patch, color in zip(bp["boxes"], colors):
            patch.set_facecolor(color)
            patch.set_alpha(0.6)
        ax.set_xticks([gi * width + (len(clients) - 1) / 2 for gi in range(len(groups))],
                      [group_label(g, members[g]) for g in groups])
        ax.set_ylabel(f"{label} ({unit})")
        ax.set_title(label)
        if var == "rtt_dl":
            ax.set_yscale("log")
    axes[0].legend([Patch(facecolor=COLORS[j], alpha=0.6) for j in range(len(clients))], clients)
    fig.suptitle("Mesmo cliente, grupos de servidores diferentes (bigodes a 1.5·IQR; triângulo branco = média)")
    save(fig, figs, "tratamento_grupos_servidor.png")


# ------------------------------------------------------------------ 3.2 MLE
def plot_mle(series, figs, clients):
    for c in clients:
        for var in ["rtt_dl", "rtt_ul", "dl_throughput", "ul_throughput"]:
            label, unit = VARS[var]
            pdf = read_csv(os.path.join(series, "mle", f"pdf__{c}__{var}.csv"))
            models = [k for k in pdf if k != "x"]
            fig, axes = plt.subplots(2, 2, figsize=(10, 7.6))
            axes = axes.ravel()
            hist = read_csv(os.path.join(series, "eda", f"hist__{c}__{var}.csv"))
            bars(axes[0], hist, "grey", "dados")
            for mname, color in zip(models, COLORS):
                axes[0].plot(pdf["x"], pdf[mname], color=color, lw=1.6, label=mname)
            # Densidades com forma < 1 (ex.: Gamma k = 0.62) divergem em 0; limita o eixo pelo histograma.
            hmax = max(hist["density"])
            pmax = max(max(v for v in pdf[m] if not math.isnan(v)) for m in models)
            axes[0].set_ylim(0, 1.1 * max(hmax, min(pmax, 3 * hmax)))
            axes[0].set_xlabel(f"{label} ({unit})")
            axes[0].set_ylabel("densidade")
            axes[0].legend(fontsize=8)
            axes[0].set_title("Histograma + densidades MLE")
            for ax, mname, color in zip(axes[1:], models, COLORS):
                tag = mname.replace(" ", "").replace("-", "")
                qq = read_csv(os.path.join(series, "mle", f"qq__{c}__{var}__{tag}.csv"))
                ax.scatter(qq["teorico"], qq["empirico"], s=6, color=color, alpha=0.6)
                lo = min(min(qq["teorico"]), min(qq["empirico"]))
                hi = max(max(qq["teorico"]), max(qq["empirico"]))
                ax.plot([lo, hi], [lo, hi], color="black", lw=0.8)
                ax.set_title(f"QQ — {mname}")
                ax.set_xlabel(f"quantil teórico ({unit})")
                ax.set_ylabel(f"quantil observado ({unit})")
            fig.suptitle(f"{c} — {label}")
            save(fig, figs, f"mle__{c}__{var}.png")

        pmf = read_csv(os.path.join(series, "mle", f"pmf__{c}__loss.csv"))
        models = [k for k in pmf if k not in ("left", "right", "count", "density")]
        fig, axes = plt.subplots(1, 1 + len(models), figsize=(11, 3.7))
        bars(axes[0], pmf, "grey", "dados")
        centers = [(l + r) / 2 for l, r in zip(pmf["left"], pmf["right"])]
        for mname, color in zip(models, COLORS):
            axes[0].step(centers, pmf[mname], where="mid", color=color, lw=1.6, label=mname)
        axes[0].set_xlabel("pacotes perdidos em n_t = 1000")
        axes[0].set_ylabel("densidade")
        axes[0].set_yscale("symlog", linthresh=1e-3)
        axes[0].legend(fontsize=8)
        axes[0].set_title("Histograma + massa por bin (MLE)")
        for ax, mname, color in zip(axes[1:], models, COLORS):
            tag = mname.replace(" ", "").replace("-", "")
            qq = read_csv(os.path.join(series, "mle", f"qq__{c}__loss__{tag}.csv"))
            ax.scatter(qq["teorico"], qq["empirico"], s=6, color=color, alpha=0.6)
            hi = max(max(qq["teorico"]), max(qq["empirico"]))
            ax.plot([0, hi], [0, hi], color="black", lw=0.8)
            ax.set_title(f"QQ — {mname}")
            ax.set_xlabel("quantil teórico (pacotes)")
            ax.set_ylabel("quantil observado (pacotes)")
        fig.suptitle(f"{c} — Perda de pacotes (contagem com n_t = 1000)")
        save(fig, figs, f"mle__{c}__loss.png")


# ------------------------------------------------------------------ 3.3 Bayes
def plot_bayes(series, figs, clients):
    for c in clients:
        fig, axes = plt.subplots(2, 3, figsize=(12, 7))
        axes = axes.ravel()
        axes[-1].axis("off")
        for ax, var in zip(axes, ["rtt_dl", "rtt_ul", "dl_throughput", "ul_throughput", "loss"]):
            label, unit = VARS[var]
            if var == "loss":
                p = read_csv(os.path.join(series, "bayes", f"pred__{c}__loss__BetaBinomial.csv"))
                bars(ax, p, "grey", "teste")
                centers = [(l + r) / 2 for l, r in zip(p["left"], p["right"])]
                ax.step(centers, p["pred"], where="mid", color=COLORS[0], lw=1.6, label="Beta-Binomial")
                ax.set_xlabel("pacotes perdidos em n_t = 1000")
            else:
                bars(ax, read_csv(os.path.join(series, "bayes", f"teste_hist__{c}__{var}.csv")), "grey", "teste")
                for f, color in zip(sorted(glob.glob(os.path.join(series, "bayes", f"pred__{c}__{var}__*.csv"))),
                                    COLORS):
                    tag = os.path.basename(f)[:-4].split("__")[-1]
                    name = PRED_NAMES.get(tag, tag)
                    d = read_csv(f)
                    ax.plot(d["x"], d["pdf"], color=color, lw=1.6, label=name)
                ax.set_xlabel(f"{label} ({unit})")
            ax.set_ylabel("densidade")
            ax.set_title(label, fontsize=10)
            ax.legend(fontsize=8)
        fig.suptitle(f"{c} — preditiva posterior (prior fraca) × histograma do teste")
        save(fig, figs, f"bayes__{c}.png")


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else "out"
    series, tables, figs = (os.path.join(out, d) for d in ("series", "tables", "figures"))
    os.makedirs(figs, exist_ok=True)
    clients = clients_from(series)
    plot_eda(series, figs, clients)
    plot_evidence(series, tables, figs, clients)
    plot_treatment(series, figs, clients)
    plot_mle(series, figs, clients)
    plot_bayes(series, figs, clients)
    print(f"{len(glob.glob(os.path.join(figs, '*.png')))} figuras em {figs}")


if __name__ == "__main__":
    main()
