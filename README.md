<div align="center">

# AlperFirmware

**Underground-style WiFi / BLE security firmware for the ESP32 family.**

ESP32 · ESP32-S3 · ESP32-C5/C6 · ESP32-S2 — one codebase, 25 supported devices.

![AlperFirmware UI](docs/ui-preview.png)

</div>

---

> ⚠️ **Legal / lab use only.** AlperFirmware is a learning and authorized-testing
> tool. Only use it on networks and radios **you own or have explicit written
> permission to assess**. The offensive modules ship as gated scaffolds on
> purpose. You are responsible for staying on the right side of the law.

## What it is

A pocket WiFi/BLE recon and auditing firmware with a dark "hacker-mafia" UI:
matte-black base, blood-crimson + toxic-green accents, a skull-and-circuit crest.
It boots straight into a menu and runs each tool as a module.

| Module | Status | Notes |
| --- | --- | --- |
| **WiFi SCAN** | ✅ working | passive AP scan: SSID, RSSI, channel, encryption |
| **BLE SNIFF** | 🟡 scaffold | NimBLE passive scan wiring in progress |
| **DEAUTH** | 🟥 gated scaffold | target picker + TX loop structure, frame TX left as TODO |
| **BEACON SPAM** | 🟥 gated scaffold | SSID source + beacon loop structured, TX left as TODO |
| **WARDRIVE** | 🟡 scaffold | scan + GPS fix → Wigle CSV on SD (CAP_GPS\|CAP_SD) |
| **PACKET MON** | 🟡 scaffold | promiscuous RX callback + live counters |
| **SETTINGS** | ✅ working | board/chip/firmware info |

Offensive modules are behind an authorization confirm (`REQUIRE_AUTH_CONFIRM`)
and their transmit calls are intentionally not implemented in this public tree.

## Supported devices (25)

Pick exactly one at build time with a `-D ALPER_BOARD_*` flag.

| # | Device | Chip | Display | Flag |
| --- | --- | --- | --- | --- |
| 1 | CYD 2.8" (2432S028) | ESP32 | 320×240 touch | `ALPER_BOARD_CYD_2432S028` |
| 2 | CYD 2.4" (2432S024) | ESP32 | 320×240 touch | `ALPER_BOARD_CYD_2432S024` |
| 3 | CYD 3.2" (2432S032) | ESP32 | 320×240 touch | `ALPER_BOARD_CYD_2432S032` |
| 4 | CYD 3.5" (3248S035) | ESP32 | 480×320 touch | `ALPER_BOARD_CYD_3_5` |
| 5 | M5StickC | ESP32 | 160×80 | `ALPER_BOARD_M5STICKC` |
| 6 | M5StickC Plus | ESP32 | 240×135 | `ALPER_BOARD_M5STICKC_PLUS` |
| 7 | M5StickC Plus2 | ESP32 | 240×135 | `ALPER_BOARD_M5STICKC_PLUS2` |
| 8 | M5Stack Core2 | ESP32 | 320×240 touch | `ALPER_BOARD_M5CORE2` |
| 9 | M5Stack CoreS3 | ESP32-S3 | 320×240 touch | `ALPER_BOARD_M5CORES3` |
| 10 | M5 Cardputer | ESP32-S3 | 240×135 + kbd | `ALPER_BOARD_M5CARDPUTER` |
| 11 | M5 Cardputer ADV | ESP32-S3 | 240×135 + kbd | `ALPER_BOARD_M5CARDPUTER_ADV` |
| 12 | M5Stack StickS3 | ESP32-S3 | 240×135 | `ALPER_BOARD_M5STICKS3` |
| 13 | M5 Nano C6 | ESP32-C6 | headless | `ALPER_BOARD_M5NANO_C6` |
| 14 | LilyGo T-Display-S3 | ESP32-S3 | 320×170 | `ALPER_BOARD_TDISPLAY_S3` |
| 15 | LilyGo T-Deck | ESP32-S3 | 320×240 + kbd | `ALPER_BOARD_TDECK` |
| 16 | LilyGo T-Embed | ESP32-S3 | 320×170 + dial | `ALPER_BOARD_TEMBED` |
| 17 | LilyGo T-Embed CC1101 | ESP32-S3 | 320×170 + SubGHz | `ALPER_BOARD_TEMBED_CC1101` |
| 18 | LilyGo T-Dongle-S3 | ESP32-S3 | 160×80 | `ALPER_BOARD_TDONGLE_S3` |
| 19 | Flipper Zero WiFi Dev Board | ESP32-S2 | headless/UART | `ALPER_BOARD_FLIPPER_DEVBOARD` |
| 20 | Flipper Dev Board Pro | ESP32-S3 | headless/UART | `ALPER_BOARD_FLIPPER_DEVBOARD_PRO` |
| 21 | ESP32-C5-DevKitC-1 | ESP32-C5 | headless (dual-band) | `ALPER_BOARD_ESP32C5_DEVKIT` |
| 22 | Seeed XIAO ESP32-S3 | ESP32-S3 | headless | `ALPER_BOARD_XIAO_S3` |
| 23 | Classic ESP32 WROOM DevKit | ESP32 | headless | `ALPER_BOARD_ESP32_WROOM` |
| 24 | ESP32-S3-DevKitC-1 | ESP32-S3 | headless | `ALPER_BOARD_ESP32S3_DEVKITC` |
| 25 | Waveshare ESP32-C5 Touch 3.5" | ESP32-C5 | 480×320 touch (dual-band) | `ALPER_BOARD_WS_C5_TOUCH_35` |

Display geometry and capability flags for each device live in
[`include/boards.h`](include/boards.h). Headless targets drive the same menu over
the serial console, so **every one of the 25 compiles and runs** — screened
targets add the TFT UI on top.

> Device list compiled from the publicly documented target sets of ESP32 Marauder,
> Bruce and GhostESP. Display drivers and geometry are correct per family; a
> handful of per-board button GPIOs are marked `VERIFY` in the HAL and should be
> checked against the board schematic before wiring physical buttons.

## Build

Needs [PlatformIO](https://platformio.org/).

```bash
# screened example: Cheap Yellow Display 2.8"
pio run -e esp32 \
  && pio run -e esp32 -t upload

# or set your board flag in platformio.ini build_flags:
#   -D ALPER_BOARD_TDISPLAY_S3
```

For an ESP32-S3 target use the `esp32-s3` env. Pick your device's flag from the
table above; with no flag set the build falls back to a headless classic ESP32.

## Layout

```
alperfirmware/
├─ platformio.ini        # esp32 + esp32-s3 envs
├─ include/
│  ├─ config.h           # pins, timings, auth gate
│  └─ boards.h           # 25-device compatibility table + selector
├─ src/
│  ├─ main.cpp           # splash → menu → module loop
│  ├─ theme.h            # hacker-mafia RGB565 palette
│  ├─ ui.h / ui.cpp      # TFT / serial UI abstraction
│  └─ modules/           # one file per tool
└─ docs/ui-preview.png
```

## Roadmap

- [ ] Per-board HAL (button GPIOs, keyboard/dial input, backlight)
- [ ] Finish NimBLE scan + BLE device list UI
- [ ] On-screen result pagination and target pinning
- [ ] SD + GPS wardrive logging (Wigle CSV)
- [ ] Promiscuous packet monitor with live PPS graph

## License

MIT — see [LICENSE](LICENSE). Built by Yusuf Alper · [@YasuoBey32](https://github.com/YasuoBey32)
