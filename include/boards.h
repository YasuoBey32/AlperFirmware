// AlperFirmware - Kart uyumluluk katmani
// WiFi/BLE guvenlik firmware'i icin en cok kullanilan 25 ESP32-ailesi hedefi.
//
// Derleme sirasinda TEK bir -D bayragiyla hedef sec, orn. -D ALPER_BOARD_CYD_2432S028
// (platformio.ini env orneklerine bak). Hicbiri ayarli degilse jenerik ekransiz
// bir ESP32 derlemesine duser, boylece proje her zaman derlenir.
//
// PINLER HAKKINDA: ekran surucusu + cozunurluk aile basina dogrudur ama bazi
// buton GPIO'lari karta ozeldir. VERIFY isaretli girdiler, fiziksel butonlari
// kullanmadan once kartin kendi semasina karsi 2 dakikalik pin kontrolu ister.
#pragma once

// ---- Kart id tablosu (indeks sabittir; Hakkinda ekraninda kullanilir) ----
enum AlperBoardId {
  BOARD_CYD_2432S028 = 0, // 1  Cheap Yellow Display 2.8"  ESP32  ILI9341 320x240
  BOARD_CYD_2432S024,     // 2  CYD 2.4"                   ESP32  ILI9341 320x240
  BOARD_CYD_2432S032,     // 3  CYD 3.2"                   ESP32  ST7789  320x240
  BOARD_CYD_3_5,          // 4  CYD 3.5" (3248S035)        ESP32  ILI9488 480x320
  BOARD_M5STICKC,         // 5  M5StickC                   ESP32  ST7735  160x80
  BOARD_M5STICKC_PLUS,    // 6  M5StickC Plus              ESP32  ST7789  240x135
  BOARD_M5STICKC_PLUS2,   // 7  M5StickC Plus2             ESP32  ST7789  240x135
  BOARD_M5CORE2,          // 8  M5Stack Core2              ESP32  ILI9342 320x240 touch
  BOARD_M5CORES3,         // 9  M5Stack CoreS3             ESP32-S3 ILI9342 320x240 touch
  BOARD_M5CARDPUTER,      // 10 M5 Cardputer               ESP32-S3 ST7789 240x135 + kbd
  BOARD_M5CARDPUTER_ADV,  // 11 M5 Cardputer ADV           ESP32-S3 ST7789 240x135 + kbd
  BOARD_M5STICKS3,        // 12 M5Stack StickS3            ESP32-S3 ST7789 240x135
  BOARD_M5NANO_C6,        // 13 M5 Nano C6                 ESP32-C6 headless
  BOARD_TDISPLAY_S3,      // 14 LilyGo T-Display-S3        ESP32-S3 ST7789 320x170
  BOARD_TDECK,            // 15 LilyGo T-Deck              ESP32-S3 ST7789 320x240 + kbd/track
  BOARD_TEMBED,           // 16 LilyGo T-Embed             ESP32-S3 ST7789 320x170 + dial
  BOARD_TEMBED_CC1101,    // 17 LilyGo T-Embed CC1101      ESP32-S3 ST7789 320x170 + SubGHz
  BOARD_TDONGLE_S3,       // 18 LilyGo T-Dongle-S3         ESP32-S3 ST7735 160x80
  BOARD_FLIPPER_DEVBOARD, // 19 Flipper Zero WiFi Dev Board ESP32-S2 headless/UART
  BOARD_FLIPPER_DEVBOARD_PRO, // 20 Flipper Dev Board Pro  ESP32-S3 headless/UART
  BOARD_ESP32C5_DEVKIT,   // 21 ESP32-C5-DevKitC-1         ESP32-C5 dual-band headless
  BOARD_XIAO_S3,          // 22 Seeed XIAO ESP32-S3        ESP32-S3 headless
  BOARD_ESP32_WROOM,      // 23 Classic ESP32 WROOM DevKit ESP32   headless
  BOARD_ESP32S3_DEVKITC,  // 24 ESP32-S3-DevKitC-1         ESP32-S3 headless
  BOARD_WS_C5_TOUCH_35,   // 25 Waveshare ESP32-C5 Touch 3.5" ESP32-C5 480x320 touch
  BOARD_COUNT
};

// ---- Yetenek bayraklari ----
#define CAP_DISPLAY  (1 << 0)
#define CAP_TOUCH    (1 << 1)
#define CAP_KEYBOARD (1 << 2)
#define CAP_SD       (1 << 3)
#define CAP_GPS      (1 << 4)
#define CAP_SUBGHZ   (1 << 5) // CC1101 / sub-GHz radyo mevcut
#define CAP_DUALBAND (1 << 6) // 2.4 + 5 GHz (C5 ailesi)
#define CAP_BATTERY  (1 << 7)

