#ifndef PINS_H
#define PINS_H

#include <Arduino.h>

// ===== KEYPAD =====
constexpr uint8_t PIN_KEYPAD_R1 = 13;
constexpr uint8_t PIN_KEYPAD_R2 = 12;
constexpr uint8_t PIN_KEYPAD_R3 = 14;
constexpr uint8_t PIN_KEYPAD_R4 = 27;
constexpr uint8_t PIN_KEYPAD_C1 = 26;
constexpr uint8_t PIN_KEYPAD_C2 = 25;
constexpr uint8_t PIN_KEYPAD_C3 = 33;
constexpr uint8_t PIN_KEYPAD_C4 = 32;

// ===== LCD =====
constexpr uint8_t PIN_LCD_SDA = 22;
constexpr uint8_t PIN_LCD_SCL = 21;

// ===== BUZZER =====
constexpr uint8_t PIN_BUZZER = 17;

// ===== LEDS =====
constexpr uint8_t PIN_LED_RED = 4;
constexpr uint8_t PIN_LED_GREEN = 16;

// ===== SERVO =====
constexpr uint8_t PIN_SERVO = 18;

#endif
