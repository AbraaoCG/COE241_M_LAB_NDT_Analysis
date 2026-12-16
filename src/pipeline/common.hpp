#pragma once
// Utilidades compartilhadas pelas etapas MLE e Bayes.

#include <memory>
#include <string>
#include <vector>

#include "dist/distributions.hpp"
#include "io/dataset.hpp"

namespace ndt::pipeline {

struct FittedModel {
    std::string role;  // "principal" ou "alternativa"
    std::unique_ptr<dist::ContinuousDist> d;
};

// Modelos de cada variável contínua (D14, D16): o sugerido no enunciado vem primeiro.
std::vector<FittedModel> fit_continuous_models(io::Var v, const std::vector<double>& y);

bool is_rtt(io::Var v);
bool is_throughput(io::Var v);

// Nome de modelo sem espaços/hífens, para nomes de arquivo.
std::string file_tag(const std::string& model_name);

// Grade de n pontos igualmente espaçados em [lo, hi].
std::vector<double> grid(double lo, double hi, std::size_t n);

}  // namespace ndt::pipeline
