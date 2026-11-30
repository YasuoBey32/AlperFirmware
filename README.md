<div align="center">

# AlperFirmware

**ESP32 ailesi icin yeralti tarzi WiFi / BLE guvenlik firmware'i.**

ESP32 · ESP32-S3 · ESP32-C5/C6 · ESP32-S2 — tek kod tabani, 25 desteklenen cihaz.

![AlperFirmware arayuz](docs/ui-preview.png)

</div>

---

> ⚠️ **Yasal / yalnizca laboratuvar kullanimi.** AlperFirmware bir ogrenme ve
> yetkili test aracidir. Yalnizca **sana ait olan ya da yazili izin aldigin**
> aglarda ve radyolarda kullan. Saldiri moduleri bilerek kapali/iskelet olarak
> gelir. Yasalara uygun davranmak senin sorumlulugundadir.

## Nedir

Koyu "hacker-mafya" temali, cep boyutunda bir WiFi/BLE kesif ve denetim
firmware'i: mat siyah zemin, kan kirmizisi + zehir yesili vurgular, kafatasi-devre
armasi. Acilista dogrudan menuye duser ve her araci bir modul olarak calistirir.

| Modul | Durum | Not |
| --- | --- | --- |
| **WiFi SCAN** | ✅ calisir | pasif AP taramasi: SSID, RSSI, kanal, sifreleme |
| **BLE SNIFF** | 🟡 iskelet | NimBLE pasif tarama baglanmasi suruyor |
| **DEAUTH** | 🟥 kapali iskelet | hedef secici + TX dongu yapisi var, cerceve gonderimi TODO |
| **BEACON SPAM** | 🟥 kapali iskelet | SSID kaynagi + beacon dongusu yapildi, gonderim TODO |
| **WARDRIVE** | 🟡 iskelet | tarama + GPS konumu → SD'ye Wigle CSV (CAP_GPS\|CAP_SD) |
| **PACKET MON** | 🟡 iskelet | promiscuous RX geri cagrisi + canli sayaclar |
| **SETTINGS** | ✅ calisir | kart/cip/firmware bilgisi |

Saldiri moduleri bir yetki onayinin (`REQUIRE_AUTH_CONFIRM`) arkasindadir ve
gonderim (TX) cagrilari bu acik agacta bilerek uygulanmamistir.

## Desteklenen cihazlar (25)

Derleme sirasinda `-D ALPER_BOARD_*` bayragiyla tam olarak birini sec.

| # | Cihaz | Cip | Ekran | Bayrak |
| --- | --- | --- | --- | --- |
| 1 | CYD 2.8" (2432S028) | ESP32 | 320×240 dokunmatik | `ALPER_BOARD_CYD_2432S028` |
| 2 | CYD 2.4" (2432S024) | ESP32 | 320×240 dokunmatik | `ALPER_BOARD_CYD_2432S024` |
| 3 | CYD 3.2" (2432S032) | ESP32 | 320×240 dokunmatik | `ALPER_BOARD_CYD_2432S032` |
| 4 | CYD 3.5" (3248S035) | ESP32 | 480×320 dokunmatik | `ALPER_BOARD_CYD_3_5` |
| 5 | M5StickC | ESP32 | 160×80 | `ALPER_BOARD_M5STICKC` |
| 6 | M5StickC Plus | ESP32 | 240×135 | `ALPER_BOARD_M5STICKC_PLUS` |
| 7 | M5StickC Plus2 | ESP32 | 240×135 | `ALPER_BOARD_M5STICKC_PLUS2` |
| 8 | M5Stack Core2 | ESP32 | 320×240 dokunmatik | `ALPER_BOARD_M5CORE2` |
| 9 | M5Stack CoreS3 | ESP32-S3 | 320×240 dokunmatik | `ALPER_BOARD_M5CORES3` |
| 10 | M5 Cardputer | ESP32-S3 | 240×135 + klavye | `ALPER_BOARD_M5CARDPUTER` |
| 11 | M5 Cardputer ADV | ESP32-S3 | 240×135 + klavye | `ALPER_BOARD_M5CARDPUTER_ADV` |
| 12 | M5Stack StickS3 | ESP32-S3 | 240×135 | `ALPER_BOARD_M5STICKS3` |
| 13 | M5 Nano C6 | ESP32-C6 | ekransiz | `ALPER_BOARD_M5NANO_C6` |
| 14 | LilyGo T-Display-S3 | ESP32-S3 | 320×170 | `ALPER_BOARD_TDISPLAY_S3` |
| 15 | LilyGo T-Deck | ESP32-S3 | 320×240 + klavye | `ALPER_BOARD_TDECK` |
| 16 | LilyGo T-Embed | ESP32-S3 | 320×170 + cevir dugme | `ALPER_BOARD_TEMBED` |
| 17 | LilyGo T-Embed CC1101 | ESP32-S3 | 320×170 + SubGHz | `ALPER_BOARD_TEMBED_CC1101` |
| 18 | LilyGo T-Dongle-S3 | ESP32-S3 | 160×80 | `ALPER_BOARD_TDONGLE_S3` |
| 19 | Flipper Zero WiFi Dev Board | ESP32-S2 | ekransiz/UART | `ALPER_BOARD_FLIPPER_DEVBOARD` |
| 20 | Flipper Dev Board Pro | ESP32-S3 | ekransiz/UART | `ALPER_BOARD_FLIPPER_DEVBOARD_PRO` |
| 21 | ESP32-C5-DevKitC-1 | ESP32-C5 | ekransiz (cift bant) | `ALPER_BOARD_ESP32C5_DEVKIT` |
| 22 | Seeed XIAO ESP32-S3 | ESP32-S3 | ekransiz | `ALPER_BOARD_XIAO_S3` |
| 23 | Klasik ESP32 WROOM DevKit | ESP32 | ekransiz | `ALPER_BOARD_ESP32_WROOM` |
| 24 | ESP32-S3-DevKitC-1 | ESP32-S3 | ekransiz | `ALPER_BOARD_ESP32S3_DEVKITC` |
| 25 | Waveshare ESP32-C5 Touch 3.5" | ESP32-C5 | 480×320 dokunmatik (cift bant) | `ALPER_BOARD_WS_C5_TOUCH_35` |

