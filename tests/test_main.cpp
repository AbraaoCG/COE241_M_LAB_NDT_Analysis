// Testes unitários: funções especiais contra valores conhecidos, consistência das
// distribuições e recuperação de parâmetros pelo MLE em amostras sintéticas.
// Os geradores aleatórios da <random> são usados só aqui, para simular dados.

#include <cmath>
#include <cstdio>
#include <numbers>
#include <random>
#include <string>
#include <vector>

#include "bayes/bayes.hpp"
#include "dist/distributions.hpp"
#include "lrt/lrt.hpp"
#include "mle/mle.hpp"
#include "special/special.hpp"
#include "stats/descriptive.hpp"

using namespace ndt;

namespace {
int g_fail = 0;
int g_total = 0;

void check(bool ok, const std::string& what) {
    ++g_total;
    if (!ok) {
        ++g_fail;
        std::printf("  FALHOU: %s\n", what.c_str());
    }
}

void near(double got, double want, double tol, const std::string& what) {
    const bool ok = std::fabs(got - want) <= tol * std::max(1.0, std::fabs(want));
    ++g_total;
    if (!ok) {
        ++g_fail;
        std::printf("  FALHOU: %s: obtido %.15g, esperado %.15g\n", what.c_str(), got, want);
    }
}

// Integral numérica por Simpson em [a, b] com m subintervalos (m par).
template <class F>
double simpson(F f, double a, double b, int m = 20000) {
    const double h = (b - a) / m;
    double s = f(a) + f(b);
    for (int i = 1; i < m; ++i) s += f(a + i * h) * (i % 2 ? 4.0 : 2.0);
    return s * h / 3.0;
}

void test_special() {
    std::printf("[special]\n");
    const double euler = 0.5772156649015329;
    near(special::digamma(1.0), -euler, 1e-13, "digamma(1)");
    near(special::digamma(0.5), -euler - 2.0 * std::log(2.0), 1e-13, "digamma(0.5)");
    near(special::digamma(10.0), 2.251752589066721, 1e-13, "digamma(10)");
    near(special::trigamma(1.0), std::numbers::pi * std::numbers::pi / 6.0, 1e-12, "trigamma(1)");
    near(special::trigamma(0.5), std::numbers::pi * std::numbers::pi / 2.0, 1e-12, "trigamma(0.5)");
    near(special::log_minus_digamma(5000.0), std::log(5000.0) - special::digamma(5000.0), 1e-12,
         "ln x - digamma(x) em x grande");

    for (double x : {0.1, 1.0, 3.0, 12.0}) near(special::gamma_p(1.0, x), 1.0 - std::exp(-x), 1e-13, "P(1,x)");
    for (double x : {0.2, 2.0, 7.5}) near(special::gamma_p(0.5, x), std::erf(std::sqrt(x)), 1e-13, "P(0.5,x)");
    near(special::gamma_p(3.0, 2.0), 1.0 - 5.0 * std::exp(-2.0), 1e-13, "P(3,2)");
    near(special::gamma_p(5000.0, 5000.0) + special::gamma_q(5000.0, 5000.0), 1.0, 1e-13, "P + Q = 1 (a grande)");
    near(special::gamma_p(5000.0, 5000.0), 0.5018807, 1e-5, "P(a,a) ~ 1/2 + 1/(3 sqrt(2 pi a))");

    near(special::beta_inc(1.0, 1.0, 0.37), 0.37, 1e-14, "I_x(1,1) = x");
    near(special::beta_inc(2.5, 1.0, 0.6), std::pow(0.6, 2.5), 1e-13, "I_x(a,1) = x^a");
    near(special::beta_inc(2.0, 3.0, 0.3), 0.3483, 1e-12, "I_0.3(2,3)");
    near(special::beta_inc(4.0, 7.0, 0.8) + special::beta_inc(7.0, 4.0, 0.2), 1.0, 1e-13, "simetria da beta");

    near(special::normal_cdf(1.959963984540054), 0.975, 1e-14, "Phi(1.96)");
    near(special::normal_quantile(0.975), 1.959963984540054, 1e-13, "Phi^-1(0.975)");
    near(special::normal_quantile(0.5), 0.0, 1e-14, "Phi^-1(0.5)");
    near(special::normal_quantile(1e-10), -6.361340902404056, 1e-11, "Phi^-1(1e-10)");
    near(special::normal_quantile(0.999), 3.090232306167813, 1e-12, "Phi^-1(0.999)");

    near(special::chi2_1_quantile(0.95), 3.841458820694124, 1e-12, "chi2_1 crítico 5%");
    near(special::chi2_1_sf(3.841458820694124), 0.05, 1e-12, "P(chi2_1 > 3.841)");
}

void test_distributions() {
    std::printf("[dist]\n");
    // Cada densidade integra 1 e tem a média anunciada.
    const dist::Gamma g(3.0, 0.5);
    near(simpson([&](double x) { return g.pdf(x); }, 1e-9, 80.0), 1.0, 1e-8, "Gamma integra 1");
    near(g.quantile(0.3), special::invert_cdf([&](double x) { return g.cdf(x); }, 0.3, 0.0, 50.0), 1e-10,
         "quantil Gamma");
    near(g.cdf(g.quantile(0.9)), 0.9, 1e-11, "CDF(quantil) Gamma");

    const dist::Weibull w(4.5, 600.0);
    near(simpson([&](double x) { return x * w.pdf(x); }, 1e-9, 2000.0), w.mean(), 1e-7, "média Weibull");
    near(w.cdf(w.quantile(0.42)), 0.42, 1e-12, "quantil Weibull");

    const dist::LogNormal ln(2.0, 0.7);
    near(simpson([&](double x) { return x * ln.pdf(x); }, 1e-9, 400.0, 200000), ln.mean(), 1e-6, "média Lognormal");

    const dist::ScaledBetaPrime bp(2.0, 10.0, 5.0);
    near(simpson([&](double x) { return bp.pdf(x); }, 1e-12, 400.0, 400000), 1.0, 1e-6, "BetaPrime integra 1");
    near(simpson([&](double x) { return x * bp.pdf(x); }, 1e-12, 400.0, 400000), bp.mean(), 1e-5,
         "média BetaPrime = k b/(a-1)");
    near(bp.cdf(bp.quantile(0.975)), 0.975, 1e-10, "quantil BetaPrime");

    const dist::BetaBinomial bb(1000, 0.4, 30.0);
    double s = 0.0, m = 0.0, m2 = 0.0;
    for (long x = 0; x <= 1000; ++x) {
        const double p = bb.pmf(x);
        s += p;
        m += x * p;
        m2 += static_cast<double>(x) * x * p;
    }
    near(s, 1.0, 1e-10, "Beta-Binomial soma 1");
    near(m, bb.mean(), 1e-8, "média Beta-Binomial");
    near(m2 - m * m, bb.var(), 1e-6, "variância Beta-Binomial");

    const dist::Binomial bin(10, 0.3);
    near(bin.cdf(3), 0.6496107184, 1e-9, "CDF Binomial(10, 0.3) em 3");
    check(bin.quantile(0.5) == 3, "mediana Binomial(10, 0.3) = 3");
}

void test_descriptive() {
    std::printf("[stats]\n");
    const std::vector<double> x = {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
    near(stats::mean(x), 5.0, 1e-15, "média");
    near(stats::var_mle(x), 4.0, 1e-15, "variância MLE");
    near(stats::var_sample(x), 32.0 / 7.0, 1e-15, "variância amostral");
    std::vector<double> s = {1.0, 2.0, 3.0, 4.0};
    near(stats::quantile_sorted(s, 0.5), 2.5, 1e-15, "mediana tipo 7");
    near(stats::quantile_sorted(s, 0.9), 3.7, 1e-15, "q0.9 tipo 7");
    const auto b = stats::box_stats({1, 2, 3, 4, 5, 6, 7, 8, 100});
    check(b.fliers.size() == 1 && b.fliers[0] == 100.0, "boxplot detecta o outlier 100");
    near(b.whishi, 8.0, 1e-15, "bigode superior");
}

void test_mle() {
    std::printf("[mle]\n");
    std::mt19937_64 rng(20261216);
    const int n = 200000;

    std::gamma_distribution<double> gd(3.0, 1.0 / 0.5);  // forma 3, escala 2 (taxa 0.5)
    std::vector<double> yg(n);
    for (auto& v : yg) v = gd(rng);
    const auto fg = mle::fit_gamma(yg);
    near(fg.shape(), 3.0, 0.02, "MLE Gamma k");
    near(fg.rate(), 0.5, 0.02, "MLE Gamma beta");

    std::gamma_distribution<double> gd_big(5000.0, 0.1);
    std::vector<double> yb(5000);
    for (auto& v : yb) v = gd_big(rng);
    near(mle::fit_gamma(yb).shape(), 5000.0, 0.1, "MLE Gamma com k grande");

    std::weibull_distribution<double> wd(5.0, 900.0);
    std::vector<double> yw(n);
    for (auto& v : yw) v = wd(rng);
    const auto fw = mle::fit_weibull(yw);
    near(fw.shape(), 5.0, 0.02, "MLE Weibull k");
    near(fw.scale(), 900.0, 0.01, "MLE Weibull lambda");

    std::lognormal_distribution<double> ld(2.5, 0.4);
    std::vector<double> yl(n);
    for (auto& v : yl) v = ld(rng);
    const auto fl = mle::fit_lognormal(yl);
    near(fl.mu(), 2.5, 0.01, "MLE Lognormal mu");
    near(fl.sigma(), 0.4, 0.01, "MLE Lognormal sigma");

    // Beta-Binomial: p_t ~ Beta(0.5, 20) via razão de Gammas, x_t ~ Binomial(1000, p_t).
    std::gamma_distribution<double> ga(0.5, 1.0), gb(20.0, 1.0);
    mle::Counts xs(20000);
    for (auto& x : xs) {
        const double u = ga(rng), v = gb(rng);
        std::binomial_distribution<long> bd(1000, u / (u + v));
        x = bd(rng);
    }
    const auto fbb = mle::fit_beta_binomial(xs, 1000);
    check(fbb.has_value(), "MLE Beta-Binomial convergiu");
    if (fbb) {
        near(fbb->a(), 0.5, 0.05, "MLE Beta-Binomial a");
        near(fbb->b(), 20.0, 0.08, "MLE Beta-Binomial b");
        // Ótimo local: a verossimilhança no MLE não pode perder para pontos vizinhos.
        const double ll = mle::loglik(*fbb, xs);
        const dist::BetaBinomial viz(1000, fbb->a() * 1.02, fbb->b() * 0.98);
        check(ll >= mle::loglik(viz, xs), "MLE Beta-Binomial é máximo local");
    }
}

void test_bayes_and_lrt() {
    std::printf("[bayes/lrt]\n");
    // Normal–Normal à mão: μ0 = 0, τ0² = 1, σ² = 1, dados {1, 2, 3}: τn² = 1/4, μn = 6/4.
    const auto nn = bayes::normal_normal({1.0, 2.0, 3.0}, 0.0, 1.0, 1.0);
    near(nn.taun2, 0.25, 1e-15, "Normal-Normal tau_n^2");
    near(nn.mun, 1.5, 1e-15, "Normal-Normal mu_n");
    near(nn.pred_var(), 1.25, 1e-15, "Normal-Normal variância preditiva");

    const auto gg = bayes::gamma_gamma({2.0, 4.0}, 3.0, 1.0, 1.0);  // a_n = 7, b_n = 7
    near(gg.an, 7.0, 1e-15, "Gama-Gama a_n");
    near(gg.bn, 7.0, 1e-15, "Gama-Gama b_n");
    near(gg.pred_mean(), 3.0 * 7.0 / 6.0, 1e-15, "Gama-Gama média preditiva");
    near(gg.predictive().mean(), gg.pred_mean(), 1e-14, "Beta-prime = fórmula 24");
    near(gg.predictive().var(), gg.pred_var(), 1e-14, "Beta-prime = fórmula 25");

    const auto bb = bayes::beta_binomial({3, 5}, 100, 1.0, 1.0);  // a_n = 9, b_n = 193
    near(bb.an, 9.0, 1e-15, "Beta-Binomial a_n");
    near(bb.bn, 193.0, 1e-15, "Beta-Binomial b_n");
    near(bb.predictive().mean(), 100.0 * 9.0 / 202.0, 1e-12, "média preditiva (eq. 13)");

    // LRT: a fórmula fechada tem que bater com -2(ℓ0 - ℓ1) calculado direto.
    std::mt19937_64 rng(7);
    std::gamma_distribution<double> ga(4.0, 25.0), gb(4.0, 30.0);
    std::normal_distribution<double> na(10.0, 2.0), nb(10.5, 2.0);
    std::vector<double> a(300), b(250), c(300), d(250);
    for (auto& v : a) v = ga(rng);
    for (auto& v : b) v = gb(rng);
    for (auto& v : c) v = na(rng);
    for (auto& v : d) v = nb(rng);
    const auto lg = lrt::lrt_gamma(a, b, 0.05);
    near(lg.w_closed, lg.w_loglik, 1e-9, "LRT Gamma: fórmula = verossimilhanças");
    const auto lnm = lrt::lrt_normal(c, d, 0.05);
    near(lnm.w_closed, lnm.w_loglik, 1e-9, "LRT Normal: fórmula = verossimilhanças");
    near(lnm.critical, 3.841458820694124, 1e-12, "LRT crítico");
}
}  // namespace

int main() {
    test_special();
    test_distributions();
    test_descriptive();
    test_mle();
    test_bayes_and_lrt();
    std::printf("\n%d de %d verificações passaram.\n", g_total - g_fail, g_total);
    return g_fail == 0 ? 0 : 1;
}
