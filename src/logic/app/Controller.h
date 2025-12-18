#ifndef SAFE_CONTROLLER_H
#define SAFE_CONTROLLER_H

#include <Arduino.h>

#include "logic/domain/Safe.h"
#include "drivers/display/messages.h"
#include "drivers/display/lcd.h"
#include "drivers/input/keypad_setup.h"
#include "drivers/actuators/ServoMotor.h"
#include "drivers/actuators/LedManager.h"
#include "drivers/sound/BuzzerAlert.h"
#include "storage/Storage.h"
#include "services/messaging/MqttClient.h"

#define CODE_LENGTH 4

class Controller {
public:
  Controller();

  void begin();
  void read();
  void handleRemoteCommand(const char* cmd);

private:
  enum class SetupStage : uint8_t {
    IDLE,
    ENTER_CODE,
    CONFIRM_CODE
  };

  /* ===== Dependencies ===== */
  Storage _storage;
  Safe _safe;
  LedManager _leds;
  BuzzerAlert _buzzer;
  ServoMotor _servo;

  /* ===== State ===== */
  SetupStage _setupStage;

  /* ===== Input ===== */
  String _inputCode;
  String _tempCode;

  void handleKey(char key);
  void startChangeCode();

  /* ===== Setup ===== */
  void handleSetup(char key);
  void startSetup();
  void handleSetupEnter(char key);
  void handleSetupConfirm(char key);
  void finishSetupSuccess();
  void finishSetupError();
  void resetSetup();

  /* ===== Locked / Unlocked ===== */
  void handleLocked(char key);
  void handleUnlocked(char key);
  void lockSafe();
  void unlockSuccess();
  void unlockError();

  /* ===== Helpers ===== */
  bool isDigit(char key);
  void appendDigit(char key);
  void resetInput();

  /* ===== Modules ===== */
  void modulesLock();
  void modulesUnlock();
  void modulesError();
  void toggleMute();
};

#endif
