#pragma once
// Testes de razão de verossimilhança da Parte 2 (seção 6).

#include <cstddef>
#include <string>
#include <vector>

namespace ndt::lrt {

using Vec = std::vector<double>;

struct LrtResult {
    std::string model;
    std::size_t nA = 0, nB = 0;
    double meanA = 0, meanB = 0, meanAll = 0;
    double plugin = 0;            // k (Gamma) ou σ² (Normal)
    double loglik0 = 0, loglik1 = 0;
    double w_closed = 0;          // fórmula fechada do enunciado
    double w_loglik = 0;          // -2 (ℓ0 - ℓ1) calculado direto das verossimilhanças
    double alpha = 0, critical = 0, p_value = 0;
    bool reject = false;
};

// 6.1: Y_gi ~ Gamma(k, β_g), k comum estimado por MLE em A ∪ B (D23).
//   W = 2k [n_A ln(Ȳ/Ȳ_A) + n_B ln(Ȳ/Ȳ_B)]
LrtResult lrt_gamma(const Vec& a, const Vec& b, double alpha);

// 6.2: Y_gi ~ N(μ_g, σ²), σ² = variância MLE combinada dentro dos grupos (D23).
//   W = (1/σ²) · n_A n_B / (n_A + n_B) · (Ȳ_A - Ȳ_B)²
LrtResult lrt_normal(const Vec& a, const Vec& b, double alpha);

}  // namespace ndt::lrt
