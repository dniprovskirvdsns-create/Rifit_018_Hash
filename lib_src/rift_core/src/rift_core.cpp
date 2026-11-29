#include "rift_core.hpp"
#include "io/file_hasher.hpp"
#include "output/report_io.hpp"
#include "crypto_digest.hpp"
#include "rift_xml.hpp"
#include "rift_yaml.hpp"
#include "rift_toml.hpp"
#include "rift_b64.hpp"
#include "rift_db.hpp"
#include "rift_cfg.hpp"
#include "rift_str.hpp"
#include "rift_time.hpp"
#include "rift_audit.hpp"
#include <windows.h>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <sstream>

namespace rift::core {

namespace {

bool is_abs_path(const std::string& p) {
    if (p.empty()) return false;
    if (p[0] == '/' || p[0] == '\\') return true;
    if (p.size() >= 2 && std::isalpha(static_cast<unsigned char>(p[0])) && p[1] == ':') return true;
    return false;
}

std::string normalize_slashes(const std::string& p) {
    std::string out = p;
    for (char& c : out) {
        if (c == '/') c = '\\';
    }
    return out;
}

bool parse_bool_flag(const std::string& val, bool fallback) {
    std::string low = rift::str::to_lower(rift::str::trim_ws(val));
    if (low == "1" || low == "true" || low == "yes" || low == "on") return true;
    if (low == "0" || low == "false" || low == "no" || low == "off") return false;
    return fallback;
}

std::string json_escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '"':  out += "\\\""; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned int>(static_cast<unsigned char>(c)));
                    out += buf;
                } else {
                    out.push_back(c);
                }
                break;
        }
    }
    return out;
}

std::string csv_escape(const std::string& s) {
    std::string out = "\"";
    for (char c : s) {
        if (c == '"') out += "\"\"";
        else out.push_back(c);
    }
    out.push_back('"');
    return out;
}

void finalize_bundle(rift::hash::HashBundle& b) {
    b.digest_tag = rift::crypto::make_digest_hex(b.crc32, b.fnv1a, b.djb2);
}

void write_file_bytes(const std::string& path, const std::string& content) {
    std::ofstream ofs(path, std::ios::binary);
    if (ofs) {
        ofs.write(content.data(), static_cast<std::streamsize>(content.size()));
    }
}

} // namespace

std::string get_exe_dir() {
    char buf[MAX_PATH] = {0};
    DWORD n = GetModuleFileNameA(nullptr, buf, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return ".";
    std::string s(buf, n);
    size_t pos = s.find_last_of("\\/");
    return (pos != std::string::npos) ? s.substr(0, pos) : std::string(".");
}

std::string get_project_root(const std::string& exe_dir) {
    size_t pos = exe_dir.find_last_of("\\/");
    return (pos != std::string::npos) ? exe_dir.substr(0, pos) : exe_dir;
}

std::string resolve_project_path(const std::string& base_dir, const std::string& rel_or_abs) {
    std::string cleaned = normalize_slashes(rift::str::trim_ws(rel_or_abs));
    if (cleaned.empty()) return normalize_slashes(base_dir);
    if (is_abs_path(cleaned)) return cleaned;
    std::string b = normalize_slashes(base_dir);
    if (!b.empty() && b.back() == '\\') {
        return b + cleaned;
    }
    return b + "\\" + cleaned;
}

std::string format_bytes_human(uintmax_t bytes) {
    const char* units[] = {"B", "KB", "MB", "GB", "TB"};
    double val = static_cast<double>(bytes);
    int idx = 0;
    while (val >= 1024.0 && idx < 4) {
        val /= 1024.0;
        ++idx;
    }
    char buf[64];
    if (idx == 0) {
        std::snprintf(buf, sizeof(buf), "%llu B", static_cast<unsigned long long>(bytes));
    } else {
        std::snprintf(buf, sizeof(buf), "%.2f %s (%llu B)", val, units[idx], static_cast<unsigned long long>(bytes));
    }
    return std::string(buf);
}

std::string apply_hex_case(const std::string& hex_str, bool uppercase) {
    std::string out = hex_str;
    for (char& c : out) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (std::isxdigit(uc)) {
            c = static_cast<char>(uppercase ? std::toupper(uc) : std::tolower(uc));
        }
    }
    return out;
}

