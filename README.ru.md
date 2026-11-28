# ESP32 Marauder — порт для M5StickS3

Порт [ESP32 Marauder](https://github.com/justcallmekoko/ESP32Marauder) v1.21.0 на
**M5StickS3** (ESP32-S3-PICO-1-N8R8, 8 МБ flash, 8 МБ PSRAM).

Это патч поверх апстрима, а не переписывание: экран, кнопки, питание панели,
статус-бар и сборочное окружение под конкретную плату.

**English: [README.md](README.md)**

## Состояние

Работает: загрузка, меню, обе кнопки, пассивный скан Wi-Fi, скан BLE, консоль по USB
(`help`, `scanall`, `stopscan`, `settings`, `reboot`), реальный заряд и индикация USB.

Чего в этой плате нет физически: SD-карты, GPS, тача, отдельного топливомера, RGB-светодиода.
Соответствующие ветки Marauder либо скрыты, либо ничего не делают.

Известные баги и ограничения: [docs/KNOWN_ISSUES.ru.md](docs/KNOWN_ISSUES.ru.md).

## Установка готового образа

`releases/M5StickS3-Marauder-v1.21.0.bin` — слитый factory-образ, писать по адресу `0x0`.

**M5Burner:** добавить файл как локальную прошивку и жечь как есть (M5Burner пишет с
`--flash_mode dio`, как и нужно этому образу).

**esptool:**

```powershell
python -m esptool --port COM12 --baud 921600 --before default-reset --after hard-reset `
  write-flash -z --flash_mode dio --flash_freq 80m --flash_size detect 0x0 `
  M5StickS3-Marauder-v1.21.0.bin
```

`--flash_mode dio` обязателен. С заголовком QIO загрузчик второй ступени виснет по
watchdog, и экран остаётся чёрным.

## Сборка из исходников

```powershell
python -m pip install platformio
powershell -ExecutionPolicy Bypass -File pio\build.ps1
```

`pio\build.ps1` генерирует `pio\platformio.ini` из шаблона `pio\platformio.ini.in`,
подставляя пути к библиотеке Network на твоей машине, и запускает PlatformIO.
Тулчейн: pioarduino 55.03.39 (Arduino core 3.3.9 / IDF 5.5.4).

Результат: `pio\.pio\build\marauder-sticks3\firmware.factory.bin`.

Распиновка, сборка, прошивка и объяснение каждого патча: [docs/PORT.ru.md](docs/PORT.ru.md).

## Документация

| Документ | Что внутри |
|---|---|
| [docs/PORT.ru.md](docs/PORT.ru.md) | распиновка, сборка, прошивка, зачем каждый патч |
| [docs/KNOWN_ISSUES.ru.md](docs/KNOWN_ISSUES.ru.md) | известные баги, ограничения, что не проверено |
| [docs/LEGAL.ru.md](docs/LEGAL.ru.md) | правовая оговорка, лицензии, допустимое использование |

English: [docs/PORT.en.md](docs/PORT.en.md), [docs/KNOWN_ISSUES.en.md](docs/KNOWN_ISSUES.en.md),
[docs/LEGAL.en.md](docs/LEGAL.en.md).

## Лицензия

Апстрим ESP32 Marauder — AGPL-3.0, форк сохраняет эту лицензию. Вложенные библиотеки
остаются под своими лицензиями (TFT_eSPI, NimBLE-Arduino, ArduinoJson, LinkedList,
AsyncTCP, ESPAsyncWebServer, ESP32Ping, MicroNMEA, EspSoftwareSerial, Adafruit BusIO).

Перед использованием и распространением прочитай [docs/LEGAL.ru.md](docs/LEGAL.ru.md).
