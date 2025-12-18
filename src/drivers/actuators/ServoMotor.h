#ifndef SERVO_MOTOR_H
#define SERVO_MOTOR_H

#include <Arduino.h>
#include <ESP32Servo.h>

#include "config/pins.h"

class ServoMotor {
  public:
    ServoMotor();
    void begin();

    void lock();
    void unlock();

  private:
    static constexpr uint8_t LOCK_POSITION = 0;
    static constexpr uint8_t UNLOCK_POSITION = 90;

    Servo _servo;
};

#endif
