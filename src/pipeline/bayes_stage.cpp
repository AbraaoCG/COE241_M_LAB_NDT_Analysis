// Seção 3.3 — Inferência bayesiana conjugada, preditiva e comparação com o teste (D18–D21).

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <string>
#include <vector>

#include "bayes/bayes.hpp"
#include "io/table.hpp"
#include "mle/mle.hpp"
#include "pipeline/common.hpp"
#include "pipeline/pipeline.hpp"
#include "stats/descriptive.hpp"

namespace ndt::pipeline {

namespace {
using io::Var;
using stats::Vec;

struct Prior {
    std::string label;
    double n0;  // peso em pseudo-observações (D19)
};

std::string kv(const char* a, double va, const char* b, double vb) {
    char buf[200];
    std::snprintf(buf, sizeof buf, "%s=%.6g; %s=%.6g", a, va, b, vb);
    return buf;
}

Vec logs(const Vec& y) {
    Vec out;
    for (double v : y) out.push_back(std::log(v));
    return out;
}

double coverage(const Vec& y, double lo, double hi) {
    const auto inside = std::count_if(y.begin(), y.end(), [&](double v) { return v >= lo && v <= hi; });
    return 100.0 * static_cast<double>(inside) / static_cast<double>(y.size());
}

struct Tables {
    io::Table post{{"cliente", "variável", "modelo", "prior", "hiperparâmetros da prior", "parâmetro", "n treino",
                    "MLE (treino)", "E[θ|r]", "DP[θ|r]", "diferença E[θ|r] vs MLE (%)", "hiperparâmetros da posterior"}};
    io::Table pred{{"cliente", "variável", "modelo", "prior", "E[Y_novo|r]", "Var[Y_novo|r]", "média teste",
                    "variância teste", "erro da média (%)", "Var pred / Var teste", "IP95 inf", "IP95 sup",
                    "cobertura IP95 no teste (%)", "n teste"}};
    io::Table split{{"cliente", "n treino", "n teste", "início treino", "fim treino", "início teste", "fim teste"}};
};

void add_pred_row(Tables& t, const std::string& client, const std::string& var, const std::string& model,
                  const std::string& prior, double e, double v, const Vec& test, double lo, double hi) {
    const double tm = stats::mean(test);
    const double tv = stats::var_sample(test);
    t.pred.add({io::txt(client), io::txt(var), io::txt(model), io::txt(prior), io::num(e), io::num(v), io::num(tm),
                io::num(tv), io::num(100.0 * (e - tm) / tm, 3), io::num(v / tv, 3), io::num(lo), io::num(hi),
                io::num(coverage(test, lo, hi), 3), io::num(static_cast<double>(test.size()), 6)});
}

void write_pred_series(const Context& ctx, const std::string& base, const dist::ContinuousDist& pred,
                       const Vec& test) {
    const std::string dir = ctx.series_dir() + "/bayes";
    const auto h = stats::histogram_fd(test);
    Vec left, right, count, dens;
    for (std::size_t i = 0; i < h.counts.size(); ++i) {
        left.push_back(h.edges[i]);
        right.push_back(h.edges[i + 1]);
        count.push_back(static_cast<double>(h.counts[i]));
        dens.push_back(h.density(i));
    }
    io::write_series(dir + "/teste_hist__" + base + ".csv", {"left", "right", "count", "density"},
                     {left, right, count, dens});
    const double pad = 0.05 * (h.edges.back() - h.edges.front());
    const Vec xs = grid(std::max(h.edges.front() - pad, 1e-9), h.edges.back() + pad, 400);
    Vec p;
    for (double x : xs) p.push_back(pred.pdf(x));
    io::write_series(dir + "/pred__" + base + "__" + file_tag(pred.name()) + ".csv", {"x", "pdf"}, {xs, p});
}

// Normal–Normal (na escala original ou em ln y, para a Lognormal).
void normal_family(const Context& ctx, Tables& t, const std::string& client, Var v, const Vec& train,
                   const Vec& test, const Vec& others, bool on_log) {
    const Vec tr = on_log ? logs(train) : train;
    const Vec ot = on_log ? logs(others) : others;
    const double sigma2 = stats::var_mle(tr);  // σ² = σ̂²_MLE do treino (4.1, D21)
    const double m0 = stats::mean(ot);
    const std::string var = io::var_label(v) + " (" + io::var_unit(v) + ")";
    const std::string model = on_log ? "Lognormal (Normal–Normal em ln y)" : "Normal–Normal";
    const std::vector<Prior> priors = {{"fraca (n0=1)", 1.0},
                                       {"informativa (n0=n treino)", static_cast<double>(tr.size())}};
    for (const auto& pr : priors) {
        const double tau0_2 = sigma2 / pr.n0;
        const auto nn = bayes::normal_normal(tr, m0, tau0_2, sigma2);
        const double mle = stats::mean(tr);
        t.post.add({io::txt(client), io::txt(var), io::txt(model), io::txt(pr.label),
                    io::txt(kv("mu0", m0, "tau0^2", tau0_2) + (on_log ? " (escala log)" : "")),
                    io::txt(on_log ? "μ de ln y" : "μ (ms)"), io::num(static_cast<double>(tr.size()), 6),
                    io::num(mle, 6), io::num(nn.mun, 6), io::num(std::sqrt(nn.taun2)),
                    io::num(100.0 * (nn.mun - mle) / mle, 3), io::txt(kv("mu_n", nn.mun, "tau_n^2", nn.taun2))});
        if (on_log) {
            const dist::LogNormal pred(nn.mun, std::sqrt(nn.pred_var()));
            add_pred_row(t, client, var, model, pr.label, pred.mean(), pred.var(), test, pred.quantile(0.025),
                         pred.quantile(0.975));
            if (pr.n0 == 1.0) write_pred_series(ctx, client + "__" + io::var_key(v), pred, test);
        } else {
            const auto pred = nn.predictive();
            add_pred_row(t, client, var, model, pr.label, nn.pred_mean(), nn.pred_var(), test, pred.quantile(0.025),
                         pred.quantile(0.975));
            if (pr.n0 == 1.0) write_pred_series(ctx, client + "__" + io::var_key(v), pred, test);
        }
    }
}

// Gama–Gama para o throughput (4.3).
void gamma_gamma(const Context& ctx, Tables& t, const std::string& client, Var v, const Vec& train, const Vec& test,
                 const Vec& others) {
    const double k = mle::fit_gamma(train).shape();  // k̂_MLE do treino (D21)
    const double m0 = stats::mean(others);
    const std::string var = io::var_label(v) + " (" + io::var_unit(v) + ")";
    const std::vector<Prior> priors = {{"fraca (n0=1)", 1.0},
                                       {"informativa (n0=n treino)", static_cast<double>(train.size())}};
    for (const auto& pr : priors) {
        const double a0 = pr.n0 * k;
        const double b0 = pr.n0 * m0;
        const auto gg = bayes::gamma_gamma(train, k, a0, b0);
        const double mle = k / stats::mean(train);
        t.post.add({io::txt(client), io::txt(var), io::txt("Gama–Gama (k=" + io::fmt(k, 5) + ")"), io::txt(pr.label),
                    io::txt(kv("a0", a0, "b0", b0)), io::txt("β (1/Mbps)"),
                    io::num(static_cast<double>(train.size()), 6), io::num(mle, 6), io::num(gg.post_mean(), 6),
                    io::num(std::sqrt(gg.post_var())), io::num(100.0 * (gg.post_mean() - mle) / mle, 3),
                    io::txt(kv("a_n", gg.an, "b_n", gg.bn))});
        const auto pred = gg.predictive();
        add_pred_row(t, client, var, "Gama–Gama (Beta-prime escalada)", pr.label, gg.pred_mean(), gg.pred_var(), test,
                     pred.quantile(0.025), pred.quantile(0.975));
        if (pr.n0 == 1.0) write_pred_series(ctx, client + "__" + io::var_key(v), pred, test);
    }
}

// Beta–Binomial para a perda (4.2), com n_t fixo.
void beta_binomial(const Context& ctx, Tables& t, const std::string& client, const Vec& train_pct,
                   const Vec& test_pct, const Vec& others_pct, long nt, bool main_nt) {
    const auto x_tr = mle::loss_to_counts(train_pct, nt);
    const auto x_te = mle::loss_to_counts(test_pct, nt);
    Vec test(x_te.begin(), x_te.end());
    const double m0 = stats::mean(others_pct) / 100.0;
    const double ntr = static_cast<double>(x_tr.size());
    const std::string var = "Perda (pacotes perdidos em n_t=" + std::to_string(nt) + ")";

    struct BetaPrior {
        std::string label;
        double a0, b0;
    };
    std::vector<BetaPrior> priors;
    if (main_nt) priors.push_back({"uniforme Beta(1,1)", 1.0, 1.0});
    priors.push_back({"fraca (n0=1)", m0 * static_cast<double>(nt), (1.0 - m0) * static_cast<double>(nt)});
    if (main_nt)
        priors.push_back({"informativa (n0=n treino)", m0 * ntr * static_cast<double>(nt),
                          (1.0 - m0) * ntr * static_cast<double>(nt)});

    for (const auto& pr : priors) {
        const auto bb = bayes::beta_binomial(x_tr, nt, pr.a0, pr.b0);
        const double mle = bb.x_tot / bb.n_tot;
        t.post.add({io::txt(client), io::txt(var), io::txt("Beta–Binomial"), io::txt(pr.label),
                    io::txt(kv("a0", pr.a0, "b0", pr.b0)), io::txt("p"), io::num(ntr, 6), io::num(mle, 6),
                    io::num(bb.post_mean(), 6), io::num(std::sqrt(bb.post_var())),
                    io::num(100.0 * (bb.post_mean() - mle) / mle, 3), io::txt(kv("a_n", bb.an, "b_n", bb.bn))});
        const auto pred = bb.predictive();
        const double lo = static_cast<double>(pred.quantile(0.025));
        const double hi = static_cast<double>(pred.quantile(0.975));
        add_pred_row(t, client, var, "Beta–Binomial (preditiva Beta-Binomial)", pr.label, pred.mean(), pred.var(),
                     test, lo, hi);

        if (main_nt && pr.label.rfind("fraca", 0) == 0) {
            const auto h = stats::histogram_fd(test, true);
            Vec left, right, count, dens, model;
            for (std::size_t i = 0; i < h.counts.size(); ++i) {
                left.push_back(h.edges[i]);
                right.push_back(h.edges[i + 1]);
                count.push_back(static_cast<double>(h.counts[i]));
                dens.push_back(h.density(i));
                double mass = 0.0;
                for (long k = std::max(0L, static_cast<long>(std::ceil(h.edges[i])));
                     k <= static_cast<long>(std::floor(h.edges[i + 1])); ++k)
                    mass += pred.pmf(k);
                model.push_back(mass / (h.edges[i + 1] - h.edges[i]));
            }
            io::write_series(ctx.series_dir() + "/bayes/pred__" + client + "__loss__BetaBinomial.csv",
                             {"left", "right", "count", "density", "pred"}, {left, right, count, dens, model});
        }
    }
}
}  // namespace

void run_bayes(const Context& ctx) {
    Tables t;
    for (const auto& c : ctx.selected()) {
        const auto recs = ctx.entity(c);
        const auto n_train = static_cast<std::size_t>(std::floor(ctx.cfg.train_frac * static_cast<double>(recs.size())));
        const std::vector<io::Record> train(recs.begin(), recs.begin() + static_cast<long>(n_train));
        const std::vector<io::Record> test(recs.begin() + static_cast<long>(n_train), recs.end());
        const auto others = ctx.others(c);
        t.split.add({io::txt(c), io::num(static_cast<double>(train.size()), 6), io::num(static_cast<double>(test.size()), 6),
                     io::txt(train.front().timestamp), io::txt(train.back().timestamp), io::txt(test.front().timestamp),
                     io::txt(test.back().timestamp)});

        for (Var v : {Var::RttDl, Var::RttUl}) {
            const Vec tr = io::values(train, v), te = io::values(test, v), ot = io::values(others, v);
            normal_family(ctx, t, c, v, tr, te, ot, false);
            normal_family(ctx, t, c, v, tr, te, ot, true);
        }
        for (Var v : {Var::DlThroughput, Var::UlThroughput}) {
            const Vec tr = io::values(train, v), te = io::values(test, v), ot = io::values(others, v);
            gamma_gamma(ctx, t, c, v, tr, te, ot);
            normal_family(ctx, t, c, v, tr, te, ot, true);
        }
        const Vec tr = io::values(train, Var::Loss), te = io::values(test, Var::Loss), ot = io::values(others, Var::Loss);
        for (long nt : ctx.cfg.nt_sensitivity) beta_binomial(ctx, t, c, tr, te, ot, nt, nt == ctx.cfg.nt_main);
    }
    t.split.write(ctx.tables_dir() + "/bayes_divisao_treino_teste", "Divisão treino/teste (70/30 temporal, D20)");
    t.post.write(ctx.tables_dir() + "/bayes_posterior", "Bayes — posterior e comparação com o MLE",
                 "MLE e posterior calculados só no treino (D21). Prior fraca vale 1 pseudo-observação; informativa vale "
                 "n_treino pseudo-observações; média a priori = média dos outros clientes no mesmo servidor (D19).");
    t.pred.write(ctx.tables_dir() + "/bayes_preditiva", "Bayes — preditiva × dados de teste",
                 "Variância do teste com divisor n−1. IP95 = quantis 2.5% e 97.5% da preditiva. Na perda, valores em "
                 "pacotes perdidos por n_t.");
}

}  // namespace ndt::pipeline
