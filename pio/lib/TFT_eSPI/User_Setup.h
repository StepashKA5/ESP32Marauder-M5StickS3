// User_Setup for M5StickS3 (ESP32-S3-PICO-1-N8R8, ST7789 135x240)
// Pins taken from Bruce firmware board config (m5stack-sticks3).
#define USER_SETUP_INFO "M5StickS3"

#define CGRAM_OFFSET

#define ST7789_2_DRIVER

#define TFT_RGB_ORDER TFT_RGB

#define TFT_WIDTH  135
#define TFT_HEIGHT 240

#define TFT_MOSI 39
// Panel is write-only. -1 makes TFT_eSPI alias MISO to MOSI, and with the 3.x
// SPI driver that combination wedges the first transfer; use an unused real pin.
#define TFT_MISO 43
#define TFT_SCLK 40
#define TFT_CS   41
#define TFT_DC   45
#define TFT_RST  21
#define TFT_BL   38
#define TFT_BACKLIGHT_ON HIGH

#define TOUCH_CS -1

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

// StickS3 panel is happy at 20 MHz; bump to 40 MHz after verifying no corruption.
#define SPI_FREQUENCY       20000000
#define SPI_READ_FREQUENCY  16000000
#define SPI_TOUCH_FREQUENCY 2500000
