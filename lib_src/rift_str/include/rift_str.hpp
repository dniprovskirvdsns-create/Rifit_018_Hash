#pragma once
#include <string>

namespace rift::str {

std::string trim_ws(const std::string& s);
std::string to_lower(const std::string& s);
bool starts_with(const std::string& s, const std::string& prefix);

} // namespace rift::str
