#include "rift_cfg.hpp"
#include "rift_str.hpp"
#include <fstream>

namespace rift::cfg {

std::string read_ini_value(const std::string& ini_path, const std::string& key, const std::string& fallback) {
    std::ifstream ifs(ini_path);
    if (!ifs) return fallback;

    std::string line;
    while (std::getline(ifs, line)) {
        std::string clean = rift::str::trim_ws(line);
        if (clean.empty() || clean[0] == ';' || clean[0] == '#' || clean[0] == '[') continue;
        size_t eq = clean.find('=');
        if (eq == std::string::npos) continue;
        std::string k = rift::str::trim_ws(clean.substr(0, eq));
        std::string v = rift::str::trim_ws(clean.substr(eq + 1));
        if (k == key && !v.empty()) {
            return v;
        }
    }
    return fallback;
}

} // namespace rift::cfg
