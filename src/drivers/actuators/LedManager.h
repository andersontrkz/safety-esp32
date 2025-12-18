#ifndef LED_MANAGER_H
#define LED_MANAGER_H

#include <Arduino.h>

#include "config/pins.h"

class LedManager {
  public:
    LedManager();
    void begin();

    void lockedStatus();
    void unlockedStatus();
    void errorStatus();
    void successSequence();
    void errorSequence();
    void offStatus();

  private:
    void greenOn();
    void greenOff();
    void redOn();
    void redOff();
};

#endif
