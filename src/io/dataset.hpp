#pragma once
// Leitura e limpeza do CSV do M-Lab NDT (D06, D07, D08).

#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace ndt::io {

enum class Var { DlThroughput, UlThroughput, RttDl, RttUl, Loss };

const std::vector<Var>& all_vars();
std::string var_key(Var v);    // nome curto para arquivos, ex.: "dl_throughput"
std::string var_label(Var v);  // rótulo pt-BR, ex.: "Throughput de download"
std::string var_unit(Var v);   // "Mbps", "ms" ou "%"

// Uma linha do CSV já convertida: throughput em Mbps, RTT em ms, perda em %.
// Valor ausente (sentinela negativa no arquivo) vira NaN.
struct Record {
    std::string timestamp, client, server;
    double dl = 0, ul = 0, rtt_dl = 0, rtt_ul = 0, loss = 0;
    double get(Var v) const;
};

struct LoadReport {
    std::size_t rows = 0;
    std::map<std::string, std::size_t> missing_by_column;  // coluna original -> nº de sentinelas
    std::map<std::string, std::size_t> missing_patterns;   // "dl+rtt_dl+loss" -> nº de linhas
    std::size_t duplicate_timestamps = 0;
    bool sorted_by_time = true;
    std::string first_ts, last_ts;
};

std::vector<Record> load_ndt_csv(const std::string& path, LoadReport& report);

// Valores válidos (não-NaN) de uma variável.
std::vector<double> values(const std::vector<Record>& recs, Var v);

// Ordena por timestamp de forma estável (empates mantêm a ordem do arquivo).
void sort_by_time(std::vector<Record>& recs);

std::vector<std::string> unique_clients(const std::vector<Record>& recs);
std::vector<std::string> unique_servers(const std::vector<Record>& recs);

}  // namespace ndt::io
