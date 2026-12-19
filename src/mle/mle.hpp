#pragma once
// Estimadores de Máxima Verossimilhança (seção 3.2).

#include <optional>
#include <vector>

#include "dist/distributions.hpp"

namespace ndt::mle {

using Vec = std::vector<double>;
using Counts = std::vector<long>;

// Normal: μ̂ = ȳ, σ̂² = (1/n) Σ (y - ȳ)².
dist::Normal fit_normal(const Vec& y);

// Lognormal: Normal aplicada a ln y.
dist::LogNormal fit_lognormal(const Vec& y);

// Gamma(k, β): resolve ln k - ψ(k) = ln ȳ - (1/n) Σ ln y por Newton
// (chute inicial de Minka) e depois β̂ = k̂ / ȳ.
dist::Gamma fit_gamma(const Vec& y);

// Weibull(k, λ): Newton salvaguardado (com intervalo) na equação da forma
//   Σ y^k ln y / Σ y^k - 1/k - (1/n) Σ ln y = 0,   λ̂ = ((1/n) Σ y^k)^(1/k).
dist::Weibull fit_weibull(const Vec& y);

// Converte perda em % para contagens x_t = round(n_t · f_t / 100) (D15).
Counts loss_to_counts(const Vec& loss_pct, long n_t);

// Binomial(n_t, p): p̂ = Σ x_t / (n · n_t).
dist::Binomial fit_binomial(const Counts& x, long n_t);

// Beta-Binomial(n_t, a, b): Nelder–Mead em (ln a, ln b), partindo do método dos momentos.
// Vazio se não houver nenhuma perda (o MLE degenera em a → 0).
std::optional<dist::BetaBinomial> fit_beta_binomial(const Counts& x, long n_t);

double loglik(const dist::ContinuousDist& d, const Vec& y);
double loglik(const dist::DiscreteDist& d, const Counts& x);
inline double aic(double ll, int n_params) { return 2.0 * n_params - 2.0 * ll; }

}  // namespace ndt::mle
