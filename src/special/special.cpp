#include "special/special.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace ndt::special {

namespace {
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr double kFpMin = 1e-300;
constexpr double kEps = 1e-15;
constexpr int kMaxIter = 10'000'000;

// Parte assintótica de ln(x) - ψ(x) para x >= 10:
// ln x - ψ(x) = 1/(2x) + 1/(12x²) - 1/(120x⁴) + 1/(252x⁶) - 1/(240x⁸) + 1/(132x¹⁰) - ...
double log_minus_digamma_asymptotic(double x) {
    const double inv = 1.0 / x;
    const double inv2 = inv * inv;
    const double series =
        inv2 * (1.0 / 12 - inv2 * (1.0 / 120 - inv2 * (1.0 / 252 - inv2 * (1.0 / 240 - inv2 * (1.0 / 132)))));
    return 0.5 * inv + series;
}

// Série de P(a, x), válida para x < a + 1.
double gamma_p_series(double a, double x) {
    double ap = a;
    double del = 1.0 / a;
    double sum = del;
    for (int n = 0; n < kMaxIter; ++n) {
        ap += 1.0;
        del *= x / ap;
        sum += del;
        if (std::fabs(del) < std::fabs(sum) * kEps) break;
    }
    return sum * std::exp(-x + a * std::log(x) - std::lgamma(a));
}

// Fração contínua de Q(a, x), válida para x >= a + 1 (Lentz modificado).
double gamma_q_cont_frac(double a, double x) {
    double b = x + 1.0 - a;
    double c = 1.0 / kFpMin;
    double d = 1.0 / b;
    double h = d;
    for (int i = 1; i < kMaxIter; ++i) {
        const double an = -static_cast<double>(i) * (static_cast<double>(i) - a);
        b += 2.0;
        d = an * d + b;
        if (std::fabs(d) < kFpMin) d = kFpMin;
        c = b + an / c;
        if (std::fabs(c) < kFpMin) c = kFpMin;
        d = 1.0 / d;
        const double del = d * c;
        h *= del;
        if (std::fabs(del - 1.0) < kEps) break;
    }
    return std::exp(-x + a * std::log(x) - std::lgamma(a)) * h;
}

// Fração contínua da beta incompleta (Lentz modificado).
double beta_cont_frac(double a, double b, double x) {
    const double qab = a + b;
    const double qap = a + 1.0;
    const double qam = a - 1.0;
    double c = 1.0;
    double d = 1.0 - qab * x / qap;
    if (std::fabs(d) < kFpMin) d = kFpMin;
    d = 1.0 / d;
    double h = d;
    for (int m = 1; m < kMaxIter; ++m) {
        const double md = static_cast<double>(m);
        const double m2 = 2.0 * md;
        double aa = md * (b - md) * x / ((qam + m2) * (a + m2));
        d = 1.0 + aa * d;
        if (std::fabs(d) < kFpMin) d = kFpMin;
        c = 1.0 + aa / c;
        if (std::fabs(c) < kFpMin) c = kFpMin;
        d = 1.0 / d;
        h *= d * c;
        aa = -(a + md) * (qab + md) * x / ((a + m2) * (qap + m2));
        d = 1.0 + aa * d;
        if (std::fabs(d) < kFpMin) d = kFpMin;
        c = 1.0 + aa / c;
        if (std::fabs(c) < kFpMin) c = kFpMin;
        d = 1.0 / d;
        const double del = d * c;
        h *= del;
        if (std::fabs(del - 1.0) < kEps) break;
    }
    return h;
}
}  // namespace

double digamma(double x) {
    if (!(x > 0.0)) return kNaN;
    double shift = 0.0;
    while (x < 10.0) {  // ψ(x) = ψ(x + 1) - 1/x
        shift -= 1.0 / x;
        x += 1.0;
    }
    return shift + std::log(x) - log_minus_digamma_asymptotic(x);
}

double trigamma(double x) {
    if (!(x > 0.0)) return kNaN;
    double shift = 0.0;
    while (x < 10.0) {  // ψ'(x) = ψ'(x + 1) + 1/x²
        shift += 1.0 / (x * x);
        x += 1.0;
    }
    // ψ'(x) ≈ 1/x + 1/(2x²) + 1/(6x³) - 1/(30x⁵) + 1/(42x⁷) - 1/(30x⁹) + 5/(66x¹¹)
    const double inv = 1.0 / x;
    const double inv2 = inv * inv;
    const double series =
        inv + 0.5 * inv2 +
        inv * inv2 * (1.0 / 6 - inv2 * (1.0 / 30 - inv2 * (1.0 / 42 - inv2 * (1.0 / 30 - inv2 * (5.0 / 66)))));
    return shift + series;
}

double log_minus_digamma(double x) {
    if (!(x > 0.0)) return kNaN;
    if (x >= 10.0) return log_minus_digamma_asymptotic(x);
    return std::log(x) - digamma(x);
}

double log_beta(double a, double b) { return std::lgamma(a) + std::lgamma(b) - std::lgamma(a + b); }

double log_choose(double n, double k) {
    return std::lgamma(n + 1.0) - std::lgamma(k + 1.0) - std::lgamma(n - k + 1.0);
}

