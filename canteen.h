#ifndef CANTEEN_H
#define CANTEEN_H

#include <time.h>
#include <stdint.h>
#include "ui.h"

#define MAX_MENU_ITEMS 50
#define MAX_CART_ITEMS 20
#define DISCOUNT_THRESHOLD 200.0
#define DISCOUNT_RATE 0.10  // 10% auto-discount
#define STORAGE_FILE "canteen_records.bin"
#define MENU_STORAGE_FILE "canteen_menu.bin"
#define STORAGE_MAGIC 0x43414E54 // "CANT"
#define MENU_STORAGE_MAGIC 0x4D454E55 // "MENU"
#define ADMIN_SECRET_CODE "admin123"

#define MAX_CUSTOMER_NAME 64
#define MAX_PHONE_LEN 24

typedef struct {
    int id;
    char name[40];
    float price;
} MenuItem;

typedef struct {
    int itemId;
    char name[40];
    float unitPrice;
    int quantity;
    float totalPrice;
} OrderItem;

// Persistent Secure Storage Structure
typedef struct {
    int orderId;
    char customerName[MAX_CUSTOMER_NAME];
    char customerPhone[MAX_PHONE_LEN];
    time_t timestamp;
    int itemCount;
    OrderItem items[MAX_CART_ITEMS];
    float subtotal;
    float discount;
    float finalTotal;
    char couponCode[16];
    unsigned int checksum;
} StoredOrder;

// Menu Module Prototypes
int initMenu(MenuItem menu[]);
int saveMenuToStorage(const MenuItem menu[], int count);
void displayMenu(const MenuItem menu[], int count);
int addMenuItem(MenuItem menu[], int *count, const char *name, float price);
int removeMenuItem(MenuItem menu[], int *count, int itemId);
int updateMenuItemPrice(MenuItem menu[], int count, int itemId, float newPrice);

// Billing & Coupon Module Prototypes
void addToOrder(OrderItem cart[], int *cartCount, const MenuItem menu[], int menuCount, int itemId, int qty);
void viewCurrentCart(const OrderItem cart[], int cartCount);
float calculateSubtotal(const OrderItem cart[], int cartCount);
float calculateDiscount(float subtotal);
float calculateDiscountWithCoupon(float subtotal, const char *couponCode, char *discountLabel, size_t labelSize);
void printFinalBill(int orderId, const char *customerName, const char *customerPhone, const OrderItem cart[], int cartCount, const char *couponCode);

// Storage & Analytics Module Prototypes
int getNextOrderId(void);
int saveOrderToStorage(int orderId, const char *customerName, const char *customerPhone, const OrderItem cart[], int cartCount, float subtotal, float discount, float finalTotal, const char *couponCode);
void displayOrderHistory(void);
void displayDetailedRevenueAnalytics(void);

// Admin Module Prototypes
void runAdminPanel(MenuItem menu[], int *menuCount);

// Utility
void clearInputBuffer(void);

#endif
