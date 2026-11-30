// AlperFirmware - UI theme (hacker-mafia)
// Matte black base, blood crimson + toxic green, gold trim.
#pragma once
#include <TFT_eSPI.h>

// RGB565 palette
namespace AlperTheme {
  static const uint16_t BG        = 0x0000; // pure black
  static const uint16_t PANEL     = 0x1082; // near-black panel
  static const uint16_t CRIMSON   = 0xC000; // blood red
  static const uint16_t CRIMSON_D = 0x6000; // dim red
  static const uint16_t TOXIC     = 0x07E0; // toxic green
  static const uint16_t TOXIC_D   = 0x03E0; // dim green
  static const uint16_t GOLD      = 0xD5A0; // brass/gold
  static const uint16_t TEXT      = 0x07E0; // default text = green
  static const uint16_t MUTED     = 0x5AEB; // grey
  static const uint16_t SELECT_BG = 0x3000; // highlight bar
}
