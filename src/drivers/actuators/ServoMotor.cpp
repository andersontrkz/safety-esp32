#include "ServoMotor.h"

ServoMotor::ServoMotor() {}

void ServoMotor::begin() {
  _servo.attach(PIN_SERVO);
  _servo.write(LOCK_POSITION);
}

void ServoMotor::lock() {
  _servo.write(LOCK_POSITION);
}

void ServoMotor::unlock() {
  _servo.write(UNLOCK_POSITION);
}
