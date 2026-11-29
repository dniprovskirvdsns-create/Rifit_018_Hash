#pragma once
#include <cstdint>
#include <string>

namespace rift::hash {

struct HashBundle {
    uint32_t crc32 = 0;
    uint64_t fnv1a = 0;
    uint32_t djb2  = 0;
    std::string digest_tag;
    uintmax_t byte_count = 0;
};

uint32_t crc32_compute(const uint8_t* data, size_t len);
uint64_t fnv1a_64_compute(const uint8_t* data, size_t len);
uint32_t djb2_compute(const uint8_t* data, size_t len);
HashBundle compute_bytes(const uint8_t* data, size_t len);

} // namespace rift::hash
