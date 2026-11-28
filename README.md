# ESP32 Marauder — M5StickS3 port

[ESP32 Marauder](https://github.com/justcallmekoko/ESP32Marauder) v1.21.0 running on the
**M5StickS3** (ESP32-S3-PICO-1-N8R8, 8 MB flash, 8 MB PSRAM).

It is a patch on top of upstream, not a rewrite. Display, buttons, panel power, status bar
and the build environment for this board — that is the whole diff.

**Русская версия: [README.ru.md](README.ru.md)**

## Status

Boot, menu, both buttons, passive Wi-Fi scan, BLE scan, the serial CLI (`help`, `scanall`,
`stopscan`, `settings`, `reboot`) and real battery / USB indication all work.

Some upstream features expect hardware this device does not have: SD card, GPS, touch
screen, a dedicated battery gauge, RGB LED. Marauder hides or stubs those paths.

Known bugs and limitations: [docs/KNOWN_ISSUES.en.md](docs/KNOWN_ISSUES.en.md).

## Install the prebuilt image

`releases/M5StickS3-Marauder-v1.21.0.bin` is a merged factory image. Flash it at `0x0`.

In **M5Burner**, add the file as local firmware and burn it as is — M5Burner writes with
`--flash_mode dio`, which is exactly what this image needs.

With **esptool**:

```powershell
python -m esptool --port COM12 --baud 921600 --before default-reset --after hard-reset `
  write-flash -z --flash_mode dio --flash_freq 80m --flash_size detect 0x0 `
  M5StickS3-Marauder-v1.21.0.bin
```

`--flash_mode dio` is not optional. With a QIO header the second-stage bootloader hangs in
the watchdog and the screen just stays dark.

## Build from source

```powershell
python -m pip install platformio
powershell -ExecutionPolicy Bypass -File pio\build.ps1
```

`pio\build.ps1` takes `pio\platformio.ini.in`, substitutes the Network library paths of your
machine into it, writes `pio\platformio.ini` and then calls PlatformIO. Toolchain:
pioarduino 55.03.39 (Arduino core 3.3.9 / IDF 5.5.4).

The image lands in `pio\.pio\build\marauder-sticks3\firmware.factory.bin`.

Port details, pin map and the upstream bugs I had to work around are in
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

Upstream ESP32 Marauder is AGPL-3.0, and this fork stays on it. Bundled libraries keep their
own licences: TFT_eSPI, NimBLE-Arduino, ArduinoJson, LinkedList, AsyncTCP, ESPAsyncWebServer,
ESP32Ping, MicroNMEA, EspSoftwareSerial, Adafruit BusIO.

Read the [legal notice](docs/LEGAL.en.md) before using or redistributing this.
