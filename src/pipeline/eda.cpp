// Seção 3.1 — Análise exploratória + tabelas de evidência que embasam D07, D13, D15 e D16.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "io/table.hpp"
#include "mle/mle.hpp"
#include "pipeline/pipeline.hpp"
#include "stats/descriptive.hpp"

namespace ndt::pipeline {

namespace {
using io::Var;
using stats::Vec;

std::string prob_label(double p) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "q%.2f", p);
    return buf;
}

// Tabela de estatísticas descritivas: uma linha por grupo (D10, D11).
io::Table summary_table(const std::string& group_header, const std::vector<std::pair<std::string, Vec>>& groups) {
    std::vector<std::string> headers = {group_header, "n", "média", "mediana", "variância", "desvio"};
    const auto& probs = stats::default_probs();
    for (double p : probs)
        if (p != 0.5) headers.push_back(prob_label(p));
    headers.insert(headers.end(), {"mín", "máx"});
    io::Table t(headers);
    for (const auto& [label, x] : groups) {
        const auto s = stats::summarize(x, probs);
        std::vector<io::Cell> row = {io::txt(label), io::num(static_cast<double>(s.n), 6), io::num(s.mean),
                                     io::num(s.median), io::num(s.var), io::num(s.sd)};
        for (std::size_t i = 0; i < probs.size(); ++i)
            if (probs[i] != 0.5) row.push_back(io::num(s.quantiles[i]));
        row.push_back(io::num(s.min));
        row.push_back(io::num(s.max));
        t.add(row);
    }
    return t;
}

Vec values_where(const std::vector<io::Record>& data, Var v, const std::function<bool(const io::Record&)>& keep) {
    Vec out;
    for (const auto& r : data) {
        const double x = r.get(v);
        if (!std::isnan(x) && keep(r)) out.push_back(x);
    }
    return out;
}

double median_of(Vec x) {
    if (x.empty()) return std::nan("");
    std::sort(x.begin(), x.end());
    return stats::quantile_sorted(x, 0.5);
}

double quantile_of(Vec x, double p) {
    if (x.empty()) return std::nan("");
    std::sort(x.begin(), x.end());
    return stats::quantile_sorted(x, p);
}

// Assimetria teórica da Weibull com forma k (long double contra cancelamento em k grande).
double weibull_skewness(double k) {
    const long double g1 = std::exp(std::lgamma(1.0L + 1.0L / k));
    const long double g2 = std::exp(std::lgamma(1.0L + 2.0L / k));
    const long double g3 = std::exp(std::lgamma(1.0L + 3.0L / k));
    const long double var = g2 - g1 * g1;
    return static_cast<double>((g3 - 3.0L * g1 * g2 + 2.0L * g1 * g1 * g1) / std::pow(var, 1.5L));
}

void write_preprocessing(const Context& ctx) {
    io::Table t({"item", "valor"});
    t.add({io::txt("linhas no arquivo"), io::num(static_cast<double>(ctx.load.rows), 6)});
    t.add({io::txt("primeiro timestamp"), io::txt(ctx.load.first_ts)});
    t.add({io::txt("último timestamp"), io::txt(ctx.load.last_ts)});
    t.add({io::txt("arquivo em ordem temporal?"), io::txt(ctx.load.sorted_by_time ? "sim" : "não")});
    t.add({io::txt("timestamps repetidos"), io::num(static_cast<double>(ctx.load.duplicate_timestamps), 6)});
    for (const auto& [col, n] : ctx.load.missing_by_column)
        t.add({io::txt("sentinelas (valor < 0) em " + col), io::num(static_cast<double>(n), 6)});
    for (const auto& [pat, n] : ctx.load.missing_patterns)
        t.add({io::txt("linhas com ausência conjunta em " + pat), io::num(static_cast<double>(n), 6)});
    // Resolução do RTT: muitos valores vêm em ms inteiros, o que gera empates (afeta o KS).
    for (Var v : {Var::RttDl, Var::RttUl}) {
        const Vec x = io::values(ctx.data, v);
        const auto ints = std::count_if(x.begin(), x.end(), [](double y) { return std::fabs(y - std::round(y)) < 1e-6; });
        t.add({io::txt("% do " + io::var_label(v) + " com valor inteiro em ms"),
               io::num(100.0 * static_cast<double>(ints) / static_cast<double>(x.size()), 3)});
    }
    t.write(ctx.tables_dir() + "/preprocessamento", "Pré-processamento",
            "Valores negativos são sentinelas de ausência; saem só da variável afetada (D07). "
            "Unidades: throughput em Mbps, RTT em ms, perda em % (D08).");
}

