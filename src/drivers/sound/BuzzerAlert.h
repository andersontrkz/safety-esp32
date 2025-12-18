#ifndef BUZZER_ALERT_H
#define BUZZER_ALERT_H

#include <Arduino.h>

#include "config/pins.h"

class BuzzerAlert {
  public:
    BuzzerAlert();
    void begin();

    void beepKey();
    void beepSuccess();
    void beepError();
    void beepSuccessSequence();

    void toggleMute();
    bool isMuted() const;

  private:
    static constexpr uint8_t PWM_RESOLUTION = 8;
    static constexpr uint8_t PWM_DUTY = 128;
    static constexpr uint16_t FREQ_KEY = 3000;
    static constexpr uint16_t FREQ_SUCCESS = 1000;
    static constexpr uint16_t FREQ_ERROR = 200;

    bool _muted = false;

    void toneOn(uint16_t freq);
    void toneOff();

    void mute();
    void unmute();
};

#endif
