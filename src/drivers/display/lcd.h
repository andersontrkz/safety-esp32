#ifndef LCD_H
#define LCD_H

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "icons.h"
#include "config/pins.h"

#define LCD_ADDRESS 0x27
#define LCD_COLS 20
#define LCD_ROWS 4

extern LiquidCrystal_I2C lcd;

void lcdInit();

#endif
