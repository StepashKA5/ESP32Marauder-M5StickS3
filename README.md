# ESP32 Marauder — M5StickS3 port

Port of [ESP32 Marauder](https://github.com/justcallmekoko/ESP32Marauder) v1.21.0 to
**M5StickS3** (ESP32-S3-PICO-1-N8R8, 8 MB flash, 8 MB PSRAM).

The port is a patch on top of upstream, not a rewrite: display, buttons, panel power,
status bar and build environment for this board.

**Русская версия: [README.ru.md](README.ru.md)**

## Status

Working: boot, menu, both buttons, passive Wi-Fi scan, BLE scan, serial CLI
(`help`, `scanall`, `stopscan`, `settings`, `reboot`), real battery / USB indication.

Not available on this hardware (there is no such hardware in the device): SD card,
GPS, touch screen, dedicated battery gauge, RGB LED. Marauder hides or stubs those paths.

Known bugs and limitations: [docs/KNOWN_ISSUES.en.md](docs/KNOWN_ISSUES.en.md).

## Install the prebuilt image

`releases/M5StickS3-Marauder-v1.21.0.bin` — merged factory image, flash at `0x0`.

**M5Burner:** add the file as a local firmware and burn it as is (M5Burner writes with
`--flash_mode dio`, exactly what this image needs).

**esptool:**

```powershell
python -m esptool --port COM12 --baud 921600 --before default-reset --after hard-reset `
  write-flash -z --flash_mode dio --flash_freq 80m --flash_size detect 0x0 `
  M5StickS3-Marauder-v1.21.0.bin
```

`--flash_mode dio` is mandatory. With a QIO header the second-stage bootloader hangs in
the watchdog and the screen stays dark.

## Build from source

```powershell
python -m pip install platformio
powershell -ExecutionPolicy Bypass -File pio\build.ps1
```

`pio\build.ps1` generates `pio\platformio.ini` from `pio\platformio.ini.in` with the core
Network library paths of your machine, then runs PlatformIO. Toolchain: pioarduino
55.03.39 (Arduino core 3.3.9 / IDF 5.5.4).

Output: `pio\.pio\build\marauder-sticks3\firmware.factory.bin`.

Port details, pin map and the bug list that had to be worked around are in
[docs/PORT.en.md](docs/PORT.en.md).

## Documentation

| Document | Contents |
|---|---|
| [docs/PORT.en.md](docs/PORT.en.md) | pin map, build, flashing, why each patch exists |
| [docs/KNOWN_ISSUES.en.md](docs/KNOWN_ISSUES.en.md) | known bugs, limitations, what is not tested |
| [docs/LEGAL.en.md](docs/LEGAL.en.md) | legal notice, licensing, acceptable use |

Russian: [docs/PORT.ru.md](docs/PORT.ru.md), [docs/KNOWN_ISSUES.ru.md](docs/KNOWN_ISSUES.ru.md),
[docs/LEGAL.ru.md](docs/LEGAL.ru.md).

## Licence

Upstream ESP32 Marauder is AGPL-3.0; this fork keeps that licence. Bundled libraries keep
their own licences (TFT_eSPI, NimBLE-Arduino, ArduinoJson, LinkedList, AsyncTCP,
ESPAsyncWebServer, ESP32Ping, MicroNMEA, EspSoftwareSerial, Adafruit BusIO).

Read [docs/LEGAL.en.md](docs/LEGAL.en.md) before using or redistributing.