void write_group_tables(const Context& ctx) {
    const auto clients = io::unique_clients(ctx.data);
    const auto servers = io::unique_servers(ctx.data);

    std::vector<std::pair<std::string, Vec>> overall;
    for (Var v : io::all_vars())
        overall.emplace_back(io::var_label(v) + " (" + io::var_unit(v) + ")", io::values(ctx.data, v));
    summary_table("variável", overall)
        .write(ctx.tables_dir() + "/eda_geral", "Estatísticas descritivas — todos os testes");

    for (Var v : io::all_vars()) {
        const std::string unit = " (" + io::var_unit(v) + ")";
        std::vector<std::pair<std::string, Vec>> by_client, by_server, by_client_srv;
        for (const auto& c : clients) {
            by_client.emplace_back(c, values_where(ctx.data, v, [&](const io::Record& r) { return r.client == c; }));
            by_client_srv.emplace_back(c, values_where(ctx.data, v, [&](const io::Record& r) {
                                           return r.client == c && r.server == ctx.cfg.server;
                                       }));
        }
        for (const auto& s : servers)
            by_server.emplace_back(s, values_where(ctx.data, v, [&](const io::Record& r) { return r.server == s; }));

        summary_table("cliente", by_client)
            .write(ctx.tables_dir() + "/eda_cliente_" + io::var_key(v), io::var_label(v) + unit + " por cliente",
                   "Todos os servidores. Variância e desvio com divisor n−1 (D11).");
        summary_table("servidor", by_server)
            .write(ctx.tables_dir() + "/eda_servidor_" + io::var_key(v), io::var_label(v) + unit + " por servidor",
                   "Todos os clientes. Variância e desvio com divisor n−1 (D11).");
        summary_table("cliente", by_client_srv)
            .write(ctx.tables_dir() + "/eda_cliente_" + ctx.cfg.server + "_" + io::var_key(v),
                   io::var_label(v) + unit + " por cliente, só contra o " + ctx.cfg.server,
                   "Subconjunto usado na modelagem (D13).");
    }

    // Resumo por cliente no servidor de modelagem, para escolher o par (D12).
    io::Table sel({"cliente", "n", "throughput down mediana (Mbps)", "throughput down q0.10", "throughput up mediana",
                   "RTT down mediana (ms)", "RTT down q0.90", "perda média (%)", "perda mediana (%)",
                   "perda = 0 (%)"});
    for (const auto& c : clients) {
        std::vector<io::Record> recs;
        for (const auto& r : ctx.data)
            if (r.client == c && r.server == ctx.cfg.server) recs.push_back(r);
        const Vec dl = io::values(recs, Var::DlThroughput), ul = io::values(recs, Var::UlThroughput);
        const Vec rtt = io::values(recs, Var::RttDl), loss = io::values(recs, Var::Loss);
        const double zeros = static_cast<double>(std::count(loss.begin(), loss.end(), 0.0));
        sel.add({io::txt(c), io::num(static_cast<double>(recs.size()), 6), io::num(median_of(dl)),
                 io::num(quantile_of(dl, 0.10)), io::num(median_of(ul)), io::num(median_of(rtt)),
                 io::num(quantile_of(rtt, 0.90)), io::num(stats::mean(loss)), io::num(median_of(loss)),
                 io::num(100.0 * zeros / static_cast<double>(loss.size()))});
    }
    sel.write(ctx.tables_dir() + "/eda_resumo_clientes_" + ctx.cfg.server,
              "Resumo por cliente contra o " + ctx.cfg.server + " (apoio à escolha do par, D12)");
}

