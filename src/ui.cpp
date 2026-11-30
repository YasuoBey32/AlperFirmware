#include "ui.h"

AlperUI UI;

void AlperUI::begin() {
  _screen = alperHasDisplay();
  Serial.begin(115200);
  delay(50);
  Serial.println();
  Serial.println("==============================");
  Serial.print ("  AlperFirmware v"); Serial.println(ALPER_FW_VERSION);
  Serial.print ("  kart : "); Serial.println(alperActiveBoard().name);
  Serial.print ("  cip  : "); Serial.println(alperActiveBoard().chip);
  Serial.println("==============================");
  // ALPER_WITH_TFT tanimliysa: TFT_eSPI baslat, aktif kart geometrisine gore
  // ekrani dondur ve siyah zemini burada boya.
}

void AlperUI::clear() {
  if (!_screen) return;
  // tft.fillScreen(AlperTheme::BG);
}

void AlperUI::header(const char* title) {
  Serial.print("[ "); Serial.print(title); Serial.println(" ]");
  if (!_screen) return;
  // AlperTheme renkleriyle kafatasi-devre armasi + kirmizi baslik ciz
}

void AlperUI::statusBar() {
  if (!_screen) return;
  // batarya %, wifi cubuklari, 4G etiketi, saat, yanip sonen imlec
}

void AlperUI::menuItem(int row, const char* label, bool selected, uint16_t color) {
  if (selected) { Serial.print(" > "); } else { Serial.print("   "); }
  Serial.println(label);
  if (!_screen) return;
  // secili -> SELECT_BG cubugu + kirmizi oklar, degilse yesil [label]
}

void AlperUI::banner(const char* line, uint16_t color) {
  Serial.print("** "); Serial.println(line);
}

void AlperUI::log(const char* line) {
  Serial.println(line);
}
