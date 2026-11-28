#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>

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

    char cmd[PATH_MAX + 32];
    snprintf(cmd, sizeof(cmd), "xdg-open \"%s\" >/dev/null 2>&1 &", htmlPath);
    int res = system(cmd);
    (void)res;
    return 0;
}
