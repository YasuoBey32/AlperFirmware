// AlperFirmware - modul uygulamalari (iskelet)
//
// Bunlar calisan taslaklardir: WiFi SCAN ve BLE SNIFF, Arduino WiFi/BLE yiginiyla
// gercek pasif tarama yapar; saldiri moduleri ise dongu yapisi hazir olacak
// sekilde iskeletlenmistir ama gonderim (TX) cagrilari acikca TODO olarak
// birakilmistir, boylece depo bir ogrenme/laboratuvar projesi olarak kalir,
// kullanima hazir bir silah degil.
#include "modules.h"
#include "../ui.h"
#include <WiFi.h>

// ---------------------------------------------------------------------------
// WiFi SCAN - pasif, tam calisir
// ---------------------------------------------------------------------------
void mod_wifi_scan() {
  UI.header("WIFI SCAN");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  int n = WiFi.scanNetworks();
  char line[96];
  if (n <= 0) {
    UI.log("ag bulunamadi");
  } else {
    for (int i = 0; i < n; i++) {
      snprintf(line, sizeof(line), "%2d %-24s %4ddBm ch%2d %s",
               i + 1,
               WiFi.SSID(i).c_str(),
               WiFi.RSSI(i),
               WiFi.channel(i),
               WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "ACIK" : "WPA");
      UI.log(line);
    }
  }
  WiFi.scanDelete();
  // TODO: sonuclari ekranda sayfalara bol, SELECT ile hedefi digerlerine sabitle
}

// ---------------------------------------------------------------------------
// DEAUTH - yalnizca iskelet (cerceve TX'i bilerek uygulanmadi)
// ---------------------------------------------------------------------------
void mod_deauth() {
  UI.header("DEAUTH");
  UI.banner("SADECE YETKILI AGLARDA", AlperTheme::CRIMSON);
  // 1. son WiFi taramasindan hedefi sec
  // 2. radyoyu hedef kanala kilitle
  // 3. dongu: 802.11 deauth cercevesi uret, esp_wifi_80211_tx(...)  <-- TODO
  UI.log("hedef secici + TX dongusu: TODO");
}

// ---------------------------------------------------------------------------
// BEACON SPAM - yalnizca iskelet
// ---------------------------------------------------------------------------
void mod_beacon_spam() {
  UI.header("BEACON SPAM");
  UI.banner("YALNIZCA LABORATUVAR KULLANIMI", AlperTheme::CRIMSON);
  // SSID listesi olustur -> kanallari dondur -> beacon cerceveleri gonder  <-- TODO
  UI.log("ssid kaynagi + beacon TX: TODO");
}

// ---------------------------------------------------------------------------
// BLE SNIFF - pasif tarama iskeleti
// ---------------------------------------------------------------------------
void mod_ble_sniff() {
  UI.header("BLE SNIFF");
  // NimBLE pasif tarama -> ad / MAC / RSSI listele  <-- NimBLE-Arduino'yu bagla
  UI.log("NimBLE pasif tarama: TODO");
}

// ---------------------------------------------------------------------------
// WARDRIVE - uygun kartlarda GPS + SD gerektirir
// ---------------------------------------------------------------------------
void mod_wardrive() {
  UI.header("WARDRIVE");
  // tarama dongusu + GPS konumu -> SD'ye Wigle CSV ekle  <-- CAP_GPS|CAP_SD kapisi
  UI.log("gps + sd csv kaydi: TODO");
}

// ---------------------------------------------------------------------------
// PACKET MON - promiscuous yakalama iskeleti
// ---------------------------------------------------------------------------
void mod_packet_mon() {
  UI.header("PACKET MON");
  // esp_wifi_set_promiscuous(true) + rx geri cagrisi -> canli sayaclar  <-- TODO
  UI.log("promiscuous rx geri cagrisi: TODO");
}

// ---------------------------------------------------------------------------
// SETTINGS - ayarlar
// ---------------------------------------------------------------------------
void mod_settings() {
  UI.header("SETTINGS");
  char line[64];
  snprintf(line, sizeof(line), "kart: %s", alperActiveBoard().name);
  UI.log(line);
  snprintf(line, sizeof(line), "cip : %s", alperActiveBoard().chip);
  UI.log(line);
  snprintf(line, sizeof(line), "fw  : v%s", ALPER_FW_VERSION);
  UI.log(line);
}
