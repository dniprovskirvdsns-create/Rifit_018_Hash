#include "rift_core.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string root = rift::core::get_project_root(rift::core::get_exe_dir());
    rift::core::AppConfig cfg = rift::core::load_app_config(root);

    std::string mode = (argc > 1) ? argv[1] : "text";
    std::string arg2 = (argc > 2) ? argv[2] : "Rifit RIFT";

    rift::core::HashResult res;
    if (mode == "--file" || mode == "-f") {
        std::string full = rift::core::resolve_project_path(root, arg2);
        res = rift::core::hash_file_unified(full, "CLI FILE");
    } else if (mode == "--folder" || mode == "-d") {
        std::string full = rift::core::resolve_project_path(root, arg2);
        res = rift::core::hash_folder_unified(full, "CLI FOLDER");
    } else {
        std::string text = (mode == "--text" || mode == "-t") ? arg2 : mode;
        res = rift::core::hash_text_unified(text, "CLI TEXT");
    }

    if (!res.ok) {
        std::cerr << rift::core::build_report_text(res, cfg.uppercase_hex);
        return 1;
    }

    std::string saved;
    rift::core::persist_result(root, cfg, res, saved);
    std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
    return 0;
}
