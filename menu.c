#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <io.h>
#ifndef _S_IREAD
#define _S_IREAD 0400
#endif
#ifndef _S_IWRITE
#define _S_IWRITE 0200
#endif
#ifndef S_IRUSR
#define S_IRUSR 0400
#endif
#ifndef S_IWUSR
#define S_IWUSR 0200
#endif
#endif
#include "canteen.h"

// Default menu items to initialize system on first start
static const MenuItem DEFAULT_MENU[6] = {
    {1, "Masala Dosa", 60.00f},
    {2, "Paneer Roll", 80.00f},
    {3, "Veg Biryani", 110.00f},
    {4, "Samosa (2 pcs)", 30.00f},
    {5, "Cold Coffee", 50.00f},
    {6, "Masala Chai", 20.00f}
};

int saveMenuToStorage(const MenuItem menu[], int count) {
    FILE *fp = fopen(MENU_STORAGE_FILE, "wb");
    if (!fp) {
        printf(UI_ERROR "Unable to open menu storage file for writing.\n");
        return 0;
    }

    uint32_t header[2] = {MENU_STORAGE_MAGIC, (uint32_t)count};
    if (fwrite(header, sizeof(uint32_t), 2, fp) != 2) {
        printf(UI_ERROR "Failed to write menu storage header.\n");
        fclose(fp);
        return 0;
    }

    if (fwrite(menu, sizeof(MenuItem), count, fp) != (size_t)count) {
        printf(UI_ERROR "Failed to write menu items to storage.\n");
        fclose(fp);
        return 0;
    }

#ifdef _WIN32
    _chmod(MENU_STORAGE_FILE, _S_IREAD | _S_IWRITE);
#else
    chmod(MENU_STORAGE_FILE, S_IRUSR | S_IWUSR);
#endif
    fclose(fp);
    return 1;
}

int initMenu(MenuItem menu[]) {
    FILE *fp = fopen(MENU_STORAGE_FILE, "rb");
    if (fp) {
        uint32_t header[2];
        if (fread(header, sizeof(uint32_t), 2, fp) == 2 && header[0] == MENU_STORAGE_MAGIC) {
            int count = (int)header[1];
            if (count > MAX_MENU_ITEMS) count = MAX_MENU_ITEMS;
            if (fread(menu, sizeof(MenuItem), count, fp) == (size_t)count) {
                fclose(fp);
                return count;
            }
        }
        fclose(fp);
    }

    // Initialize with default items if file does not exist or was corrupted
    for (int i = 0; i < 6; i++) {
        menu[i] = DEFAULT_MENU[i];
    }
    saveMenuToStorage(menu, 6);
    return 6;
}

void displayMenu(const MenuItem menu[], int count) {
    printf("\n" C_CARD_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════╗\n");
    printf("  ║                     COLLEGE CANTEEN MENU                      ║\n");
    printf("  ╠══════╦═══════════════════════════════════════╦════════════════╣\n");
    printf("  ║ %-4s ║ %-29s ║ %-14s ║\n", "ID", "Item Name", "Price (Rs)");
    printf("  ╠══════╬═══════════════════════════════════════╬════════════════╣\n");

    for (int i = 0; i < count; i++) {
        printf("  ║ " C_CARD_TITLE "%-4d" C_CARD_CYAN " ║ " C_CARD_TITLE "%-29s" C_CARD_CYAN " ║ " C_CARD_GREEN "Rs %11.2f" C_CARD_CYAN " ║\n",
               menu[i].id, menu[i].name, menu[i].price);
    }
    printf("  ╚══════╩═══════════════════════════════════════╩════════════════╝\n" C_RESET);
    printf("\033[1;33m  ★ SPECIAL OFFER: Get 10%% OFF on all orders above Rs %.2f!\033[0m\n\n", DISCOUNT_THRESHOLD);
}

int addMenuItem(MenuItem menu[], int *count, const char *name, float price) {
    if (*count >= MAX_MENU_ITEMS) {
        printf(UI_ERROR "Cannot add item. Menu is full (Max %d items).\n", MAX_MENU_ITEMS);
        return 0;
    }

    if (price <= 0.0f) {
        printf(UI_ERROR "Item price must be greater than zero.\n");
        return 0;
    }

    // Determine unique auto-incremented Item ID
    int highestId = 0;
    for (int i = 0; i < *count; i++) {
        if (menu[i].id > highestId) {
            highestId = menu[i].id;
        }
    }

    int newIndex = *count;
    menu[newIndex].id = highestId + 1;
    strncpy(menu[newIndex].name, name, sizeof(menu[newIndex].name) - 1);
    menu[newIndex].name[sizeof(menu[newIndex].name) - 1] = '\0';
    menu[newIndex].price = price;

    (*count)++;
    saveMenuToStorage(menu, *count);
    printf(UI_SUCCESS "Added item: [ID: %d] %s - Rs %.2f\n", menu[newIndex].id, menu[newIndex].name, menu[newIndex].price);
    return 1;
}

int removeMenuItem(MenuItem menu[], int *count, int itemId) {
    int foundIndex = -1;
    for (int i = 0; i < *count; i++) {
        if (menu[i].id == itemId) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf(UI_ERROR "Item ID %d not found in menu.\n", itemId);
        return 0;
    }

    char removedName[40];
    strcpy(removedName, menu[foundIndex].name);

    for (int i = foundIndex; i < (*count) - 1; i++) {
        menu[i] = menu[i + 1];
    }
    (*count)--;

    saveMenuToStorage(menu, *count);
    printf(UI_SUCCESS "Removed item [ID: %d] '%s' from menu.\n", itemId, removedName);
    return 1;
}

int updateMenuItemPrice(MenuItem menu[], int count, int itemId, float newPrice) {
    if (newPrice <= 0.0f) {
        printf(UI_ERROR "Price must be greater than zero.\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        if (menu[i].id == itemId) {
            float oldPrice = menu[i].price;
            menu[i].price = newPrice;
            saveMenuToStorage(menu, count);
            printf(UI_SUCCESS "Updated '%s' [ID: %d] price from Rs %.2f to Rs %.2f\n",
                   menu[i].name, itemId, oldPrice, newPrice);
            return 1;
        }
    }

    printf(UI_ERROR "Item ID %d not found in menu.\n", itemId);
    return 0;
}
