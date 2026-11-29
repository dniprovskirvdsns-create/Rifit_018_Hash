#include <cstring>
#include "ui/main_window.hpp"
#include "rift_core.hpp"
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>

namespace {

constexpr int IDC_EDIT_INPUT   = 201;
constexpr int IDC_EDIT_VERIFY  = 202;
constexpr int IDC_BTN_TEXT     = 203;
constexpr int IDC_BTN_BROWSE   = 204;
constexpr int IDC_BTN_FOLDER   = 205;
constexpr int IDC_BTN_VERIFY   = 206;
constexpr int IDC_BTN_DB       = 207;
constexpr int IDC_BTN_COPY     = 208;
constexpr int IDC_BTN_SAVE     = 209;
constexpr int IDC_BTN_OPEN_OUT = 210;
constexpr int IDC_BTN_CLEAR    = 211;
constexpr int IDC_EDIT_OUTPUT  = 212;
constexpr int IDI_RIFT_ICON_ID = 101;

struct AppState {
    HWND hEditInput   = nullptr;
    HWND hEditVerify  = nullptr;
    HWND hEditOutput  = nullptr;
    HFONT hFont       = nullptr;
    HBRUSH hBgBrush   = nullptr;
    HBRUSH hBoxBrush  = nullptr;
    std::string project_root;
    rift::core::AppConfig cfg;
    rift::core::HashResult last_result;
};

std::string get_control_text(HWND hWnd) {
    int len = GetWindowTextLengthA(hWnd);
    if (len <= 0) return {};
    std::string buf(static_cast<size_t>(len) + 1, '\0');
    GetWindowTextA(hWnd, buf.data(), len + 1);
    buf.resize(static_cast<size_t>(len));
    return buf;
}

void set_control_text(HWND hWnd, const std::string& text) {
    SetWindowTextA(hWnd, text.c_str());
}

void copy_to_clipboard(HWND hwnd, const std::string& text) {
    if (!OpenClipboard(hwnd)) return;
    EmptyClipboard();
    size_t bytes = text.size() + 1;
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hMem) {
        void* p = GlobalLock(hMem);
        if (p) {
            std::memcpy(p, text.data(), bytes);
            GlobalUnlock(hMem);
            SetClipboardData(CF_TEXT, hMem);
        }
    }
    CloseClipboard();
}

void process_text_input(AppState* st) {
    std::string text = get_control_text(st->hEditInput);
    st->last_result = rift::core::hash_text_unified(text, "GUI TEXT");
    set_control_text(st->hEditOutput, rift::core::build_report_text(st->last_result, st->cfg.uppercase_hex));
}

void process_file_path(AppState* st, const std::string& file_path) {
    st->last_result = rift::core::hash_file_unified(file_path, "GUI FILE");
    set_control_text(st->hEditOutput, rift::core::build_report_text(st->last_result, st->cfg.uppercase_hex));
}

void process_folder_path(AppState* st, const std::string& folder_path) {
    st->last_result = rift::core::hash_folder_unified(folder_path, "GUI FOLDER");
    set_control_text(st->hEditOutput, rift::core::build_report_text(st->last_result, st->cfg.uppercase_hex));
}

void verify_expected_hash(HWND hwnd, AppState* st) {
    std::string expected = get_control_text(st->hEditVerify);
    bool matched = st->last_result.ok && rift::core::verify_any_digest(st->last_result.bundle, expected);
    MessageBoxA(
        hwnd,
        matched ? "MATCH: Expected hash matches calculated digest." : "MISMATCH: Expected hash does not match.",
        "RIFT Hash Verify",
        MB_OK | (matched ? MB_ICONINFORMATION : MB_ICONWARNING)
    );
}

void lookup_hash_in_db(HWND hwnd, AppState* st) {
    std::string query = get_control_text(st->hEditVerify);
    size_t total_recs = rift::core::get_db_record_count(st->project_root, st->cfg);

    if (query.empty()) {
        MessageBoxA(hwnd,
                    ("Database records count: " + std::to_string(total_recs)).c_str(),
                    "RIFT DB Info",
                    MB_OK | MB_ICONINFORMATION);
        return;
    }

    rift::db::DbRecord found;
    if (rift::core::lookup_digest_in_db(st->project_root, st->cfg, query, found)) {
        std::string info =
            "FOUND in rift_hash.db (total: " + std::to_string(total_recs) + ")\n"
            "Source : " + found.source + "\n"
            "Bytes  : " + std::to_string(found.bytes) + "\n"
            "CRC32  : " + found.crc32 + "\n"
            "FNV1A  : " + found.fnv1a_64 + "\n"
            "DJB2   : " + found.djb2 + "\n"
            "Digest : " + found.digest;
        MessageBoxA(hwnd, info.c_str(), "RIFT DB Lookup", MB_OK | MB_ICONINFORMATION);
    } else {
        MessageBoxA(hwnd,
                    ("Not found in DB (total records: " + std::to_string(total_recs) + ")").c_str(),
                    "RIFT DB Lookup",
                    MB_OK | MB_ICONWARNING);
    }
}

