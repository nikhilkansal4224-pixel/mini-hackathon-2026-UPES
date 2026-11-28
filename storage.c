#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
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

#define STORAGE_VERSION 1

static const unsigned char CRYPTO_KEY[] = {0x5F, 0xA3, 0x19, 0x7E, 0xC4, 0x82, 0xD1, 0x3B};

static unsigned int computeChecksum(const StoredOrder *order) {
    const unsigned char *ptr = (const unsigned char *)order;
    size_t dataLen = offsetof(StoredOrder, checksum);
    unsigned int sum = 0x55AA55AA;

    for (size_t i = 0; i < dataLen; i++) {
        sum = ((sum << 5) | (sum >> 27)) + ptr[i];
    }
    return sum;
}

static void cipherPayload(unsigned char *buffer, size_t length) {
    size_t keyLen = sizeof(CRYPTO_KEY);
    for (size_t i = 0; i < length; i++) {
        buffer[i] ^= CRYPTO_KEY[i % keyLen];
    }
}

int getNextOrderId(void) {
    FILE *fp = fopen(STORAGE_FILE, "rb");
    if (!fp) {
        return 1001;
    }

    uint32_t header[2];
    if (fread(header, sizeof(uint32_t), 2, fp) != 2 || header[0] != STORAGE_MAGIC) {
        fclose(fp);
        return 1001;
    }

    int maxId = 1000;
    StoredOrder record;
    while (fread(&record, sizeof(StoredOrder), 1, fp) == 1) {
        cipherPayload((unsigned char *)&record, sizeof(StoredOrder));
        if (record.orderId > maxId) {
            maxId = record.orderId;
        }
    }

    fclose(fp);
    return maxId + 1;
}

int saveOrderToStorage(int orderId, const char *customerName, const char *customerPhone, const OrderItem cart[], int cartCount, float subtotal, float discount, float finalTotal, const char *couponCode) {
    FILE *fp = fopen(STORAGE_FILE, "r+b");

    if (!fp) {
        fp = fopen(STORAGE_FILE, "w+b");
        if (!fp) {
            printf(UI_ERROR "Could not create storage file.\n");
            return 0;
        }

        uint32_t header[2] = {STORAGE_MAGIC, STORAGE_VERSION};
        if (fwrite(header, sizeof(uint32_t), 2, fp) != 2) {
            printf(UI_ERROR "Failed to write storage header.\n");
            fclose(fp);
            return 0;
        }

#ifdef _WIN32
        _chmod(STORAGE_FILE, _S_IREAD | _S_IWRITE);
#else
        chmod(STORAGE_FILE, S_IRUSR | S_IWUSR);
#endif
    } else {
        uint32_t header[2];
        if (fread(header, sizeof(uint32_t), 2, fp) != 2 || header[0] != STORAGE_MAGIC) {
            printf(UI_ERROR "Storage file header is invalid or corrupted.\n");
            fclose(fp);
            return 0;
        }
        fseek(fp, 0, SEEK_END);
    }

    StoredOrder record;
    memset(&record, 0, sizeof(StoredOrder));
    record.orderId = orderId;
    if (customerName && strlen(customerName) > 0) {
        strncpy(record.customerName, customerName, sizeof(record.customerName) - 1);
    } else {
        strcpy(record.customerName, "Walk-in");
    }
    if (customerPhone && strlen(customerPhone) > 0) {
        strncpy(record.customerPhone, customerPhone, sizeof(record.customerPhone) - 1);
    } else {
        strcpy(record.customerPhone, "N/A");
    }
    record.timestamp = time(NULL);
    record.itemCount = (cartCount > MAX_CART_ITEMS) ? MAX_CART_ITEMS : cartCount;
    for (int i = 0; i < record.itemCount; i++) {
        record.items[i] = cart[i];
    }
    record.subtotal = subtotal;
    record.discount = discount;
    record.finalTotal = finalTotal;
    if (couponCode && strlen(couponCode) > 0) {
        strncpy(record.couponCode, couponCode, sizeof(record.couponCode) - 1);
    } else {
        strcpy(record.couponCode, "NONE");
    }
    record.checksum = computeChecksum(&record);

    cipherPayload((unsigned char *)&record, sizeof(StoredOrder));

    if (fwrite(&record, sizeof(StoredOrder), 1, fp) != 1) {
        printf(UI_ERROR "Failed to write order to storage.\n");
        fclose(fp);
        return 0;
    }

    fflush(fp);
    fclose(fp);
    return 1;
}

