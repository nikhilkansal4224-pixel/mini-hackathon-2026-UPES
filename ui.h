#ifndef UI_H
#define UI_H

// ANSI Formatting Codes
#define C_RESET         "\033[0m"
#define C_BOLD          "\033[1m"
#define C_DIM           "\033[2m"

// Software White Canvas Background
#define C_WHITE_BG      "\033[47m"        // Standard White Background
#define C_BLACK_TXT     "\033[30m"        // Deep Black Text
#define C_CARD          "\033[47;30m"     // White Background with Black Text

// High-Contrast Accent Colors for White Background Cards
#define C_CARD_TITLE    "\033[47;1;30m"   // Bold Black
#define C_CARD_BLUE     "\033[47;1;34m"   // Bold Blue
#define C_CARD_GREEN    "\033[47;1;32m"   // Bold Forest Green (Prices & Totals)
#define C_CARD_RED      "\033[47;1;31m"   // Bold Crimson Red
#define C_CARD_MAGENTA  "\033[47;1;35m"   // Bold Purple/Magenta
#define C_CARD_AMBER    "\033[47;1;33m"   // Bold Amber/Brown (Discounts & Warnings)
#define C_CARD_CYAN     "\033[47;1;36m"   // Bold Cyan

// Status Badges
#define UI_SUCCESS      "\033[1;32m[✔ SUCCESS]\033[0m "
#define UI_ERROR        "\033[1;31m[✖ ERROR]\033[0m "
#define UI_WARNING      "\033[1;33m[⚠ WARNING]\033[0m "
#define UI_INFO         "\033[1;34m[ℹ INFO]\033[0m "

#endif
