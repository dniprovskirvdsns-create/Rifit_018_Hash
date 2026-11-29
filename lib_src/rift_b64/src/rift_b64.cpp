#include "rift_b64.hpp"
#include <vector>

namespace rift::b64 {

namespace {

constexpr const char* kB64Table =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

int b64_val(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

} // namespace

std::string encode_base64(const uint8_t* data, size_t len) {
    if (!data || len == 0) return {};
    std::string out;
    out.reserve(((len + 2) / 3) * 4);

    size_t i = 0;
    while (i + 2 < len) {
        uint32_t v = (static_cast<uint32_t>(data[i]) << 16) |
                     (static_cast<uint32_t>(data[i + 1]) << 8) |
                     static_cast<uint32_t>(data[i + 2]);
        out.push_back(kB64Table[(v >> 18) & 0x3F]);
        out.push_back(kB64Table[(v >> 12) & 0x3F]);
        out.push_back(kB64Table[(v >> 6) & 0x3F]);
        out.push_back(kB64Table[v & 0x3F]);
        i += 3;
    }

    if (i + 1 == len) {
        uint32_t v = static_cast<uint32_t>(data[i]) << 16;
        out.push_back(kB64Table[(v >> 18) & 0x3F]);
        out.push_back(kB64Table[(v >> 12) & 0x3F]);
        out.push_back('=');
        out.push_back('=');
    } else if (i + 2 == len) {
        uint32_t v = (static_cast<uint32_t>(data[i]) << 16) |
                     (static_cast<uint32_t>(data[i + 1]) << 8);
        out.push_back(kB64Table[(v >> 18) & 0x3F]);
        out.push_back(kB64Table[(v >> 12) & 0x3F]);
        out.push_back(kB64Table[(v >> 6) & 0x3F]);
        out.push_back('=');
    }
    return out;
}

std::string decode_base64_text(const std::string& b64_str) {
    std::vector<int> vals;
    vals.reserve(b64_str.size());
    for (unsigned char c : b64_str) {
        if (c == '=') {
            vals.push_back(-2);
        } else {
            int v = b64_val(c);
            if (v >= 0) vals.push_back(v);
        }
    }

    std::string out;
    for (size_t i = 0; i + 3 < vals.size(); i += 4) {
        int a = vals[i], b = vals[i + 1], c = vals[i + 2], d = vals[i + 3];
        if (a < 0 || b < 0) break;
        uint32_t triple = (static_cast<uint32_t>(a) << 18) |
                          (static_cast<uint32_t>(b) << 12) |
                          (static_cast<uint32_t>(c >= 0 ? c : 0) << 6) |
                          static_cast<uint32_t>(d >= 0 ? d : 0);
        out.push_back(static_cast<char>((triple >> 16) & 0xFF));
        if (c >= 0) out.push_back(static_cast<char>((triple >> 8) & 0xFF));
        if (d >= 0) out.push_back(static_cast<char>(triple & 0xFF));
    }
    return out;
}

} // namespace rift::b64
