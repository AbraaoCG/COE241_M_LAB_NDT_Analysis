#include "dist/distributions.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <numbers>
#include <stdexcept>

#include "special/special.hpp"

namespace ndt::dist {

namespace {
constexpr double kNegInf = -std::numeric_limits<double>::infinity();
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
const double kHalfLog2Pi = 0.5 * std::log(2.0 * std::numbers::pi);

std::string fmt_params(const char* a, double va, const char* b, double vb) {
    char buf[160];
    std::snprintf(buf, sizeof buf, "%s=%.6g; %s=%.6g", a, va, b, vb);
    return buf;
}
}  // namespace

// ---------------------------------------------------------------- ContinuousDist
double ContinuousDist::pdf(double x) const { return std::exp(logpdf(x)); }

double ContinuousDist::quantile(double p) const {
    const double m = mean();
    const double s = std::sqrt(var());
    double lo = m - 12.0 * s;
    double hi = m + 12.0 * s;
    if (!std::isfinite(lo) || !std::isfinite(hi)) {
        lo = 0.0;
        hi = 1.0;
    }
    lo = std::max(lo, 0.0);  // as distribuições sem quantil fechado aqui têm suporte em (0, ∞)
    return special::invert_cdf([this](double x) { return cdf(x); }, p, lo, hi);
}

// ---------------------------------------------------------------- Normal
Normal::Normal(double mu, double sigma) : mu_(mu), sigma_(sigma) {
    if (!(sigma > 0.0)) throw std::invalid_argument("Normal: sigma deve ser > 0");
}
std::string Normal::params() const { return fmt_params("mu", mu_, "sigma2", sigma_ * sigma_); }
double Normal::logpdf(double x) const {
    const double z = (x - mu_) / sigma_;
    return -kHalfLog2Pi - std::log(sigma_) - 0.5 * z * z;
}
double Normal::cdf(double x) const { return special::normal_cdf((x - mu_) / sigma_); }
double Normal::quantile(double p) const { return mu_ + sigma_ * special::normal_quantile(p); }

// ---------------------------------------------------------------- LogNormal
LogNormal::LogNormal(double mu, double sigma) : mu_(mu), sigma_(sigma) {
    if (!(sigma > 0.0)) throw std::invalid_argument("LogNormal: sigma deve ser > 0");
}
std::string LogNormal::params() const { return fmt_params("mu_log", mu_, "sigma2_log", sigma_ * sigma_); }
double LogNormal::logpdf(double x) const {
    if (!(x > 0.0)) return kNegInf;
    const double lx = std::log(x);
    const double z = (lx - mu_) / sigma_;
    return -lx - kHalfLog2Pi - std::log(sigma_) - 0.5 * z * z;  // inclui o jacobiano 1/y
}
double LogNormal::cdf(double x) const {
    if (!(x > 0.0)) return 0.0;
    return special::normal_cdf((std::log(x) - mu_) / sigma_);
}
double LogNormal::quantile(double p) const { return std::exp(mu_ + sigma_ * special::normal_quantile(p)); }
double LogNormal::mean() const { return std::exp(mu_ + 0.5 * sigma_ * sigma_); }
double LogNormal::var() const {
    const double s2 = sigma_ * sigma_;
    return std::expm1(s2) * std::exp(2.0 * mu_ + s2);
}

// ---------------------------------------------------------------- Gamma
Gamma::Gamma(double shape, double rate) : k_(shape), beta_(rate) {
    if (!(shape > 0.0) || !(rate > 0.0)) throw std::invalid_argument("Gamma: k e beta devem ser > 0");
}
std::string Gamma::params() const { return fmt_params("k", k_, "beta", beta_); }
double Gamma::logpdf(double x) const {
    if (!(x > 0.0)) return kNegInf;
    return k_ * std::log(beta_) - std::lgamma(k_) + (k_ - 1.0) * std::log(x) - beta_ * x;
}
double Gamma::cdf(double x) const { return special::gamma_p(k_, beta_ * x); }

// ---------------------------------------------------------------- Weibull
Weibull::Weibull(double shape, double scale) : k_(shape), lambda_(scale) {
    if (!(shape > 0.0) || !(scale > 0.0)) throw std::invalid_argument("Weibull: k e lambda devem ser > 0");
}
std::string Weibull::params() const { return fmt_params("k", k_, "lambda", lambda_); }
double Weibull::logpdf(double x) const {
    if (!(x > 0.0)) return kNegInf;
    const double lz = std::log(x / lambda_);
    return std::log(k_ / lambda_) + (k_ - 1.0) * lz - std::exp(k_ * lz);
}
double Weibull::cdf(double x) const {
    if (!(x > 0.0)) return 0.0;
    return -std::expm1(-std::pow(x / lambda_, k_));
}
double Weibull::quantile(double p) const { return lambda_ * std::pow(-std::log1p(-p), 1.0 / k_); }
double Weibull::mean() const { return lambda_ * std::exp(std::lgamma(1.0 + 1.0 / k_)); }
double Weibull::var() const {
    const double g1 = std::exp(std::lgamma(1.0 + 1.0 / k_));
    const double g2 = std::exp(std::lgamma(1.0 + 2.0 / k_));
    return lambda_ * lambda_ * (g2 - g1 * g1);
}

// ---------------------------------------------------------------- ScaledBetaPrime
ScaledBetaPrime::ScaledBetaPrime(double alpha, double beta, double scale)
    : alpha_(alpha), beta_(beta), scale_(scale) {
    if (!(alpha > 0.0) || !(beta > 0.0) || !(scale > 0.0))
        throw std::invalid_argument("ScaledBetaPrime: parâmetros devem ser > 0");
}
std::string ScaledBetaPrime::params() const {
    char buf[200];
    std::snprintf(buf, sizeof buf, "alpha(k)=%.6g; beta(a_n)=%.6g; escala(b_n)=%.6g", alpha_, beta_, scale_);
    return buf;
}
double ScaledBetaPrime::logpdf(double x) const {
    if (!(x > 0.0)) return kNegInf;
    const double u = x / scale_;
    return -special::log_beta(alpha_, beta_) - std::log(scale_) + (alpha_ - 1.0) * std::log(u) -
           (alpha_ + beta_) * std::log1p(u);
}
double ScaledBetaPrime::cdf(double x) const {
    if (!(x > 0.0)) return 0.0;
    return special::beta_inc(alpha_, beta_, x / (x + scale_));
}
double ScaledBetaPrime::mean() const { return beta_ > 1.0 ? alpha_ * scale_ / (beta_ - 1.0) : kNaN; }
double ScaledBetaPrime::var() const {
    if (!(beta_ > 2.0)) return kNaN;
    const double bm1 = beta_ - 1.0;
    return alpha_ * (alpha_ + beta_ - 1.0) * scale_ * scale_ / (bm1 * bm1 * (beta_ - 2.0));
}

// ---------------------------------------------------------------- DiscreteDist
void DiscreteDist::build_cdf() {
    cdf_.assign(static_cast<size_t>(n_) + 1, 0.0);
    double acc = 0.0;
    for (long x = 0; x <= n_; ++x) {
        acc += std::exp(logpmf(x));
        cdf_[static_cast<size_t>(x)] = std::min(acc, 1.0);
    }
}
double DiscreteDist::pmf(long x) const { return (x < 0 || x > n_) ? 0.0 : std::exp(logpmf(x)); }
double DiscreteDist::cdf(long x) const {
    if (x < 0) return 0.0;
    if (x >= n_) return 1.0;
    return cdf_[static_cast<size_t>(x)];
}
long DiscreteDist::quantile(double p) const {
    const auto it = std::lower_bound(cdf_.begin(), cdf_.end(), p);
    if (it == cdf_.end()) return n_;
    return static_cast<long>(it - cdf_.begin());
}

// ---------------------------------------------------------------- Binomial
Binomial::Binomial(long n, double p) : DiscreteDist(n), p_(p) {
    if (n < 0 || p < 0.0 || p > 1.0) throw std::invalid_argument("Binomial: parâmetros inválidos");
    build_cdf();
}
std::string Binomial::params() const {
    char buf[120];
    std::snprintf(buf, sizeof buf, "n=%ld; p=%.6g", n(), p_);
    return buf;
}
double Binomial::logpmf(long x) const {
    if (x < 0 || x > n()) return kNegInf;
    const double nd = static_cast<double>(n());
    const double xd = static_cast<double>(x);
    double lp = special::log_choose(nd, xd);
    if (x > 0) lp += (p_ > 0.0) ? xd * std::log(p_) : kNegInf;
    if (x < n()) lp += (p_ < 1.0) ? (nd - xd) * std::log1p(-p_) : kNegInf;
    return lp;
}
double Binomial::mean() const { return static_cast<double>(n()) * p_; }
double Binomial::var() const { return static_cast<double>(n()) * p_ * (1.0 - p_); }

// ---------------------------------------------------------------- BetaBinomial
BetaBinomial::BetaBinomial(long n, double a, double b) : DiscreteDist(n), a_(a), b_(b) {
    if (n < 0 || !(a > 0.0) || !(b > 0.0)) throw std::invalid_argument("BetaBinomial: parâmetros inválidos");
    build_cdf();
}
std::string BetaBinomial::params() const {
    char buf[160];
    std::snprintf(buf, sizeof buf, "n=%ld; a=%.6g; b=%.6g", n(), a_, b_);
    return buf;
}
double BetaBinomial::logpmf(long x) const {
    if (x < 0 || x > n()) return kNegInf;
    const double nd = static_cast<double>(n());
    const double xd = static_cast<double>(x);
    return special::log_choose(nd, xd) + special::log_beta(xd + a_, nd - xd + b_) - special::log_beta(a_, b_);
}
double BetaBinomial::mean() const { return static_cast<double>(n()) * a_ / (a_ + b_); }
double BetaBinomial::var() const {
    const double nd = static_cast<double>(n());
    const double s = a_ + b_;
    return nd * a_ * b_ * (s + nd) / (s * s * (s + 1.0));
}

}  // namespace ndt::dist
