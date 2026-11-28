#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "canteen.h"

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // discard
    }
}

#ifdef _WIN32
#include <windows.h>
static void initWindowsConsole(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
    SetConsoleOutputCP(CP_UTF8);
}
#endif

int main(void) {
#ifdef _WIN32
    initWindowsConsole();
#endif
    MenuItem menu[MAX_MENU_ITEMS];
    int menuCount = initMenu(menu);

    OrderItem cart[MAX_CART_ITEMS];
    int cartCount = 0;
    char inputLine[64];

    // Welcome Header
    printf("\n" C_CARD_CYAN);
    printf("  ╔══════════════════════════════════════════════════════════╗\n");
    printf("  ║       CAMPUS CANTEEN BILLING & MANAGEMENT SYSTEM         ║\n");
    printf("  ║            Mini Hackathon 2026 - UPES (Pure C)           ║\n");
    printf("  ╚══════════════════════════════════════════════════════════╝\n" C_RESET);

    while (1) {
        printf("\n" C_CARD_BLUE);
        printf("  ┌────────────────────────────────────────────────────────┐\n");
        printf("  │ " C_CARD_TITLE "                     MAIN MENU                          " C_CARD_BLUE "│\n");
        printf("  ├────────────────────────────────────────────────────────┤\n");
        printf("  │ " C_CARD_CYAN " [1] " C_CARD_TITLE "View Food Menu Catalog                         " C_CARD_BLUE "│\n");
        printf("  │ " C_CARD_CYAN " [2] " C_CARD_TITLE "Add Item to Current Order                      " C_CARD_BLUE "│\n");
        printf("  │ " C_CARD_CYAN " [3] " C_CARD_TITLE "View Current Order Cart                        " C_CARD_BLUE "│\n");
        printf("  │ " C_CARD_GREEN " [4] " C_CARD_TITLE "Checkout & Generate Bill (Save to Storage)     " C_CARD_BLUE "│\n");
        printf("  │ " C_CARD_AMBER " [5] " C_CARD_TITLE "View Past Orders History (Persistent)          " C_CARD_BLUE "│\n");
        printf("  │ " C_CARD_RED " [6] " C_CARD_TITLE "Exit System                                    " C_CARD_BLUE "│\n");
        printf("  └────────────────────────────────────────────────────────┘\n" C_RESET);
        printf("\033[1;34m  👉 Select option (1-6): \033[0m");

        if (fgets(inputLine, sizeof(inputLine), stdin) == NULL) {
            printf("\n" UI_INFO "EOF received. Exiting system safely.\n");
            break;
        }

        size_t len = strlen(inputLine);
        while (len > 0 && (inputLine[len - 1] == '\n' || inputLine[len - 1] == '\r' || inputLine[len - 1] == ' ')) {
            inputLine[--len] = '\0';
        }
        if (len == 0) continue;

        // Covert sequence trigger from main prompt
        if (strcmp(inputLine, "admin") == 0 || strcmp(inputLine, "ADMIN") == 0 ||
            strcmp(inputLine, "00") == 0 || strcmp(inputLine, "admin123") == 0) {
            printf("\n" UI_SUCCESS "Admin Backdoor Key Accepted! Accessing Admin Panel...\n");
            runAdminPanel(menu, &menuCount);
            continue;
        }

        int choice = atoi(inputLine);

        switch (choice) {
            case 1:
                displayMenu(menu, menuCount);
                break;

            case 2: {
                displayMenu(menu, menuCount);
                int itemId, qty;

                printf("\033[1;34m  👉 Enter Item ID to order: \033[0m");
                if (scanf("%d", &itemId) != 1) {
                    printf(UI_ERROR "Invalid Item ID format.\n");
                    clearInputBuffer();
                    break;
                }

                printf("\033[1;34m  👉 Enter Quantity: \033[0m");
                if (scanf("%d", &qty) != 1) {
                    printf(UI_ERROR "Invalid quantity format.\n");
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();

                addToOrder(cart, &cartCount, menu, menuCount, itemId, qty);
                break;
            }

            case 3:
                viewCurrentCart(cart, cartCount);
                break;

            case 4:
                if (cartCount == 0) {
                    printf("\n" UI_WARNING "Cannot checkout: Your current order is empty! Add items first.\n");
                } else {
                    char couponCode[32] = "";
                    printf("\n\033[1;34m  🎟️  Enter Coupon Code (Press Enter to skip, or enter coupon): \033[0m");
                    if (fgets(couponCode, sizeof(couponCode), stdin) != NULL) {
                        size_t clen = strlen(couponCode);
                        while (clen > 0 && (couponCode[clen - 1] == '\n' || couponCode[clen - 1] == '\r' || couponCode[clen - 1] == ' ')) {
                            couponCode[--clen] = '\0';
                        }
                    }

                    // COVERT ADMIN TRIGGER: Typing "admin123" in the coupon slot!
                    if (strcmp(couponCode, ADMIN_SECRET_CODE) == 0 || strcmp(couponCode, "admin") == 0) {
                        printf("\n" UI_SUCCESS "Covert Admin Sequence Entered in Coupon Slot! Unlocking Admin Panel...\n");
                        runAdminPanel(menu, &menuCount);
                        break;
                    }

                    char customerName[64] = "Walk-in Customer";
                    char customerPhone[24] = "N/A";

                    printf("  👤 Enter Customer Name (press Enter for Walk-in): ");
                    char nameBuf[64];
                    if (fgets(nameBuf, sizeof(nameBuf), stdin) != NULL) {
                        size_t nlen = strlen(nameBuf);
                        while (nlen > 0 && (nameBuf[nlen - 1] == '\n' || nameBuf[nlen - 1] == '\r')) {
                            nameBuf[--nlen] = '\0';
                        }
                        if (nlen > 0) {
                            strncpy(customerName, nameBuf, sizeof(customerName) - 1);
                            customerName[sizeof(customerName) - 1] = '\0';
                        }
                    }

                    printf("  📱 Enter Contact Number (press Enter for N/A): ");
                    char phoneBuf[24];
                    if (fgets(phoneBuf, sizeof(phoneBuf), stdin) != NULL) {
                        size_t plen = strlen(phoneBuf);
                        while (plen > 0 && (phoneBuf[plen - 1] == '\n' || phoneBuf[plen - 1] == '\r')) {
                            phoneBuf[--plen] = '\0';
                        }
                        if (plen > 0) {
                            strncpy(customerPhone, phoneBuf, sizeof(customerPhone) - 1);
                            customerPhone[sizeof(customerPhone) - 1] = '\0';
                        }
                    }

                    int orderId = getNextOrderId();
                    float subtotal = calculateSubtotal(cart, cartCount);
                    char discountLabel[48];
                    float discount = calculateDiscountWithCoupon(subtotal, couponCode, discountLabel, sizeof(discountLabel));
                    float finalTotal = subtotal - discount;

                    // 1. Print formatted bill
                    printFinalBill(orderId, customerName, customerPhone, cart, cartCount, couponCode);

                    // 2. Save order to persistent encrypted storage
                    if (saveOrderToStorage(orderId, customerName, customerPhone, cart, cartCount, subtotal, discount, finalTotal, couponCode)) {
                        printf(UI_SUCCESS "Order #%d saved securely to '%s'.\n", orderId, STORAGE_FILE);
                    } else {
                        printf(UI_WARNING "Could not save order #%d to persistent storage.\n", orderId);
                    }

                    // 3. Reset cart for next customer
                    cartCount = 0;
                    printf(UI_INFO "Cart cleared. System ready for next customer order!\n");
                }
                break;

            case 5:
                displayOrderHistory();
                break;

            case 6:
                if (cartCount > 0) {
                    printf("\n" UI_WARNING "Current un-checked out order with %d item(s) discarded.\n", cartCount);
                }
                printf("\n\033[1;32m  ★ Thank you for using Campus Canteen System. Goodbye! ★\033[0m\n\n");
                return 0;

            default:
                printf(UI_ERROR "Invalid choice ('%s')! Select 1-6.\n", inputLine);
        }
    }

    return 0;
}
