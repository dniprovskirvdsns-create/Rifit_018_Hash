#include "rift_db.hpp"
#include "rift_str.hpp"
#include <fstream>
#include <sstream>
#include <vector>

namespace rift::db {

namespace {

std::string sanitize_field(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '\r' || c == '\n' || c == '|') {
            out.push_back(' ');
        } else {
            out.push_back(c);
        }
    }
    return out;
}

std::vector<std::string> split_pipe(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, '|')) {
        parts.push_back(item);
    }
    return parts;
}

} // namespace

bool append_db_record(const std::string& db_path, const DbRecord& rec) {
    std::ofstream ofs(db_path, std::ios::app | std::ios::binary);
    if (!ofs) return false;

    ofs << "RIFTDB|"
        << sanitize_field(rec.tag) << "|"
        << sanitize_field(rec.source) << "|"
        << rec.bytes << "|"
        << sanitize_field(rec.crc32) << "|"
        << sanitize_field(rec.fnv1a_64) << "|"
        << sanitize_field(rec.djb2) << "|"
        << sanitize_field(rec.digest) << "|"
        << rec.elapsed_ms << "\n";
    return static_cast<bool>(ofs);
}

size_t count_db_records(const std::string& db_path) {
    std::ifstream ifs(db_path, std::ios::binary);
    if (!ifs) return 0;

    size_t count = 0;
    std::string line;
    while (std::getline(ifs, line)) {
        if (rift::str::starts_with(line, "RIFTDB|")) {
            ++count;
        }
    }
    return count;
}

bool find_db_record_by_digest(const std::string& db_path, const std::string& digest_query, DbRecord& out_rec) {
    std::ifstream ifs(db_path, std::ios::binary);
    if (!ifs) return false;

    std::string q = rift::str::to_lower(rift::str::trim_ws(digest_query));
    if (q.empty()) return false;

    std::string line;
    while (std::getline(ifs, line)) {
        if (!rift::str::starts_with(line, "RIFTDB|")) continue;
        auto p = split_pipe(line);
        if (p.size() < 9) continue;

        std::string crc_l = rift::str::to_lower(p[4]);
        std::string fnv_l = rift::str::to_lower(p[5]);
        std::string djb_l = rift::str::to_lower(p[6]);
        std::string dig_l = rift::str::to_lower(p[7]);

        if (crc_l == q || fnv_l == q || djb_l == q || dig_l == q) {
            out_rec.tag        = p[1];
            out_rec.source     = p[2];
            out_rec.bytes      = static_cast<uintmax_t>(std::strtoull(p[3].c_str(), nullptr, 10));
            out_rec.crc32      = p[4];
            out_rec.fnv1a_64   = p[5];
            out_rec.djb2       = p[6];
            out_rec.digest     = p[7];
            out_rec.elapsed_ms = static_cast<uint64_t>(std::strtoull(p[8].c_str(), nullptr, 10));
            return true;
        }
    }
    return false;
}

} // namespace rift::db
