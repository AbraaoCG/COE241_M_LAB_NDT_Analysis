#pragma once
// Tabelas de saída em CSV (precisão total) e Markdown (arredondado, para o relatório).

#include <string>
#include <vector>

namespace ndt::io {

struct Cell {
    std::string text;
    double num = 0.0;
    bool is_num = false;
    int sig = 4;  // algarismos significativos no Markdown
};

Cell num(double v, int sig = 4);
Cell txt(std::string s);

// Formata com `sig` algarismos significativos; notação científica só para valores
// muito grandes ou muito pequenos. Ponto como separador decimal.
std::string fmt(double v, int sig = 4);

class Table {
public:
    explicit Table(std::vector<std::string> headers);
    void add(std::vector<Cell> row);
    std::size_t rows() const { return rows_.size(); }
    void write_csv(const std::string& path) const;
    void write_md(const std::string& path, const std::string& title, const std::string& note = "") const;
    // Escreve <base>.csv e <base>.md.
    void write(const std::string& base, const std::string& title, const std::string& note = "") const;

private:
    std::vector<std::string> headers_;
    std::vector<std::vector<Cell>> rows_;
};

// Escreve colunas numéricas de mesmo tamanho num CSV (séries para os gráficos).
void write_series(const std::string& path, const std::vector<std::string>& headers,
                  const std::vector<std::vector<double>>& columns);

void ensure_dir(const std::string& dir);

}  // namespace ndt::io
