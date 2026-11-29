#include "bash/bash_shell.hpp"
#include "bash/bash_commands.hpp"
#include "rift_core.hpp"
#include "rift_str.hpp"
#include <windows.h>
#include <cctype>
#include <iostream>

namespace rift::bash {

namespace {

bool is_abs_win_or_posix_path(const std::string& p) {
    if (p.empty()) return false;
    if (p[0] == '/' || p[0] == '\\') return true;
    if (p.size() >= 2 && std::isalpha(static_cast<unsigned char>(p[0])) && p[1] == ':') return true;
    return false;
}

} // namespace

std::string resolve_path(const ShellContext& ctx, const std::string& input_path) {
    std::string expanded = expand_vars(ctx, rift::str::trim_ws(input_path));
    if (expanded.empty()) return ctx.cwd;
    if (is_abs_win_or_posix_path(expanded)) {
        return expanded;
    }
    if (!ctx.cwd.empty() && (ctx.cwd.back() == '\\' || ctx.cwd.back() == '/')) {
        return ctx.cwd + expanded;
    }
    return ctx.cwd + "\\" + expanded;
}

std::string expand_vars(const ShellContext& ctx, const std::string& text) {
    std::string out;
    out.reserve(text.size());

    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '$' && i + 1 < text.size()) {
            size_t start = i + 1;
            size_t end = start;
            while (end < text.size() &&
                   (std::isalnum(static_cast<unsigned char>(text[end])) || text[end] == '_')) {
                ++end;
            }
            if (end > start) {
                std::string name = text.substr(start, end - start);
                auto it = ctx.vars.find(name);
                if (it != ctx.vars.end()) {
                    out += it->second;
                } else {
                    char env_buf[1024] = {0};
                    DWORD got = GetEnvironmentVariableA(name.c_str(), env_buf, sizeof(env_buf));
                    if (got > 0 && got < sizeof(env_buf)) {
                        out.append(env_buf, got);
                    }
                }
                i = end - 1;
                continue;
            }
        }
        out.push_back(text[i]);
    }
    return out;
}

void init_shell_context(ShellContext& ctx, const std::string& exe_dir) {
    char cur_buf[MAX_PATH] = {0};
    DWORD n = GetCurrentDirectoryA(MAX_PATH, cur_buf);
    ctx.cwd = (n > 0 && n < MAX_PATH) ? std::string(cur_buf, n) : exe_dir;

    size_t pos = exe_dir.find_last_of("\\/");
    ctx.project_root = (pos != std::string::npos) ? exe_dir.substr(0, pos) : exe_dir;

    ctx.vars["RIFT_CORP"] = "Rifit";
    ctx.vars["RIFT_TAG"]  = "RIFT";
    ctx.vars["RIFT_ROOT"] = ctx.project_root;
    ctx.vars["RIFT_OUT"]  = ctx.project_root + "\\out";
    ctx.vars["RIFT_LOGS"] = ctx.project_root + "\\logs";
    ctx.running = true;
}