AppConfig load_app_config(const std::string& project_root) {
    AppConfig cfg;
    std::string ini_path = resolve_project_path(project_root, "config\\rift_hash.ini");
    cfg.company       = rift::cfg::read_ini_value(ini_path, "company", "Rifit");
    cfg.tag           = rift::cfg::read_ini_value(ini_path, "tag", "RIFT");
    cfg.output_dir    = rift::cfg::read_ini_value(ini_path, "output_dir", "out");
    cfg.logs_dir      = rift::cfg::read_ini_value(ini_path, "logs_dir", "logs");
    cfg.db_file       = rift::cfg::read_ini_value(ini_path, "db_file", "out/rift_hash.db");
    cfg.uppercase_hex = parse_bool_flag(rift::cfg::read_ini_value(ini_path, "uppercase_hex", "0"), false);
    cfg.export_json   = parse_bool_flag(rift::cfg::read_ini_value(ini_path, "export_json", "1"), true);
    cfg.export_csv    = parse_bool_flag(rift::cfg::read_ini_value(ini_path, "export_csv", "1"), true);
    cfg.export_xml    = parse_bool_flag(rift::cfg::read_ini_value(ini_path, "export_xml", "1"), true);
    cfg.export_yaml   = parse_bool_flag(rift::cfg::read_ini_value(ini_path, "export_yaml", "1"), true);
    cfg.export_toml   = parse_bool_flag(rift::cfg::read_ini_value(ini_path, "export_toml", "1"), true);
    cfg.export_b64    = parse_bool_flag(rift::cfg::read_ini_value(ini_path, "export_b64", "1"), true);
    return cfg;
}

HashResult hash_text_unified(const std::string& text, const std::string& label_prefix) {
    HashResult res;
    uint64_t t0 = rift::time::steady_ms();
    res.bundle = rift::hash::compute_bytes(reinterpret_cast<const uint8_t*>(text.data()), text.size());
    finalize_bundle(res.bundle);
    res.elapsed_ms = rift::time::steady_ms() - t0;
    res.source_label = label_prefix + ": " + text;
    res.ok = true;
    return res;
}

HashResult hash_file_unified(const std::string& file_path, const std::string& label_prefix) {
    HashResult res;
    std::string cleaned = normalize_slashes(rift::str::trim_ws(file_path));
    if (cleaned.empty()) {
        res.ok = false;
        res.error = "File path is empty";
        res.source_label = label_prefix + ": <empty>";
        return res;
    }

    DWORD attrs = GetFileAttributesA(cleaned.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        res.ok = false;
        res.error = "File not found: " + cleaned;
        res.source_label = label_prefix + ": " + cleaned;
        return res;
    }
    if ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        res.ok = false;
        res.error = "Path is a directory, not a file: " + cleaned;
        res.source_label = label_prefix + ": " + cleaned;
        return res;
    }

    std::string err;
    uint64_t t0 = rift::time::steady_ms();
    if (!rift::io::hash_file_path(cleaned, res.bundle, err)) {
        res.ok = false;
        res.error = err;
        res.source_label = label_prefix + ": " + cleaned;
        return res;
    }
    finalize_bundle(res.bundle);
    res.elapsed_ms = rift::time::steady_ms() - t0;
    res.source_label = label_prefix + ": " + cleaned;
    res.ok = true;
    return res;
}

