#include "bayes/bayes.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

#include "stats/descriptive.hpp"

namespace ndt::bayes {

namespace {
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
}

dist::Normal NormalNormal::predictive() const { return dist::Normal(mun, std::sqrt(pred_var())); }

NormalNormal normal_normal(const Vec& y, double mu0, double tau0_2, double sigma2) {
    if (y.empty() || !(tau0_2 > 0.0) || !(sigma2 > 0.0)) throw std::invalid_argument("normal_normal: entrada inválida");
    NormalNormal r;
    r.mu0 = mu0;
    r.tau0_2 = tau0_2;
    r.sigma2 = sigma2;
    r.n = y.size();
    r.ybar = stats::mean(y);
    const double n = static_cast<double>(r.n);
    r.taun2 = 1.0 / (1.0 / tau0_2 + n / sigma2);
    r.mun = r.taun2 * (mu0 / tau0_2 + n * r.ybar / sigma2);
    return r;
}

double GammaGamma::pred_mean() const { return an > 1.0 ? k * bn / (an - 1.0) : kNaN; }
double GammaGamma::pred_var() const {
    if (!(an > 2.0)) return kNaN;
    const double am1 = an - 1.0;
    return k * (k + an - 1.0) * bn * bn / (am1 * am1 * (an - 2.0));
}
dist::ScaledBetaPrime GammaGamma::predictive() const { return dist::ScaledBetaPrime(k, an, bn); }

GammaGamma gamma_gamma(const Vec& y, double k, double a0, double b0) {
    if (y.empty() || !(k > 0.0) || !(a0 > 0.0) || !(b0 > 0.0)) throw std::invalid_argument("gamma_gamma: entrada inválida");
    GammaGamma r;
    r.k = k;
    r.a0 = a0;
    r.b0 = b0;
    r.n = y.size();
    for (double v : y) r.sum_y += v;
    r.an = a0 + static_cast<double>(r.n) * k;
    r.bn = b0 + r.sum_y;
    return r;
}

double BetaBinom::post_var() const {
    const double s = an + bn;
    return an * bn / (s * s * (s + 1.0));
}
dist::BetaBinomial BetaBinom::predictive() const { return dist::BetaBinomial(n_t, an, bn); }

BetaBinom beta_binomial(const Counts& x, long n_t, double a0, double b0) {
    if (x.empty() || !(a0 > 0.0) || !(b0 > 0.0)) throw std::invalid_argument("beta_binomial: entrada inválida");
    BetaBinom r;
    r.n_t = n_t;
    r.a0 = a0;
    r.b0 = b0;
    r.n = x.size();
    for (long v : x) r.x_tot += static_cast<double>(v);
    r.n_tot = static_cast<double>(r.n) * static_cast<double>(n_t);
    r.an = a0 + r.x_tot;
    r.bn = b0 + (r.n_tot - r.x_tot);
    return r;
}

}  // namespace ndt::bayes
