#pragma once
#include "bash/bash_shell.hpp"
#include <string>
#include <vector>

namespace rift::bash {

std::vector<std::string> tokenize_args(const std::string& line);
void print_help();
void cmd_hash_text(ShellContext& ctx, const std::string& text);
void cmd_hash_file(ShellContext& ctx, const std::string& raw_path);
void cmd_check_hex(const std::string& actual, const std::string& expected);
void cmd_save_last(ShellContext& ctx, const std::string& label);
void cmd_pwd(const ShellContext& ctx);
void cmd_cd(ShellContext& ctx, const std::string& raw_target);
void cmd_ls(const ShellContext& ctx, const std::string& raw_target);
void cmd_cat(const ShellContext& ctx, const std::string& raw_target);
void cmd_set_var(ShellContext& ctx, const std::string& assign_expr);
void cmd_env(const ShellContext& ctx);
void cmd_launch_tool(const ShellContext& ctx, const std::string& tool_name);

} // namespace rift::bash