// Evidência para D13: o RTT de um cliente mistura servidores "perto" e "longe".
void write_rtt_evidence(const Context& ctx) {
    const auto clients = io::unique_clients(ctx.data);
    const auto servers = io::unique_servers(ctx.data);

    std::set<std::string> far;
    io::Table srv({"servidor", "n", "RTT down mediana (ms)", "grupo"});
    for (const auto& s : servers) {
        const Vec x = values_where(ctx.data, Var::RttDl, [&](const io::Record& r) { return r.server == s; });
        const double med = median_of(x);
        const bool is_far = med > ctx.cfg.far_rtt_ms;
        if (is_far) far.insert(s);
        srv.add({io::txt(s), io::num(static_cast<double>(x.size()), 6), io::num(med), io::txt(is_far ? "longe" : "perto")});
    }
    char note[200];
    std::snprintf(note, sizeof note, "Servidor classificado como \"longe\" se a mediana do RTT de download > %.0f ms.",
                  ctx.cfg.far_rtt_ms);
    srv.write(ctx.tables_dir() + "/evidencia_rtt_servidores", "Evidência D13 — grupos de servidores", note);

    std::vector<std::string> headers = {"cliente"};
    headers.insert(headers.end(), servers.begin(), servers.end());
    io::Table mat(headers);
    for (const auto& c : clients) {
        std::vector<io::Cell> row = {io::txt(c)};
        for (const auto& s : servers)
            row.push_back(io::num(median_of(values_where(
                ctx.data, Var::RttDl, [&](const io::Record& r) { return r.client == c && r.server == s; }))));
        mat.add(row);
    }
    mat.write(ctx.tables_dir() + "/evidencia_rtt_matriz", "Evidência D13 — mediana do RTT de download (ms), cliente × servidor");

    io::Table sep({"cliente", "n perto", "n longe", "% longe", "q0.99 perto (ms)", "q0.01 longe (ms)",
                   "grupos separados?", "média todos (ms)", "mediana todos (ms)", "média " + ctx.cfg.server,
                   "mediana " + ctx.cfg.server, "% " + ctx.cfg.server + " com RTT > limiar",
                   "throughput down mediana " + ctx.cfg.server + " RTT ≤ limiar",
                   "throughput down mediana " + ctx.cfg.server + " RTT > limiar"});
    for (const auto& c : clients) {
        const Vec near = values_where(ctx.data, Var::RttDl,
                                      [&](const io::Record& r) { return r.client == c && !far.count(r.server); });
        const Vec farv = values_where(ctx.data, Var::RttDl,
                                      [&](const io::Record& r) { return r.client == c && far.count(r.server); });
        const Vec all = values_where(ctx.data, Var::RttDl, [&](const io::Record& r) { return r.client == c; });
        const Vec sub = values_where(ctx.data, Var::RttDl,
                                     [&](const io::Record& r) { return r.client == c && r.server == ctx.cfg.server; });
        const double q99n = quantile_of(near, 0.99), q01f = quantile_of(farv, 0.01);
        // Dentro do servidor de modelagem: testes com "assinatura de longe" (RTT acima do limiar).
        Vec thr_lo, thr_hi;
        for (const auto& r : ctx.data) {
            if (r.client != c || r.server != ctx.cfg.server || std::isnan(r.rtt_dl) || std::isnan(r.dl)) continue;
            (r.rtt_dl > ctx.cfg.far_rtt_ms ? thr_hi : thr_lo).push_back(r.dl);
        }
        const double share_hi = 100.0 * static_cast<double>(thr_hi.size()) /
                                static_cast<double>(thr_hi.size() + thr_lo.size());
        sep.add({io::txt(c), io::num(static_cast<double>(near.size()), 6), io::num(static_cast<double>(farv.size()), 6),
                 io::num(100.0 * static_cast<double>(farv.size()) / static_cast<double>(all.size()), 3),
                 io::num(q99n), io::num(q01f), io::txt(q99n < q01f ? "sim" : "não"), io::num(stats::mean(all)),
                 io::num(median_of(all)), io::num(stats::mean(sub)), io::num(median_of(sub)), io::num(share_hi, 3),
                 io::num(median_of(thr_lo)), io::num(median_of(thr_hi))});
    }
    sep.write(ctx.tables_dir() + "/evidencia_rtt_clientes", "Evidência D13 — separação perto × longe por cliente",
              std::string("\"Separados\" = o q0.99 do RTT nos servidores perto fica abaixo do q0.01 nos servidores "
                          "longe. Limiar = ") + io::fmt(ctx.cfg.far_rtt_ms) + " ms.");

    // Fração de testes do servidor de modelagem com RTT acima do limiar, por hora UTC.
    io::Table hour({"hora (UTC)", "n", "% com RTT down > limiar"});
    for (int h = 0; h < 24; ++h) {
        double n = 0, hi = 0;
        for (const auto& r : ctx.data) {
            if (r.server != ctx.cfg.server || std::isnan(r.rtt_dl) || r.timestamp.size() < 13) continue;
            if (std::stoi(r.timestamp.substr(11, 2)) != h) continue;
            n += 1;
            if (r.rtt_dl > ctx.cfg.far_rtt_ms) hi += 1;
        }
        hour.add({io::num(h), io::num(n), io::num(n > 0 ? 100.0 * hi / n : std::nan(""), 3)});
    }
    hour.write(ctx.tables_dir() + "/evidencia_rtt_" + ctx.cfg.server + "_hora",
               "Evidência D13 — testes do " + ctx.cfg.server + " com RTT de download > " +
                   io::fmt(ctx.cfg.far_rtt_ms) + " ms, por hora UTC");

    // Séries para o histograma de evidência dos clientes escolhidos (todos os servidores).
    for (const auto& c : ctx.selected()) {
        const Vec near = values_where(ctx.data, Var::RttDl,
                                      [&](const io::Record& r) { return r.client == c && !far.count(r.server); });
        const Vec farv = values_where(ctx.data, Var::RttDl,
                                      [&](const io::Record& r) { return r.client == c && far.count(r.server); });
        Vec all = near;
        all.insert(all.end(), farv.begin(), farv.end());
        const auto h = stats::histogram_fd(all, false, 80);
        const auto hn = stats::histogram_with_edges(near, h.edges);
        const auto hf = stats::histogram_with_edges(farv, h.edges);
        Vec left, right, cn, cf;
        for (std::size_t i = 0; i + 1 < h.edges.size(); ++i) {
            left.push_back(h.edges[i]);
            right.push_back(h.edges[i + 1]);
            cn.push_back(static_cast<double>(hn.counts[i]));
            cf.push_back(static_cast<double>(hf.counts[i]));
        }
        io::write_series(ctx.series_dir() + "/evidence/rtt_grupos__" + c + ".csv",
                         {"left", "right", "count_perto", "count_longe"}, {left, right, cn, cf});
    }
}

