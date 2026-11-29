#include "ui/main_window.hpp"
#include <windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    return rift::ui::run_main_window(hInstance, nCmdShow);
}
