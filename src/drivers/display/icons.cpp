#include <Arduino.h>

#include "icons.h"

const byte iconLocked[8] PROGMEM = {
  0b01110,
  0b10001,
  0b10001,
  0b11111,
  0b11011,
  0b11011,
  0b11111
};

const byte iconUnlocked[8] PROGMEM = {
  0b01110,
  0b10000,
  0b10000,
  0b11111,
  0b11011,
  0b11011,
  0b11111
};

const byte iconCheck[8] PROGMEM = {
  0b00000,
  0b00001,
  0b00011,
  0b10110,
  0b11100,
  0b01000,
  0b00000,
  0b00000
};

const byte iconError[8] PROGMEM = {
  0b00000,
  0b10001,
  0b11011,
  0b01110,
  0b01110,
  0b11011,
  0b10001,
  0b00000
};

const byte iconPointSmall[8] PROGMEM = {
  0b00000,
  0b00000,
  0b00000,
  0b01110,
  0b01110,
  0b01110,
  0b00000,
  0b00000
};

const byte iconPointLarge[8] PROGMEM = {
  0b00000,
  0b00000,
  0b01110,
  0b11111,
  0b11111,
  0b11111,
  0b01110,
  0b00000
};

void load_icons(LiquidCrystal_I2C &lcd) {
  byte icon[8];

  memcpy_P(icon, iconLocked, sizeof(icon));
  lcd.createChar(ICON_LOCKED_CHAR, icon);

  memcpy_P(icon, iconUnlocked, sizeof(icon));
  lcd.createChar(ICON_UNLOCKED_CHAR, icon);

  memcpy_P(icon, iconCheck, sizeof(icon));
  lcd.createChar(ICON_CHECK_CHAR, icon);

  memcpy_P(icon, iconError, sizeof(icon));
  lcd.createChar(ICON_ERROR_CHAR, icon);

  memcpy_P(icon, iconPointSmall, sizeof(icon));
  lcd.createChar(ICON_POINT_SMALL_CHAR, icon);
  
  memcpy_P(icon, iconPointLarge, sizeof(icon));
  lcd.createChar(ICON_POINT_LARGE_CHAR, icon);
};
