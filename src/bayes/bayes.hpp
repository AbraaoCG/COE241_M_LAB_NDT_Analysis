#pragma once
// Inferência bayesiana com priors conjugadas (seções 3.3 e 4).

#include <cstddef>
#include <vector>

#include "dist/distributions.hpp"

namespace ndt::bayes {

using Vec = std::vector<double>;
using Counts = std::vector<long>;

// 4.1 Normal–Normal: y_i | μ ~ N(μ, σ²) com σ² conhecida; μ ~ N(μ0, τ0²).
//   τn² = (1/τ0² + n/σ²)^(-1),  μn = τn² (μ0/τ0² + n ȳ/σ²),  R_novo | r ~ N(μn, σ² + τn²).
struct NormalNormal {
    double mu0 = 0, tau0_2 = 0, sigma2 = 0;
    std::size_t n = 0;
    double ybar = 0;
    double mun = 0, taun2 = 0;
    double pred_mean() const { return mun; }
    double pred_var() const { return sigma2 + taun2; }
    dist::Normal predictive() const;
};
NormalNormal normal_normal(const Vec& y, double mu0, double tau0_2, double sigma2);

// 4.3 Gama–Gama: y_i | β ~ Gamma(k, β) com k conhecido; β ~ Gamma(a0, b0).
//   a_n = a0 + n k,  b_n = b0 + Σ y_i;  preditiva Beta-prime escalada (eqs. 23–25).
struct GammaGamma {
    double k = 0, a0 = 0, b0 = 0;
    std::size_t n = 0;
    double sum_y = 0;
    double an = 0, bn = 0;
    double post_mean() const { return an / bn; }
    double post_var() const { return an / (bn * bn); }
    double pred_mean() const;  // k b_n / (a_n - 1)
    double pred_var() const;   // k (k + a_n - 1) b_n² / ((a_n - 1)² (a_n - 2))
    dist::ScaledBetaPrime predictive() const;
};
GammaGamma gamma_gamma(const Vec& y, double k, double a0, double b0);

// 4.2 Beta–Binomial: x_t | p ~ Binomial(n_t, p); p ~ Beta(a0, b0).
//   a_n = a0 + x_tot,  b_n = b0 + (n_tot - x_tot);  preditiva Beta-Binomial(n*, a_n, b_n).
struct BetaBinom {
    long n_t = 0;
    double a0 = 0, b0 = 0;
    std::size_t n = 0;
    double x_tot = 0, n_tot = 0;
    double an = 0, bn = 0;
    double post_mean() const { return an / (an + bn); }
    double post_var() const;
    dist::BetaBinomial predictive() const;  // com n* = n_t
};
BetaBinom beta_binomial(const Counts& x, long n_t, double a0, double b0);

}  // namespace ndt::bayes
