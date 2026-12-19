#include "io/dataset.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>

namespace ndt::io {

namespace {
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();

std::vector<std::string> split_csv_line(const std::string& line) {
    std::vector<std::string> out;
    std::string field;
    std::istringstream ss(line);
    while (std::getline(ss, field, ',')) out.push_back(field);
    if (!line.empty() && line.back() == ',') out.emplace_back();
    return out;
}

double parse_double(const std::string& s) {
    char* end = nullptr;
    const double v = std::strtod(s.c_str(), &end);
    if (end == s.c_str()) throw std::runtime_error("valor numérico inválido: '" + s + "'");
    return v;
}
}  // namespace

const std::vector<Var>& all_vars() {
    static const std::vector<Var> v = {Var::DlThroughput, Var::UlThroughput, Var::RttDl, Var::RttUl, Var::Loss};
    return v;
}

std::string var_key(Var v) {
    switch (v) {
        case Var::DlThroughput: return "dl_throughput";
        case Var::UlThroughput: return "ul_throughput";
        case Var::RttDl: return "rtt_dl";
        case Var::RttUl: return "rtt_ul";
        case Var::Loss: return "loss";
    }
    return "?";
}

std::string var_label(Var v) {
    switch (v) {
        case Var::DlThroughput: return "Throughput de download";
        case Var::UlThroughput: return "Throughput de upload";
        case Var::RttDl: return "RTT de download";
        case Var::RttUl: return "RTT de upload";
        case Var::Loss: return "Perda de pacotes";
    }
    return "?";
}

std::string var_unit(Var v) {
    switch (v) {
        case Var::DlThroughput:
        case Var::UlThroughput: return "Mbps";
        case Var::RttDl:
        case Var::RttUl: return "ms";
        case Var::Loss: return "%";
    }
    return "?";
}

double Record::get(Var v) const {
    switch (v) {
        case Var::DlThroughput: return dl;
        case Var::UlThroughput: return ul;
        case Var::RttDl: return rtt_dl;
        case Var::RttUl: return rtt_ul;
        case Var::Loss: return loss;
    }
    return kNaN;
}

std::vector<Record> load_ndt_csv(const std::string& path, LoadReport& report) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("não foi possível abrir " + path);
    std::string line;
    if (!std::getline(in, line)) throw std::runtime_error("arquivo vazio: " + path);
    // Cabeçalho esperado (ordem do arquivo fornecido).
    const std::vector<std::string> expected = {"timestamp", "download_throughput_bps", "rtt_download_sec",
                                               "upload_throughput_bps", "rtt_upload_sec", "packet_loss_percent",
                                               "client", "server"};
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (split_csv_line(line) != expected) throw std::runtime_error("cabeçalho inesperado em " + path);

    std::vector<Record> recs;
    std::set<std::string> seen_ts;
    std::string prev_ts;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        const auto f = split_csv_line(line);
        if (f.size() != expected.size()) throw std::runtime_error("linha com nº de campos errado: " + line);

        Record r;
        r.timestamp = f[0];
        r.client = f[6];
        r.server = f[7];
        const double raw[5] = {parse_double(f[1]), parse_double(f[2]), parse_double(f[3]), parse_double(f[4]),
                               parse_double(f[5])};
        // D07: valor negativo é sentinela de ausência; sai só desta variável.
        // D08: bps -> Mbps, s -> ms, perda continua em %.
        static const char* short_names[5] = {"dl", "rtt_dl", "ul", "rtt_ul", "loss"};
        std::string pattern;
        for (int i = 0; i < 5; ++i) {
            if (raw[i] < 0.0) {
                ++report.missing_by_column[expected[static_cast<std::size_t>(i) + 1]];
                pattern += (pattern.empty() ? "" : "+") + std::string(short_names[i]);
            }
        }
        if (!pattern.empty()) ++report.missing_patterns[pattern];
        r.dl = raw[0] < 0.0 ? kNaN : raw[0] / 1e6;
        r.rtt_dl = raw[1] < 0.0 ? kNaN : raw[1] * 1e3;
        r.ul = raw[2] < 0.0 ? kNaN : raw[2] / 1e6;
        r.rtt_ul = raw[3] < 0.0 ? kNaN : raw[3] * 1e3;
        r.loss = raw[4] < 0.0 ? kNaN : raw[4];

        if (!seen_ts.insert(r.timestamp).second) ++report.duplicate_timestamps;
        if (!prev_ts.empty() && r.timestamp < prev_ts) report.sorted_by_time = false;
        prev_ts = r.timestamp;
        recs.push_back(std::move(r));
    }
    report.rows = recs.size();
    if (!seen_ts.empty()) {
        report.first_ts = *seen_ts.begin();
        report.last_ts = *seen_ts.rbegin();
    }
    return recs;
}

std::vector<double> values(const std::vector<Record>& recs, Var v) {
    std::vector<double> out;
    out.reserve(recs.size());
    for (const auto& r : recs) {
        const double x = r.get(v);
        if (!std::isnan(x)) out.push_back(x);
    }
    return out;
}

void sort_by_time(std::vector<Record>& recs) {
    // O formato "AAAA-MM-DD hh:mm:ss.sss +0000" ordena corretamente como texto.
    std::stable_sort(recs.begin(), recs.end(),
                     [](const Record& a, const Record& b) { return a.timestamp < b.timestamp; });
}

std::vector<std::string> unique_clients(const std::vector<Record>& recs) {
    std::set<std::string> s;
    for (const auto& r : recs) s.insert(r.client);
    return {s.begin(), s.end()};
}

std::vector<std::string> unique_servers(const std::vector<Record>& recs) {
    std::set<std::string> s;
    for (const auto& r : recs) s.insert(r.server);
    return {s.begin(), s.end()};
}

}  // namespace ndt::io