double gamma_p(double a, double x) {
    if (!(a > 0.0) || std::isnan(x)) return kNaN;
    if (x <= 0.0) return 0.0;
    if (x < a + 1.0) return gamma_p_series(a, x);
    return 1.0 - gamma_q_cont_frac(a, x);
}

double gamma_q(double a, double x) {
    if (!(a > 0.0) || std::isnan(x)) return kNaN;
    if (x <= 0.0) return 1.0;
    if (x < a + 1.0) return 1.0 - gamma_p_series(a, x);
    return gamma_q_cont_frac(a, x);
}

double beta_inc(double a, double b, double x) {
    if (!(a > 0.0) || !(b > 0.0) || std::isnan(x)) return kNaN;
    if (x <= 0.0) return 0.0;
    if (x >= 1.0) return 1.0;
    const double log_front = -log_beta(a, b) + a * std::log(x) + b * std::log1p(-x);
    if (x < (a + 1.0) / (a + b + 2.0)) return std::exp(log_front) * beta_cont_frac(a, b, x) / a;
    // Simetria I_x(a, b) = 1 - I_{1-x}(b, a) para a fração contínua convergir rápido.
    return 1.0 - std::exp(log_front) * beta_cont_frac(b, a, 1.0 - x) / b;
}

double normal_cdf(double z) { return 0.5 * std::erfc(-z / std::numbers::sqrt2); }

double normal_quantile(double p) {
    if (std::isnan(p) || p < 0.0 || p > 1.0) return kNaN;
    if (p == 0.0) return -std::numeric_limits<double>::infinity();
    if (p == 1.0) return std::numeric_limits<double>::infinity();

    // Coeficientes do algoritmo de P. J. Acklam (erro relativo < 1.15e-9 antes do refinamento).
    static constexpr double a[] = {-3.969683028665376e+01, 2.209460984245205e+02, -2.759285104469687e+02,
                                   1.383577518672690e+02,  -3.066479806614716e+01, 2.506628277459239e+00};
    static constexpr double b[] = {-5.447609879822406e+01, 1.615858368580409e+02, -1.556989798598866e+02,
                                   6.680131188771972e+01,  -1.328068155288572e+01};
    static constexpr double c[] = {-7.784894002430293e-03, -3.223964580411365e-01, -2.400758277161838e+00,
                                   -2.549732539343734e+00, 4.374664141464968e+00,  2.938163982698783e+00};
    static constexpr double d[] = {7.784695709041462e-03, 3.224671290700398e-01, 2.445134137142996e+00,
                                   3.754408661907416e+00};
    constexpr double p_low = 0.02425;
    constexpr double p_high = 1.0 - p_low;

    double x;
    if (p < p_low) {
        const double q = std::sqrt(-2.0 * std::log(p));
        x = (((((c[0] * q + c[1]) * q + c[2]) * q + c[3]) * q + c[4]) * q + c[5]) /
            ((((d[0] * q + d[1]) * q + d[2]) * q + d[3]) * q + 1.0);
    } else if (p <= p_high) {
        const double q = p - 0.5;
        const double r = q * q;
        x = (((((a[0] * r + a[1]) * r + a[2]) * r + a[3]) * r + a[4]) * r + a[5]) * q /
            (((((b[0] * r + b[1]) * r + b[2]) * r + b[3]) * r + b[4]) * r + 1.0);
    } else {
        const double q = std::sqrt(-2.0 * std::log1p(-p));
        x = -(((((c[0] * q + c[1]) * q + c[2]) * q + c[3]) * q + c[4]) * q + c[5]) /
            ((((d[0] * q + d[1]) * q + d[2]) * q + d[3]) * q + 1.0);
    }

    // Dois passos de Halley usando a CDF exata (erfc) levam à precisão dupla.
    const double sqrt_2pi = std::sqrt(2.0 * std::numbers::pi);
    for (int it = 0; it < 2; ++it) {
        const double e = normal_cdf(x) - p;
        const double u = e * sqrt_2pi * std::exp(0.5 * x * x);
        x -= u / (1.0 + 0.5 * x * u);
    }
    return x;
}

double chi2_1_sf(double w) {
    if (std::isnan(w)) return kNaN;
    if (w <= 0.0) return 1.0;
    return std::erfc(std::sqrt(0.5 * w));
}

double chi2_1_quantile(double p) {
    const double z = normal_quantile(0.5 * (1.0 + p));
    return z * z;
}

double invert_cdf(const std::function<double(double)>& cdf, double p, double lo, double hi) {
    if (std::isnan(p) || p < 0.0 || p > 1.0) return kNaN;
    // Garante cdf(lo) <= p <= cdf(hi), expandindo o intervalo se preciso.
    for (int guard = 0; guard < 2000 && cdf(hi) < p; ++guard) {
        const double width = std::max(hi - lo, 1e-12);
        lo = hi;
        hi += 2.0 * width;
    }
    for (int guard = 0; guard < 2000 && cdf(lo) > p; ++guard) {
        const double width = std::max(hi - lo, 1e-12);
        hi = lo;
        lo -= 2.0 * width;
    }
    for (int it = 0; it < 300; ++it) {
        const double mid = 0.5 * (lo + hi);
        if (cdf(mid) < p) lo = mid;
        else hi = mid;
        if (hi - lo <= 1e-13 * std::max(std::fabs(mid), 1e-12)) break;
    }
    return 0.5 * (lo + hi);
}

}  // namespace ndt::special
