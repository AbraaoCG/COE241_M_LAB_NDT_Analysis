#pragma once
// Distribuições usadas no projeto: densidade/massa, CDF, quantil, média e variância.

#include <string>
#include <vector>

namespace ndt::dist {

// ---------------------------------------------------------------- contínuas
class ContinuousDist {
public:
    virtual ~ContinuousDist() = default;
    virtual std::string name() const = 0;
    virtual int n_params() const = 0;
    virtual std::string params() const = 0;  // texto "k=..., beta=..."
    virtual double logpdf(double x) const = 0;
    virtual double cdf(double x) const = 0;
    virtual double quantile(double p) const;  // padrão: inverte a CDF por bisseção
    virtual double mean() const = 0;
    virtual double var() const = 0;
    double pdf(double x) const;
};

// Normal(μ, σ²).
class Normal final : public ContinuousDist {
public:
    Normal(double mu, double sigma);
    std::string name() const override { return "Normal"; }
    int n_params() const override { return 2; }
    std::string params() const override;
    double logpdf(double x) const override;
    double cdf(double x) const override;
    double quantile(double p) const override;
    double mean() const override { return mu_; }
    double var() const override { return sigma_ * sigma_; }
    double mu() const { return mu_; }
    double sigma() const { return sigma_; }

private:
    double mu_, sigma_;
};

// Lognormal: ln Y ~ Normal(μ, σ²).
class LogNormal final : public ContinuousDist {
public:
    LogNormal(double mu, double sigma);
    std::string name() const override { return "Lognormal"; }
    int n_params() const override { return 2; }
    std::string params() const override;
    double logpdf(double x) const override;
    double cdf(double x) const override;
    double quantile(double p) const override;
    double mean() const override;
    double var() const override;
    double mu() const { return mu_; }
    double sigma() const { return sigma_; }

private:
    double mu_, sigma_;
};

// Gamma(k, β) com forma k e taxa β: f(y) = β^k / Γ(k) · y^(k-1) · e^(-βy).
class Gamma final : public ContinuousDist {
public:
    Gamma(double shape, double rate);
    std::string name() const override { return "Gamma"; }
    int n_params() const override { return 2; }
    std::string params() const override;
    double logpdf(double x) const override;
    double cdf(double x) const override;
    double mean() const override { return k_ / beta_; }
    double var() const override { return k_ / (beta_ * beta_); }
    double shape() const { return k_; }
    double rate() const { return beta_; }

private:
    double k_, beta_;
};

// Weibull(k, λ): F(y) = 1 - exp(-(y/λ)^k).
class Weibull final : public ContinuousDist {
public:
    Weibull(double shape, double scale);
    std::string name() const override { return "Weibull"; }
    int n_params() const override { return 2; }
    std::string params() const override;
    double logpdf(double x) const override;
    double cdf(double x) const override;
    double quantile(double p) const override;
    double mean() const override;
    double var() const override;
    double shape() const { return k_; }
    double scale() const { return lambda_; }

private:
    double k_, lambda_;
};

// Beta-prime escalada (preditiva do modelo Gama–Gama, eq. 23 do enunciado):
// Y/s ~ BetaPrime(α, β), ou seja, Y/(Y + s) ~ Beta(α, β). Com α = k, β = a_n, s = b_n.
class ScaledBetaPrime final : public ContinuousDist {
public:
    ScaledBetaPrime(double alpha, double beta, double scale);
    std::string name() const override { return "BetaPrime escalada"; }
    int n_params() const override { return 3; }
    std::string params() const override;
    double logpdf(double x) const override;
    double cdf(double x) const override;
    double mean() const override;  // existe se β > 1
    double var() const override;   // existe se β > 2

private:
    double alpha_, beta_, scale_;
};

// ---------------------------------------------------------------- discretas
// Suporte {0, 1, ..., n}; a CDF é tabelada na construção.
class DiscreteDist {
public:
    virtual ~DiscreteDist() = default;
    virtual std::string name() const = 0;
    virtual int n_params() const = 0;
    virtual std::string params() const = 0;
    virtual double logpmf(long x) const = 0;
    virtual double mean() const = 0;
    virtual double var() const = 0;
    long n() const { return n_; }
    double pmf(long x) const;
    double cdf(long x) const;
    long quantile(double p) const;  // menor x com F(x) >= p

protected:
    explicit DiscreteDist(long n) : n_(n) {}
    void build_cdf();  // chamar no construtor da classe derivada

private:
    long n_;
    std::vector<double> cdf_;
};

// Binomial(n, p).
class Binomial final : public DiscreteDist {
public:
    Binomial(long n, double p);
    std::string name() const override { return "Binomial"; }
    int n_params() const override { return 1; }  // n é fixado (n_t), só p é estimado
    std::string params() const override;
    double logpmf(long x) const override;
    double mean() const override;
    double var() const override;
    double p() const { return p_; }

private:
    double p_;
};

// Beta-Binomial(n, a, b): P(X = x) = C(n, x) B(x + a, n - x + b) / B(a, b).
class BetaBinomial final : public DiscreteDist {
public:
    BetaBinomial(long n, double a, double b);
    std::string name() const override { return "Beta-Binomial"; }
    int n_params() const override { return 2; }
    std::string params() const override;
    double logpmf(long x) const override;
    double mean() const override;
    double var() const override;
    double a() const { return a_; }
    double b() const { return b_; }

private:
    double a_, b_;
};

}  // namespace ndt::dist
