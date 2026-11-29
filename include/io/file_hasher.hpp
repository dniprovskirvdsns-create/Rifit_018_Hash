#pragma once
#include "rift_hash_common.hpp"
#include <string>

namespace rift::io {

bool hash_file_path(const std::string& path, rift::hash::HashBundle& out, std::string& err);

} // namespace rift::io
