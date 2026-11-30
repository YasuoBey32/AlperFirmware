#include "ui.h"

AlperUI UI;

void AlperUI::begin() {
  _screen = alperHasDisplay();
  Serial.begin(115200);
  delay(50);
  Serial.println();
  Serial.println("==============================");
  Serial.print ("  AlperFirmware v"); Serial.println(ALPER_FW_VERSION);
  Serial.print ("  board: "); Serial.println(alperActiveBoard().name);
  Serial.print ("  chip : "); Serial.println(alperActiveBoard().chip);
  Serial.println("==============================");
  // When ALPER_WITH_TFT is defined, init TFT_eSPI, set rotation from the
  // active board geometry, and paint the black base here.
}

void AlperUI::clear() {
  if (!_screen) return;
  // tft.fillScreen(AlperTheme::BG);
}

void AlperUI::header(const char* title) {
  Serial.print("[ "); Serial.print(title); Serial.println(" ]");
  if (!_screen) return;
  // draw skull-circuit crest + crimson title in AlperTheme colors
}

void AlperUI::statusBar() {
  if (!_screen) return;
  // battery %, wifi bars, 4G tag, clock, blinking cursor
}

void AlperUI::menuItem(int row, const char* label, bool selected, uint16_t color) {
  if (selected) { Serial.print(" > "); } else { Serial.print("   "); }
  Serial.println(label);
  if (!_screen) return;
  // selected -> SELECT_BG bar + crimson arrows, else green [label]
}

void AlperUI::banner(const char* line, uint16_t color) {
  Serial.print("** "); Serial.println(line);
}

void AlperUI::log(const char* line) {
  Serial.println(line);
}