void displayOrderHistory(void) {
    FILE *fp = fopen(STORAGE_FILE, "rb");
    if (!fp) {
        printf("\n" C_CARD_CYAN);
        printf("  ╔═══════════════════════════════════════════════════════════════╗\n");
        printf("  ║                     PAST ORDERS HISTORY                       ║\n");
        printf("  ╚═══════════════════════════════════════════════════════════════╝\n" C_RESET);
        printf(UI_INFO "No order history found yet. Storage initializes on first checkout.\n");
        return;
    }

    uint32_t header[2];
    if (fread(header, sizeof(uint32_t), 2, fp) != 2 || header[0] != STORAGE_MAGIC) {
        printf("\n" UI_ERROR "Invalid storage signature or file corrupted.\n");
        fclose(fp);
        return;
    }

    printf("\n" C_CARD_BLUE);
    printf("  ╔═════════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("  ║                               SECURE ORDER HISTORY                                      ║\n");
    printf("  ╠══════════╦══════════════════╦════════════╦═════════════╦═════════════╦══════════════════╣\n");
    printf("  ║ %-8s ║ %-16s ║ %-10s ║ %-11s ║ %-11s ║ %-16s ║\n",
           "Order ID", "Date / Time", "Items", "Subtotal", "Discount", "Total (Rs)");
    printf("  ╠══════════╬══════════════════╬════════════╬═════════════╬═════════════╬══════════════════╣\n");

    StoredOrder record;
    int count = 0;
    float cumulativeRevenue = 0.0f;
    float cumulativeDiscounts = 0.0f;

    while (fread(&record, sizeof(StoredOrder), 1, fp) == 1) {
        cipherPayload((unsigned char *)&record, sizeof(StoredOrder));

        unsigned int expectedChecksum = computeChecksum(&record);
        if (record.checksum != expectedChecksum) {
            printf(UI_WARNING "Order record %d failed integrity check (corrupted/tampered).\n", record.orderId);
            continue;
        }

        char timeBuffer[26];
        struct tm *tmInfo = localtime(&record.timestamp);
        if (tmInfo) {
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M", tmInfo);
        } else {
            strcpy(timeBuffer, "Unknown");
        }

        printf("  ║ " C_CARD_TITLE "#%-7d" C_CARD_BLUE " ║ " C_CARD_CYAN "%-16s" C_CARD_BLUE " ║ " C_CARD_TITLE "%-10d" C_CARD_BLUE " ║ " C_CARD_TITLE "%11.2f" C_CARD_BLUE " ║ " C_CARD_AMBER "%11.2f" C_CARD_BLUE " ║ " C_CARD_GREEN "Rs %13.2f" C_CARD_BLUE " ║\n",
               record.orderId,
               timeBuffer,
               record.itemCount,
               record.subtotal,
               record.discount,
               record.finalTotal);

        printf("  ║ " C_CARD_TITLE "  ⤷ Customer: \033[1;37m%-18.18s\033[0m | Phone: \033[1;36m%-14.14s\033[0m | Items: ",
               record.customerName, record.customerPhone);
        for (int i = 0; i < record.itemCount; i++) {
            printf("%dx %s%s", record.items[i].quantity, record.items[i].name,
                   (i == record.itemCount - 1) ? "" : ", ");
        }
        if (strlen(record.couponCode) > 0 && strcmp(record.couponCode, "NONE") != 0) {
            printf(" | Coupon: \033[1;33m%s\033[0m", record.couponCode);
        }
        printf(C_CARD_BLUE " ║\n");

        cumulativeRevenue += record.finalTotal;
        cumulativeDiscounts += record.discount;
        count++;
    }

    fclose(fp);

    printf("  ╚══════════╩══════════════════╩════════════╩═════════════╩═════════════╩══════════════════╝\n" C_RESET);
    if (count == 0) {
        printf(UI_INFO "No valid orders stored yet.\n\n");
    } else {
        printf(C_CARD_GREEN "\n  ┌───────────────────────────────┬───────────────────────────────┬───────────────────────────────┐\n");
        printf("  │ " C_CARD_TITLE "Total Orders: %-15d" C_CARD_GREEN " │ " C_CARD_TITLE "Discounts: Rs %-13.2f" C_CARD_GREEN " │ " C_CARD_TITLE "Net Revenue: " C_CARD_GREEN "Rs %-12.2f" C_CARD_GREEN " │\n",
               count, cumulativeDiscounts, cumulativeRevenue);
        printf("  └───────────────────────────────┴───────────────────────────────┴───────────────────────────────┘\n\n" C_RESET);
    }
}

typedef struct {
    char name[40];
    int totalQty;
    float totalSales;
} ItemAnalytics;

void displayDetailedRevenueAnalytics(void) {
    FILE *fp = fopen(STORAGE_FILE, "rb");
    if (!fp) {
        printf("\n" UI_INFO "No sales data available yet. Please complete orders first.\n");
        return;
    }

    uint32_t header[2];
    if (fread(header, sizeof(uint32_t), 2, fp) != 2 || header[0] != STORAGE_MAGIC) {
        printf("\n" UI_ERROR "Storage file signature mismatch or file corrupted.\n");
        fclose(fp);
        return;
    }

    StoredOrder record;
    int totalOrders = 0;
    int totalItemsSold = 0;
    float grossSubtotal = 0.0f;
    float totalDiscounts = 0.0f;
    float netRevenue = 0.0f;

    ItemAnalytics itemStats[MAX_MENU_ITEMS * 2];
    int uniqueItemCount = 0;

    while (fread(&record, sizeof(StoredOrder), 1, fp) == 1) {
        cipherPayload((unsigned char *)&record, sizeof(StoredOrder));
        if (record.checksum != computeChecksum(&record)) {
            continue;
        }

        totalOrders++;
        grossSubtotal += record.subtotal;
        totalDiscounts += record.discount;
        netRevenue += record.finalTotal;

        for (int i = 0; i < record.itemCount; i++) {
            totalItemsSold += record.items[i].quantity;

            int foundIdx = -1;
            for (int j = 0; j < uniqueItemCount; j++) {
                if (strcmp(itemStats[j].name, record.items[i].name) == 0) {
                    foundIdx = j;
                    break;
                }
            }

            if (foundIdx != -1) {
                itemStats[foundIdx].totalQty += record.items[i].quantity;
                itemStats[foundIdx].totalSales += record.items[i].totalPrice;
            } else if (uniqueItemCount < (int)(sizeof(itemStats)/sizeof(itemStats[0]))) {
                strncpy(itemStats[uniqueItemCount].name, record.items[i].name, sizeof(itemStats[uniqueItemCount].name) - 1);
                itemStats[uniqueItemCount].name[sizeof(itemStats[uniqueItemCount].name) - 1] = '\0';
                itemStats[uniqueItemCount].totalQty = record.items[i].quantity;
                itemStats[uniqueItemCount].totalSales = record.items[i].totalPrice;
                uniqueItemCount++;
            }
        }
    }

    fclose(fp);

    printf("\n" C_CARD_MAGENTA);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("  ║                     ADMIN FINANCIAL & REVENUE DASHBOARD                       ║\n");
    printf("  ╠═══════════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║ " C_CARD_TITLE "%-28s" C_CARD_MAGENTA " : " C_CARD_TITLE "%-44d" C_CARD_MAGENTA "║\n", "Total Orders Completed", totalOrders);
    printf("  ║ " C_CARD_TITLE "%-28s" C_CARD_MAGENTA " : " C_CARD_CYAN "%-44d" C_CARD_MAGENTA "║\n", "Total Items Sold", totalItemsSold);
    printf("  ║ " C_CARD_TITLE "%-28s" C_CARD_MAGENTA " : " C_CARD_TITLE "Rs %-41.2f" C_CARD_MAGENTA "║\n", "Gross Sales Subtotal", grossSubtotal);
    printf("  ║ " C_CARD_TITLE "%-28s" C_CARD_MAGENTA " : " C_CARD_AMBER "Rs %-41.2f" C_CARD_MAGENTA "║\n", "Discounts Given", totalDiscounts);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║ " C_CARD_GREEN "%-28s" C_CARD_MAGENTA " : " C_CARD_GREEN "Rs %-41.2f" C_CARD_MAGENTA "║\n", "NET CANTEEN REVENUE", netRevenue);
    if (totalOrders > 0) {
        printf("  ║ " C_CARD_CYAN "%-28s" C_CARD_MAGENTA " : " C_CARD_CYAN "Rs %-41.2f" C_CARD_MAGENTA "║\n", "Average Order Value (AOV)", netRevenue / totalOrders);
    }
    printf("  ╚═══════════════════════════════════════════════════════════════════════════════╝\n\n");

    printf("  ╔═══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("  ║                          ITEM-WISE SALES BREAKDOWN                            ║\n");
    printf("  ╠══════════════════════════════╦══════════════╦═════════════════════╦═══════════╣\n");
    printf("  ║ %-28s ║ %-12s ║ %-19s ║ %-9s ║\n", "Item Name", "Units Sold", "Revenue Generated", "Share");
    printf("  ╠══════════════════════════════╬══════════════╬═════════════════════╬═══════════╣\n");

    for (int i = 0; i < uniqueItemCount; i++) {
        float share = (grossSubtotal > 0.0f) ? (itemStats[i].totalSales / grossSubtotal) * 100.0f : 0.0f;
        printf("  ║ " C_CARD_TITLE "%-28s" C_CARD_MAGENTA " ║ " C_CARD_TITLE "%-12d" C_CARD_MAGENTA " ║ " C_CARD_GREEN "Rs %16.2f" C_CARD_MAGENTA " ║ " C_CARD_CYAN "%8.1f%%" C_CARD_MAGENTA " ║\n",
               itemStats[i].name,
               itemStats[i].totalQty,
               itemStats[i].totalSales,
               share);
    }
    printf("  ╚══════════════════════════════╩══════════════╩═════════════════════╩═══════════╝\n\n" C_RESET);
}
