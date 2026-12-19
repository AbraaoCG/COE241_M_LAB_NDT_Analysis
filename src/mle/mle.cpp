#include "mle/mle.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <map>
#include <stdexcept>

#include "special/special.hpp"
#include "stats/descriptive.hpp"

namespace ndt::mle {

namespace {
Vec logs(const Vec& y) {
    Vec out;
    out.reserve(y.size());
    for (double v : y) {
        if (!(v > 0.0)) throw std::invalid_argument("modelo exige dados > 0");
        out.push_back(std::log(v));
    }
    return out;
}

// Nelder–Mead 2-D minimizando f. Devolve o melhor ponto encontrado.
std::array<double, 2> nelder_mead(const std::function<double(const std::array<double, 2>&)>& f,
                                  std::array<double, 2> start, double step, int max_iter = 20000,
                                  double tol = 1e-12) {
    using P = std::array<double, 2>;
    std::array<P, 3> s = {start, P{start[0] + step, start[1]}, P{start[0], start[1] + step}};
    std::array<double, 3> fs = {f(s[0]), f(s[1]), f(s[2])};
    for (int it = 0; it < max_iter; ++it) {
        // ordena: s[0] melhor, s[2] pior
        std::array<int, 3> idx = {0, 1, 2};
        std::sort(idx.begin(), idx.end(), [&](int a, int b) { return fs[a] < fs[b]; });
        const std::array<P, 3> s_old = s;
        const std::array<double, 3> f_old = fs;
        for (int i = 0; i < 3; ++i) {
            s[i] = s_old[idx[i]];
            fs[i] = f_old[idx[i]];
        }
        if (std::fabs(fs[2] - fs[0]) <= tol * (std::fabs(fs[0]) + 1e-12)) break;

        const P c = {(s[0][0] + s[1][0]) / 2.0, (s[0][1] + s[1][1]) / 2.0};
        auto along = [&](double t) { return P{c[0] + t * (s[2][0] - c[0]), c[1] + t * (s[2][1] - c[1])}; };
        const P r = along(-1.0);
        const double fr = f(r);
        if (fr < fs[0]) {
            const P e = along(-2.0);
            const double fe = f(e);
            if (fe < fr) {
                s[2] = e;
                fs[2] = fe;
            } else {
                s[2] = r;
                fs[2] = fr;
            }
        } else if (fr < fs[1]) {
            s[2] = r;
            fs[2] = fr;
        } else {
            const P k = (fr < fs[2]) ? along(-0.5) : along(0.5);
            const double fk = f(k);
            if (fk < std::min(fr, fs[2])) {
                s[2] = k;
                fs[2] = fk;
            } else {  // encolhe em direção ao melhor ponto
                for (int i = 1; i < 3; ++i) {
                    s[i] = {s[0][0] + 0.5 * (s[i][0] - s[0][0]), s[0][1] + 0.5 * (s[i][1] - s[0][1])};
                    fs[i] = f(s[i]);
                }
            }
        }
    }
    const auto best = std::min_element(fs.begin(), fs.end()) - fs.begin();
    return s[static_cast<std::size_t>(best)];
}
}  // namespace

dist::Normal fit_normal(const Vec& y) {
    if (y.size() < 2) throw std::invalid_argument("fit_normal: poucos dados");
    return dist::Normal(stats::mean(y), std::sqrt(stats::var_mle(y)));
}

dist::LogNormal fit_lognormal(const Vec& y) {
    const Vec ly = logs(y);
    return dist::LogNormal(stats::mean(ly), std::sqrt(stats::var_mle(ly)));
}

dist::Gamma fit_gamma(const Vec& y) {
    const Vec ly = logs(y);
    const double m = stats::mean(y);
    const double s = std::log(m) - stats::mean(ly);  // > 0 pela desigualdade de Jensen
    if (!(s > 0.0)) throw std::invalid_argument("fit_gamma: dados constantes");
    double k = (3.0 - s + std::sqrt((s - 3.0) * (s - 3.0) + 24.0 * s)) / (12.0 * s);
    for (int it = 0; it < 200; ++it) {
        const double f = special::log_minus_digamma(k) - s;  // decrescente em k
        const double fp = 1.0 / k - special::trigamma(k);    // < 0
        double k_new = k - f / fp;
        if (!(k_new > 0.0)) k_new = 0.5 * k;
        const bool done = std::fabs(k_new - k) <= 1e-13 * k;
        k = k_new;
        if (done) break;
    }
    return dist::Gamma(k, k / m);
}

dist::Weibull fit_weibull(const Vec& y) {
    const double c = *std::max_element(y.begin(), y.end());
    Vec lz = logs(y);
    for (double& v : lz) v -= std::log(c);  // z = y / c <= 1 evita overflow em z^k
    const double mean_lz = stats::mean(lz);
    const double n = static_cast<double>(y.size());

    struct Eval {
        double g, gp, sum_zk;
    };
    auto eval = [&](double k) {
        double b = 0.0, a = 0.0, a2 = 0.0;
        for (double l : lz) {
            const double w = std::exp(k * l);
            b += w;
            a += w * l;
            a2 += w * l * l;
        }
        const double r = a / b;
        return Eval{r - 1.0 / k - mean_lz, a2 / b - r * r + 1.0 / (k * k), b};
    };

    // g(k) é crescente; constrói um intervalo [lo, hi] com g(lo) < 0 < g(hi).
    const double sd_l = std::sqrt(stats::var_mle(lz));
    double k = sd_l > 0.0 ? 1.2825 / sd_l : 1.0;  // chute: sd(ln Y) = π / (k √6)
    double lo = k, hi = k;
    while (eval(lo).g > 0.0) lo *= 0.5;
    while (eval(hi).g < 0.0) hi *= 2.0;
    for (int it = 0; it < 200; ++it) {
        const Eval e = eval(k);
        if (e.g > 0.0) hi = k;
        else lo = k;
        double k_new = k - e.g / e.gp;
        if (!(k_new > lo && k_new < hi)) k_new = 0.5 * (lo + hi);  // passo de bisseção
        const bool done = std::fabs(k_new - k) <= 1e-13 * k;
        k = k_new;
        if (done) break;
    }
    const double lambda = c * std::pow(eval(k).sum_zk / n, 1.0 / k);
    return dist::Weibull(k, lambda);
}

Counts loss_to_counts(const Vec& loss_pct, long n_t) {
    Counts out;
    out.reserve(loss_pct.size());
    for (double f : loss_pct) {
        long x = std::lround(static_cast<double>(n_t) * f / 100.0);
        out.push_back(std::clamp(x, 0L, n_t));
    }
    return out;
}

dist::Binomial fit_binomial(const Counts& x, long n_t) {
    if (x.empty()) throw std::invalid_argument("fit_binomial: sem dados");
    double tot = 0.0;
    for (long v : x) tot += static_cast<double>(v);
    return dist::Binomial(n_t, tot / (static_cast<double>(x.size()) * static_cast<double>(n_t)));
}

std::optional<dist::BetaBinomial> fit_beta_binomial(const Counts& x, long n_t) {
    if (x.size() < 2) return std::nullopt;
    std::map<long, double> freq;  // agrupa valores repetidos
    double sum = 0.0;
    for (long v : x) {
        freq[v] += 1.0;
        sum += static_cast<double>(v);
    }
    if (sum <= 0.0) return std::nullopt;
    const double n = static_cast<double>(n_t);

    auto negll = [&](const std::array<double, 2>& p) {
        const double a = std::exp(p[0]);
        const double b = std::exp(p[1]);
        if (!std::isfinite(a) || !std::isfinite(b)) return 1e300;
        const double lb_ab = special::log_beta(a, b);
        double ll = 0.0;
        for (const auto& [xv, cnt] : freq) {
            const double xd = static_cast<double>(xv);
            ll += cnt * (special::log_choose(n, xd) + special::log_beta(xd + a, n - xd + b) - lb_ab);
        }
        return std::isfinite(ll) ? -ll : 1e300;
    };

    // Método dos momentos: Var = n m (1 - m) [1 + (n - 1) ρ], ρ = 1 / (a + b + 1).
    Vec xd;
    for (long v : x) xd.push_back(static_cast<double>(v));
    const double m1 = std::clamp(stats::mean(xd) / n, 1e-9, 1.0 - 1e-9);
    const double v = stats::var_mle(xd);
    double rho = (v / (n * m1 * (1.0 - m1)) - 1.0) / (n - 1.0);
    rho = std::clamp(rho, 1e-6, 0.999);
    const double s = 1.0 / rho - 1.0;
    std::array<double, 2> start = {std::log(m1 * s), std::log((1.0 - m1) * s)};

    auto best = nelder_mead(negll, start, 0.5);
    best = nelder_mead(negll, best, 0.1);  // reinício para não parar cedo demais
    return dist::BetaBinomial(n_t, std::exp(best[0]), std::exp(best[1]));
}

double loglik(const dist::ContinuousDist& d, const Vec& y) {
    double ll = 0.0;
    for (double v : y) ll += d.logpdf(v);
    return ll;
}

double loglik(const dist::DiscreteDist& d, const Counts& x) {
    double ll = 0.0;
    for (long v : x) ll += d.logpmf(v);
    return ll;
}

}  // namespace ndt::mle
