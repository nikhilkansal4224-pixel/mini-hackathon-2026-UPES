#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>

static int hasCommand(const char *cmd) {
    char check[256];
    snprintf(check, sizeof(check), "which %s >/dev/null 2>&1", cmd);
    return system(check) == 0;
}

int main(void) {
    char exePath[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
    char htmlPath[PATH_MAX] = "/usr/share/campus-canteen/public/index.html";

    if (len > 0) {
        exePath[len] = '\0';
        char *dir = strrchr(exePath, '/');
        if (dir) {
            *dir = '\0';
            char localHtml[PATH_MAX];
            snprintf(localHtml, sizeof(localHtml), "%s/public/index.html", exePath);
            if (access(localHtml, F_OK) == 0) {
                strncpy(htmlPath, localHtml, sizeof(htmlPath));
            }
        }
    }

    char cmd[PATH_MAX + 128];
    const char *browsers[] = {"google-chrome", "chromium", "chromium-browser", "microsoft-edge", NULL};
    int launched = 0;

    // Launch in Standalone App Window Mode (removes tabs, address bar, navigation)
    for (int i = 0; browsers[i] != NULL; i++) {
        if (hasCommand(browsers[i])) {
            snprintf(cmd, sizeof(cmd), "%s --app=\"file://%s\" --window-size=1180,780 >/dev/null 2>&1 &", browsers[i], htmlPath);
            int res = system(cmd);
            (void)res;
            launched = 1;
            break;
        }
    }

    // Fallback if no standalone engine found
    if (!launched) {
        snprintf(cmd, sizeof(cmd), "xdg-open \"%s\" >/dev/null 2>&1 &", htmlPath);
        int res = system(cmd);
        (void)res;
    }

    return 0;
}
