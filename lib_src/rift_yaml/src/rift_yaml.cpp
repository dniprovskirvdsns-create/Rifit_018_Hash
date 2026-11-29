#include "rift_yaml.hpp"
#include <sstream>

namespace rift::yaml {

std::string quote_yaml(const std::string& raw) {
    std::string out = "\"";
    for (char c : raw) {
        if (c == '\\') out += "\\\\";
        else if (c == '"') out += "\\\"";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else out.push_back(c);
    }
    out.push_back('"');
    return out;
}

std::string build_yaml_report(const YamlReportData& d) {
    std::ostringstream oss;
    oss << "company: " << quote_yaml(d.company) << "\n"
        << "tag: " << quote_yaml(d.tag) << "\n"
        << "source: " << quote_yaml(d.source) << "\n"
        << "bytes: " << d.bytes << "\n"
        << "crc32: " << quote_yaml(d.crc32) << "\n"
        << "fnv1a_64: " << quote_yaml(d.fnv1a_64) << "\n"
        << "djb2: " << quote_yaml(d.djb2) << "\n"
        << "rift_digest: " << quote_yaml(d.digest) << "\n"
        << "elapsed_ms: " << d.elapsed_ms << "\n";
    return oss.str();
}

} // namespace rift::yaml
