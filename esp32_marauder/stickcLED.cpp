#include "configs.h" // must come first: stickcLED.h tests MARAUDER_M5STICKC before its own include of configs.h
#include "stickcLED.h"
// NB M5Stick C Plus LED is active low, so digitalWrite() calls are inverted

#if defined(MARAUDER_M5STICKS3)
    // StickS3 has no discrete LED; GPIO10 is the Grove I2C SDA line.
    #define M5LED_ON LOW
    #define M5LED_OFF HIGH
    #define STICKC_LED_PIN -1
#elif defined(MARAUDER_M5STICKCP2)
    #define M5LED_ON HIGH
    #define M5LED_OFF LOW
    #define STICKC_LED_PIN 19
#else
    #define M5LED_ON LOW
    #define M5LED_OFF HIGH
    #define STICKC_LED_PIN 10
#endif

#if defined(MARAUDER_M5STICKC) || defined(MARAUDER_M5STICKCP2)

void stickcLED::RunSetup() {
    if (STICKC_LED_PIN < 0) return;
    pinMode(STICKC_LED_PIN, OUTPUT);

if (!settings_obj.loadSetting<bool>("EnableLED")) {
    digitalWrite(STICKC_LED_PIN, M5LED_OFF);
    return;
}

delay(50);

  digitalWrite(STICKC_LED_PIN, M5LED_ON);
  delay(500);
  digitalWrite(STICKC_LED_PIN, M5LED_OFF);
  delay(250);
  digitalWrite(STICKC_LED_PIN, M5LED_ON);
  delay(500);
  digitalWrite(STICKC_LED_PIN, M5LED_OFF);
  delay(250);
  digitalWrite(STICKC_LED_PIN, M5LED_ON);
  delay(500);
  digitalWrite(STICKC_LED_PIN, M5LED_OFF);
}

void stickcLED::attackLED() {
  if (STICKC_LED_PIN < 0) return;
  if (!settings_obj.loadSetting<bool>("EnableLED"))
    return;
    
  digitalWrite(STICKC_LED_PIN, M5LED_ON);
  delay(300);
  digitalWrite(STICKC_LED_PIN, M5LED_OFF);
}

void stickcLED::sniffLED() {
  if (STICKC_LED_PIN < 0) return;
  if (!settings_obj.loadSetting<bool>("EnableLED"))
    return;
    
  digitalWrite(STICKC_LED_PIN, M5LED_ON);
  delay(300);
  digitalWrite(STICKC_LED_PIN, M5LED_OFF);
}

void stickcLED::offLED() {
  if (STICKC_LED_PIN < 0) return;
  if (!settings_obj.loadSetting<bool>("EnableLED"))
    return;
  
  digitalWrite(STICKC_LED_PIN, M5LED_OFF);
}

void stickcLED::main() {
  if (STICKC_LED_PIN < 0) return;
  // do nothing
}

#endif