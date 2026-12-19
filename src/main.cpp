// Projeto COE241 — análise do dataset M-Lab NDT.
// Uso: ndt_analysis [--data CSV] [--out DIR] [--clientA ID] [--clientB ID] [--server ID]

#include <cstdio>
#include <exception>
#include <string>

#include "io/table.hpp"
#include "pipeline/pipeline.hpp"

int main(int argc, char** argv) {
    using namespace ndt;
    pipeline::Context ctx;
    auto& cfg = ctx.cfg;
    for (int i = 1; i + 1 < argc; i += 2) {
        const std::string key = argv[i];
        const std::string val = argv[i + 1];
        if (key == "--data") cfg.data_path = val;
        else if (key == "--out") cfg.out_dir = val;
        else if (key == "--clientA") cfg.client_a = val;
        else if (key == "--clientB") cfg.client_b = val;
        else if (key == "--server") cfg.server = val;
        else {
            std::fprintf(stderr, "opção desconhecida: %s\n", key.c_str());
            return 2;
        }
    }

    try {
        ctx.data = io::load_ndt_csv(cfg.data_path, ctx.load);
        io::ensure_dir(ctx.tables_dir());
        std::printf("%zu linhas lidas de %s\n", ctx.data.size(), cfg.data_path.c_str());
        std::printf("Par: %s (A) × %s (B), servidor %s\n", cfg.client_a.c_str(), cfg.client_b.c_str(),
                    cfg.server.c_str());
        std::printf("[1/4] EDA\n");
        pipeline::run_eda(ctx);
        std::printf("[2/4] MLE\n");
        pipeline::run_mle(ctx);
        std::printf("[3/4] Bayes\n");
        pipeline::run_bayes(ctx);
        std::printf("[4/4] LRT\n");
        pipeline::run_lrt(ctx);
        std::printf("Tabelas em %s/tables, séries em %s/series\n", cfg.out_dir.c_str(), cfg.out_dir.c_str());
    } catch (const std::exception& e) {
        std::fprintf(stderr, "erro: %s\n", e.what());
        return 1;
    }
    return 0;
}
