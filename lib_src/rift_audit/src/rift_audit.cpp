#include "rift_audit.hpp"
#include <fstream>

namespace rift::audit {

bool write_audit_line(const std::string& log_path, const std::string& entry) {
    std::ofstream ofs(log_path, std::ios::app | std::ios::binary);
    if (!ofs) return false;
    ofs << entry << "\r\n";
    return static_cast<bool>(ofs);
}

} // namespace rift::audit
