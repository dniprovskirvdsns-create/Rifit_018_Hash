#include "rift_toml.hpp"
#include <sstream>

namespace rift::toml {

std::string escape_toml_str(const std::string& raw) {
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

std::string build_toml_report(const TomlReportData& d) {
    std::ostringstream oss;
    oss << "[rift_hash_report]\n"
        << "company = " << escape_toml_str(d.company) << "\n"
        << "tag = " << escape_toml_str(d.tag) << "\n"
        << "source = " << escape_toml_str(d.source) << "\n"
        << "bytes = " << d.bytes << "\n"
        << "crc32 = " << escape_toml_str(d.crc32) << "\n"
        << "fnv1a_64 = " << escape_toml_str(d.fnv1a_64) << "\n"
        << "djb2 = " << escape_toml_str(d.djb2) << "\n"
        << "rift_digest = " << escape_toml_str(d.digest) << "\n"
        << "elapsed_ms = " << d.elapsed_ms << "\n";
    return oss.str();
}

} // namespace rift::toml
