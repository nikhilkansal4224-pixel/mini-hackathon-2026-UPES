# Campus Canteen POS & Management System
*Mini Hackathon 2026 - UPES*

A full-fledged, standalone cross-platform Desktop Application that runs in **its own native window with its own application icon** (not in the terminal!). Includes a white-theme POS interface, real promotional coupon engine, dual covert admin triggers, and an automated GitHub Actions CI workflow for **macOS, Windows, and Linux**.

---

## 🖥️ Native Window Desktop Applications

Unlike basic terminal scripts, this system builds as a native desktop application:

| Platform | Native App Window | Features |
| :--- | :--- | :--- |
| **🍎 macOS** | **`Campus Canteen.app`** | Native Cocoa & WebKit desktop window, custom burger app icon (`AppIcon.icns`), Dock integration, menu bar, and zero terminal window. |
| **🪟 Windows** | **`CampusCanteen_Windows.exe`** | Compiled with `-mwindows` so it opens its own native window directly without opening a command prompt/console. |
| **🐧 Linux** | **`canteen_billing-linux-x86_64`** | Standalone native Linux binary with full UTF-8 white card interface. |

---

## 🚀 How to Launch in its Own Window

### On macOS (Double-Clickable Desktop App)
You can launch `Campus Canteen.app` directly from Finder or via terminal:
```bash
# Build the native macOS desktop app bundle
make app

# Launch in its own window (with Dock icon & native window frame)
make run-app
```
*(Or simply double-click **`Campus Canteen.app`** in Finder!)*

### On Windows
Double-click **`CampusCanteen_Windows.exe`** to launch in its own standalone window without any terminal console.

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

## ☁️ Download Pre-Built Binaries from GitHub
A GitHub Actions workflow ([.github/workflows/compile.yml](file:///Users/nikhil/Documents/GitHub/mini%20hackathon%202026%20UPES/.github/workflows/compile.yml)) builds standalone desktop packages in the cloud:
- **`Campus_Canteen_macOS.zip`** (Unzip to get `Campus Canteen.app`)
- **`CampusCanteen_Windows.exe`** (Windows Desktop Application)
- **`canteen_billing-linux-x86_64`** (Linux Binary)

Download them directly from the **Actions** tab on GitHub with zero local CPU or battery usage!
