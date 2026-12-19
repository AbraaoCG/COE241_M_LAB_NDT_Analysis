#pragma once
// Funções especiais escritas sem bibliotecas externas (D03).
// A <cmath> já fornece lgamma, tgamma, erf e erfc; aqui ficam as que faltam.

#include <functional>

namespace ndt::special {

// Digamma ψ(x) = d/dx ln Γ(x), x > 0. Recorrência até x >= 10 + série assintótica.
double digamma(double x);

// Trigamma ψ'(x), x > 0. Mesma estratégia da digamma.
double trigamma(double x);

// ln(x) - ψ(x), calculado sem cancelamento para x grande (usado no MLE da Gamma).
double log_minus_digamma(double x);

// ln B(a, b) = ln Γ(a) + ln Γ(b) - ln Γ(a + b).
double log_beta(double a, double b);

// ln C(n, k) para n, k reais (via lgamma).
double log_choose(double n, double k);

// Gama incompleta regularizada inferior P(a, x) e superior Q(a, x) = 1 - P(a, x).
// Série para x < a + 1 e fração contínua (Lentz) caso contrário.
double gamma_p(double a, double x);
double gamma_q(double a, double x);

// Beta incompleta regularizada I_x(a, b), por fração contínua (Lentz).
double beta_inc(double a, double b, double x);

// CDF e quantil (inversa) da Normal padrão. Quantil: algoritmo de Acklam
// refinado por passos de Halley, precisão próxima da dupla.
double normal_cdf(double z);
double normal_quantile(double p);

// Qui-quadrado com 1 grau de liberdade: P(χ²₁ > w) = erfc(√(w/2)) e quantil.
double chi2_1_sf(double w);
double chi2_1_quantile(double p);

// Inverte uma CDF contínua e crescente por bisseção: devolve x com cdf(x) ≈ p.
// O intervalo [lo, hi] é expandido automaticamente se não contiver a raiz.
double invert_cdf(const std::function<double(double)>& cdf, double p, double lo, double hi);

}  // namespace ndt::special