void browse_and_hash_file(HWND hwnd, AppState* st) {
    char file_buf[MAX_PATH] = {0};
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = "All Files (*.*)\0*.*\0";
    ofn.lpstrFile = file_buf;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

    if (GetOpenFileNameA(&ofn)) {
        set_control_text(st->hEditInput, file_buf);
        process_file_path(st, file_buf);
    }
}

void browse_and_hash_folder(HWND hwnd, AppState* st) {
    char dir_buf[MAX_PATH] = {0};
    BROWSEINFOA bi{};
    bi.hwndOwner = hwnd;
    bi.lpszTitle = "Select folder to hash files:";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

    LPITEMIDLIST pidl = SHBrowseForFolderA(&bi);
    if (pidl) {
        if (SHGetPathFromIDListA(pidl, dir_buf)) {
            set_control_text(st->hEditInput, dir_buf);
            process_folder_path(st, dir_buf);
        }
        CoTaskMemFree(pidl);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<AppState*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTA*>(lParam);
            st = static_cast<AppState*>(cs->lpCreateParams);
            SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));

            st->hFont = CreateFontA(
                -15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas"
            );
            st->hBgBrush  = CreateSolidBrush(RGB(22, 26, 34));
            st->hBoxBrush = CreateSolidBrush(RGB(34, 40, 52));

            HWND hLblIn = CreateWindowA("STATIC", "Input text, drop/select a file, or pick a folder:",
                WS_CHILD | WS_VISIBLE, 16, 12, 680, 18, hwnd, nullptr, cs->hInstance, nullptr);

            st->hEditInput = CreateWindowA("EDIT", "Rifit RIFT",
                WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                16, 34, 696, 26, hwnd, reinterpret_cast<HMENU>(IDC_EDIT_INPUT), cs->hInstance, nullptr);

            HWND hLblVer = CreateWindowA("STATIC", "Hash / Digest to verify or search in DB:",
                WS_CHILD | WS_VISIBLE, 16, 66, 680, 18, hwnd, nullptr, cs->hInstance, nullptr);

            st->hEditVerify = CreateWindowA("EDIT", "",
                WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                16, 88, 464, 26, hwnd, reinterpret_cast<HMENU>(IDC_EDIT_VERIFY), cs->hInstance, nullptr);

            HWND hBtnVerify = CreateWindowA("BUTTON", "Verify",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                488, 88, 104, 26, hwnd, reinterpret_cast<HMENU>(IDC_BTN_VERIFY), cs->hInstance, nullptr);

            HWND hBtnDb = CreateWindowA("BUTTON", "DB Lookup",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                600, 88, 112, 26, hwnd, reinterpret_cast<HMENU>(IDC_BTN_DB), cs->hInstance, nullptr);

            HWND hBtnText = CreateWindowA("BUTTON", "Text",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                16, 124, 76, 30, hwnd, reinterpret_cast<HMENU>(IDC_BTN_TEXT), cs->hInstance, nullptr);

            HWND hBtnFile = CreateWindowA("BUTTON", "File",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                99, 124, 76, 30, hwnd, reinterpret_cast<HMENU>(IDC_BTN_BROWSE), cs->hInstance, nullptr);

            HWND hBtnFolder = CreateWindowA("BUTTON", "Folder",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                182, 124, 92, 30, hwnd, reinterpret_cast<HMENU>(IDC_BTN_FOLDER), cs->hInstance, nullptr);

            HWND hBtnCopy = CreateWindowA("BUTTON", "Copy",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                281, 124, 82, 30, hwnd, reinterpret_cast<HMENU>(IDC_BTN_COPY), cs->hInstance, nullptr);

            HWND hBtnSave = CreateWindowA("BUTTON", "Save out/",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                370, 124, 108, 30, hwnd, reinterpret_cast<HMENU>(IDC_BTN_SAVE), cs->hInstance, nullptr);

            HWND hBtnOpen = CreateWindowA("BUTTON", "Open out/",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                485, 124, 112, 30, hwnd, reinterpret_cast<HMENU>(IDC_BTN_OPEN_OUT), cs->hInstance, nullptr);

            HWND hBtnClr = CreateWindowA("BUTTON", "Clear",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                604, 124, 108, 30, hwnd, reinterpret_cast<HMENU>(IDC_BTN_CLEAR), cs->hInstance, nullptr);

            st->hEditOutput = CreateWindowA("EDIT", "",
                WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL | ES_AUTOHSCROLL,
                16, 164, 696, 226, hwnd, reinterpret_cast<HMENU>(IDC_EDIT_OUTPUT), cs->hInstance, nullptr);

            HWND controls[] = {
                hLblIn, st->hEditInput, hLblVer, st->hEditVerify, hBtnVerify, hBtnDb,
                hBtnText, hBtnFile, hBtnFolder, hBtnCopy, hBtnSave, hBtnOpen, hBtnClr, st->hEditOutput
            };
            for (HWND c : controls) {
                SendMessageA(c, WM_SETFONT, reinterpret_cast<WPARAM>(st->hFont), TRUE);
            }

            DragAcceptFiles(hwnd, TRUE);
            process_text_input(st);
            return 0;
        }

        case WM_DROPFILES: {
            if (!st) return 0;
            HDROP hDrop = reinterpret_cast<HDROP>(wParam);
            char dropped[MAX_PATH] = {0};
            if (DragQueryFileA(hDrop, 0, dropped, MAX_PATH) > 0) {
                set_control_text(st->hEditInput, dropped);
                DWORD attrs = GetFileAttributesA(dropped);
                if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
                    process_folder_path(st, dropped);
                } else {
                    process_file_path(st, dropped);
                }
            }
            DragFinish(hDrop);
            return 0;
        }

        case WM_COMMAND: {
            if (!st) return 0;
            switch (LOWORD(wParam)) {
                case IDC_BTN_TEXT:
                    process_text_input(st);
                    break;
                case IDC_BTN_BROWSE:
                    browse_and_hash_file(hwnd, st);
                    break;
                case IDC_BTN_FOLDER:
                    browse_and_hash_folder(hwnd, st);
                    break;
                case IDC_BTN_VERIFY:
                    verify_expected_hash(hwnd, st);
                    break;
                case IDC_BTN_DB:
                    lookup_hash_in_db(hwnd, st);
                    break;
                case IDC_BTN_COPY:
                    copy_to_clipboard(hwnd, get_control_text(st->hEditOutput));
                    break;
                case IDC_BTN_SAVE: {
                    std::string saved;
                    if (rift::core::persist_result(st->project_root, st->cfg, st->last_result, saved)) {
                        size_t recs = rift::core::get_db_record_count(st->project_root, st->cfg);
                        MessageBoxA(hwnd,
                                    ("Saved reports to:\n" + saved + "\nDB records: " + std::to_string(recs)).c_str(),
                                    "RIFT Hash",
                                    MB_OK | MB_ICONINFORMATION);
                    } else {
                        MessageBoxA(hwnd, "Failed to save report.", "RIFT Hash", MB_OK | MB_ICONERROR);
                    }
                    break;
                }
                case IDC_BTN_OPEN_OUT: {
                    std::string out_dir = rift::core::resolve_project_path(st->project_root, st->cfg.output_dir);
                    ShellExecuteA(hwnd, "open", out_dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                    break;
                }
                case IDC_BTN_CLEAR:
                    set_control_text(st->hEditInput, "");
                    set_control_text(st->hEditVerify, "");
                    set_control_text(st->hEditOutput, "");
                    st->last_result = rift::core::HashResult{};
                    break;
            }
            return 0;
        }

        case WM_CTLCOLORSTATIC: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            HWND hCtl = reinterpret_cast<HWND>(lParam);
            if (hCtl == st->hEditOutput) {
                SetTextColor(hdc, RGB(220, 232, 245));
                SetBkColor(hdc, RGB(34, 40, 52));
                return reinterpret_cast<LRESULT>(st->hBoxBrush);
            }
            SetTextColor(hdc, RGB(210, 220, 235));
            SetBkColor(hdc, RGB(22, 26, 34));
            return reinterpret_cast<LRESULT>(st->hBgBrush);
        }

        case WM_CTLCOLOREDIT: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, RGB(235, 242, 250));
            SetBkColor(hdc, RGB(34, 40, 52));
            return reinterpret_cast<LRESULT>(st->hBoxBrush);
        }

        case WM_ERASEBKGND: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect(hdc, &rc, st->hBgBrush);
            return 1;
        }

        case WM_DESTROY: {
            if (st) {
                if (st->hFont) DeleteObject(st->hFont);
                if (st->hBgBrush) DeleteObject(st->hBgBrush);
                if (st->hBoxBrush) DeleteObject(st->hBoxBrush);
            }
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

} // namespace

namespace rift::ui {

int run_main_window(HINSTANCE hInstance, int nCmdShow) {
    AppState state;
    state.project_root = rift::core::get_project_root(rift::core::get_exe_dir());
    state.cfg = rift::core::load_app_config(state.project_root);

    const char* cls_name = "RifitHashMainWindow";
    WNDCLASSA wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = cls_name;
    wc.hIcon = LoadIconA(hInstance, MAKEINTRESOURCEA(IDI_RIFT_ICON_ID));
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);

    RegisterClassA(&wc);

    std::string title = state.cfg.company + " Hash Studio [" + state.cfg.tag + "]";
    HWND hwnd = CreateWindowExA(
        0, cls_name, title.c_str(),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 744, 444,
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

} // namespace rift::ui
