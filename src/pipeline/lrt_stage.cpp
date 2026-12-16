// Seção 6 — Testes de razão de verossimilhança entre os dois clientes escolhidos (D22, D23).

#include <string>
#include <vector>

#include "io/table.hpp"
#include "lrt/lrt.hpp"
#include "pipeline/pipeline.hpp"

namespace ndt::pipeline {

void run_lrt(const Context& ctx) {
    const auto a = ctx.entity(ctx.cfg.client_a);
    const auto b = ctx.entity(ctx.cfg.client_b);
    io::Table t({"variável", "modelo", "papel", "n_A", "n_B", "Ȳ_A", "Ȳ_B", "Ȳ (A∪B)", "plug-in (k ou σ²)",
                 "W (fórmula)", "W = −2 log Λ (via logL)", "χ²₁ crítico", "p-valor", "decisão"});

    struct Item {
        io::Var v;
        bool gamma;
        std::string role;
    };
    const std::vector<Item> items = {{io::Var::DlThroughput, true, "principal"},
                                     {io::Var::UlThroughput, true, "complemento"},
                                     {io::Var::RttDl, false, "principal"},
                                     {io::Var::RttUl, false, "complemento"}};
    for (const auto& it : items) {
        const auto xa = io::values(a, it.v);
        const auto xb = io::values(b, it.v);
        const auto r = it.gamma ? lrt::lrt_gamma(xa, xb, ctx.cfg.alpha) : lrt::lrt_normal(xa, xb, ctx.cfg.alpha);
        const std::string p = r.p_value < 1e-16 ? "< 1e-16" : io::fmt(r.p_value, 3);
        t.add({io::txt(io::var_label(it.v) + " (" + io::var_unit(it.v) + ")"), io::txt(r.model), io::txt(it.role),
               io::num(static_cast<double>(r.nA), 6), io::num(static_cast<double>(r.nB), 6), io::num(r.meanA, 5),
               io::num(r.meanB, 5), io::num(r.meanAll, 5), io::num(r.plugin, 5), io::num(r.w_closed, 6),
               io::num(r.w_loglik, 6), io::num(r.critical), io::txt(p),
               io::txt(r.reject ? "rejeita H0" : "não rejeita H0")});
    }
    t.write(ctx.tables_dir() + "/lrt", "LRT — " + ctx.cfg.client_a + " (A) × " + ctx.cfg.client_b + " (B), contra o " +
                                           ctx.cfg.server,
            "α = 0.05. Gamma: k comum = MLE em A∪B. Normal: σ² = variância MLE combinada dentro dos grupos (D23). "
            "As duas colunas de W devem coincidir: a fórmula fechada é o −2 log Λ das verossimilhanças.");
}

}  // namespace ndt::pipeline
