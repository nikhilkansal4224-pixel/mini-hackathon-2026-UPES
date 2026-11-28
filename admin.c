#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "canteen.h"

void runAdminPanel(MenuItem menu[], int *menuCount) {
    char adminLine[64];
    char itemName[40];
    float itemPrice;
    int itemId;

    while (1) {
        printf("\n" C_CARD_MAGENTA);
        printf("  ╔══════════════════════════════════════════════════════════╗\n");
        printf("  ║           CANTEEN SECURE ADMIN CONTROL PANEL             ║\n");
        printf("  ╠══════════════════════════════════════════════════════════╣\n");
        printf("  ║ " C_CARD_CYAN " [1] " C_CARD_TITLE "View Revenue & Item Sales Analytics                 " C_CARD_MAGENTA "║\n");
        printf("  ║ " C_CARD_CYAN " [2] " C_CARD_TITLE "View Current Menu Catalog                           " C_CARD_MAGENTA "║\n");
        printf("  ║ " C_CARD_GREEN " [3] " C_CARD_TITLE "Add New Item to Menu                                " C_CARD_MAGENTA "║\n");
        printf("  ║ " C_CARD_RED " [4] " C_CARD_TITLE "Remove Item from Menu                               " C_CARD_MAGENTA "║\n");
        printf("  ║ " C_CARD_AMBER " [5] " C_CARD_TITLE "Update Menu Item Price                              " C_CARD_MAGENTA "║\n");
        printf("  ║ " C_CARD_BLUE " [6] " C_CARD_TITLE "View Detailed Order History Records                 " C_CARD_MAGENTA "║\n");
        printf("  ║ " C_CARD_TITLE " [7] " C_CARD_TITLE "Lock & Return to Customer / Main Menu               " C_CARD_MAGENTA "║\n");
        printf("  ╚══════════════════════════════════════════════════════════╝\n" C_RESET);
        printf("\033[1;35m  ⚙️  Select admin option (1-7): \033[0m");

        if (fgets(adminLine, sizeof(adminLine), stdin) == NULL) {
            printf("\n" UI_INFO "EOF detected. Returning to main menu.\n");
            break;
        }

        size_t len = strlen(adminLine);
        while (len > 0 && (adminLine[len - 1] == '\n' || adminLine[len - 1] == '\r' || adminLine[len - 1] == ' ')) {
            adminLine[--len] = '\0';
        }
        if (len == 0) continue;

        int adminChoice = atoi(adminLine);

        switch (adminChoice) {
            case 1:
                displayDetailedRevenueAnalytics();
                break;

            case 2:
                displayMenu(menu, *menuCount);
                break;

            case 3:
                printf("\033[1;34m\n  👉 Enter New Item Name: \033[0m");
                if (fgets(itemName, sizeof(itemName), stdin) == NULL) break;
                len = strlen(itemName);
                if (len > 0 && itemName[len - 1] == '\n') itemName[len - 1] = '\0';

                if (strlen(itemName) == 0) {
                    printf(UI_ERROR "Item name cannot be empty.\n");
                    break;
                }

                printf("\033[1;34m  👉 Enter Item Price (Rs): \033[0m");
                if (scanf("%f", &itemPrice) != 1) {
                    printf(UI_ERROR "Invalid price format.\n");
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();

                addMenuItem(menu, menuCount, itemName, itemPrice);
                break;

            case 4:
                displayMenu(menu, *menuCount);
                printf("\033[1;31m\n  👉 Enter Item ID to remove: \033[0m");
                if (scanf("%d", &itemId) != 1) {
                    printf(UI_ERROR "Invalid ID format.\n");
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();

                removeMenuItem(menu, menuCount, itemId);
                break;

            case 5:
                displayMenu(menu, *menuCount);
                printf("\033[1;33m\n  👉 Enter Item ID to update price: \033[0m");
                if (scanf("%d", &itemId) != 1) {
                    printf(UI_ERROR "Invalid ID format.\n");
                    clearInputBuffer();
                    break;
                }

                printf("\033[1;33m  👉 Enter New Price (Rs): \033[0m");
                if (scanf("%f", &itemPrice) != 1) {
                    printf(UI_ERROR "Invalid price format.\n");
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();

                updateMenuItemPrice(menu, *menuCount, itemId, itemPrice);
                break;

            case 6:
                displayOrderHistory();
                break;

            case 7:
                printf("\n" UI_INFO "Admin Mode Locked. Returning to Main Canteen Menu...\n");
                return;

            default:
                printf(UI_ERROR "Invalid admin choice (%s)! Select 1-7.\n", adminLine);
        }
    }
}
