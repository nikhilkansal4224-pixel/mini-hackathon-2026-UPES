# Campus Canteen POS & Management System
*Mini Hackathon 2026 - UPES*

A full-fledged, standalone cross-platform Desktop Application that runs in **its own native window with its own application icon** (not in the terminal!). Includes a white-theme POS interface, real promotional coupon engine, dual covert admin triggers, and automated GitHub Actions CI/CD pipeline building **standalone installers for macOS, Windows, and Linux** published directly to GitHub Releases.

---

## 📦 Download Standalone Installers (GitHub Releases)

Pre-built production installers are automatically built and published via GitHub Actions. **No compiler, runtime, or source code needed!**

| Platform | Installer Package | Format | How to Install |
| :--- | :--- | :--- | :--- |
| **🍏 macOS** | **`Campus_Canteen_macOS_Installer.dmg`** | Apple Disk Image (DMG) | Open `.dmg` and drag **Campus Canteen** to Applications. Runs as a native `.app` with Dock icon and native window! |
| **🪟 Windows** | **`Campus_Canteen_Windows_Setup.exe`** | NSIS Setup Wizard | Run setup to install to Program Files, creating Desktop and Start Menu shortcuts. Opens standalone window without console! |
| **🐧 Linux (Debian/Ubuntu)** | **`campus-canteen_1.0.0_amd64.deb`** | Debian Package | Install with `sudo dpkg -i campus-canteen_1.0.0_amd64.deb`. Adds application menu entry and icon. |
| **🐧 Linux (Portable)** | **`campus-canteen-1.0.0-linux-x86_64.tar.gz`** | Tarball Archive | Extract and run `./campus-canteen`. |

---

## 🖥️ Native Window Desktop Applications

Unlike basic terminal scripts, this system builds as a native desktop application:

| Platform | Native App Window | Features |
| :--- | :--- | :--- |
| **🍎 macOS** | **`Campus Canteen.app`** | Native Cocoa & WebKit desktop window, custom burger app icon (`AppIcon.icns`), Dock integration, menu bar, and zero terminal window. |
| **🪟 Windows** | **`CampusCanteen_Windows.exe`** | Compiled with `-mwindows` so it opens its own native window directly without opening a command prompt/console. |
| **🐧 Linux** | **`campus-canteen`** | Standalone native Linux desktop launcher with menu desktop entry and icon. |

---

## 🚀 How to Launch Locally (Optional)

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
Run **`Campus_Canteen_Windows_Setup.exe`** or double-click **`CampusCanteen_Windows.exe`** to launch in its own standalone window without any terminal console.

### On Linux
Run `campus-canteen` or launch from the Application Menu.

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

## ☁️ Automated GitHub Actions CI/CD Pipeline
The workflow in [`.github/workflows/compile.yml`](.github/workflows/compile.yml):
1. Builds native macOS bundle and packages `Campus_Canteen_macOS_Installer.dmg`.
2. Compiles Windows C binaries and builds `Campus_Canteen_Windows_Setup.exe` via NSIS.
3. Builds Linux binaries, generates `.deb` package and portable `.tar.gz`.
4. Publishes a GitHub Release containing **strictly the installers** (no source code required).
