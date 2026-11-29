#pragma once
#include <cstdint>
#include <string>

namespace rift::yaml {

struct YamlReportData {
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

std::string quote_yaml(const std::string& raw);
std::string build_yaml_report(const YamlReportData& d);

} // namespace rift::yaml
