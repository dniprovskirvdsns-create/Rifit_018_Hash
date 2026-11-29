#pragma once
#include <cstdint>
#include <string>

namespace rift::time {

uint64_t steady_ms();
std::string format_ms(uint64_t ms);

} // namespace rift::time