// Evidência para D16: tetos de plano deixam o throughput assimétrico à esquerda.
void write_throughput_evidence(const Context& ctx) {
    io::Table t({"cliente", "variável", "n", "mediana (Mbps)", "q0.99", "máx", "% ≥ 0.95·q0.99", "assimetria g1",
                 "k Gamma", "assimetria Gamma 2/√k", "k Weibull", "assimetria Weibull"});
    for (const auto& c : io::unique_clients(ctx.data)) {
        for (Var v : {Var::DlThroughput, Var::UlThroughput}) {
            const Vec x = values_where(ctx.data, v,
                                       [&](const io::Record& r) { return r.client == c && r.server == ctx.cfg.server; });
            const double q99 = quantile_of(x, 0.99);
            const double near_cap = static_cast<double>(
                std::count_if(x.begin(), x.end(), [&](double y) { return y >= 0.95 * q99; }));
            const auto g = mle::fit_gamma(x);
            const auto w = mle::fit_weibull(x);
            t.add({io::txt(c), io::txt(v == Var::DlThroughput ? "download" : "upload"),
                   io::num(static_cast<double>(x.size()), 6), io::num(median_of(x)), io::num(q99),
                   io::num(*std::max_element(x.begin(), x.end())),
                   io::num(100.0 * near_cap / static_cast<double>(x.size()), 3), io::num(stats::skewness(x), 3),
                   io::num(g.shape()), io::num(2.0 / std::sqrt(g.shape()), 3), io::num(w.shape()),
                   io::num(weibull_skewness(w.shape()), 3)});
        }
    }
    t.write(ctx.tables_dir() + "/evidencia_throughput",
            "Evidência D16 — teto de plano e assimetria do throughput (contra o " + ctx.cfg.server + ")",
            "A Gamma tem assimetria 2/√k > 0 sempre; a Weibull fica negativa para k > 3.6. "
            "\"% ≥ 0.95·q0.99\" mede quanta massa encosta no teto.");
}

