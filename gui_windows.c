#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include <string.h>

static int fileExists(const char *path) {
    DWORD dwAttrib = GetFileAttributesA(path);
    return (dwAttrib != INVALID_FILE_ATTRIBUTES && !(dwAttrib & FILE_ATTRIBUTE_DIRECTORY));
}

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

    // Convert backslashes to forward slashes for file:// URL
    char fileUrl[MAX_PATH + 32];
    snprintf(fileUrl, sizeof(fileUrl), "file:///%s", htmlPath);
    for (char *p = fileUrl; *p; p++) {
        if (*p == '\\') *p = '/';
    }

    // Launch in Dedicated App Window Mode (strips tabs, URL bar, navigation buttons)
    char args[MAX_PATH + 128];
    snprintf(args, sizeof(args), "--app=\"%s\" --window-size=1180,780", fileUrl);

    // List of candidate browser engines that support standalone --app mode
    const char *candidates[] = {
        "C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe",
        "C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe",
        "C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe",
        "C:\\Program Files (x86)\\Google\\Chrome\\Application\\chrome.exe",
        NULL
    };

    int launched = 0;
    for (int i = 0; candidates[i] != NULL; i++) {
        if (fileExists(candidates[i])) {
            HINSTANCE res = ShellExecuteA(NULL, "open", candidates[i], args, NULL, SW_SHOWNORMAL);
            if ((INT_PTR)res > 32) {
                launched = 1;
                break;
            }
        }
    }

    // Try system PATH command 'msedge.exe' or 'chrome.exe'
    if (!launched) {
        HINSTANCE res = ShellExecuteA(NULL, "open", "msedge.exe", args, NULL, SW_SHOWNORMAL);
        if ((INT_PTR)res > 32) {
            launched = 1;
        }
    }

    if (!launched) {
        HINSTANCE res = ShellExecuteA(NULL, "open", "chrome.exe", args, NULL, SW_SHOWNORMAL);
        if ((INT_PTR)res > 32) {
            launched = 1;
        }
    }

    // Fallback if no standalone engine is available
    if (!launched) {
        ShellExecuteA(NULL, "open", htmlPath, NULL, NULL, SW_SHOWNORMAL);
    }

    return 0;
}
