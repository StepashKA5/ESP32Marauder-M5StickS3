# M5StickS3 port — technical notes

The board: **M5StickS3**, SoC ESP32-S3-PICO-1-N8R8 (8 MB flash, 8 MB octal PSRAM), an
ST7789 240x135 panel in landscape, backlight on GPIO38, two buttons, IR, ES8311 codec.

## Pin map (from the M5Stack schematic / Bruce board config)

| Function | GPIO |
|---|---|
| LCD SCLK | 40 |
| LCD MOSI | 39 |
| LCD CS | 41 |
| LCD DC | 45 |
| LCD RST | 21 |
| LCD backlight | 38 |
| Button A (front) | 11 |
| Button B (side) | 12 |
| Grove I2C | SDA 9 / SCL 10 |
| System I2C (PMIC, IMU) | SDA 47 / SCL 48 |
| IR TX / RX | 46 / 42 |
| M5PM1 PMIC | I2C 0x6E (battery 0x22, VIN 0x24) |

The buttons are Marauder's `C` (select) and `D` (next). There is no third button.

## Build

```powershell
python -m pip install platformio
powershell -ExecutionPolicy Bypass -File pio\build.ps1
```

`build.ps1` renders `pio\platformio.ini` from `pio\platformio.ini.in`. The reason is
annoying but simple: PlatformIO does not propagate framework library includes into
third-party library builds, so the Network library paths of the local installation have to
be substituted by hand.

Toolchain: pioarduino **55.03.39** (Arduino core 3.3.9, IDF 5.5.4). Do not mix it with
Arduino core 2.x — the patches below target the 3.x SPI/RMT layout.

## Flash

```powershell
python -m esptool --port COM12 --baud 921600 --before default-reset --after hard-reset `
  write-flash -z --flash_mode dio --flash_freq 80m --flash_size detect 0x0 firmware.factory.bin
```

`--flash_mode dio` is required. A QIO header hangs the second-stage bootloader
(`TG0WDT_SYS_RST` before the app starts). M5Burner uses the same mode, so the release image
can be burned there without changes.

## Why each patch exists

| Patch | Symptom without it |
|---|---|
| `-DCONFIG_IDF_TARGET_ESP32S3`, `ARDUINO_ESP32S3_DEV` check in `TFT_eSPI.h` | TFT_eSPI compiles the generic ESP32 header and writes SPI registers through base 0 → `StoreProhibited` inside `tft.init()` |
| `SPI_PORT 2` in `Processors/TFT_eSPI_ESP32_S3.h` | IDF 5.x indexes GPSPI as 2/3; `REG_SPI_BASE(i<2)` returns 0, so register pokes go to low memory |
| `digitalWrite` for CS/DC when pin >= 32 | `GPIO.out1_w1t*.val` is not a writable word on core 3.x, store faults |
| `TFT_MISO 43` in `User_Setup.h` | `-1` aliases MISO to MOSI and `spi.transfer()` never returns |
| `-Wl,--wrap=ieee80211_raw_frame_sanity_check` instead of `-Wl,-zmuldefs` | `-zmuldefs` splices two RMT implementations; the board `abort()`s in a global constructor before `setup()` |
| M5PM1 power-on sequence (`sticks3_power_on`) in `setup()` | display init succeeds but the panel stays dark — the LCD rail is PMIC-owned |
| `HAS_PSRAM` with `qio_opi` memory type | PSRAM init must match the board; wrong mode hangs the bootloader |
| UI block in `configs.h` (`KEY_*`, 2x text) | inherited `KEY_X` came from the portrait width (135) and shifted every row 53 px left |

## Behavioural changes on this board

Four menu rows, 26 px each, 2x GLCD text; labels are truncated to the 228 px of width that
are actually there.

The stock per-item coloured highlight left 1 px stripes, so selection is a flat white plate
now. Marquee scrolling and the per-second `updateStatusBar()` are disabled — both repainted
the row and the whole bar, and the result read as flicker. The bar itself carries the
channel, the current menu title, and the battery percentage, or `USB` when VIN is present.

No OTA either. The 8 MB partition table has a single factory app, so updates go over USB
only.

## Verified

Boot, banner, button navigation across menus, passive Wi-Fi scan, BLE scan, CLI commands,
battery/USB indication, long idle without watchdog resets. Attack features were not run
against third-party networks.