// Evidência para D15: arredondamento com n_t fixo e sobredispersão da Binomial.
void write_loss_evidence(const Context& ctx) {
    std::vector<std::string> headers = {"grupo", "n", "média (%)", "desvio (%)", "perda = 0 real (%)"};
    for (long nt : ctx.cfg.nt_sensitivity) headers.push_back("x_t = 0 com n_t=" + std::to_string(nt) + " (%)");
    headers.push_back("dispersão Var(x)/[n_t p(1-p)], n_t=" + std::to_string(ctx.cfg.nt_main));
    io::Table t(headers);

    auto add_row = [&](const std::string& label, const Vec& loss) {
        const double n = static_cast<double>(loss.size());
        std::vector<io::Cell> row = {io::txt(label), io::num(n, 6), io::num(stats::mean(loss)),
                                     io::num(std::sqrt(stats::var_sample(loss))),
                                     io::num(100.0 * static_cast<double>(std::count(loss.begin(), loss.end(), 0.0)) / n, 3)};
        for (long nt : ctx.cfg.nt_sensitivity) {
            const auto xs = mle::loss_to_counts(loss, nt);
            row.push_back(io::num(100.0 * static_cast<double>(std::count(xs.begin(), xs.end(), 0L)) / n, 3));
        }
        const auto xs = mle::loss_to_counts(loss, ctx.cfg.nt_main);
        Vec xd(xs.begin(), xs.end());
        const double p = stats::mean(xd) / static_cast<double>(ctx.cfg.nt_main);
        const double bin_var = static_cast<double>(ctx.cfg.nt_main) * p * (1.0 - p);
        row.push_back(io::num(bin_var > 0.0 ? stats::var_sample(xd) / bin_var : std::nan("")));
        t.add(row);
    };
    add_row("todos os testes", io::values(ctx.data, Var::Loss));
    for (const auto& c : io::unique_clients(ctx.data))
        add_row(c + " × " + ctx.cfg.server,
                values_where(ctx.data, Var::Loss,
                             [&](const io::Record& r) { return r.client == c && r.server == ctx.cfg.server; }));
    t.write(ctx.tables_dir() + "/evidencia_perda", "Evidência D15 — perda: arredondamento e sobredispersão",
            "Sob a Binomial com p único, o índice de dispersão deveria ficar perto de 1.");
}

// Séries dos gráficos da 3.1 para os clientes escolhidos (subconjunto de modelagem).
// Servidores "longe": mediana do RTT de download (todos os clientes) acima do limiar.
std::set<std::string> far_servers(const Context& ctx) {
    std::set<std::string> far;
    for (const auto& s : io::unique_servers(ctx.data))
        if (median_of(values_where(ctx.data, Var::RttDl, [&](const io::Record& r) { return r.server == s; })) >
            ctx.cfg.far_rtt_ms)
            far.insert(s);
    return far;
}

// Tratamento dos dados (D13): o mesmo cliente muda de comportamento conforme o grupo de servidores,
// o que justifica fixar um servidor. Grupos: perto (sem o servidor de modelagem), longe, o servidor
// de modelagem e todos juntos.
void write_server_group_treatment(const Context& ctx) {
    const auto far = far_servers(ctx);
    const auto servers = io::unique_servers(ctx.data);
    struct Group {
        std::string key;
        std::function<bool(const std::string&)> in;
        std::string members;  // sufixos numéricos, ex.: "01/02/03"
    };
    std::vector<Group> groups = {
        {"perto", [&](const std::string& s) { return s != ctx.cfg.server && far.count(s) == 0; }, ""},
        {"longe", [&](const std::string& s) { return s != ctx.cfg.server && far.count(s) > 0; }, ""},
        {ctx.cfg.server, [&](const std::string& s) { return s == ctx.cfg.server; }, ""},
        {"todos", [](const std::string&) { return true; }, ""},
    };
    for (auto& g : groups)
        for (const auto& s : servers)
            if (g.in(s)) g.members += (g.members.empty() ? "" : "/") + s.substr(s.size() >= 2 ? s.size() - 2 : 0);

    io::Table t({"cliente", "grupo", "servidores", "n", "n por servidor", "RTT down mediana (ms)",
                 "RTT down média (ms)", "throughput down mediana (Mbps)", "throughput down média (Mbps)",
                 "perda média (%)"});
    const std::vector<Var> box_vars = {Var::RttDl, Var::DlThroughput};
    std::map<Var, io::Table> box, fliers;
    for (Var v : box_vars) {
        box.emplace(v, io::Table({"cliente", "grupo", "servidores", "n", "whislo", "q1", "med", "q3", "whishi", "mean"}));
        fliers.emplace(v, io::Table({"cliente", "grupo", "valor"}));
    }
    for (const auto& c : ctx.selected()) {
        for (const auto& g : groups) {
            std::vector<io::Record> recs;
            std::map<std::string, double> per_server;
            for (const auto& r : ctx.data) {
                if (r.client != c || !g.in(r.server)) continue;
                recs.push_back(r);
                per_server[r.server] += 1;
            }
            double lo = 1e300, hi = 0;
            for (const auto& [s, n] : per_server) lo = std::min(lo, n), hi = std::max(hi, n);
            const std::string range = lo == hi ? io::fmt(lo) : io::fmt(lo) + "–" + io::fmt(hi);
            const Vec rtt = io::values(recs, Var::RttDl), thr = io::values(recs, Var::DlThroughput),
                      loss = io::values(recs, Var::Loss);
            t.add({io::txt(c), io::txt(g.key), io::txt(g.members), io::num(static_cast<double>(recs.size())),
                   io::txt(range), io::num(median_of(rtt)), io::num(stats::mean(rtt)), io::num(median_of(thr)),
                   io::num(stats::mean(thr)), io::num(stats::mean(loss))});
            for (Var v : box_vars) {
                const Vec x = io::values(recs, v);
                const auto b = stats::box_stats(x);
                box.at(v).add({io::txt(c), io::txt(g.key), io::txt(g.members), io::num(static_cast<double>(x.size())),
                               io::num(b.whislo), io::num(b.q1), io::num(b.med), io::num(b.q3), io::num(b.whishi),
                               io::num(b.mean)});
                for (double f : b.fliers) fliers.at(v).add({io::txt(c), io::txt(g.key), io::num(f)});
            }
        }
    }
    t.write(ctx.tables_dir() + "/tratamento_grupos_servidor",
            "Tratamento dos dados (D13) — o mesmo cliente em grupos de servidores diferentes",
            "Mudança em relação à proposta do enunciado, decidida após a exploração dos dados: a modelagem e o "
            "LRT usam só os testes contra o " + ctx.cfg.server + ". Servidor \"longe\" se a mediana do RTT de "
            "download (todos os clientes) passa de " + io::fmt(ctx.cfg.far_rtt_ms) + " ms; \"perto\" exclui o " +
            ctx.cfg.server + ".");
    const std::string dir = ctx.series_dir() + "/eda";
    for (Var v : box_vars) {
        box.at(v).write_csv(dir + "/grupos__" + io::var_key(v) + ".csv");
        fliers.at(v).write_csv(dir + "/grupos_fliers__" + io::var_key(v) + ".csv");
    }
}

