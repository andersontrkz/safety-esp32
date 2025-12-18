#include "Controller.h"

Controller::Controller()
: _storage(),
  _safe(_storage),
  _leds(),
  _buzzer(),
  _servo(),
  _setupStage(SetupStage::IDLE),
  _inputCode(""),
  _tempCode("") {}

// ============================================================
// ========================= BEGIN ============================
// ============================================================

void Controller::begin() {
  showStartingMessage();

  _leds.begin();
  _buzzer.begin();
  _servo.begin();

  if (_safe.hasCode()) {
    _safe.lock();
    showLockedMessage();
    modulesLock();
  } else {
    _safe.unlock();
    showSetupMessage();
    modulesUnlock();
  }
}

void Controller::read() {
  char key = keypad.getKey();
  if (key) {
    handleKey(key);
  }
}

// ============================================================
// ========================= INPUT ============================
// ============================================================

void Controller::handleKey(char key) {
  _buzzer.beepKey();

  if (!_safe.hasCode()) {
    handleSetup(key);
    return;
  }

  if (_safe.isLocked()) {
    handleLocked(key);
  } else {
    handleUnlocked(key);
  }
}

// ============================================================
// ========================= SETUP ============================
// ============================================================

void Controller::handleSetup(char key) {
  switch (_setupStage) {

    case SetupStage::IDLE:
      if (key == 'A') {
        startSetup();
      }
      break;

    case SetupStage::ENTER_CODE:
      handleSetupEnter(key);
      break;

    case SetupStage::CONFIRM_CODE:
      handleSetupConfirm(key);
      break;
  }
}

void Controller::startSetup() {
  resetInput();
  _tempCode = "";

  showEnterCodeMessage();
  _setupStage = SetupStage::ENTER_CODE;
}

void Controller::handleSetupEnter(char key) {
  if (isDigit(key)) {
    appendDigit(key);

    if (_inputCode.length() == CODE_LENGTH) {
      _tempCode = _inputCode;
      resetInput();

      showConfirmCodeMessage();
      _setupStage = SetupStage::CONFIRM_CODE;
    }
  }

  if (key == '*') {
    resetSetup();
  }
}

void Controller::handleSetupConfirm(char key) {
  if (isDigit(key)) {
    appendDigit(key);

    if (_inputCode.length() == CODE_LENGTH) {
      if (_inputCode.equals(_tempCode)) {
        finishSetupSuccess();
      } else {
        finishSetupError();
      }
    }
  }

  if (key == '*') {
    resetSetup();
  }
}

void Controller::finishSetupSuccess() {
  _safe.setCode(_tempCode);
  lockSafe();
}

void Controller::finishSetupError() {
  showCodeMismatchMessage();
  modulesError();
  resetSetup();
}

void Controller::resetSetup() {
  resetInput();
  _tempCode = "";
  _setupStage = SetupStage::IDLE;
  showSetupMessage();
}

// ============================================================
// ========================= LOCKED ===========================
// ============================================================

void Controller::handleLocked(char key) {
  if (isDigit(key)) {
    appendDigit(key);

    if (_inputCode.length() == CODE_LENGTH) {
      if (_safe.unlockWithCode(_inputCode)) {
        unlockSuccess();
      } else {
        unlockError();
      }
    }

    return;
  }

  if (key == '*') {
    resetInput();
    showLockedMessage();
  }
}

void Controller::unlockSuccess() {
  showUnlockedMessage(_buzzer.isMuted());
  modulesUnlock();
  resetInput();
  _safe.unlock();
  mqttPublishStatus("UNLOCKED");
}

void Controller::unlockError() {
  showAccessDeniedMessage();
  modulesError();

  resetInput();
  showLockedMessage();
}

// ============================================================
// ========================= UNLOCKED =========================
// ============================================================

void Controller::handleUnlocked(char key) {
  if (key == 'A') {
    _safe.clearCode();
    startChangeCode();
  }

  if (key == 'B') {
    lockSafe();
  }

  if (key == 'C') {
    toggleMute();
    showUnlockedMessage(_buzzer.isMuted());
  }
}

void Controller::startChangeCode() {
  _setupStage = SetupStage::IDLE;
  showSetupMessage();
}

void Controller::lockSafe() {
  modulesLock();
  resetInput();
  _safe.lock();
  showLockedMessage();
  mqttPublishStatus("LOCKED");
}

// ============================================================
// ========================= HELPERS ==========================
// ============================================================

bool Controller::isDigit(char key) {
  return key >= '0' && key <= '9';
}

void Controller::appendDigit(char key) {
  if (_inputCode.length() < CODE_LENGTH) {
    _inputCode += key;
    lcd.print('*');
  }
}

void Controller::resetInput() {
  _inputCode = "";
  lcd.setCursor(0, 1);
}

// ============================================================
// ========================= HARDWARE =========================
// ============================================================

void Controller::modulesLock() {
  _servo.lock();
  _leds.lockedStatus();
  _buzzer.beepSuccess();
}

void Controller::modulesUnlock() {
  _servo.unlock();
  _leds.unlockedStatus();
  _buzzer.beepSuccessSequence();
}

void Controller::modulesError() {
  _buzzer.beepError();
  _leds.errorSequence();
}

void Controller::toggleMute() {
  if (_buzzer.isMuted()) {
    showUnmutedMessage();
    _buzzer.toggleMute();
    _buzzer.beepKey();
    _leds.successSequence();
  } else {
    showMutedMessage();
    _buzzer.toggleMute();
    _leds.successSequence();
  }
}
