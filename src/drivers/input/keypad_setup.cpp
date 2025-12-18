#include "keypad_setup.h"

namespace {
  constexpr uint16_t KEYPAD_DEBOUNCE_MS = 20;

  constexpr char KEYMAP[ROWS][COLS] = {
    { '1', '2', '3', 'A' },
    { '4', '5', '6', 'B' },
    { '7', '8', '9', 'C' },
    { '*', '0', '#', 'D' }
  };

  byte ROW_PINS[ROWS] = {
    PIN_KEYPAD_R1,
    PIN_KEYPAD_R2,
    PIN_KEYPAD_R3,
    PIN_KEYPAD_R4
  };

  byte COL_PINS[COLS] = {
    PIN_KEYPAD_C1,
    PIN_KEYPAD_C2,
    PIN_KEYPAD_C3,
    PIN_KEYPAD_C4
  };
}

Keypad keypad = Keypad(
  makeKeymap(KEYMAP),
  ROW_PINS,
  COL_PINS,
  ROWS,
  COLS
);

void keypadInit() {
  keypad.setDebounceTime(KEYPAD_DEBOUNCE_MS);
};
