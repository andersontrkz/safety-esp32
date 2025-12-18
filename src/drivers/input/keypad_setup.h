#ifndef KEYPAD_SETUP_H
#define KEYPAD_SETUP_H

#include <Keypad.h>

#include "config/pins.h"

#define ROWS 4
#define COLS 4

extern char keys[ROWS][COLS];

extern byte rowPins[ROWS];
extern byte colPins[COLS];

extern Keypad keypad;

void keypadInit();

#endif
