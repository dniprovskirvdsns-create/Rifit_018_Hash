#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

namespace rift::hex {

std::string u32_to_hex(uint32_t value, bool upper = false);
std::string u64_to_hex(uint64_t value, bool upper = false);
std::string bytes_to_hex(const uint8_t* data, size_t len, bool upper = false);

} // namespace rift::hex
