#include "output/report_io.hpp"
#include <cstdio>
#include <fstream>
#include <sstream>

namespace rift::output {

std::string format_report(const std::string& source_label, const rift::hash::HashBundle& h) {
    char c_buf[16], f_buf[24], d_buf[16];
    std::snprintf(c_buf, sizeof(c_buf), "%08x", h.crc32);
    std::snprintf(f_buf, sizeof(f_buf), "%016llx", static_cast<unsigned long long>(h.fnv1a));
    std::snprintf(d_buf, sizeof(d_buf), "%08x", h.djb2);

    std::ostringstream oss;
    oss << "Source     : " << source_label << "\r\n"
        << "Bytes      : " << h.byte_count << "\r\n"
        << "CRC32      : " << c_buf << "\r\n"
        << "FNV1A-64   : " << f_buf << "\r\n"
        << "DJB2       : " << d_buf << "\r\n"
        << "RIFT-DIGEST: " << h.digest_tag << "\r\n";
    return oss.str();
}

bool save_report_and_log(const std::string& root_dir, const std::string& source_label, const rift::hash::HashBundle& h, std::string& saved_report_path) {
    std::string report_txt = format_report(source_label, h);
    saved_report_path = root_dir + "\\out\\last_hash_report.txt";
    std::string log_path = root_dir + "\\logs\\rift_hash.log";

    std::ofstream ofs(saved_report_path, std::ios::binary);
    if (!ofs) {
        return false;
    }
    ofs.write(report_txt.data(), static_cast<std::streamsize>(report_txt.size()));
    ofs.close();

    std::ofstream lfs(log_path, std::ios::app | std::ios::binary);
    if (lfs) {
        lfs << "[RIFT] " << source_label << " | bytes=" << h.byte_count << " | crc32=" << std::hex << h.crc32 << std::dec << "\n";
    }
    return true;
}

} // namespace rift::output
