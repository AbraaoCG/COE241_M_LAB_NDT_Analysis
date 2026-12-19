#include "pipeline/pipeline.hpp"

namespace ndt::pipeline {

std::vector<io::Record> Context::entity(const std::string& client) const {
    std::vector<io::Record> out;
    for (const auto& r : data)
        if (r.client == client && r.server == cfg.server) out.push_back(r);
    io::sort_by_time(out);
    return out;
}

std::vector<io::Record> Context::others(const std::string& client) const {
    std::vector<io::Record> out;
    for (const auto& r : data)
        if (r.client != client && r.server == cfg.server) out.push_back(r);
    return out;
}

}  // namespace ndt::pipeline
