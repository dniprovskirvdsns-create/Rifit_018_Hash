#include "rift_hash_common.hpp"
#include <cstdio>

namespace rift::hash {

uint32_t crc32_compute(const uint8_t* data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int b = 0; b < 8; ++b) {
            uint32_t mask = -(crc & 1u);
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }
    return ~crc;
}

uint64_t fnv1a_64_compute(const uint8_t* data, size_t len) {
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; i < len; ++i) {
        h ^= static_cast<uint64_t>(data[i]);
        h *= 1099511628211ULL;
    }
    return h;
}

uint32_t djb2_compute(const uint8_t* data, size_t len) {
    uint32_t h = 5381u;
    for (size_t i = 0; i < len; ++i) {
        h = ((h << 5) + h) + static_cast<uint32_t>(data[i]);
    }
    return h;
}

HashBundle compute_bytes(const uint8_t* data, size_t len) {
    HashBundle out;
    out.byte_count = len;
    out.crc32 = crc32_compute(data, len);
    out.fnv1a = fnv1a_64_compute(data, len);
    out.djb2  = djb2_compute(data, len);

    char buf[33];
    uint64_t mix = out.fnv1a ^ (static_cast<uint64_t>(out.crc32) << 32) ^ static_cast<uint64_t>(out.djb2);
    std::snprintf(buf, sizeof(buf), "%016llx%016llx",
                  static_cast<unsigned long long>(out.fnv1a),
                  static_cast<unsigned long long>(mix));
    out.digest_tag = buf;
    return out;
}

} // namespace rift::hash