void write_eda_series(const Context& ctx) {
    const std::string dir = ctx.series_dir() + "/eda";
    for (Var v : io::all_vars()) {
        io::Table box({"cliente", "whislo", "q1", "med", "q3", "whishi", "mean"});
        io::Table fliers({"cliente", "valor"});
        for (const auto& c : ctx.selected()) {
            const auto recs = ctx.entity(c);
            const Vec x = io::values(recs, v);
            const auto h = stats::histogram_fd(x);
            Vec left, right, count, dens;
            for (std::size_t i = 0; i < h.counts.size(); ++i) {
                left.push_back(h.edges[i]);
                right.push_back(h.edges[i + 1]);
                count.push_back(static_cast<double>(h.counts[i]));
                dens.push_back(h.density(i));
            }
            io::write_series(dir + "/hist__" + c + "__" + io::var_key(v) + ".csv", {"left", "right", "count", "density"},
                             {left, right, count, dens});
            const auto b = stats::box_stats(x);
            box.add({io::txt(c), io::num(b.whislo), io::num(b.q1), io::num(b.med), io::num(b.q3), io::num(b.whishi),
                     io::num(b.mean)});
            for (double f : b.fliers) fliers.add({io::txt(c), io::num(f)});
        }
        box.write_csv(dir + "/box__" + io::var_key(v) + ".csv");
        fliers.write_csv(dir + "/box_fliers__" + io::var_key(v) + ".csv");
    }
    for (const auto& c : ctx.selected()) {
        const auto recs = ctx.entity(c);
        Vec dl, ul, rd, ru, lo;
        for (const auto& r : recs) {
            dl.push_back(r.dl);
            ul.push_back(r.ul);
            rd.push_back(r.rtt_dl);
            ru.push_back(r.rtt_ul);
            lo.push_back(r.loss);
        }
        io::write_series(dir + "/pontos__" + c + ".csv",
                         {"dl_throughput", "ul_throughput", "rtt_dl", "rtt_ul", "loss"}, {dl, ul, rd, ru, lo});
    }
}
}  // namespace

void run_eda(const Context& ctx) {
    write_preprocessing(ctx);
    write_group_tables(ctx);
    write_rtt_evidence(ctx);
    write_throughput_evidence(ctx);
    write_loss_evidence(ctx);
    write_server_group_treatment(ctx);
    write_eda_series(ctx);
}

}  // namespace ndt::pipeline
