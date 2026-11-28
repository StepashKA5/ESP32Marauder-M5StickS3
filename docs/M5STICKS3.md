# M5StickS3 port

ESP32 Marauder v1.21.0 running on M5StickS3 (ESP32-S3-PICO-1-N8R8, 8 MB flash,
8 MB PSRAM, ST7789 135x240). No touch, two buttons, IR, ES8311 codec.

## Build

```powershell
# once: python -m pip install platformio
powershell -ExecutionPolicy Bypass -File pio\build.ps1
```

The script generates `pio\platformio.ini` from `pio\platformio.ini.in` using the
core Network library paths of this machine and runs PlatformIO. Toolchain is
pioarduino 55.03.39 (Arduino core 3.3.9 / IDF 5.5.4).

Output: `pio\.pio\build\marauder-sticks3\firmware.factory.bin`.

## Flash

```powershell
python -m esptool --port COM12 --baud 921600 --before default-reset --after hard-reset `
  write-flash -z --flash_mode dio --flash_freq 80m --flash_size detect 0x0 firmware.factory.bin
```

`--flash_mode dio` is mandatory: a QIO header makes the bootloader hang in the
watchdog before the app starts. M5Burner uses the same setting, so the release
image can be dropped into it as is.

## What the port changes

| Area | Change |
|---|---|
| `configs.h` | `MARAUDER_M5STICKS3` board block: feature set, buttons (GPIO 11/12), ST7789 pins, screen geometry, 4 rows x 26 px with 2x text, `MARAUDER_SPLASH_TITLE` |
| `Display.cpp` | board-aware splash title |
| `MenuFunctions.cpp` | minimal status bar (channel / menu title / battery or USB), flat white selection, no marquee, no per-second status repaint |
| `WiFiScan.*` | `inline` WiFiScan globals, `--wrap`ped `ieee80211_raw_frame_sanity_check` instead of `-Wl,-zmuldefs` |
| `CommandLine.cpp`, `lang_var.h` | `M5StickS3 Marauder` banner |
| `stickcLED.cpp` | compiles with the shared M5Stick-C LED path |
| `pio/lib/TFT_eSPI` | Bodmer 2.5.34 with three patches: force the S3 processor header, `SPI_PORT = 2`, `digitalWrite` CS/DC for pins >= 32 |

Panel power is enabled through the M5PM1 PMIC (I2C 0x6E) in `setup()`, using the
same register sequence as M5GFX's `sticks3_power_on`.

## Verified

Boot, banner, button navigation, passive Wi-Fi scan over USB-CDC (`scanall`),
status bar values, no watchdog resets. Attacks (deauth, evil portal, beacon
spam) were not and should not be exercised against third-party networks.

## Licensing and legal

Upstream is AGPL-3.0; this fork keeps it. The firmware is dual-use security
software. Keep the description neutral, do not publish attack demos or captures
of other people's networks, and only test on hardware and networks you own or
have written permission to test.
