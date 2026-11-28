# Campus Canteen Management & Billing System
*Mini Hackathon 2026 - UPES*

A pure C (C99), high-performance compiled software with a companion **standalone White POS Software UI**, full coupon discount engine, covert admin triggers, and an **automated GitHub Actions CI workflow** that compiles the software in the cloud with zero local resource usage.

---

## 🌟 Key Features

### 1. Dual Covert Admin Access (Zero Passwords / No Visible Buttons)
To keep administrative functions completely concealed from customers:
- **Trigger Method 1**: **Tap the 🍔 Canteen Logo 3 times rapidly**.
- **Trigger Method 2**: **Type `admin123` into the Coupon Slot** and submit.
- **Trigger Method 3 (CLI)**: Type `admin` or `admin123` at the prompt.
- **Instant Unlock**: There is no password prompt; entering the secret sequence immediately unlocks the **Admin Control Panel** with:
  - Financial KPIs (Net Revenue, Total Orders, Food Items Sold, Discounts Awarded).
  - Item-wise Sales breakdown & percentage contribution.
  - Live Menu Item Management (Add/Delete items, update prices).

---

### 2. Coupon Discount Engine
Customers can apply real promotional discount coupons in the dedicated **Coupon Slot**:

| Coupon Code | Discount Benefit |
| :--- | :--- |
| **`UPES2026`** / **`UPES20`** | **20% OFF** on the entire order |
| **`SAVE15`** | **15% OFF** on the order |
| **`FLAT50`** | **Flat ₹50 OFF** on the bill |
| *(None / Default)* | **10% OFF** automatically applied on all orders exceeding ₹200.00 |

*Typing `admin123` in this same coupon slot covertly unlocks the Admin Control Panel!*

---

### 3. Automated Cloud Compilation via GitHub Actions
A GitHub Actions workflow ([.github/workflows/compile.yml](file:///Users/nikhil/Documents/GitHub/mini%20hackathon%202026%20UPES/.github/workflows/compile.yml)) is pre-configured:
- Compiles the Pure C codebase on GitHub's cloud runners on every push or manual click.
- Produces pre-compiled, standalone executables for:
  - **Linux (`canteen_billing-linux-x86_64`)**
  - **macOS (`canteen_billing-macos`)**
- Download pre-compiled binaries from the **Actions** tab on GitHub with zero local CPU or battery usage!

---

## 🛠️ How to Run

### 1. Standalone White POS GUI Software
Simply open [public/index.html](file:///Users/nikhil/Documents/GitHub/mini%20hackathon%202026%20UPES/public/index.html) in your browser:
- Features a clean white background, item grid, interactive cart, coupon slot, printable receipt popup, and 3-tap admin access.
- Works 100% standalone and offline without requiring Python or server runtimes.

### 2. Compiled C Terminal Software
```bash
# Compile locally with GCC (C99 strict warnings)
make

# Run the compiled software
make run
```
*(During checkout, the software prompts for coupon codes where you can enter `UPES20` or covertly enter `admin123` to access the admin panel!)*
