# Порт на M5StickS3 — технические заметки

Плата: **M5StickS3**, SoC ESP32-S3-PICO-1-N8R8 (8 МБ flash, 8 МБ octal PSRAM). Панель
ST7789 240x135 в ландшафте, подсветка GPIO38, две кнопки, IR, кодек ES8311.

## Распиновка

Сверял по схеме M5Stack и конфигу Bruce.

| Функция | GPIO |
|---|---|
| LCD SCLK | 40 |
| LCD MOSI | 39 |
| LCD CS | 41 |
| LCD DC | 45 |
| LCD RST | 21 |
| Подсветка | 38 |
| Кнопка A (спереди) | 11 |
| Кнопка B (сбоку) | 12 |
| Grove I2C | SDA 9 / SCL 10 |
| Системный I2C (PMIC, IMU) | SDA 47 / SCL 48 |
| IR TX / RX | 46 / 42 |
| M5PM1 PMIC | I2C 0x6E (батарея 0x22, VIN 0x24) |

Кнопки подключены к веткам Marauder `C` (выбор) и `D` (следующий); третьей кнопки нет.

## Сборка

```powershell
python -m pip install platformio
powershell -ExecutionPolicy Bypass -File pio\build.ps1
```

`build.ps1` собирает `pio\platformio.ini` из шаблона `pio\platformio.ini.in`, подставляя
пути к библиотеке Network из локальной установки PlatformIO. Без этого не выйдет:
PlatformIO не прокидывает include-пути фреймворка в сторонние библиотеки.

Тулчейн: pioarduino **55.03.39** (Arduino core 3.3.9, IDF 5.5.4). С core 2.x не мешать —
патчи ниже рассчитаны на раскладку SPI/RMT из 3.x.

## Прошивка

```powershell
python -m esptool --port COM12 --baud 921600 --before default-reset --after hard-reset `
  write-flash -z --flash_mode dio --flash_freq 80m --flash_size detect 0x0 firmware.factory.bin
```

`--flash_mode dio` обязателен: с заголовком QIO загрузчик второй ступени виснет
(`TG0WDT_SYS_RST` до старта приложения). M5Burner пишет тем же режимом, поэтому образ из
releases можно жечь там без правок.

## Зачем каждый патч

Каждый пункт появился не от хорошей жизни. Справа — что ломается, если патч убрать.

| Патч | Что будет без него |
|---|---|
| `-DCONFIG_IDF_TARGET_ESP32S3` и проверка `ARDUINO_ESP32S3_DEV` в `TFT_eSPI.h` | TFT_eSPI собирает хедер обычного ESP32 и пишет в регистры SPI через базу 0 → `StoreProhibited` в `tft.init()` |
| `SPI_PORT 2` в `Processors/TFT_eSPI_ESP32_S3.h` | в IDF 5.x GPSPI индексируется как 2/3, а `REG_SPI_BASE(i<2)` возвращает 0 — запись уходит в мусорные адреса |
| `digitalWrite` для CS/DC при пине >= 32 | `GPIO.out1_w1t*.val` в core 3.x не пишется, store падает |
| `TFT_MISO 43` в `User_Setup.h` | `-1` алиасится на MOSI, и `spi.transfer()` не возвращается |
| `-Wl,--wrap=ieee80211_raw_frame_sanity_check` вместо `-Wl,-zmuldefs` | `-zmuldefs` склеивает две реализации RMT, плата делает `abort()` в глобальном конструкторе ещё до `setup()` |
| Последовательность включения M5PM1 (`sticks3_power_on`) в `setup()` | инициализация дисплея проходит, но панель остаётся тёмной — её питанием владеет PMIC |
| `HAS_PSRAM` + тип памяти `qio_opi` | режим PSRAM должен совпадать с платой, иначе виснет загрузчик |
| UI-блок в `configs.h` (`KEY_*`, текст 2x) | унаследованный `KEY_X` считался от портретной ширины (135) и сдвигал все строки на 53 px влево |

## Что изменено в поведении

Меню: 4 строки по 26 px, текст 2x, подписи режутся по доступным 228 px. Выделение — плоская
белая плашка; штатное цветное оставляло полоски в 1 px. Бегущую строку (marquee) и
ежесекундный `updateStatusBar()` пришлось отключить: оба перерисовывали строку и весь бар,
это читалось как мерцание.

В статус-баре теперь канал, название текущего меню, заряд или `USB` при наличии VIN. OTA нет:
в таблице разделов 8 МБ только factory-раздел, обновление только по USB.

## Что проверено

Загрузка, баннер, навигация по меню кнопками, пассивный скан Wi-Fi, скан BLE, команды
консоли, индикация заряда и USB, длинный простой без watchdog-сбросов. Атакующие функции
на чужих сетях не запускались.
