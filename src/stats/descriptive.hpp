#pragma once
// Estatísticas descritivas, histograma, boxplot e estatística KS.

#include <cstddef>
#include <vector>

#include "dist/distributions.hpp"

namespace ndt::stats {

using Vec = std::vector<double>;

// Quantis padrão do projeto (D10).
const Vec& default_probs();

double mean(const Vec& x);
double var_sample(const Vec& x);  // divisor n - 1 (tabelas, D11)
double var_mle(const Vec& x);     // divisor n (modelos, D11)
double skewness(const Vec& x);    // g1 = m3 / m2^(3/2)

// Quantil tipo 7 (Hyndman–Fan) sobre um vetor JÁ ordenado.
double quantile_sorted(const Vec& sorted, double p);

struct Summary {
    std::size_t n = 0;
    double mean = 0, median = 0, var = 0, sd = 0, min = 0, max = 0, skewness = 0;
    Vec probs;      // níveis dos quantis
    Vec quantiles;  // valores na mesma ordem de probs
};
Summary summarize(Vec x, const Vec& probs = default_probs());

// Estatísticas do boxplot de Tukey (bigodes a 1.5·IQR).
struct BoxStats {
    double whislo = 0, q1 = 0, med = 0, q3 = 0, whishi = 0, mean = 0;
    Vec fliers;
};
BoxStats box_stats(Vec x);

// Histograma com largura de Freedman–Diaconis (h = 2·IQR·n^(-1/3)), no máximo max_bins.
// Com integer_bins, a largura vira um inteiro >= 1 e as bordas ficam em k - 0.5.
struct Histogram {
    Vec edges;                        // tamanho = bins + 1
    std::vector<std::size_t> counts;  // tamanho = bins
    std::size_t n = 0;
    double density(std::size_t i) const;  // contagem / (n · largura)
};
Histogram histogram_fd(const Vec& x, bool integer_bins = false, std::size_t max_bins = 60);
Histogram histogram_with_edges(const Vec& x, const Vec& edges);

// KS: D = sup |F_n(x) - F(x)|, para distribuição contínua.
double ks_statistic(Vec x, const dist::ContinuousDist& d);

}  // namespace ndt::stats
