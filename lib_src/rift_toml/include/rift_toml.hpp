#pragma once
#include <cstdint>
#include <string>

namespace rift::toml {

struct TomlReportData {
    std::string company;
    std::string tag;
    std::string source;
    uintmax_t bytes = 0;
    std::string crc32;
    std::string fnv1a_64;
    std::string djb2;
    std::string digest;
    uint64_t elapsed_ms = 0;
};

std::string escape_toml_str(const std::string& raw);
std::string build_toml_report(const TomlReportData& d);

} // namespace rift::toml
