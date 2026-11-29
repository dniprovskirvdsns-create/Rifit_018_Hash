#include "crypto_digest.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>

namespace rift::crypto {

namespace {
std::string to_lower_trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    std::string out = s.substr(start, end - start);
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}
} // namespace

std::string make_digest_hex(uint32_t crc32, uint64_t fnv1a, uint32_t djb2) {
    uint64_t mix1 = fnv1a ^ (static_cast<uint64_t>(crc32) << 32) ^ static_cast<uint64_t>(djb2);
    uint64_t mix2 = (mix1 * 11400714819323198485ULL) ^ (static_cast<uint64_t>(djb2) << 32) ^ crc32;
    char buf[65];
    std::snprintf(buf, sizeof(buf), "%016llx%016llx%016llx%016llx",
                  static_cast<unsigned long long>(fnv1a),
                  static_cast<unsigned long long>(mix1),
                  static_cast<unsigned long long>(mix2),
                  static_cast<unsigned long long>(mix1 ^ mix2));
    return std::string(buf);
}

bool verify_hex_equal(const std::string& actual_hex, const std::string& expected_hex) {
    std::string a = to_lower_trim(actual_hex);
    std::string b = to_lower_trim(expected_hex);
    if (a.empty() || b.empty()) return false;
    return a == b;
}

} // namespace rift::crypto
