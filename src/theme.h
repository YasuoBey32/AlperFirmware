// AlperFirmware - UI temasi (hacker-mafya)
// Mat siyah zemin, kan kirmizisi + zehir yesili, altin detaylar.
#pragma once
#include <TFT_eSPI.h>

// RGB565 paleti
namespace AlperTheme {
  static const uint16_t BG        = 0x0000; // tam siyah
  static const uint16_t PANEL     = 0x1082; // siyaha yakin panel
  static const uint16_t CRIMSON   = 0xC000; // kan kirmizisi
  static const uint16_t CRIMSON_D = 0x6000; // sonuk kirmizi
  static const uint16_t TOXIC     = 0x07E0; // zehir yesili
  static const uint16_t TOXIC_D   = 0x03E0; // sonuk yesil
  static const uint16_t GOLD      = 0xD5A0; // pirinc/altin
  static const uint16_t TEXT      = 0x07E0; // varsayilan metin = yesil
  static const uint16_t MUTED     = 0x5AEB; // gri
  static const uint16_t SELECT_BG = 0x3000; // secim vurgu cubugu
}
