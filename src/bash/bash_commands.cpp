#include "bash/bash_commands.hpp"
#include "rift_core.hpp"
#include "rift_str.hpp"
#include <windows.h>
#include <fstream>
#include <iostream>

namespace rift::bash {

namespace {
rift::core::HashResult g_last_res;
bool g_has_last = false;
} // namespace

std::vector<std::string> tokenize_args(const std::string& line) {
    std::vector<std::string> tokens;
    std::string cur;
    bool in_quotes = false;
    char quote_char = '\0';

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (!in_quotes && (c == '"' || c == '\'')) {
            in_quotes = true;
            quote_char = c;
        } else if (in_quotes && c == quote_char) {
            in_quotes = false;
            quote_char = '\0';
        } else if (!in_quotes && (c == ' ' || c == '\t')) {
            if (!cur.empty()) {
                tokens.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) {
        tokens.push_back(cur);
    }
    return tokens;
}

void print_help() {
    std::cout
        << "Rifit Native Bash [RIFT] - Built-in Commands:\n"
        << "  hash <text>           calculate hashes for text (supports $VARS)\n"
        << "  file <path>           calculate hashes for a file\n"
        << "  folder <path>         calculate hashes for a folder\n"
        << "  check <hex1> <hex2>   compare two hex digests (0=match, 1=mismatch)\n"
        << "  db <hex>              search hash/digest in out/rift_hash.db\n"
        << "  save [label]          save last hash report to out/ and log\n"
        << "  pwd                   print current working directory\n"
        << "  cd <dir>              change current directory\n"
        << "  ls [dir]              list files and folders in directory\n"
        << "  cat <file>            print text file contents\n"
        << "  export KEY=VALUE      set session variable\n"
        << "  env                   show session variables\n"
        << "  gui | cli | cmdtool   launch Rifit companion binaries directly\n"
        << "  clear                 print blank separator lines\n"
        << "  help                  show this help\n"
        << "  exit                  exit rift_hash_bash\n";
}

void cmd_hash_text(ShellContext& ctx, const std::string& text) {
    rift::core::AppConfig cfg = rift::core::load_app_config(ctx.project_root);
    auto res = rift::core::hash_text_unified(text, "BASH TEXT");
    g_last_res = res;
    g_has_last = res.ok;
    ctx.last_digest = res.bundle.digest_tag;
    ctx.vars["LAST_DIGEST"] = res.bundle.digest_tag;
    std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
}

void cmd_hash_file(ShellContext& ctx, const std::string& raw_path) {
    rift::core::AppConfig cfg = rift::core::load_app_config(ctx.project_root);
    std::string full_path = resolve_path(ctx, raw_path);
    auto res = rift::core::hash_file_unified(full_path, "BASH FILE");
    if (!res.ok) {
        std::cerr << "rift-bash: file: " << res.error << "\n";
        return;
    }
    g_last_res = res;
    g_has_last = true;
    ctx.last_digest = res.bundle.digest_tag;
    ctx.vars["LAST_DIGEST"] = res.bundle.digest_tag;
    std::cout << rift::core::build_report_text(res, cfg.uppercase_hex);
}

void cmd_check_hex(const std::string& actual, const std::string& expected) {
    rift::hash::HashBundle dummy;
    dummy.digest_tag = actual;
    bool ok = rift::core::verify_any_digest(dummy, expected);
    std::cout << (ok ? "0 (MATCH)\n" : "1 (MISMATCH)\n");
}

void cmd_save_last(ShellContext& ctx, const std::string& label) {
    if (!g_has_last || !g_last_res.ok) {
        std::cerr << "rift-bash: save: run 'hash' or 'file' first\n";
        return;
    }
    rift::core::AppConfig cfg = rift::core::load_app_config(ctx.project_root);
    rift::core::HashResult tagged = g_last_res;
    tagged.source_label = label + " (" + g_last_res.source_label + ")";
    std::string saved_path;
    if (rift::core::persist_result(ctx.project_root, cfg, tagged, saved_path)) {
        std::cout << "Saved report: " << saved_path << " (DB records: "
                  << rift::core::get_db_record_count(ctx.project_root, cfg) << ")\n";
    } else {
        std::cerr << "rift-bash: save: failed to write report\n";
    }
}

void cmd_pwd(const ShellContext& ctx) {
    std::cout << ctx.cwd << "\n";
}

void cmd_cd(ShellContext& ctx, const std::string& raw_target) {
    std::string target = resolve_path(ctx, raw_target);
    if (SetCurrentDirectoryA(target.c_str())) {
        char buf[MAX_PATH] = {0};
        DWORD n = GetCurrentDirectoryA(MAX_PATH, buf);
        ctx.cwd = (n > 0 && n < MAX_PATH) ? std::string(buf, n) : target;
    } else {
        std::cerr << "rift-bash: cd: " << target << ": No such directory\n";
    }
}

void cmd_ls(const ShellContext& ctx, const std::string& raw_target) {
    std::string dir = resolve_path(ctx, raw_target);
    std::string pattern = dir;
    if (!pattern.empty() && pattern.back() != '\\' && pattern.back() != '/') {
        pattern += "\\*";
    } else {
        pattern += "*";
    }

    WIN32_FIND_DATAA ffd{};
    HANDLE hFind = FindFirstFileA(pattern.c_str(), &ffd);
    if (hFind == INVALID_HANDLE_VALUE) {
        std::cerr << "rift-bash: ls: cannot open '" << dir << "'\n";
        return;
    }

    do {
        const char* name = ffd.cFileName;
        if (std::string(name) == "." || std::string(name) == "..") continue;
        bool is_dir = (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        std::cout << (is_dir ? "[DIR]  " : "[FILE] ") << name << "\n";
    } while (FindNextFileA(hFind, &ffd) != 0);

    FindClose(hFind);
}

void cmd_cat(const ShellContext& ctx, const std::string& raw_target) {
    std::string path = resolve_path(ctx, raw_target);
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs) {
        std::cerr << "rift-bash: cat: " << path << ": No such file\n";
        return;
    }
    std::cout << ifs.rdbuf();
    std::cout << "\n";
}

void cmd_set_var(ShellContext& ctx, const std::string& assign_expr) {
    size_t eq = assign_expr.find('=');
    if (eq == std::string::npos || eq == 0) {
        std::cerr << "rift-bash: invalid assignment, use KEY=VALUE\n";
        return;
    }
    std::string key = rift::str::trim_ws(assign_expr.substr(0, eq));
    std::string val = expand_vars(ctx, assign_expr.substr(eq + 1));
    ctx.vars[key] = val;
}

void cmd_env(const ShellContext& ctx) {
    for (const auto& kv : ctx.vars) {
        std::cout << kv.first << "=" << kv.second << "\n";
    }
}

void cmd_launch_tool(const ShellContext& ctx, const std::string& tool_name) {
    std::string target_exe = ctx.project_root + "\\bin\\";
    if (tool_name == "gui") {
        target_exe += "rift_hash.exe";
    } else if (tool_name == "cli") {
        target_exe += "rift_hash_cli.exe";
    } else {
        target_exe += "rift_hash_cmd.exe";
    }

    STARTUPINFOA si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    std::string cmd_line = "\"" + target_exe + "\"";

    if (CreateProcessA(target_exe.c_str(), cmd_line.data(), nullptr, nullptr, FALSE,
                       CREATE_NEW_CONSOLE, nullptr, ctx.project_root.c_str(), &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        std::cout << "Launched: " << target_exe << "\n";
    } else {
        std::cerr << "rift-bash: failed to launch " << target_exe << "\n";
    }
}

} // namespace rift::bash
