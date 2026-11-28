#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "canteen.h"

void addToOrder(OrderItem cart[], int *cartCount, const MenuItem menu[], int menuCount, int itemId, int qty) {
    int menuIndex = -1;

    for (int i = 0; i < menuCount; i++) {
        if (menu[i].id == itemId) {
            menuIndex = i;
            break;
        }
    }

    if (menuIndex == -1) {
        printf(UI_ERROR "Invalid Item ID (%d). Please select from the menu.\n", itemId);
        return;
    }

    if (qty <= 0) {
        printf(UI_ERROR "Quantity must be at least 1.\n");
        return;
    }

    for (int i = 0; i < *cartCount; i++) {
        if (cart[i].itemId == itemId) {
            cart[i].quantity += qty;
            cart[i].totalPrice = cart[i].quantity * cart[i].unitPrice;
            printf(UI_SUCCESS "Updated: %s (New Qty: %d, Total: Rs %.2f)\n",
                   cart[i].name, cart[i].quantity, cart[i].totalPrice);
            return;
        }
    }

    if (*cartCount < MAX_CART_ITEMS) {
        OrderItem newItem;
        newItem.itemId = menu[menuIndex].id;
        strncpy(newItem.name, menu[menuIndex].name, sizeof(newItem.name) - 1);
        newItem.name[sizeof(newItem.name) - 1] = '\0';
        newItem.unitPrice = menu[menuIndex].price;
        newItem.quantity = qty;
        newItem.totalPrice = qty * menu[menuIndex].price;

        cart[*cartCount] = newItem;
        (*cartCount)++;
        printf(UI_SUCCESS "Added to order: %d x %s (Rs %.2f)\n",
               qty, newItem.name, newItem.totalPrice);
    } else {
        printf(UI_WARNING "Order cart is full! (Max %d distinct items).\n", MAX_CART_ITEMS);
    }
}

