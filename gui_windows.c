#include <windows.h>
#include <shellapi.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    // Launch standalone white-background POS software window without console
    ShellExecuteA(NULL, "open", "public\\index.html", NULL, NULL, SW_SHOWNORMAL);
    return 0;
}
