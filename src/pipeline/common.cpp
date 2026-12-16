#include "pipeline/common.hpp"

#include "mle/mle.hpp"

namespace ndt::pipeline {

bool is_rtt(io::Var v) { return v == io::Var::RttDl || v == io::Var::RttUl; }
bool is_throughput(io::Var v) { return v == io::Var::DlThroughput || v == io::Var::UlThroughput; }

std::vector<FittedModel> fit_continuous_models(io::Var v, const std::vector<double>& y) {
    std::vector<FittedModel> out;
    if (is_rtt(v)) {
        out.push_back({"principal", std::make_unique<dist::Normal>(mle::fit_normal(y))});
        out.push_back({"alternativa", std::make_unique<dist::LogNormal>(mle::fit_lognormal(y))});
        out.push_back({"alternativa", std::make_unique<dist::Gamma>(mle::fit_gamma(y))});
    } else if (is_throughput(v)) {
        out.push_back({"principal", std::make_unique<dist::Gamma>(mle::fit_gamma(y))});
        out.push_back({"alternativa", std::make_unique<dist::LogNormal>(mle::fit_lognormal(y))});
        out.push_back({"alternativa", std::make_unique<dist::Weibull>(mle::fit_weibull(y))});
    }
    return out;
}

std::string file_tag(const std::string& model_name) {
    std::string out;
    for (char c : model_name)
        if (c != ' ' && c != '-') out += c;
    return out;
}

std::vector<double> grid(double lo, double hi, std::size_t n) {
    std::vector<double> g(n);
    for (std::size_t i = 0; i < n; ++i)
        g[i] = lo + (hi - lo) * static_cast<double>(i) / static_cast<double>(n - 1);
    return g;
}

}  // namespace ndt::pipeline
