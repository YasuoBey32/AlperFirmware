// AlperFirmware - genel derleme yapilandirmasi
#pragma once

#ifndef ALPER_FW_VERSION
#define ALPER_FW_VERSION "2.1"
#endif

#define ALPER_FW_NAME "AlperFirmware"
#define ALPER_FW_AUTHOR "Yusuf Alper (@YasuoBey32)"

// --- Giris pinleri (karta/butonlara gore ayarla) ---
#define PIN_BTN_UP     12
#define PIN_BTN_DOWN   13
#define PIN_BTN_SELECT 14
#define PIN_BTN_BACK   15

// --- Davranis ---
#define MENU_REPEAT_MS 160   // basili tutarken tus tekrar gecikmesi
#define STATUSBAR_MS   1000  // durum cubugu yenileme periyodu

// --- Yasal / guvenlik kapisi ---
// Saldiri moduleri, operator yetki onayi vermeden calismaz.
#define REQUIRE_AUTH_CONFIRM 1
