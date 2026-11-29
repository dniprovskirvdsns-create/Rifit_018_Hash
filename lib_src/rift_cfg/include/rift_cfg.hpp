#pragma once
#include <string>

namespace rift::cfg {

std::string read_ini_value(const std::string& ini_path, const std::string& key, const std::string& fallback);

} // namespace rift::cfg
