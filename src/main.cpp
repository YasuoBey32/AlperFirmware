// AlperFirmware - entry point
// ESP32-family WiFi/BLE security lab firmware. Hacker-mafia UI.
// Author: Yusuf Alper (@YasuoBey32)
//
// Flow: splash -> menu -> module -> back to menu.
// Input: 4 buttons (UP/DOWN/SELECT/BACK). On keyboard boards the HAL maps keys.
// Headless boards drive the menu over the serial console.
#include <Arduino.h>
#include "../include/config.h"
#include "../include/boards.h"
#include "ui.h"
#include "modules/modules.h"

static int   g_cursor = 0;
static bool  g_authOk = !REQUIRE_AUTH_CONFIRM; // offensive gate

// ---- input (replace with per-board HAL) ----
static bool pressed(uint8_t pin) {
#if defined(BOARD_ESP32S3) || defined(BOARD_ESP32)
  return digitalRead(pin) == LOW; // active-low buttons
#else
  return false;
#endif
}

static void drawMenu() {
  UI.clear();
  UI.statusBar();
  UI.header(ALPER_FW_NAME " v" ALPER_FW_VERSION);
  for (int i = 0; i < ALPER_MENU_LEN; i++) {
    uint16_t c = ALPER_MENU[i].offensive ? AlperTheme::CRIMSON : AlperTheme::TOXIC;
    UI.menuItem(i, ALPER_MENU[i].label, i == g_cursor, c);
  }
}

static void splash() {
  UI.clear();
  UI.header(ALPER_FW_NAME);
  UI.banner("// underground wifi/ble ops", AlperTheme::GOLD);
  UI.banner("use only on networks you own", AlperTheme::CRIMSON);
  delay(1200);
}

void setup() {
  UI.begin();
  pinMode(PIN_BTN_UP,     INPUT_PULLUP);
  pinMode(PIN_BTN_DOWN,   INPUT_PULLUP);
  pinMode(PIN_BTN_SELECT, INPUT_PULLUP);
  pinMode(PIN_BTN_BACK,   INPUT_PULLUP);
  splash();
  drawMenu();
}

void loop() {
  static uint32_t lastKey = 0;
  uint32_t now = millis();
  if (now - lastKey < MENU_REPEAT_MS) return;

  if (pressed(PIN_BTN_UP))   { g_cursor = (g_cursor - 1 + ALPER_MENU_LEN) % ALPER_MENU_LEN; drawMenu(); lastKey = now; }
  if (pressed(PIN_BTN_DOWN)) { g_cursor = (g_cursor + 1) % ALPER_MENU_LEN;                  drawMenu(); lastKey = now; }

  if (pressed(PIN_BTN_SELECT)) {
    AlperModule& m = ALPER_MENU[g_cursor];
    if (m.offensive && !g_authOk) {
      UI.banner("hold SELECT to confirm authorization", AlperTheme::CRIMSON);
      g_authOk = true; // demo gate; replace with a real hold-to-confirm
    } else {
      m.run();
    }
    drawMenu();
    lastKey = now;
  }
}
