#include <cstring>
#include <windows.h>
#include <shellapi.h>
#include <fstream>
#include <sstream>
#include <string>

namespace {

constexpr const char* kUninstallRegKey =
    "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Rifit_018_Hash";

std::string get_exe_dir() {
    char buf[MAX_PATH] = {0};
    DWORD n = GetModuleFileNameA(nullptr, buf, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return ".";
    std::string s(buf, n);
    size_t pos = s.find_last_of("\\/");
    return (pos != std::string::npos) ? s.substr(0, pos) : std::string(".");
}

std::string read_text_file(const std::string& path) {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs) return {};
    std::ostringstream oss;
    oss << ifs.rdbuf();
    return oss.str();
}

void remove_windows_app_entry() {
    RegDeleteKeyA(HKEY_CURRENT_USER, kUninstallRegKey);
}

void kill_running_rift_bins() {
    const char* procs[] = {
        "rift_hash.exe",
        "rift_hash_cli.exe",
        "rift_hash_cmd.exe",
        "rift_hash_bash.exe"
    };
    for (const char* p : procs) {
        std::string cmd = "cmd.exe /c taskkill /F /IM " + std::string(p) + " >nul 2>&1";
        STARTUPINFOA si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi{};
        if (CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE,
                           CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, 1500);
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        }
    }
}

bool remove_dir_tree_win(const std::string& dir_path) {
    if (dir_path.size() <= 3) return false;
    std::string double_null(dir_path.size() + 2, '\0');
    std::memcpy(double_null.data(), dir_path.data(), dir_path.size());

    SHFILEOPSTRUCTA fo{};
    fo.hwnd = nullptr;
    fo.wFunc = FO_DELETE;
    fo.pFrom = double_null.c_str();
    fo.pTo = nullptr;
    fo.fFlags = FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT;
    int rc = SHFileOperationA(&fo);
    return (rc == 0 && !fo.fAnyOperationsAborted);
}

void schedule_self_and_root_cleanup(const std::string& project_root) {
    std::string bat_path;
    char tmp_dir[MAX_PATH] = {0};
    if (GetTempPathA(MAX_PATH, tmp_dir) > 0) {
        bat_path = std::string(tmp_dir) + "rift_cleanup_self.bat";
    } else {
        bat_path = "C:\\Windows\\Temp\\rift_cleanup_self.bat";
    }

    std::ofstream ofs(bat_path, std::ios::binary);
    if (ofs) {
        ofs << "@echo off\r\n"
            << "ping 127.0.0.1 -n 2 >nul\r\n"
            << "rmdir /s /q \"" << project_root << "\" >nul 2>&1\r\n"
            << "del /f /q \"%~f0\" >nul 2>&1\r\n";
        ofs.close();

        STARTUPINFOA si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        PROCESS_INFORMATION pi{};
        std::string cmd = "cmd.exe /c \"" + bat_path + "\"";
        if (CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE,
                           CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        }
    }
}

} // namespace

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    std::string project_root = get_exe_dir();

    std::string msg_content = read_text_file(project_root + "\\uninstall.msg");
    std::string dat_content = read_text_file(project_root + "\\uninstall.dat");

    std::string prompt =
        "Rifit (RIFT) Uninstaller\n\n" +
        (msg_content.empty()
            ? std::string("This will completely remove Rifit and all its files.\n")
            : msg_content) +
        "\nTarget root: " + project_root +
        (dat_content.empty() ? std::string("") : ("\n\nMetadata (uninstall.dat):\n" + dat_content)) +
        "\n\nContinue with full removal?";

    int ans = MessageBoxA(nullptr, prompt.c_str(), "RIFT Uninstall", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
    if (ans != IDYES) {
        MessageBoxA(nullptr, "Uninstall cancelled.", "RIFT Uninstall", MB_OK | MB_ICONINFORMATION);
        return 0;
    }

    remove_windows_app_entry();
    kill_running_rift_bins();
    remove_dir_tree_win(project_root);
    schedule_self_and_root_cleanup(project_root);

    MessageBoxA(nullptr,
                ("Rifit files, registry entry, and directory removed:\n" + project_root).c_str(),
                "RIFT Uninstall",
                MB_OK | MB_ICONINFORMATION);
    return 0;
}
