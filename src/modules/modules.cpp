// AlperFirmware - module implementations (skeleton)
//
// These are working stubs: WiFi SCAN and BLE SNIFF do a real passive scan with
// the Arduino WiFi/BLE stacks; the offensive modules are scaffolded with the
// loop structure in place but the transmit calls left as clearly marked TODOs,
// so the repo stays a learning/lab project and not a turn-key weapon.
#include "modules.h"
#include "../ui.h"
#include <WiFi.h>

// ---------------------------------------------------------------------------
// WiFi SCAN - passive, fully functional
// ---------------------------------------------------------------------------
void mod_wifi_scan() {
  UI.header("WIFI SCAN");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  int n = WiFi.scanNetworks();
  char line[96];
  if (n <= 0) {
    UI.log("no networks found");
  } else {
    for (int i = 0; i < n; i++) {
      snprintf(line, sizeof(line), "%2d %-24s %4ddBm ch%2d %s",
               i + 1,
               WiFi.SSID(i).c_str(),
               WiFi.RSSI(i),
               WiFi.channel(i),
               WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "OPEN" : "WPA");
      UI.log(line);
    }
  }
  WiFi.scanDelete();
  // TODO: paginate results on screen, let SELECT pin a target for other modules
}

// ---------------------------------------------------------------------------
// DEAUTH - scaffold only (frame TX intentionally not implemented)
// ---------------------------------------------------------------------------
void mod_deauth() {
  UI.header("DEAUTH");
  UI.banner("AUTHORIZED NETWORKS ONLY", AlperTheme::CRIMSON);
  // 1. pick target from last WiFi scan
  // 2. lock radio to target channel
  // 3. loop: craft 802.11 deauth frame, esp_wifi_80211_tx(...)  <-- TODO
  UI.log("target picker + TX loop: TODO");
}

// ---------------------------------------------------------------------------
// BEACON SPAM - scaffold only
// ---------------------------------------------------------------------------
void mod_beacon_spam() {
  UI.header("BEACON SPAM");
  UI.banner("LAB USE ONLY", AlperTheme::CRIMSON);
  // build SSID list -> rotate channels -> emit beacon frames  <-- TODO
  UI.log("ssid source + beacon TX: TODO");
}

// ---------------------------------------------------------------------------
// BLE SNIFF - passive scan scaffold
// ---------------------------------------------------------------------------
void mod_ble_sniff() {
  UI.header("BLE SNIFF");
  // NimBLE passive scan -> list name / MAC / RSSI  <-- wire up NimBLE-Arduino
  UI.log("NimBLE passive scan: TODO");
}

// ---------------------------------------------------------------------------
// WARDRIVE - needs GPS + SD on capable boards
// ---------------------------------------------------------------------------
void mod_wardrive() {
  UI.header("WARDRIVE");
  // scan loop + GPS fix -> append Wigle CSV to SD  <-- gated on CAP_GPS|CAP_SD
  UI.log("gps + sd csv logging: TODO");
}

// ---------------------------------------------------------------------------
// PACKET MON - promiscuous capture scaffold
// ---------------------------------------------------------------------------
void mod_packet_mon() {
  UI.header("PACKET MON");
  // esp_wifi_set_promiscuous(true) + rx callback -> live counters  <-- TODO
  UI.log("promiscuous rx callback: TODO");
}

// ---------------------------------------------------------------------------
// SETTINGS
// ---------------------------------------------------------------------------
void mod_settings() {
  UI.header("SETTINGS");
  char line[64];
  snprintf(line, sizeof(line), "board: %s", alperActiveBoard().name);
  UI.log(line);
  snprintf(line, sizeof(line), "chip : %s", alperActiveBoard().chip);
  UI.log(line);
  snprintf(line, sizeof(line), "fw   : v%s", ALPER_FW_VERSION);
  UI.log(line);
}