HashResult hash_folder_unified(const std::string& folder_path, const std::string& label_prefix) {
    HashResult res;
    uint64_t t0 = rift::time::steady_ms();

    std::string base = normalize_slashes(rift::str::trim_ws(folder_path));
    while (!base.empty() && base.back() == '\\') {
        base.pop_back();
    }
    if (base.empty()) {
        res.ok = false;
        res.error = "Empty folder path";
        return res;
    }

    DWORD attrs = GetFileAttributesA(base.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0) {
        res.ok = false;
        res.error = "Folder does not exist: " + base;
        res.source_label = label_prefix + ": " + base;
        return res;
    }

    std::string pattern = base + "\\*";
    WIN32_FIND_DATAA ffd{};
    HANDLE hFind = FindFirstFileA(pattern.c_str(), &ffd);
    if (hFind == INVALID_HANDLE_VALUE) {
        res.ok = false;
        res.error = "Cannot open folder: " + base;
        return res;
    }

    uint32_t agg_crc = 0xFFFFFFFFu;
    uint64_t agg_fnv = 14695981039346656037ULL;
    uint32_t agg_djb = 5381u;
    uintmax_t total_bytes = 0;
    uintmax_t file_count = 0;

    do {
        const char* name = ffd.cFileName;
        if (std::string(name) == "." || std::string(name) == "..") continue;
        if ((ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) continue;

        std::string full_file = base + "\\" + name;
        rift::hash::HashBundle fb;
        std::string ferr;
        if (rift::io::hash_file_path(full_file, fb, ferr)) {
            ++file_count;
            total_bytes += fb.byte_count;

            std::string rec = std::string(name) + ":" + std::to_string(fb.byte_count) + ":" + std::to_string(fb.fnv1a);
            for (unsigned char c : rec) {
                agg_fnv ^= static_cast<uint64_t>(c);
                agg_fnv *= 1099511628211ULL;
                agg_djb = ((agg_djb << 5) + agg_djb) + static_cast<uint32_t>(c);
                agg_crc ^= c;
                for (int bit = 0; bit < 8; ++bit) {
                    uint32_t mask = -(agg_crc & 1u);
                    agg_crc = (agg_crc >> 1) ^ (0xEDB88320u & mask);
                }
            }
        }
    } while (FindNextFileA(hFind, &ffd) != 0);

    FindClose(hFind);

    res.bundle.byte_count = total_bytes;
    res.bundle.crc32 = ~agg_crc;
    res.bundle.fnv1a = agg_fnv;
    res.bundle.djb2  = agg_djb;
    finalize_bundle(res.bundle);

    res.elapsed_ms = rift::time::steady_ms() - t0;
    res.source_label = label_prefix + " (" + std::to_string(file_count) + " files): " + base;
    res.ok = true;
    return res;
}

bool verify_any_digest(const rift::hash::HashBundle& bundle, const std::string& expected_hex) {
    char crc_buf[16], fnv_buf[24], djb_buf[16];
    std::snprintf(crc_buf, sizeof(crc_buf), "%08x", bundle.crc32);
    std::snprintf(fnv_buf, sizeof(fnv_buf), "%016llx", static_cast<unsigned long long>(bundle.fnv1a));
    std::snprintf(djb_buf, sizeof(djb_buf), "%08x", bundle.djb2);

    return rift::crypto::verify_hex_equal(crc_buf, expected_hex) ||
           rift::crypto::verify_hex_equal(fnv_buf, expected_hex) ||
           rift::crypto::verify_hex_equal(djb_buf, expected_hex) ||
           rift::crypto::verify_hex_equal(bundle.digest_tag, expected_hex);
}

std::string build_report_text(const HashResult& res, bool uppercase_hex) {
    if (!res.ok) {
        return "ERROR: " + res.error + "\r\n";
    }
    std::string raw = rift::output::format_report(res.source_label, res.bundle);
    std::ostringstream oss;
    oss << apply_hex_case(raw, uppercase_hex)
        << "Size       : " << format_bytes_human(res.bundle.byte_count) << "\r\n"
        << "Elapsed    : " << rift::time::format_ms(res.elapsed_ms) << "\r\n";
    return oss.str();
}

std::string build_report_json(const AppConfig& cfg, const HashResult& res) {
    char c_buf[16], f_buf[24], d_buf[16];
    std::snprintf(c_buf, sizeof(c_buf), "%08x", res.bundle.crc32);
    std::snprintf(f_buf, sizeof(f_buf), "%016llx", static_cast<unsigned long long>(res.bundle.fnv1a));
    std::snprintf(d_buf, sizeof(d_buf), "%08x", res.bundle.djb2);

    std::string c_str = apply_hex_case(c_buf, cfg.uppercase_hex);
    std::string f_str = apply_hex_case(f_buf, cfg.uppercase_hex);
    std::string d_str = apply_hex_case(d_buf, cfg.uppercase_hex);
    std::string tag_str = apply_hex_case(res.bundle.digest_tag, cfg.uppercase_hex);

    std::ostringstream oss;
    oss << "{\n"
        << "  \"company\": \"" << json_escape(cfg.company) << "\",\n"
        << "  \"tag\": \"" << json_escape(cfg.tag) << "\",\n"
        << "  \"source\": \"" << json_escape(res.source_label) << "\",\n"
        << "  \"bytes\": " << res.bundle.byte_count << ",\n"
        << "  \"crc32\": \"" << c_str << "\",\n"
        << "  \"fnv1a_64\": \"" << f_str << "\",\n"
        << "  \"djb2\": \"" << d_str << "\",\n"
        << "  \"rift_digest\": \"" << json_escape(tag_str) << "\",\n"
        << "  \"elapsed_ms\": " << res.elapsed_ms << "\n"
        << "}\n";
    return oss.str();
}

std::string build_report_csv(const HashResult& res) {
    char c_buf[16], f_buf[24], d_buf[16];
    std::snprintf(c_buf, sizeof(c_buf), "%08x", res.bundle.crc32);
    std::snprintf(f_buf, sizeof(f_buf), "%016llx", static_cast<unsigned long long>(res.bundle.fnv1a));
    std::snprintf(d_buf, sizeof(d_buf), "%08x", res.bundle.djb2);

    std::ostringstream oss;
    oss << "source,bytes,crc32,fnv1a_64,djb2,rift_digest,elapsed_ms\r\n"
        << csv_escape(res.source_label) << ","
        << res.bundle.byte_count << ","
        << c_buf << ","
        << f_buf << ","
        << d_buf << ","
        << csv_escape(res.bundle.digest_tag) << ","
        << res.elapsed_ms << "\r\n";
    return oss.str();
}

std::string build_report_xml(const AppConfig& cfg, const HashResult& res) {
    char c_buf[16], f_buf[24], d_buf[16];
    std::snprintf(c_buf, sizeof(c_buf), "%08x", res.bundle.crc32);
    std::snprintf(f_buf, sizeof(f_buf), "%016llx", static_cast<unsigned long long>(res.bundle.fnv1a));
    std::snprintf(d_buf, sizeof(d_buf), "%08x", res.bundle.djb2);

    rift::xml::XmlReportData xd;
    xd.company = cfg.company;
    xd.tag = cfg.tag;
    xd.source = res.source_label;
    xd.bytes = res.bundle.byte_count;
    xd.crc32 = apply_hex_case(c_buf, cfg.uppercase_hex);
    xd.fnv1a_64 = apply_hex_case(f_buf, cfg.uppercase_hex);
    xd.djb2 = apply_hex_case(d_buf, cfg.uppercase_hex);
    xd.digest = apply_hex_case(res.bundle.digest_tag, cfg.uppercase_hex);
    xd.elapsed_ms = res.elapsed_ms;
    return rift::xml::build_xml_report(xd);
}

std::string build_report_yaml(const AppConfig& cfg, const HashResult& res) {
    char c_buf[16], f_buf[24], d_buf[16];
    std::snprintf(c_buf, sizeof(c_buf), "%08x", res.bundle.crc32);
    std::snprintf(f_buf, sizeof(f_buf), "%016llx", static_cast<unsigned long long>(res.bundle.fnv1a));
    std::snprintf(d_buf, sizeof(d_buf), "%08x", res.bundle.djb2);

    rift::yaml::YamlReportData yd;
    yd.company = cfg.company;
    yd.tag = cfg.tag;
    yd.source = res.source_label;
    yd.bytes = res.bundle.byte_count;
    yd.crc32 = apply_hex_case(c_buf, cfg.uppercase_hex);
    yd.fnv1a_64 = apply_hex_case(f_buf, cfg.uppercase_hex);
    yd.djb2 = apply_hex_case(d_buf, cfg.uppercase_hex);
    yd.digest = apply_hex_case(res.bundle.digest_tag, cfg.uppercase_hex);
    yd.elapsed_ms = res.elapsed_ms;
    return rift::yaml::build_yaml_report(yd);
}

std::string build_report_toml(const AppConfig& cfg, const HashResult& res) {
    char c_buf[16], f_buf[24], d_buf[16];
    std::snprintf(c_buf, sizeof(c_buf), "%08x", res.bundle.crc32);
    std::snprintf(f_buf, sizeof(f_buf), "%016llx", static_cast<unsigned long long>(res.bundle.fnv1a));
    std::snprintf(d_buf, sizeof(d_buf), "%08x", res.bundle.djb2);

    rift::toml::TomlReportData td;
    td.company = cfg.company;
    td.tag = cfg.tag;
    td.source = res.source_label;
    td.bytes = res.bundle.byte_count;
    td.crc32 = apply_hex_case(c_buf, cfg.uppercase_hex);
    td.fnv1a_64 = apply_hex_case(f_buf, cfg.uppercase_hex);
    td.djb2 = apply_hex_case(d_buf, cfg.uppercase_hex);
    td.digest = apply_hex_case(res.bundle.digest_tag, cfg.uppercase_hex);
    td.elapsed_ms = res.elapsed_ms;
    return rift::toml::build_toml_report(td);
}

std::string build_report_b64(const HashResult& res, bool uppercase_hex) {
    std::string plain = build_report_text(res, uppercase_hex);
    return rift::b64::encode_base64(reinterpret_cast<const uint8_t*>(plain.data()), plain.size()) + "\n";
}

bool persist_result(const std::string& project_root, const AppConfig& cfg, const HashResult& res, std::string& out_report_path) {
    if (!res.ok) return false;

    std::string out_dir_abs = resolve_project_path(project_root, cfg.output_dir);
    std::string logs_dir_abs = resolve_project_path(project_root, cfg.logs_dir);
    CreateDirectoryA(out_dir_abs.c_str(), nullptr);
    CreateDirectoryA(logs_dir_abs.c_str(), nullptr);

    out_report_path = out_dir_abs + "\\last_hash_report.txt";
    std::string report_str = build_report_text(res, cfg.uppercase_hex);
    std::ofstream ofs(out_report_path, std::ios::binary);
    if (!ofs) return false;
    ofs.write(report_str.data(), static_cast<std::streamsize>(report_str.size()));
    ofs.close();

    if (cfg.export_json) {
        write_file_bytes(out_dir_abs + "\\last_hash_report.json", build_report_json(cfg, res));
    }
    if (cfg.export_csv) {
        write_file_bytes(out_dir_abs + "\\last_hash_report.csv", build_report_csv(res));
    }
    if (cfg.export_xml) {
        write_file_bytes(out_dir_abs + "\\last_hash_report.xml", build_report_xml(cfg, res));
    }
    if (cfg.export_yaml) {
        write_file_bytes(out_dir_abs + "\\last_hash_report.yaml", build_report_yaml(cfg, res));
    }
    if (cfg.export_toml) {
        write_file_bytes(out_dir_abs + "\\last_hash_report.toml", build_report_toml(cfg, res));
    }
    if (cfg.export_b64) {
        write_file_bytes(out_dir_abs + "\\last_hash_report.b64", build_report_b64(res, cfg.uppercase_hex));
    }

    char c_buf[16], f_buf[24], d_buf[16];
    std::snprintf(c_buf, sizeof(c_buf), "%08x", res.bundle.crc32);
    std::snprintf(f_buf, sizeof(f_buf), "%016llx", static_cast<unsigned long long>(res.bundle.fnv1a));
    std::snprintf(d_buf, sizeof(d_buf), "%08x", res.bundle.djb2);

    rift::db::DbRecord rec;
    rec.tag = cfg.tag;
    rec.source = res.source_label;
    rec.bytes = res.bundle.byte_count;
    rec.crc32 = apply_hex_case(c_buf, cfg.uppercase_hex);
    rec.fnv1a_64 = apply_hex_case(f_buf, cfg.uppercase_hex);
    rec.djb2 = apply_hex_case(d_buf, cfg.uppercase_hex);
    rec.digest = apply_hex_case(res.bundle.digest_tag, cfg.uppercase_hex);
    rec.elapsed_ms = res.elapsed_ms;

    std::string db_abs = resolve_project_path(project_root, cfg.db_file);
    rift::db::append_db_record(db_abs, rec);

    std::string log_file = logs_dir_abs + "\\rift_hash.log";
    std::string line = "[" + cfg.tag + "] " + res.source_label +
                       " | bytes=" + std::to_string(res.bundle.byte_count) +
                       " | crc32=" + rec.crc32 +
                       " | db=" + db_abs +
                       " | time=" + rift::time::format_ms(res.elapsed_ms);
    rift::audit::write_audit_line(log_file, line);
    return true;
}

size_t get_db_record_count(const std::string& project_root, const AppConfig& cfg) {
    std::string db_abs = resolve_project_path(project_root, cfg.db_file);
    return rift::db::count_db_records(db_abs);
}

bool lookup_digest_in_db(const std::string& project_root, const AppConfig& cfg, const std::string& query_hex, rift::db::DbRecord& out_rec) {
    std::string db_abs = resolve_project_path(project_root, cfg.db_file);
    return rift::db::find_db_record_by_digest(db_abs, query_hex, out_rec);
}

} // namespace rift::core
