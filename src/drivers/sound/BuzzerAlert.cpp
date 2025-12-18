#include "BuzzerAlert.h"

namespace {
  constexpr uint8_t BUZZER_PWM_CHANNEL = 7;
}

BuzzerAlert::BuzzerAlert() {}

void BuzzerAlert::begin() {
  ledcSetup(BUZZER_PWM_CHANNEL, FREQ_KEY, PWM_RESOLUTION);
  ledcAttachPin(PIN_BUZZER, BUZZER_PWM_CHANNEL);
  ledcWrite(BUZZER_PWM_CHANNEL, 0);
}

void BuzzerAlert::toneOn(uint16_t freq) {
  if (_muted) return;

  ledcWriteTone(BUZZER_PWM_CHANNEL, freq);
  ledcWrite(BUZZER_PWM_CHANNEL, PWM_DUTY);
}

void BuzzerAlert::toneOff() {
  ledcWrite(BUZZER_PWM_CHANNEL, 0);
}

void BuzzerAlert::beepKey() {
  toneOn(FREQ_KEY);
  delay(40);
  toneOff();
}

void BuzzerAlert::beepSuccess() {
  toneOn(FREQ_SUCCESS);
  delay(150);
  toneOff();
}

void BuzzerAlert::beepError() {
  for (uint8_t i = 0; i < 2; i++) {
    toneOn(FREQ_ERROR);
    delay(120);
    toneOff();
    delay(60);
  }
}

void BuzzerAlert::beepSuccessSequence() {
  const uint16_t tones[] = { 800, 1200, 1600 };

  for (uint8_t i = 0; i < 3; i++) {
    toneOn(tones[i]);
    delay(80);
    toneOff();
    delay(30);
  }
}

void BuzzerAlert::mute() {
  _muted = true;
  toneOff();
}

void BuzzerAlert::unmute() {
  _muted = false;
}

void BuzzerAlert::toggleMute() {
  _muted ? unmute() : mute();
}

bool BuzzerAlert::isMuted() const {
  return _muted;
}
