#pragma once
#include "rift_hash_common.hpp"
#include "rift_db.hpp"
#include <cstdint>
#include <string>

namespace rift::core {

struct AppConfig {
    std::string company = "Rifit";
    std::string tag = "RIFT";
    std::string output_dir = "out";
    std::string logs_dir = "logs";
    std::string db_file = "out/rift_hash.db";
    bool uppercase_hex = false;
    bool export_json = true;
    bool export_csv  = true;
    bool export_xml  = true;
    bool export_yaml = true;
    bool export_toml = true;
    bool export_b64  = true;
};

struct HashResult {
    bool ok = false;
    std::string error;
    std::string source_label;
    rift::hash::HashBundle bundle;
    uint64_t elapsed_ms = 0;
};

std::string get_exe_dir();
std::string get_project_root(const std::string& exe_dir);
std::string resolve_project_path(const std::string& base_dir, const std::string& rel_or_abs);
std::string format_bytes_human(uintmax_t bytes);
std::string apply_hex_case(const std::string& hex_str, bool uppercase);

AppConfig load_app_config(const std::string& project_root);

HashResult hash_text_unified(const std::string& text, const std::string& label_prefix = "TEXT");
HashResult hash_file_unified(const std::string& file_path, const std::string& label_prefix = "FILE");
HashResult hash_folder_unified(const std::string& folder_path, const std::string& label_prefix = "FOLDER");

bool verify_any_digest(const rift::hash::HashBundle& bundle, const std::string& expected_hex);

std::string build_report_text(const HashResult& res, bool uppercase_hex = false);
std::string build_report_json(const AppConfig& cfg, const HashResult& res);
std::string build_report_csv(const HashResult& res);
std::string build_report_xml(const AppConfig& cfg, const HashResult& res);
std::string build_report_yaml(const AppConfig& cfg, const HashResult& res);
std::string build_report_toml(const AppConfig& cfg, const HashResult& res);
std::string build_report_b64(const HashResult& res, bool uppercase_hex = false);

bool persist_result(const std::string& project_root, const AppConfig& cfg, const HashResult& res, std::string& out_report_path);
size_t get_db_record_count(const std::string& project_root, const AppConfig& cfg);
bool lookup_digest_in_db(const std::string& project_root, const AppConfig& cfg, const std::string& query_hex, rift::db::DbRecord& out_rec);

} // namespace rift::core
