#pragma once
#include <map>
#include <string>

namespace rift::bash {

struct ShellContext {
    std::string cwd;
    std::string project_root;
    std::map<std::string, std::string> vars;
    std::string last_digest;
    bool running = true;
};

std::string resolve_path(const ShellContext& ctx, const std::string& input_path);
std::string expand_vars(const ShellContext& ctx, const std::string& text);
void init_shell_context(ShellContext& ctx, const std::string& exe_dir);
void run_interactive_shell(ShellContext& ctx);
void execute_command_line(ShellContext& ctx, const std::string& raw_line);

} // namespace rift::bash
