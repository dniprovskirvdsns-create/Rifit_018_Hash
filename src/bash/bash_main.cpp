#include <iostream>
#include "bash/bash_shell.hpp"
#include "bash/bash_commands.hpp"
#include "rift_str.hpp"
#include <windows.h>
#include <cstring>
#include <sstream>
#include <string>

namespace {

constexpr int IDC_BASH_HISTORY = 301;
constexpr int IDC_BASH_INPUT   = 302;
constexpr int IDC_BASH_RUN     = 303;
constexpr int IDC_BASH_APP     = 304;
constexpr int IDI_RIFT_ICON_ID = 101;

struct BashGuiState {
    HWND hHistory  = nullptr;
    HWND hInput    = nullptr;
    HFONT hFont    = nullptr;
    HBRUSH hBg     = nullptr;
    HBRUSH hPanel  = nullptr;
    HBRUSH hBtn    = nullptr;
    WNDPROC prevInputProc = nullptr;
    rift::bash::ShellContext ctx;
    std::string exe_dir;
};

std::string get_exe_dir_win() {
    char buf[MAX_PATH] = {0};
    GetModuleFileNameA(nullptr, buf, MAX_PATH);
    std::string s(buf);
    size_t pos = s.find_last_of("\\/");
    return (pos != std::string::npos) ? s.substr(0, pos) : std::string(".");
}

std::string to_crlf(const std::string& src) {
    std::string out;
    out.reserve(src.size() + 32);
    for (size_t i = 0; i < src.size(); ++i) {
        if (src[i] == '\n' && (i == 0 || src[i - 1] != '\r')) {
            out += "\r\n";
        } else {
            out.push_back(src[i]);
        }
    }
    return out;
}

void append_history(BashGuiState* st, const std::string& text) {
    if (!st || !st->hHistory) return;
    int len = GetWindowTextLengthA(st->hHistory);
    SendMessageA(st->hHistory, EM_SETSEL, len, len);
    std::string crlf = to_crlf(text);
    SendMessageA(st->hHistory, EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(crlf.c_str()));
    SendMessageA(st->hHistory, EM_SCROLLCARET, 0, 0);
}

void run_bash_gui_command(HWND hwnd, BashGuiState* st) {
    if (!st) return;
    int len = GetWindowTextLengthA(st->hInput);
    std::string line;
    if (len > 0) {
        line.resize(static_cast<size_t>(len));
        GetWindowTextA(st->hInput, line.data(), len + 1);
    }
    SetWindowTextA(st->hInput, "");

    std::string trimmed = rift::str::trim_ws(line);
    append_history(st, "rift:" + st->ctx.cwd + "$ " + line + "\n");

    if (trimmed.empty()) return;
    if (trimmed == "exit" || trimmed == "quit") {
        DestroyWindow(hwnd);
        return;
    }
    if (trimmed == "clear") {
        SetWindowTextA(st->hHistory, "");
        return;
    }
    if (trimmed == "app" || trimmed == "gui") {
        rift::bash::cmd_launch_tool(st->ctx, "gui");
        append_history(st, "[RIFT] Launched rift_hash.exe\n");
        return;
    }

    std::streambuf* old_cout = std::cout.rdbuf();
    std::streambuf* old_cerr = std::cerr.rdbuf();
    std::ostringstream cap;
    std::cout.rdbuf(cap.rdbuf());
    std::cerr.rdbuf(cap.rdbuf());

    rift::bash::execute_command_line(st->ctx, line);

    std::cout.rdbuf(old_cout);
    std::cerr.rdbuf(old_cerr);

    std::string out = cap.str();
    if (!out.empty()) {
        append_history(st, out);
    }
}

LRESULT CALLBACK InputSubclassProc(HWND hEdit, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<BashGuiState*>(GetWindowLongPtrA(hEdit, GWLP_USERDATA));
    if (msg == WM_KEYDOWN && wParam == VK_RETURN && st) {
        HWND parent = GetParent(hEdit);
        run_bash_gui_command(parent, st);
        return 0;
    }
    if (st && st->prevInputProc) {
        return CallWindowProcA(st->prevInputProc, hEdit, msg, wParam, lParam);
    }
    return DefWindowProcA(hEdit, msg, wParam, lParam);
}

LRESULT CALLBACK BashWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<BashGuiState*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTA*>(lParam);
            st = static_cast<BashGuiState*>(cs->lpCreateParams);
            SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));

            rift::bash::init_shell_context(st->ctx, st->exe_dir);

            st->hFont = CreateFontA(
                -15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas"
            );
            st->hBg    = CreateSolidBrush(RGB(18, 22, 29));
            st->hPanel = CreateSolidBrush(RGB(28, 34, 45));
            st->hBtn   = CreateSolidBrush(RGB(42, 52, 68));

            st->hHistory = CreateWindowA(
                "EDIT", "",
                WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL | ES_AUTOVSCROLL,
                14, 14, 712, 340,
                hwnd, reinterpret_cast<HMENU>(IDC_BASH_HISTORY), cs->hInstance, nullptr
            );

            st->hInput = CreateWindowA(
                "EDIT", "help",
                WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                14, 366, 488, 30,
                hwnd, reinterpret_cast<HMENU>(IDC_BASH_INPUT), cs->hInstance, nullptr
            );

            HWND hBtnRun = CreateWindowA(
                "BUTTON", "Run",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                510, 366, 98, 30,
                hwnd, reinterpret_cast<HMENU>(IDC_BASH_RUN), cs->hInstance, nullptr
            );

            HWND hBtnApp = CreateWindowA(
                "BUTTON", "Open App",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                616, 366, 110, 30,
                hwnd, reinterpret_cast<HMENU>(IDC_BASH_APP), cs->hInstance, nullptr
            );

            HWND ctrls[] = { st->hHistory, st->hInput, hBtnRun, hBtnApp };
            for (HWND c : ctrls) {
                SendMessageA(c, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
            }

            SetWindowLongPtrA(st->hInput, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
            st->prevInputProc = reinterpret_cast<WNDPROC>(
                SetWindowLongPtrA(st->hInput, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(InputSubclassProc))
            );

            append_history(st,
                "Rifit Bash Application [RIFT] - standalone GUI mode (no CMD console)\n"
                "Commands: help, hash <text>, file <path>, check <h1> <h2>, save, pwd, cd, ls, cat, export, env, app, clear, exit\n\n"
            );
            SetFocus(st->hInput);
            return 0;
        }

        case WM_COMMAND: {
            if (!st) return 0;
            switch (LOWORD(wParam)) {
                case IDC_BASH_RUN:
                    run_bash_gui_command(hwnd, st);
                    SetFocus(st->hInput);
                    break;
                case IDC_BASH_APP:
                    rift::bash::cmd_launch_tool(st->ctx, "gui");
                    append_history(st, "[RIFT] Launched rift_hash.exe\n");
                    break;
            }
            return 0;
        }

        case WM_CTLCOLOREDIT: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, RGB(226, 236, 248));
            SetBkColor(hdc, RGB(28, 34, 45));
            return reinterpret_cast<LRESULT>(st->hPanel);
        }

        case WM_ERASEBKGND: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect(hdc, &rc, st->hBg);
            return 1;
        }

        case WM_DESTROY: {
            if (st) {
                if (st->hFont) DeleteObject(st->hFont);
                if (st->hBg) DeleteObject(st->hBg);
                if (st->hPanel) DeleteObject(st->hPanel);
                if (st->hBtn) DeleteObject(st->hBtn);
            }
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

} // namespace

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    BashGuiState state;
    state.exe_dir = get_exe_dir_win();

    const char* cls_name = "RifitBashAppWindow";
    WNDCLASSA wc{};
    wc.lpfnWndProc = BashWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = cls_name;
    wc.hIcon = LoadIconA(hInstance, MAKEINTRESOURCEA(IDI_RIFT_ICON_ID));
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0, cls_name, "Rifit Bash [RIFT]",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 756, 448,
        nullptr, nullptr, hInstance, &state
    );

    if (!hwnd) return 1;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return static_cast<int>(msg.wParam);
}
