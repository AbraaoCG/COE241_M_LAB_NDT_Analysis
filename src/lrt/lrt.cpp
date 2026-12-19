#include "lrt/lrt.hpp"

#include <cmath>
#include <stdexcept>

#include "dist/distributions.hpp"
#include "mle/mle.hpp"
#include "special/special.hpp"
#include "stats/descriptive.hpp"

namespace ndt::lrt {

namespace {
void finish(LrtResult& r, double alpha) {
    r.w_loglik = -2.0 * (r.loglik0 - r.loglik1);
    r.alpha = alpha;
    r.critical = special::chi2_1_quantile(1.0 - alpha);
    r.p_value = special::chi2_1_sf(r.w_closed);
    r.reject = r.w_closed > r.critical;
}

Vec concat(const Vec& a, const Vec& b) {
    Vec all = a;
    all.insert(all.end(), b.begin(), b.end());
    return all;
}
}  // namespace

LrtResult lrt_gamma(const Vec& a, const Vec& b, double alpha) {
    if (a.size() < 2 || b.size() < 2) throw std::invalid_argument("lrt_gamma: poucos dados");
    const Vec all = concat(a, b);
    LrtResult r;
    r.model = "Gamma (k comum)";
    r.nA = a.size();
    r.nB = b.size();
    r.meanA = stats::mean(a);
    r.meanB = stats::mean(b);
    r.meanAll = stats::mean(all);
    const double k = mle::fit_gamma(all).shape();
    r.plugin = k;

    // H0: β̂ = k / Ȳ para todos; H1: β̂_g = k / Ȳ_g em cada grupo.
    r.loglik0 = mle::loglik(dist::Gamma(k, k / r.meanAll), all);
    r.loglik1 = mle::loglik(dist::Gamma(k, k / r.meanA), a) + mle::loglik(dist::Gamma(k, k / r.meanB), b);
    const double nA = static_cast<double>(r.nA);
    const double nB = static_cast<double>(r.nB);
    r.w_closed = 2.0 * k * (nA * std::log(r.meanAll / r.meanA) + nB * std::log(r.meanAll / r.meanB));
    finish(r, alpha);
    return r;
}

LrtResult lrt_normal(const Vec& a, const Vec& b, double alpha) {
    if (a.size() < 2 || b.size() < 2) throw std::invalid_argument("lrt_normal: poucos dados");
    const Vec all = concat(a, b);
    LrtResult r;
    r.model = "Normal (sigma2 conhecida)";
    r.nA = a.size();
    r.nB = b.size();
    r.meanA = stats::mean(a);
    r.meanB = stats::mean(b);
    r.meanAll = stats::mean(all);
    const double nA = static_cast<double>(r.nA);
    const double nB = static_cast<double>(r.nB);
    // σ̂² combinada dentro dos grupos: [Σ_A (y - Ȳ_A)² + Σ_B (y - Ȳ_B)²] / (n_A + n_B).
    const double sigma2 = (stats::var_mle(a) * nA + stats::var_mle(b) * nB) / (nA + nB);
    r.plugin = sigma2;
    const double sigma = std::sqrt(sigma2);

    r.loglik0 = mle::loglik(dist::Normal(r.meanAll, sigma), all);
    r.loglik1 = mle::loglik(dist::Normal(r.meanA, sigma), a) + mle::loglik(dist::Normal(r.meanB, sigma), b);
    const double diff = r.meanA - r.meanB;
    r.w_closed = (1.0 / sigma2) * (nA * nB / (nA + nB)) * diff * diff;
    finish(r, alpha);
    return r;
}

}  // namespace ndt::lrt
