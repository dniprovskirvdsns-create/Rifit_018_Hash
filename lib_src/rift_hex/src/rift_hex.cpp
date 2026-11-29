#include "rift_hex.hpp"
#include <cstdio>

namespace rift::hex {

std::string u32_to_hex(uint32_t value, bool upper) {
    char buf[16];
    std::snprintf(buf, sizeof(buf), upper ? "%08X" : "%08x", value);
    return std::string(buf);
}

std::string u64_to_hex(uint64_t value, bool upper) {
    char buf[24];
    std::snprintf(buf, sizeof(buf), upper ? "%016llX" : "%016llx",
                  static_cast<unsigned long long>(value));
    return std::string(buf);
}

std::string bytes_to_hex(const uint8_t* data, size_t len, bool upper) {
    static const char* lo = "0123456789abcdef";
    static const char* hi = "0123456789ABCDEF";
    const char* tbl = upper ? hi : lo;
    std::string out;
    out.reserve(len * 2);
    for (size_t i = 0; i < len; ++i) {
        uint8_t b = data[i];
        out.push_back(tbl[(b >> 4) & 0x0F]);
        out.push_back(tbl[b & 0x0F]);
    }
    return out;
}

} // namespace rift::hex
