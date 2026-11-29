#pragma once
#include <cstdint>
#include <string>

namespace rift::db {

struct DbRecord {
    std::string tag;
    std::string source;
    uintmax_t bytes = 0;
    std::string crc32;
    std::string fnv1a_64;
    std::string djb2;
    std::string digest;
    uint64_t elapsed_ms = 0;
};

bool append_db_record(const std::string& db_path, const DbRecord& rec);
size_t count_db_records(const std::string& db_path);
bool find_db_record_by_digest(const std::string& db_path, const std::string& digest_query, DbRecord& out_rec);

} // namespace rift::db
