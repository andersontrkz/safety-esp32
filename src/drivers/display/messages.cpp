#include <Arduino.h>

#include "messages.h"

// =====================
// Constants
// =====================
namespace {
  constexpr uint8_t BAR_START_COL = 3;
  constexpr uint8_t BAR_END_COL   = 16;
  constexpr uint16_t CHAR_DELAY_MS = 100;
  constexpr uint16_t BAR_STEP_DELAY_MS = 150;
}

static const char SYSTEM_NAME[] PROGMEM = "Safely";

// =====================
// Helpers
// =====================
static void _showTypeWriter(uint8_t col, uint8_t row, const char* text, uint16_t delayMs = CHAR_DELAY_MS) {
  lcd.setCursor(col, row);
  for (uint16_t i = 0; text[i] != '\0'; ++i) {
    lcd.print(text[i]);
    delay(delayMs);
  }
}

static void _showLoadingBar(unsigned long durationMs, uint8_t row) {
  for (uint8_t col = BAR_START_COL; col < BAR_END_COL; ++col) {
    lcd.setCursor(col, row);
    lcd.write(ICON_POINT_SMALL_CHAR);
  }

  const unsigned long start = millis();

  while (millis() - start < durationMs) {
    for (uint8_t col = BAR_START_COL; col < BAR_END_COL; ++col) {
      if (millis() - start >= durationMs) return;

      lcd.setCursor(col, row);
      lcd.write(ICON_POINT_LARGE_CHAR);
      delay(BAR_STEP_DELAY_MS);
      lcd.setCursor(col, row);
      lcd.write(ICON_POINT_SMALL_CHAR);
    }
  }
}

static void _showInputSecret() {
  lcd.setCursor(7, 2);
  lcd.print(F("[____]"));
  lcd.setCursor(8, 2);
}

// =====================
// Messages
// =====================
void showStartingMessage() {
  lcd.clear();

  lcd.setCursor(1, 0);
  _showTypeWriter(1, 0, "Welcome, to ");
  for (uint8_t i = 0; pgm_read_byte(&SYSTEM_NAME[i]) != '\0'; ++i) {
    lcd.print((char)pgm_read_byte(&SYSTEM_NAME[i]));
    delay(CHAR_DELAY_MS);
  }

  _showTypeWriter(0, 2, "Starting the system.");
  _showLoadingBar(3600, 3);
}

void showSetupMessage() {
  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.print(F("Unconfigured Safe."));
  lcd.setCursor(1, 2);
  lcd.print(F("Press the A key to"));
  lcd.setCursor(2, 3);
  lcd.print(F("setup your code."));
}

void showEnterCodeMessage() {
  lcd.clear();
  lcd.setCursor(2, 1);
  lcd.print(F("Enter new code:"));
  _showInputSecret();
}

void showConfirmCodeMessage() {
  lcd.clear();
  lcd.setCursor(1, 1);
  lcd.print(F("Confirm new code:"));
  _showInputSecret();
}

void showLockedMessage() {
  lcd.clear();
  lcd.setCursor(2, 1);
  lcd.write(ICON_LOCKED_CHAR);
  lcd.print(F(" Safe Locked "));
  lcd.write(ICON_LOCKED_CHAR);
  _showInputSecret();
}

void showUnlockedMessage(bool muted) {
  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.write(ICON_UNLOCKED_CHAR);
  lcd.print(F(" Safe Unlocked "));
  lcd.write(ICON_UNLOCKED_CHAR);

  lcd.setCursor(0, 2);
  lcd.print(F("A = Reset   B = Lock"));
  lcd.setCursor(0, 3);
  lcd.print(muted ? F("C = Unmute") : F("C = Mute"));
}

void showCodeMismatchMessage() {
  lcd.clear();
  lcd.setCursor(9, 0);
  lcd.write(ICON_ERROR_CHAR);
  lcd.setCursor(3, 2);
  lcd.print(F("Code mismatch!"));
  lcd.setCursor(5, 3);
  lcd.print(F("Try again."));
}

void showAccessDeniedMessage() {
  lcd.clear();
  lcd.setCursor(9, 0);
  lcd.write(ICON_ERROR_CHAR);
  lcd.setCursor(3, 2);
  lcd.print(F("Access Denied!"));
  lcd.setCursor(5, 3);
  lcd.print(F("Try again."));
}

void showMutedMessage() {
  lcd.clear();
  lcd.setCursor(5, 1);
  lcd.write(ICON_RIGHT_ARROW);
  lcd.print(F(" Muted "));
  lcd.write(ICON_CHECK_CHAR);
}

void showUnmutedMessage() {
  lcd.clear();
  lcd.setCursor(4, 1);
  lcd.write(ICON_RIGHT_ARROW);
  lcd.print(F(" Unmuted "));
  lcd.write(ICON_CHECK_CHAR);
}