void execute_command_line(ShellContext& ctx, const std::string& raw_line) {
    std::string trimmed = rift::str::trim_ws(raw_line);
    if (trimmed.empty() || rift::str::starts_with(trimmed, "#")) return;

    std::vector<std::string> args = tokenize_args(trimmed);
    if (args.empty()) return;

    const std::string& cmd = args[0];

    if (cmd == "exit" || cmd == "quit") {
        ctx.running = false;
        return;
    }
    if (cmd == "help" || cmd == "--help" || cmd == "-h") {
        print_help();
        return;
    }
    if (cmd == "clear") {
        std::cout << "\n\n\n";
        return;
    }
    if (cmd == "pwd") {
        cmd_pwd(ctx);
        return;
    }
    if (cmd == "cd") {
        cmd_cd(ctx, args.size() > 1 ? args[1] : ctx.project_root);
        return;
    }
    if (cmd == "ls") {
        cmd_ls(ctx, args.size() > 1 ? args[1] : ".");
        return;
    }
    if (cmd == "cat") {
        if (args.size() < 2) {
            std::cerr << "rift-bash: cat: missing file operand\n";
            return;
        }
        cmd_cat(ctx, args[1]);
        return;
    }
    if (cmd == "hash") {
        if (args.size() < 2) {
            std::cerr << "rift-bash: hash: missing text operand\n";
            return;
        }
        std::string text;
        for (size_t i = 1; i < args.size(); ++i) {
            if (i > 1) text.push_back(' ');
            text += expand_vars(ctx, args[i]);
        }
        cmd_hash_text(ctx, text);
        return;
    }
    if (cmd == "file") {
        if (args.size() < 2) {
            std::cerr << "rift-bash: file: missing file path\n";
            return;
        }
        cmd_hash_file(ctx, args[1]);
        return;
    }
    if (cmd == "folder") {
        if (args.size() < 2) {
            std::cerr << "rift-bash: folder: missing folder path\n";
            return;
        }
        rift::core::AppConfig cfg = rift::core::load_app_config(ctx.project_root);
        std::string full = resolve_path(ctx, args[1]);
        auto res = rift::core::hash_folder_unified(full, "BASH FOLDER");
        if (!res.ok) {
            std::cerr << "rift-bash: folder: " << res.error << "\n";
            return;
        }
        std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
        return;
    }
    if (cmd == "db") {
        if (args.size() < 2) {
            rift::core::AppConfig cfg = rift::core::load_app_config(ctx.project_root);
            std::cout << "DB total records: " << rift::core::get_db_record_count(ctx.project_root, cfg) << "\n";
            return;
        }
        rift::core::AppConfig cfg = rift::core::load_app_config(ctx.project_root);
        rift::db::DbRecord found;
        if (rift::core::lookup_digest_in_db(ctx.project_root, cfg, expand_vars(ctx, args[1]), found)) {
            std::cout << "FOUND in DB:\n"
                      << "  Source : " << found.source << "\n"
                      << "  Bytes  : " << found.bytes << "\n"
                      << "  CRC32  : " << found.crc32 << "\n"
                      << "  FNV1A  : " << found.fnv1a_64 << "\n"
                      << "  DJB2   : " << found.djb2 << "\n"
                      << "  Digest : " << found.digest << "\n";
        } else {
            std::cout << "NOT FOUND in DB\n";
        }
        return;
    }
    if (cmd == "check") {
        if (args.size() < 3) {
            std::cerr << "rift-bash: check: usage: check <actual_hex> <expected_hex>\n";
            return;
        }
        cmd_check_hex(expand_vars(ctx, args[1]), expand_vars(ctx, args[2]));
        return;
    }
    if (cmd == "save") {
        cmd_save_last(ctx, args.size() > 1 ? expand_vars(ctx, args[1]) : "RIFT_BASH_SESSION");
        return;
    }
    if (cmd == "export" || cmd == "set") {
        if (args.size() < 2) {
            std::cerr << "rift-bash: " << cmd << ": usage: " << cmd << " KEY=VALUE\n";
            return;
        }
        std::string expr;
        for (size_t i = 1; i < args.size(); ++i) {
            if (i > 1) expr.push_back(' ');
            expr += args[i];
        }
        cmd_set_var(ctx, expr);
        return;
    }
    if (cmd == "env") {
        cmd_env(ctx);
        return;
    }
    if (cmd == "gui" || cmd == "cli" || cmd == "cmdtool") {
        cmd_launch_tool(ctx, cmd);
        return;
    }

    std::cerr << "rift-bash: " << cmd << ": command not found (type 'help')\n";
}

void run_interactive_shell(ShellContext& ctx) {
    std::cout << "Rifit Native Bash Shell [RIFT] - standalone mode (no cmd.exe wrapper)\n"
              << "Type 'help' for built-in commands or 'exit' to quit.\n\n";

    std::string line;
    while (ctx.running) {
        std::cout << "rift:" << ctx.cwd << "$ ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        execute_command_line(ctx, line);
    }
}

} // namespace rift::bash
