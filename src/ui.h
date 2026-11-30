// AlperFirmware - thin UI abstraction.
// Draws to TFT_eSPI when the active board has a display, otherwise logs over
// Serial so headless targets (DevKits, Flipper dev boards, C5) still run.
#pragma once
#include <Arduino.h>
#include "../include/boards.h"
#include "theme.h"

class AlperUI {
public:
  void begin();
  void clear();
  void header(const char* title);          // crest + title bar
  void statusBar();                        // battery / signal / clock
  void menuItem(int row, const char* label, bool selected, uint16_t color);
  void banner(const char* line, uint16_t color);
  void log(const char* line);              // body text / serial echo
  bool hasScreen() const { return _screen; }
private:
  bool _screen = false;
#ifdef ALPER_WITH_TFT
  // TFT_eSPI tft; // instantiated in ui.cpp when a display is present
#endif
};

extern AlperUI UI;