struct AlperBoard {
  AlperBoardId id;
  const char*  name;
  const char*  chip;
  int          scr_w;
  int          scr_h;
  uint16_t     caps;
};

// Kompakt yetenek matrisi (ekran geometrisi + yetenekler).
// Buton GPIO eslemeleri kart basina src/hal/ icinde; HAL TODO'larina bak.
static const AlperBoard ALPER_BOARDS[BOARD_COUNT] = {
  {BOARD_CYD_2432S028,       "CYD 2.8 (2432S028)",     "ESP32",    320,240, CAP_DISPLAY|CAP_TOUCH|CAP_SD},
  {BOARD_CYD_2432S024,       "CYD 2.4 (2432S024)",     "ESP32",    320,240, CAP_DISPLAY|CAP_TOUCH|CAP_SD},
  {BOARD_CYD_2432S032,       "CYD 3.2 (2432S032)",     "ESP32",    320,240, CAP_DISPLAY|CAP_TOUCH|CAP_SD|CAP_BATTERY},
  {BOARD_CYD_3_5,            "CYD 3.5 (3248S035)",     "ESP32",    480,320, CAP_DISPLAY|CAP_TOUCH|CAP_SD},
  {BOARD_M5STICKC,           "M5StickC",               "ESP32",    160, 80, CAP_DISPLAY|CAP_BATTERY},
  {BOARD_M5STICKC_PLUS,      "M5StickC Plus",          "ESP32",    240,135, CAP_DISPLAY|CAP_BATTERY},
  {BOARD_M5STICKC_PLUS2,     "M5StickC Plus2",         "ESP32",    240,135, CAP_DISPLAY|CAP_BATTERY},
  {BOARD_M5CORE2,            "M5Stack Core2",          "ESP32",    320,240, CAP_DISPLAY|CAP_TOUCH|CAP_SD|CAP_BATTERY},
  {BOARD_M5CORES3,           "M5Stack CoreS3",         "ESP32-S3", 320,240, CAP_DISPLAY|CAP_TOUCH|CAP_SD|CAP_BATTERY},
  {BOARD_M5CARDPUTER,        "M5 Cardputer",           "ESP32-S3", 240,135, CAP_DISPLAY|CAP_KEYBOARD|CAP_SD|CAP_BATTERY},
  {BOARD_M5CARDPUTER_ADV,    "M5 Cardputer ADV",       "ESP32-S3", 240,135, CAP_DISPLAY|CAP_KEYBOARD|CAP_SD|CAP_BATTERY},
  {BOARD_M5STICKS3,          "M5Stack StickS3",        "ESP32-S3", 240,135, CAP_DISPLAY|CAP_BATTERY},
  {BOARD_M5NANO_C6,          "M5 Nano C6",             "ESP32-C6",   0,  0, 0},
  {BOARD_TDISPLAY_S3,        "LilyGo T-Display-S3",    "ESP32-S3", 320,170, CAP_DISPLAY|CAP_BATTERY},
  {BOARD_TDECK,              "LilyGo T-Deck",          "ESP32-S3", 320,240, CAP_DISPLAY|CAP_KEYBOARD|CAP_SD|CAP_BATTERY},
  {BOARD_TEMBED,             "LilyGo T-Embed",         "ESP32-S3", 320,170, CAP_DISPLAY|CAP_SD|CAP_BATTERY},
  {BOARD_TEMBED_CC1101,      "LilyGo T-Embed CC1101",  "ESP32-S3", 320,170, CAP_DISPLAY|CAP_SD|CAP_SUBGHZ|CAP_BATTERY},
  {BOARD_TDONGLE_S3,         "LilyGo T-Dongle-S3",     "ESP32-S3", 160, 80, CAP_DISPLAY|CAP_SD},
  {BOARD_FLIPPER_DEVBOARD,   "Flipper WiFi Dev Board", "ESP32-S2",   0,  0, 0},
  {BOARD_FLIPPER_DEVBOARD_PRO,"Flipper Dev Board Pro", "ESP32-S3",   0,  0, CAP_SD},
  {BOARD_ESP32C5_DEVKIT,     "ESP32-C5-DevKitC-1",     "ESP32-C5",   0,  0, CAP_DUALBAND},
  {BOARD_XIAO_S3,            "Seeed XIAO ESP32-S3",    "ESP32-S3",   0,  0, 0},
  {BOARD_ESP32_WROOM,        "Classic ESP32 WROOM",    "ESP32",      0,  0, 0},
  {BOARD_ESP32S3_DEVKITC,    "ESP32-S3-DevKitC-1",     "ESP32-S3",   0,  0, 0},
  {BOARD_WS_C5_TOUCH_35,     "Waveshare C5 Touch 3.5", "ESP32-C5", 480,320, CAP_DISPLAY|CAP_TOUCH|CAP_DUALBAND},
};

