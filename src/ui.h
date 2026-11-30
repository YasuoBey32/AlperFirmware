// AlperFirmware - ince UI katmani.
// Aktif kartin ekrani varsa TFT_eSPI'ye cizer; yoksa (DevKit'ler, Flipper dev
// board, C5 gibi ekransiz hedefler) Serial uzerinden loglar, boylece hepsi calisir.
#pragma once
#include <Arduino.h>
#include "../include/boards.h"
#include "theme.h"

class AlperUI {
public:
  void begin();
  void clear();
  void header(const char* title);          // arma + baslik cubugu
  void statusBar();                        // batarya / sinyal / saat
  void menuItem(int row, const char* label, bool selected, uint16_t color);
  void banner(const char* line, uint16_t color);
  void log(const char* line);              // govde metni / serial ciktisi
  bool hasScreen() const { return _screen; }
private:
  bool _screen = false;
#ifdef ALPER_WITH_TFT
  // TFT_eSPI tft; // ekran varsa ui.cpp icinde olusturulur
#endif
};

extern AlperUI UI;
