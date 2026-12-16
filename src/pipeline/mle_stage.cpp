// Seção 3.2 — MLE dos modelos principais e alternativos, com diagnóstico (histograma + densidade, QQ).

#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>
#include <string>
#include <vector>

#include "io/table.hpp"
#include "mle/mle.hpp"
#include "pipeline/common.hpp"
#include "pipeline/pipeline.hpp"
#include "stats/descriptive.hpp"

namespace ndt::pipeline {

namespace {
using io::Var;
using stats::Vec;
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

std::vector<std::string> mle_headers() {
    return {"cliente", "variável", "modelo", "papel", "parâmetros (MLE)", "n", "média do modelo", "desvio do modelo",
            "média amostral", "desvio amostral", "logL", "AIC", "ΔAIC", "KS D"};
}

void fit_continuous(const Context& ctx, const std::string& client, Var v, io::Table& table) {
    const Vec y = io::values(ctx.entity(client), v);
    auto models = fit_continuous_models(v, y);
    const std::string dir = ctx.series_dir() + "/mle";
    const std::string base = client + "__" + io::var_key(v);

    std::vector<double> ll, aic;
    for (const auto& m : models) {
        ll.push_back(mle::loglik(*m.d, y));
        aic.push_back(mle::aic(ll.back(), m.d->n_params()));
    }
    const double best = *std::min_element(aic.begin(), aic.end());
    for (std::size_t i = 0; i < models.size(); ++i) {
        const auto& d = *models[i].d;
        table.add({io::txt(client), io::txt(io::var_label(v) + " (" + io::var_unit(v) + ")"), io::txt(d.name()),
                   io::txt(models[i].role), io::txt(d.params()), io::num(static_cast<double>(y.size()), 6),
                   io::num(d.mean()), io::num(std::sqrt(d.var())), io::num(stats::mean(y)),
                   io::num(std::sqrt(stats::var_sample(y))), io::num(ll[i], 7), io::num(aic[i], 7),
                   io::num(aic[i] - best, 4), io::num(stats::ks_statistic(y, d), 3)});
    }

    // Curvas de densidade numa grade que cobre os dados.
    const auto [mn, mx] = std::minmax_element(y.begin(), y.end());
    const double pad = 0.03 * (*mx - *mn);
    const Vec xs = grid(std::max(*mn - pad, 1e-9), *mx + pad, 400);
    std::vector<std::string> headers = {"x"};
    std::vector<Vec> cols = {xs};
    for (const auto& m : models) {
        headers.push_back(m.d->name());
        Vec p;
        for (double x : xs) p.push_back(m.d->pdf(x));
        cols.push_back(p);
    }
    io::write_series(dir + "/pdf__" + base + ".csv", headers, cols);

    // QQ: quantis teóricos em p_i = (i - 0.5)/n contra os dados ordenados.
    Vec sorted = y;
    std::sort(sorted.begin(), sorted.end());
    const double n = static_cast<double>(sorted.size());
    for (const auto& m : models) {
        Vec ps, theo;
        for (std::size_t i = 0; i < sorted.size(); ++i) {
            const double p = (static_cast<double>(i) + 0.5) / n;
            ps.push_back(p);
            theo.push_back(m.d->quantile(p));
        }
        io::write_series(dir + "/qq__" + base + "__" + file_tag(m.d->name()) + ".csv", {"p", "teorico", "empirico"},
                         {ps, theo, sorted});
    }
}

void fit_loss(const Context& ctx, const std::string& client, io::Table& table, io::Table& sens) {
    const Vec loss = io::values(ctx.entity(client), Var::Loss);
    const std::string dir = ctx.series_dir() + "/mle";

    for (long nt : ctx.cfg.nt_sensitivity) {
        const auto x = mle::loss_to_counts(loss, nt);
        const auto bin = mle::fit_binomial(x, nt);
        const auto bb = mle::fit_beta_binomial(x, nt);
        const double ll_bin = mle::loglik(bin, x);
        const double ll_bb = bb ? mle::loglik(*bb, x) : kNaN;
        sens.add({io::txt(client), io::num(static_cast<double>(nt), 6), io::num(bin.p()), io::num(ll_bin, 7),
                  io::num(mle::aic(ll_bin, 1), 7), io::num(bb ? bb->a() : kNaN), io::num(bb ? bb->b() : kNaN),
                  io::num(ll_bb, 7), io::num(bb ? mle::aic(ll_bb, 2) : kNaN, 7),
                  io::num(bb ? mle::aic(ll_bin, 1) - mle::aic(ll_bb, 2) : kNaN, 6)});
        if (nt != ctx.cfg.nt_main) continue;

        // Tabela principal e séries só para o n_t principal.
        std::vector<std::pair<std::string, const dist::DiscreteDist*>> models = {{"principal", &bin}};
        if (bb) models.push_back({"alternativa", &*bb});
        Vec xd(x.begin(), x.end());
        std::vector<double> aics;
        for (const auto& [role, d] : models) aics.push_back(mle::aic(mle::loglik(*d, x), d->n_params()));
        const double best = *std::min_element(aics.begin(), aics.end());
        const std::string label = "Perda (pacotes perdidos em n_t=" + std::to_string(nt) + ")";
        for (std::size_t i = 0; i < models.size(); ++i) {
            const auto* d = models[i].second;
            table.add({io::txt(client), io::txt(label), io::txt(d->name()), io::txt(models[i].first),
                       io::txt(d->params()), io::num(static_cast<double>(x.size()), 6), io::num(d->mean()),
                       io::num(std::sqrt(d->var())), io::num(stats::mean(xd)), io::num(std::sqrt(stats::var_sample(xd))),
                       io::num(mle::loglik(*d, x), 7), io::num(aics[i], 7), io::num(aics[i] - best, 4), io::num(kNaN)});
        }

        // Histograma em bins inteiros + massa de cada modelo por bin (dividida pela largura).
        const auto h = stats::histogram_fd(xd, true);
        Vec left, right, count, dens;
        std::vector<Vec> model_dens(models.size());
        for (std::size_t i = 0; i < h.counts.size(); ++i) {
            left.push_back(h.edges[i]);
            right.push_back(h.edges[i + 1]);
            count.push_back(static_cast<double>(h.counts[i]));
            dens.push_back(h.density(i));
            const long lo = static_cast<long>(std::ceil(h.edges[i]));
            const long hi = static_cast<long>(std::floor(h.edges[i + 1]));
            const double width = h.edges[i + 1] - h.edges[i];
            for (std::size_t m = 0; m < models.size(); ++m) {
                double mass = 0.0;
                for (long k = std::max(lo, 0L); k <= hi; ++k) mass += models[m].second->pmf(k);
                model_dens[m].push_back(mass / width);
            }
        }
        std::vector<std::string> headers = {"left", "right", "count", "density"};
        std::vector<Vec> cols = {left, right, count, dens};
        for (std::size_t m = 0; m < models.size(); ++m) {
            headers.push_back(models[m].second->name());
            cols.push_back(model_dens[m]);
        }
        io::write_series(dir + "/pmf__" + client + "__loss.csv", headers, cols);

        Vec sorted = xd;
        std::sort(sorted.begin(), sorted.end());
        const double n = static_cast<double>(sorted.size());
        for (const auto& [role, d] : models) {
            Vec ps, theo;
            for (std::size_t i = 0; i < sorted.size(); ++i) {
                const double p = (static_cast<double>(i) + 0.5) / n;
                ps.push_back(p);
                theo.push_back(static_cast<double>(d->quantile(p)));
            }
            io::write_series(dir + "/qq__" + client + "__loss__" + file_tag(d->name()) + ".csv",
                             {"p", "teorico", "empirico"}, {ps, theo, sorted});
        }
    }
}
}  // namespace

void run_mle(const Context& ctx) {
    io::Table table(mle_headers());
    io::Table sens({"cliente", "n_t", "p Binomial", "logL Binomial", "AIC Binomial", "a Beta-Binomial",
                    "b Beta-Binomial", "logL Beta-Binomial", "AIC Beta-Binomial", "AIC Bin − AIC BB"});
    for (const auto& c : ctx.selected()) {
        for (Var v : {Var::RttDl, Var::RttUl, Var::DlThroughput, Var::UlThroughput}) fit_continuous(ctx, c, v, table);
        fit_loss(ctx, c, table, sens);
    }
    table.write(ctx.tables_dir() + "/mle_ajustes", "MLE — modelos ajustados (" + ctx.cfg.server + ")",
                "Ajuste no subconjunto completo de cada cliente (D21). AIC = 2p − 2·logL; ΔAIC em relação ao melhor "
                "modelo da variável. KS só para modelos contínuos. Na perda, média/desvio em pacotes por n_t.");
    sens.write(ctx.tables_dir() + "/mle_perda_sensibilidade_nt", "MLE — sensibilidade da perda ao n_t (D15)",
               "AIC Bin − AIC BB > 0 indica que a Beta-Binomial explica melhor os dados.");
}

}  // namespace ndt::pipeline
