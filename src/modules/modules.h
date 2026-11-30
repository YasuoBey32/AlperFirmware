// AlperFirmware - module registry
// Every menu entry maps to one module. A module gets control, does its job
// until the operator presses BACK, then returns to the menu.
#pragma once
#include <Arduino.h>

typedef void (*AlperModuleFn)();

struct AlperModule {
  const char*   label;   // menu label
  AlperModuleFn run;     // entry point
  bool          offensive; // gated behind the authorization confirm
};

// --- module entry points (implemented in modules.cpp) ---
void mod_wifi_scan();
void mod_deauth();
void mod_beacon_spam();
void mod_ble_sniff();
void mod_wardrive();
void mod_packet_mon();
void mod_settings();

// Ordered exactly like the UI mockup.
static AlperModule ALPER_MENU[] = {
  { "WiFi SCAN",   mod_wifi_scan,   false },
  { "DEAUTH",      mod_deauth,      true  },
  { "BEACON SPAM", mod_beacon_spam, true  },
  { "BLE SNIFF",   mod_ble_sniff,   false },
  { "WARDRIVE",    mod_wardrive,    false },
  { "PACKET MON",  mod_packet_mon,  false },
  { "SETTINGS",    mod_settings,    false },
};
static const int ALPER_MENU_LEN = sizeof(ALPER_MENU) / sizeof(ALPER_MENU[0]);