void viewCurrentCart(const OrderItem cart[], int cartCount) {
    if (cartCount == 0) {
        printf("\n" UI_INFO "Your current cart is empty. Add items using option 2.\n");
        return;
    }

    printf("\n" C_CARD_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════╗\n");
    printf("  ║                      CURRENT ORDER CART                       ║\n");
    printf("  ╠══════════════════════╦══════╦════════════════╦════════════════╣\n");
    printf("  ║ %-20s ║ %-4s ║ %-14s ║ %-14s ║\n", "Item", "Qty", "Rate (Rs)", "Amount (Rs)");
    printf("  ╠══════════════════════╬══════╬════════════════╬════════════════╣\n");

    float subtotal = 0.0f;
    for (int i = 0; i < cartCount; i++) {
        printf("  ║ " C_CARD_TITLE "%-20s" C_CARD_CYAN " ║ " C_CARD_TITLE "%-4d" C_CARD_CYAN " ║ " C_CARD_TITLE "%14.2f" C_CARD_CYAN " ║ " C_CARD_GREEN "%14.2f" C_CARD_CYAN " ║\n",
               cart[i].name,
               cart[i].quantity,
               cart[i].unitPrice,
               cart[i].totalPrice);
        subtotal += cart[i].totalPrice;
    }

    float discount = calculateDiscount(subtotal);
    float estimatedTotal = subtotal - discount;

    printf("  ╠══════════════════════╩══════╩════════════════╩════════════════╣\n");
    printf("  ║ " C_CARD_TITLE "%-44s" C_CARD_CYAN "   " C_CARD_TITLE "%14.2f" C_CARD_CYAN " ║\n", "Estimated Subtotal (Rs):", subtotal);
    if (discount > 0.0f) {
        char discountStr[20];
        snprintf(discountStr, sizeof(discountStr), "-%.2f", discount);
        printf("  ║ " C_CARD_AMBER "%-44s" C_CARD_CYAN "   " C_CARD_AMBER "%14s" C_CARD_CYAN " ║\n", "Estimated Discount (10%):", discountStr);
    }
    printf("  ╠═══════════════════════════════════════════════════════════════╣\n");
    printf("  ║ " C_CARD_GREEN "%-44s" C_CARD_CYAN "   " C_CARD_GREEN "Rs %11.2f" C_CARD_CYAN " ║\n", "Estimated Payable (Rs):", estimatedTotal);
    printf("  ╚═══════════════════════════════════════════════════════════════╝\n" C_RESET);
    printf("\033[1;33m  💡 Tip: You can apply special coupons (e.g. UPES20) during checkout!\033[0m\n\n");
}

float calculateSubtotal(const OrderItem cart[], int cartCount) {
    float subtotal = 0.0f;
    for (int i = 0; i < cartCount; i++) {
        subtotal += cart[i].totalPrice;
    }
    return subtotal;
}

float calculateDiscount(float subtotal) {
    if (subtotal > DISCOUNT_THRESHOLD) {
        return subtotal * DISCOUNT_RATE;
    }
    return 0.0f;
}

float calculateDiscountWithCoupon(float subtotal, const char *couponCode, char *discountLabel, size_t labelSize) {
    char upperCode[32];
    size_t i;
    for (i = 0; couponCode[i] && i < sizeof(upperCode) - 1; i++) {
        upperCode[i] = toupper((unsigned char)couponCode[i]);
    }
    upperCode[i] = '\0';

    if (strcmp(upperCode, "UPES2026") == 0 || strcmp(upperCode, "UPES20") == 0) {
        float disc = subtotal * 0.20f; // 20% discount
        snprintf(discountLabel, labelSize, "Coupon %s (20%% OFF)", upperCode);
        return disc;
    } else if (strcmp(upperCode, "SAVE15") == 0) {
        float disc = subtotal * 0.15f; // 15% discount
        snprintf(discountLabel, labelSize, "Coupon SAVE15 (15%% OFF)");
        return disc;
    } else if (strcmp(upperCode, "FLAT50") == 0) {
        float disc = (subtotal > 50.0f) ? 50.0f : subtotal;
        snprintf(discountLabel, labelSize, "Coupon FLAT50 (Flat Rs 50 OFF)");
        return disc;
    }

    // Default volume discount
    if (subtotal > DISCOUNT_THRESHOLD) {
        snprintf(discountLabel, labelSize, "Volume Discount (10%% > Rs 200)");
        return subtotal * DISCOUNT_RATE;
    }

    snprintf(discountLabel, labelSize, "Discount");
    return 0.0f;
}

void printFinalBill(int orderId, const char *customerName, const char *customerPhone, const OrderItem cart[], int cartCount, const char *couponCode) {
    if (cartCount == 0) {
        printf("\n" UI_WARNING "No items ordered. Cart is empty.\n");
        return;
    }

    float subtotal = calculateSubtotal(cart, cartCount);
    char discountLabel[48];
    float discount = calculateDiscountWithCoupon(subtotal, couponCode, discountLabel, sizeof(discountLabel));
    float finalTotal = subtotal - discount;

    time_t now = time(NULL);
    char timeStr[26];
    struct tm *tmInfo = localtime(&now);
    if (tmInfo) {
        strftime(timeStr, sizeof(timeStr), "%a %b %d %H:%M:%S %Y", tmInfo);
    } else {
        strcpy(timeStr, "N/A");
    }

    printf("\n" C_CARD_GREEN);
    printf("  ╔═══════════════════════════════════════════════════════════════╗\n");
    printf("  ║                      FINAL CANTEEN BILL                       ║\n");
    printf("  ║ " C_CARD_MAGENTA "Order ID: #%-7d" C_CARD_GREEN "               " C_CARD_CYAN "%24s" C_CARD_GREEN " ║\n", orderId, timeStr);
    printf("  ║ " C_CARD_TITLE "Customer: %-26.26s" C_CARD_GREEN "  " C_CARD_TITLE "Phone: %-16.16s" C_CARD_GREEN " ║\n",
           (customerName && strlen(customerName) > 0) ? customerName : "Walk-in",
           (customerPhone && strlen(customerPhone) > 0) ? customerPhone : "N/A");
    printf("  ╠══════════════════════╦══════╦════════════════╦════════════════╣\n");
    printf("  ║ %-20s ║ %-4s ║ %-14s ║ %-14s ║\n", "Item", "Qty", "Rate (Rs)", "Amount (Rs)");
    printf("  ╠══════════════════════╬══════╬════════════════╬════════════════╣\n");

    for (int i = 0; i < cartCount; i++) {
        printf("  ║ " C_CARD_TITLE "%-20s" C_CARD_GREEN " ║ " C_CARD_TITLE "%-4d" C_CARD_GREEN " ║ " C_CARD_TITLE "%14.2f" C_CARD_GREEN " ║ " C_CARD_CYAN "%14.2f" C_CARD_GREEN " ║\n",
               cart[i].name,
               cart[i].quantity,
               cart[i].unitPrice,
               cart[i].totalPrice);
    }

    printf("  ╠══════════════════════╩══════╩════════════════╩════════════════╣\n");
    printf("  ║ " C_CARD_TITLE "%-44s" C_CARD_GREEN "   " C_CARD_TITLE "%14.2f" C_CARD_GREEN " ║\n", "Subtotal (Rs):", subtotal);

    if (discount > 0.0f) {
        char discountStr[20];
        snprintf(discountStr, sizeof(discountStr), "-%.2f", discount);
        printf("  ║ " C_CARD_AMBER "%-44s" C_CARD_GREEN "   " C_CARD_AMBER "%14s" C_CARD_GREEN " ║\n", discountLabel, discountStr);
    } else {
        printf("  ║ " C_CARD_TITLE "%-44s" C_CARD_GREEN "   " C_CARD_TITLE "%14.2f" C_CARD_GREEN " ║\n", "Discount:", 0.0f);
    }

    printf("  ╠═══════════════════════════════════════════════════════════════╣\n");
    printf("  ║ " C_CARD_AMBER "%-44s" C_CARD_GREEN "   " C_CARD_GREEN "Rs %11.2f" C_CARD_GREEN " ║\n", "TOTAL PAYABLE (Rs):", finalTotal);
    printf("  ╚═══════════════════════════════════════════════════════════════╝\n" C_RESET);
    printf("\033[1;36m           ★ Thank you for your order! Enjoy your meal! ★        \033[0m\n\n");
}
