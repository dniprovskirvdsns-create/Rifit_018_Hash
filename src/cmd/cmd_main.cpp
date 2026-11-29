#include "rift_core.hpp"
#include "rift_str.hpp"
#include <iostream>
#include <string>

namespace {

void print_cmd_help() {
    std::cout
        << "Rifit Hash CMD Shell [RIFT]\n"
        << "Commands:\n"
        << "  HASH <text>                 - calculate hashes for text\n"
        << "  FILE <path>                 - calculate hashes for file\n"
        << "  FOLDER <path>               - calculate hashes for folder\n"
        << "  VERIFY <actual> <expected>  - compare two hex hashes\n"
        << "  DBCOUNT                     - print records count in .db\n"
        << "  CLS                         - print separator line\n"
        << "  HELP                        - show this help\n"
        << "  EXIT                        - quit CMD mode\n";
}

void run_cmd_line(const std::string& root, const rift::core::AppConfig& cfg, const std::string& raw_line) {
    std::string line = rift::str::trim_ws(raw_line);
    if (line.empty()) return;

    std::string upper = rift::str::to_lower(line);
    for (char& ch : upper) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }

    if (upper == "HELP" || upper == "/?") {
        print_cmd_help();
        return;
    }
    if (upper == "DBCOUNT") {
        std::cout << "DB records: " << rift::core::get_db_record_count(root, cfg) << "\n";
        return;
    }
    if (upper == "CLS") {
        std::cout << "\n----------------------------------------\n";
        return;
    }
    if (rift::str::starts_with(upper, "HASH ")) {
        std::string text = line.substr(5);
        auto res = rift::core::hash_text_unified(text, "CMD TEXT");
        std::string saved;
        rift::core::persist_result(root, cfg, res, saved);
        std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
        return;
    }
    if (rift::str::starts_with(upper, "FILE ")) {
        std::string full = rift::core::resolve_project_path(root, line.substr(5));
        auto res = rift::core::hash_file_unified(full, "CMD FILE");
        if (!res.ok) {
            std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
            return;
        }
        std::string saved;
        rift::core::persist_result(root, cfg, res, saved);
        std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
        return;
    }
    if (rift::str::starts_with(upper, "FOLDER ")) {
        std::string full = rift::core::resolve_project_path(root, line.substr(7));
        auto res = rift::core::hash_folder_unified(full, "CMD FOLDER");
        if (!res.ok) {
            std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
            return;
        }
        std::string saved;
        rift::core::persist_result(root, cfg, res, saved);
        std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
        return;
    }
    if (rift::str::starts_with(upper, "VERIFY ")) {
        std::string rest = rift::str::trim_ws(line.substr(7));
        size_t sp = rest.find(' ');
        if (sp == std::string::npos) {
            std::cout << "Usage: VERIFY <actual_hex> <expected_hex>\n";
            return;
        }
        std::string actual = rest.substr(0, sp);
        std::string expected = rift::str::trim_ws(rest.substr(sp + 1));
        rift::hash::HashBundle dummy;
        dummy.digest_tag = actual;
        bool ok = rift::core::verify_any_digest(dummy, expected);
        std::cout << (ok ? "RESULT: MATCH\n" : "RESULT: MISMATCH\n");
        return;
    }

    std::cout << "'" << line << "' is not recognized as an internal command. Type HELP.\n";
}

} // namespace

int main(int argc, char* argv[]) {
    std::string root = rift::core::get_project_root(rift::core::get_exe_dir());
    rift::core::AppConfig cfg = rift::core::load_app_config(root);

    if (argc > 1) {
        std::string combined;
        for (int i = 1; i < argc; ++i) {
            if (i > 1) combined.push_back(' ');
            combined += argv[i];
        }
        run_cmd_line(root, cfg, combined);
        return 0;
    }

    std::cout << "Rifit Windows Command Processor [Version RIFT-CMD 1.2]\n"
              << "(c) " << cfg.company << " (" << cfg.tag << "). Type HELP or EXIT.\n\n";

    std::string line;
    while (true) {
        std::cout << cfg.tag << "\\CMD> ";
        if (!std::getline(std::cin, line)) break;
        std::string trimmed = rift::str::trim_ws(line);
        if (trimmed == "exit" || trimmed == "EXIT") break;
        run_cmd_line(root, cfg, line);
    }
    return 0;
}
