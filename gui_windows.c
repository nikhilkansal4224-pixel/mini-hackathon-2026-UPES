#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include <string.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    char exePath[MAX_PATH];
    DWORD len = GetModuleFileNameA(NULL, exePath, MAX_PATH);
    char htmlPath[MAX_PATH];

    if (len > 0) {
        char *lastSlash = strrchr(exePath, '\\');
        if (lastSlash) {
            *lastSlash = '\0';
        }
        snprintf(htmlPath, sizeof(htmlPath), "%s\\public\\index.html", exePath);
    } else {
        snprintf(htmlPath, sizeof(htmlPath), "public\\index.html");
    }

    // Launch standalone white-background POS software window without terminal/console
    ShellExecuteA(NULL, "open", htmlPath, NULL, NULL, SW_SHOWNORMAL);
    return 0;
}
