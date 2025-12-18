#include "LedManager.h"

LedManager::LedManager() {}

void LedManager::begin() {
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  offStatus();
}

void LedManager::lockedStatus() {
  offStatus();
  redOn();
}

void LedManager::unlockedStatus() {
  offStatus();
  greenOn();
}

void LedManager::errorStatus() {
  offStatus();
  redOn();
  greenOn();
}

void LedManager::offStatus() {
  redOff();
  greenOff();
}

void LedManager::successSequence() {
  offStatus();

  for (uint8_t i = 0; i < 3; i++) {
    greenOn();
    delay(100);
    greenOff();
    delay(200);
  }

  greenOn();
}

void LedManager::errorSequence() {
  offStatus();

  for (uint8_t i = 0; i < 3; i++) {
    redOn();
    delay(100);
    redOff();
    delay(200);
  }

  redOn();
}

void LedManager::redOn()    { digitalWrite(PIN_LED_RED, HIGH);   }
void LedManager::redOff()   { digitalWrite(PIN_LED_RED, LOW);    }
void LedManager::greenOn()  { digitalWrite(PIN_LED_GREEN, HIGH); }
void LedManager::greenOff() { digitalWrite(PIN_LED_GREEN, LOW);  }