Her cihazin ekran geometrisi ve yetenek bayraklari
[`include/boards.h`](include/boards.h) icinde. Ekransiz hedefler ayni menuyu seri
konsol uzerinden surer, bu yuzden **25 cihazin hepsi derlenir ve calisir** —
ekranli hedefler TFT arayuzunu ustune ekler.

> Cihaz listesi; ESP32 Marauder, Bruce ve GhostESP'in herkese acik belgelenen
> hedef kumelerinden derlendi. Ekran suruculeri ve geometri aile basina dogrudur;
> bir avuc karta ozel buton GPIO'su HAL icinde `VERIFY` olarak isaretli, fiziksel
> buton baglamadan once kart semasina karsi kontrol edilmeli.

## Derleme

[PlatformIO](https://platformio.org/) gerekir.

```bash
# ekranli ornek: Cheap Yellow Display 2.8"
pio run -e esp32 \
  && pio run -e esp32 -t upload

# ya da kart bayragini platformio.ini build_flags icine koy:
#   -D ALPER_BOARD_TDISPLAY_S3
```

ESP32-S3 hedefi icin `esp32-s3` env'ini kullan. Yukaridaki tablodan cihazinin
bayragini sec; bayrak ayarli degilse derleme ekransiz klasik ESP32'ye duser.

## Dizin yapisi

```
alperfirmware/
├─ platformio.ini        # esp32 + esp32-s3 env'leri
├─ include/
│  ├─ config.h           # pinler, zamanlamalar, yetki kapisi
│  └─ boards.h           # 25 cihazlik uyumluluk tablosu + secici
├─ src/
│  ├─ main.cpp           # acilis → menu → modul dongusu
│  ├─ theme.h            # hacker-mafya RGB565 paleti
│  ├─ ui.h / ui.cpp      # TFT / seri UI katmani
│  └─ modules/           # her arac icin bir dosya
└─ docs/ui-preview.png
```

## Yol haritasi

- [ ] Kart basina HAL (buton GPIO'lari, klavye/cevir dugme girisi, arka isik)
- [ ] NimBLE taramasini + BLE cihaz listesi arayuzunu tamamla
- [ ] Ekranda sonuc sayfalama ve hedef sabitleme
- [ ] SD + GPS wardrive kaydi (Wigle CSV)
- [ ] Canli PPS grafikli promiscuous paket izleyici

## Lisans

MIT — [LICENSE](LICENSE) dosyasina bak. Yapan: Yusuf Alper · [@YasuoBey32](https://github.com/YasuoBey32)
