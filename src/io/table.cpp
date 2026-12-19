#include "io/table.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace ndt::io {

namespace {
std::string csv_escape(const std::string& s) {
    if (s.find_first_of(",\"\n") == std::string::npos) return s;
    std::string out = "\"";
    for (char c : s) {
        if (c == '"') out += '"';
        out += c;
    }
    return out + "\"";
}

std::string csv_num(double v) {
    if (std::isnan(v)) return "";
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.10g", v);
    return buf;
}

std::ofstream open_out(const std::string& path) {
    std::filesystem::path p(path);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
    std::ofstream out(path);
    if (!out) throw std::runtime_error("não foi possível escrever " + path);
    return out;
}
}  // namespace

Cell num(double v, int sig) { return Cell{"", v, true, sig}; }
Cell txt(std::string s) { return Cell{std::move(s), 0.0, false, 0}; }

std::string fmt(double v, int sig) {
    if (std::isnan(v)) return "—";
    if (std::isinf(v)) return v > 0 ? "∞" : "-∞";
    char buf[64];
    const double a = std::fabs(v);
    if (a < 1e7 && v == std::round(v)) {  // inteiros (contagens) sem casas decimais
        std::snprintf(buf, sizeof buf, "%.0f", v);
    } else if (a != 0.0 && (a >= 1e7 || a < 1e-4)) {
        std::snprintf(buf, sizeof buf, "%.*e", std::max(sig - 1, 0), v);
    } else {
        int dec = a == 0.0 ? 0 : sig - 1 - static_cast<int>(std::floor(std::log10(a)));
        dec = std::clamp(dec, 0, 8);
        std::snprintf(buf, sizeof buf, "%.*f", dec, v);
    }
    return buf;
}

Table::Table(std::vector<std::string> headers) : headers_(std::move(headers)) {}

void Table::add(std::vector<Cell> row) {
    if (row.size() != headers_.size()) throw std::invalid_argument("linha com nº de colunas diferente do cabeçalho");
    rows_.push_back(std::move(row));
}

void Table::write_csv(const std::string& path) const {
    auto out = open_out(path);
    for (std::size_t i = 0; i < headers_.size(); ++i) out << (i ? "," : "") << csv_escape(headers_[i]);
    out << "\n";
    for (const auto& row : rows_) {
        for (std::size_t i = 0; i < row.size(); ++i)
            out << (i ? "," : "") << (row[i].is_num ? csv_num(row[i].num) : csv_escape(row[i].text));
        out << "\n";
    }
}

void Table::write_md(const std::string& path, const std::string& title, const std::string& note) const {
    auto out = open_out(path);
    out << "# " << title << "\n\n";
    if (!note.empty()) out << note << "\n\n";
    out << "|";
    for (const auto& h : headers_) out << " " << h << " |";
    out << "\n|";
    for (std::size_t i = 0; i < headers_.size(); ++i) out << "---|";
    out << "\n";
    for (const auto& row : rows_) {
        out << "|";
        for (const auto& c : row) out << " " << (c.is_num ? fmt(c.num, c.sig) : c.text) << " |";
        out << "\n";
    }
}

void Table::write(const std::string& base, const std::string& title, const std::string& note) const {
    write_csv(base + ".csv");
    write_md(base + ".md", title, note);
}

void write_series(const std::string& path, const std::vector<std::string>& headers,
                  const std::vector<std::vector<double>>& columns) {
    if (headers.size() != columns.size()) throw std::invalid_argument("write_series: cabeçalho e colunas diferem");
    std::size_t n = columns.empty() ? 0 : columns.front().size();
    for (const auto& c : columns)
        if (c.size() != n) throw std::invalid_argument("write_series: colunas de tamanhos diferentes");
    auto out = open_out(path);
    for (std::size_t i = 0; i < headers.size(); ++i) out << (i ? "," : "") << csv_escape(headers[i]);
    out << "\n";
    for (std::size_t r = 0; r < n; ++r) {
        for (std::size_t i = 0; i < columns.size(); ++i) out << (i ? "," : "") << csv_num(columns[i][r]);
        out << "\n";
    }
}

void ensure_dir(const std::string& dir) { std::filesystem::create_directories(dir); }

}  // namespace ndt::io
