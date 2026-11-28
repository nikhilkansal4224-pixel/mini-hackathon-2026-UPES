# Campus Canteen Management & Billing System
*Mini Hackathon 2026 - UPES*

A cross-platform, pure C (ISO C99), high-performance compiled software with a companion **standalone White POS Software UI**, full coupon discount engine, dual covert admin triggers, and an **automated GitHub Actions CI workflow** that compiles binaries for **macOS, Windows, and Linux** in the cloud with zero local resource usage.

---

## 🌟 Cross-Platform Compatibility (Mac, Windows, Linux)

| Platform | Binary Output | Build & Terminal Support |
| :--- | :--- | :--- |
| **🍎 macOS** | `canteen_billing-macos` | Native Clang/GCC with ANSI 16-color & UTF-8 box drawing |
| **🪟 Windows** | `canteen_billing-windows-x86_64.exe` | MinGW/MSVC with `ENABLE_VIRTUAL_TERMINAL_PROCESSING` UTF-8 |
| **🐧 Linux** | `canteen_billing-linux-x86_64` | Standard GCC/Clang on all distributions (Ubuntu, Fedora, Debian) |

---

## 🔑 Dual Covert Admin Access (Zero Passwords / No Visible Buttons)
To keep administrative functions completely concealed from customers:
- **Trigger Method 1**: **Tap the 🍔 Canteen Logo 3 times rapidly** in the POS UI.
- **Trigger Method 2**: **Type `admin123` into the Coupon Slot** and press Enter.
- **Trigger Method 3 (CLI)**: Type `admin` or `admin123` at the option prompt.
- **Instant Unlock**: There is no password prompt; entering the secret sequence immediately unlocks the **Admin Control Panel** with:
  - Financial KPIs (Net Revenue, Total Orders, Food Items Sold, Discounts Awarded).
  - Item-wise Sales breakdown & percentage contribution.
  - Live Menu Item Management (Add/Delete items, update prices).

---

## 🎟️ Coupon Discount Engine
Customers can apply real promotional discount coupons in the dedicated **Coupon Slot**:

| Coupon Code | Discount Benefit |
| :--- | :--- |
| **`UPES2026`** or **`UPES20`** | **20% OFF** on the order |
| **`SAVE15`** | **15% OFF** on the order |
| **`FLAT50`** | **Flat ₹50 OFF** on the bill |
| *(None / Default)* | **10% OFF** automatically applied on orders exceeding ₹200.00 |
| **`admin123`** | **Secret Admin Trigger**: Unlocks the Admin Control Panel |

---

## ☁️ Automated Cloud Compilation via GitHub Actions
A GitHub Actions workflow ([.github/workflows/compile.yml](file:///Users/nikhil/Documents/GitHub/mini%20hackathon%202026%20UPES/.github/workflows/compile.yml)) builds standalone binaries on every push:
- Automatically matrix-builds for **macOS**, **Windows (`.exe`)**, and **Linux**.
- Download pre-compiled binaries directly from the **Actions** tab on GitHub with zero local CPU or battery usage!

---

## 🛠️ How to Run

### 1. Standalone White POS GUI Software
Open [public/index.html](file:///Users/nikhil/Documents/GitHub/mini%20hackathon%202026%20UPES/public/index.html) in any browser (Safari, Chrome, Edge):
- Features a clean white background, item grid, interactive cart, coupon slot, printable receipt popup, and 3-tap admin access.
- Works 100% standalone and offline without requiring Python or server runtimes.

### 2. Compiled C Terminal Software
```bash
# Compile locally with GCC
make

# Run the compiled software
make run
```
*(On Windows, run `canteen_billing.exe`).*
