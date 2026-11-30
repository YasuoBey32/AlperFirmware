// AlperFirmware - modul kayit defteri
// Her menu ogesi bir module karsilik gelir. Modul kontrolu alir, isini yapar;
// operator BACK'e basinca menuye doner.
#pragma once
#include <Arduino.h>

typedef void (*AlperModuleFn)();

struct AlperModule {
  const char*   label;     // menu etiketi
  AlperModuleFn run;       // giris noktasi
  bool          offensive; // yetki onayi arkasinda mi
};

// --- modul giris noktalari (modules.cpp icinde) ---
void mod_wifi_scan();
void mod_deauth();
void mod_beacon_spam();
void mod_ble_sniff();
void mod_wardrive();
void mod_packet_mon();
void mod_settings();

// Tam olarak UI tasarimindaki sirada.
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