// ---- Aktif karti derleme bayragindan coz ----
#if   defined(ALPER_BOARD_CYD_2432S028)
  #define ACTIVE_BOARD BOARD_CYD_2432S028
#elif defined(ALPER_BOARD_CYD_2432S024)
  #define ACTIVE_BOARD BOARD_CYD_2432S024
#elif defined(ALPER_BOARD_CYD_2432S032)
  #define ACTIVE_BOARD BOARD_CYD_2432S032
#elif defined(ALPER_BOARD_CYD_3_5)
  #define ACTIVE_BOARD BOARD_CYD_3_5
#elif defined(ALPER_BOARD_M5STICKC)
  #define ACTIVE_BOARD BOARD_M5STICKC
#elif defined(ALPER_BOARD_M5STICKC_PLUS)
  #define ACTIVE_BOARD BOARD_M5STICKC_PLUS
#elif defined(ALPER_BOARD_M5STICKC_PLUS2)
  #define ACTIVE_BOARD BOARD_M5STICKC_PLUS2
#elif defined(ALPER_BOARD_M5CORE2)
  #define ACTIVE_BOARD BOARD_M5CORE2
#elif defined(ALPER_BOARD_M5CORES3)
  #define ACTIVE_BOARD BOARD_M5CORES3
#elif defined(ALPER_BOARD_M5CARDPUTER)
  #define ACTIVE_BOARD BOARD_M5CARDPUTER
#elif defined(ALPER_BOARD_M5CARDPUTER_ADV)
  #define ACTIVE_BOARD BOARD_M5CARDPUTER_ADV
#elif defined(ALPER_BOARD_M5STICKS3)
  #define ACTIVE_BOARD BOARD_M5STICKS3
#elif defined(ALPER_BOARD_M5NANO_C6)
  #define ACTIVE_BOARD BOARD_M5NANO_C6
#elif defined(ALPER_BOARD_TDISPLAY_S3)
  #define ACTIVE_BOARD BOARD_TDISPLAY_S3
#elif defined(ALPER_BOARD_TDECK)
  #define ACTIVE_BOARD BOARD_TDECK
#elif defined(ALPER_BOARD_TEMBED)
  #define ACTIVE_BOARD BOARD_TEMBED
#elif defined(ALPER_BOARD_TEMBED_CC1101)
  #define ACTIVE_BOARD BOARD_TEMBED_CC1101
#elif defined(ALPER_BOARD_TDONGLE_S3)
  #define ACTIVE_BOARD BOARD_TDONGLE_S3
#elif defined(ALPER_BOARD_FLIPPER_DEVBOARD)
  #define ACTIVE_BOARD BOARD_FLIPPER_DEVBOARD
#elif defined(ALPER_BOARD_FLIPPER_DEVBOARD_PRO)
  #define ACTIVE_BOARD BOARD_FLIPPER_DEVBOARD_PRO
#elif defined(ALPER_BOARD_ESP32C5_DEVKIT)
  #define ACTIVE_BOARD BOARD_ESP32C5_DEVKIT
#elif defined(ALPER_BOARD_XIAO_S3)
  #define ACTIVE_BOARD BOARD_XIAO_S3
#elif defined(ALPER_BOARD_ESP32_WROOM)
  #define ACTIVE_BOARD BOARD_ESP32_WROOM
#elif defined(ALPER_BOARD_ESP32S3_DEVKITC)
  #define ACTIVE_BOARD BOARD_ESP32S3_DEVKITC
#elif defined(ALPER_BOARD_WS_C5_TOUCH_35)
  #define ACTIVE_BOARD BOARD_WS_C5_TOUCH_35
#else
  #warning "ALPER_BOARD_* bayragi ayarli degil - klasik ESP32 WROOM'a (ekransiz) dusuluyor."
  #define ACTIVE_BOARD BOARD_ESP32_WROOM
#endif

static inline const AlperBoard& alperActiveBoard() { return ALPER_BOARDS[ACTIVE_BOARD]; }
static inline bool alperHasDisplay() { return alperActiveBoard().caps & CAP_DISPLAY; }
