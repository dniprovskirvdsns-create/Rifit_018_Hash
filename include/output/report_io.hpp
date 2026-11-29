#pragma once
#include "rift_hash_common.hpp"
#include <string>

namespace rift::output {

std::string format_report(const std::string& source_label, const rift::hash::HashBundle& h);
bool save_report_and_log(const std::string& root_dir, const std::string& source_label, const rift::hash::HashBundle& h, std::string& saved_report_path);

} // namespace rift::output
