// AlperFirmware - global build configuration
#pragma once

#ifndef ALPER_FW_VERSION
#define ALPER_FW_VERSION "2.1"
#endif

#define ALPER_FW_NAME "AlperFirmware"
#define ALPER_FW_AUTHOR "Yusuf Alper (@YasuoBey32)"

// --- Input pins (adjust to your board/buttons) ---
#define PIN_BTN_UP     12
#define PIN_BTN_DOWN   13
#define PIN_BTN_SELECT 14
#define PIN_BTN_BACK   15

// --- Behaviour ---
#define MENU_REPEAT_MS 160   // key repeat delay while held
#define STATUSBAR_MS   1000  // status bar refresh period

// --- Legal / safety gate ---
// Offensive modules refuse to run until the operator confirms authorization.
#define REQUIRE_AUTH_CONFIRM 1
