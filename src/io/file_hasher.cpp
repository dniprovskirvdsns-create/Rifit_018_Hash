#include "io/file_hasher.hpp"
#include <cstdio>
#include <fstream>
#include <vector>

namespace rift::io {

bool hash_file_path(const std::string& path, rift::hash::HashBundle& out, std::string& err) {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs) {
        err = "Failed to open file: " + path;
        return false;
    }

    uint32_t crc = 0xFFFFFFFFu;
    uint64_t fnv = 14695981039346656037ULL;
    uint32_t djb = 5381u;
    uintmax_t total = 0;

    std::vector<uint8_t> buf(65536);
    while (ifs) {
        ifs.read(reinterpret_cast<char*>(buf.data()), static_cast<std::streamsize>(buf.size()));
        std::streamsize got = ifs.gcount();
        if (got <= 0) break;

        size_t n = static_cast<size_t>(got);
        total += n;
        for (size_t i = 0; i < n; ++i) {
            uint8_t b = buf[i];
            fnv ^= static_cast<uint64_t>(b);
            fnv *= 1099511628211ULL;
            djb = ((djb << 5) + djb) + static_cast<uint32_t>(b);

            crc ^= b;
            for (int bit = 0; bit < 8; ++bit) {
                uint32_t mask = -(crc & 1u);
                crc = (crc >> 1) ^ (0xEDB88320u & mask);
            }
        }
    }

    out.byte_count = total;
    out.crc32 = ~crc;
    out.fnv1a = fnv;
    out.djb2  = djb;

    char tag[33];
    uint64_t mix = out.fnv1a ^ (static_cast<uint64_t>(out.crc32) << 32) ^ static_cast<uint64_t>(out.djb2);
    std::snprintf(tag, sizeof(tag), "%016llx%016llx",
                  static_cast<unsigned long long>(out.fnv1a),
                  static_cast<unsigned long long>(mix));
    out.digest_tag = tag;
    return true;
}

} // namespace rift::io
