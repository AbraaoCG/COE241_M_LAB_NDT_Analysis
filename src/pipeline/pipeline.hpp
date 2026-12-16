#pragma once
// Pipeline do projeto: EDA (3.1), MLE (3.2), Bayes (3.3) e LRT (seção 6).

#include <string>
#include <vector>

#include "io/dataset.hpp"

namespace ndt::pipeline {

struct Config {
    std::string data_path = "data/ndt_tests_corrigido.csv";
    std::string out_dir = "out";
    std::string client_a = "client13";  // D12 (par escolhido após a EDA)
    std::string client_b = "client01";
    std::string server = "server07";    // D13: modelagem cliente × servidor
    double alpha = 0.05;
    double train_frac = 0.70;           // D20
    long nt_main = 1000;                // D15
    std::vector<long> nt_sensitivity = {100, 1000, 10000};
    double far_rtt_ms = 50.0;           // servidor "longe" se a mediana do RTT de download passa disso
};

struct Context {
    Config cfg;
    std::vector<io::Record> data;  // todas as linhas, na ordem do arquivo
    io::LoadReport load;

    std::string tables_dir() const { return cfg.out_dir + "/tables"; }
    std::string series_dir() const { return cfg.out_dir + "/series"; }
    std::vector<std::string> selected() const { return {cfg.client_a, cfg.client_b}; }

    // Testes de um cliente contra cfg.server, em ordem temporal.
    std::vector<io::Record> entity(const std::string& client) const;
    // Testes dos demais clientes contra cfg.server (base das priors, D19).
    std::vector<io::Record> others(const std::string& client) const;
};

void run_eda(const Context& ctx);
void run_mle(const Context& ctx);
void run_bayes(const Context& ctx);
void run_lrt(const Context& ctx);

}  // namespace ndt::pipeline
