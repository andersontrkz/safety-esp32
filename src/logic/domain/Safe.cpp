#include "Safe.h"

Safe::Safe(Storage& storage) : _storage(storage), _state(State::Unlocked) {}

void Safe::lock() {
  setState(State::Locked);
}

void Safe::unlock() {
  setState(State::Unlocked);
}

bool Safe::isLocked() const {
  return _state == State::Locked;
}

void Safe::setState(State state) {
  _state = state;
}

bool Safe::hasCode() {
  return _storage.hasCode();
}

void Safe::setCode(const String& code) {
  if (code.length() != CODE_LENGTH) return;

  _storage.setCode(code);
}

bool Safe::unlockWithCode(const String& code) {

  if (!hasCode()) {
    return false;
  }

  if (code.length() != CODE_LENGTH) {
    return false;
  }

  if (_storage.getCode() == code) {
    unlock();
    return true;
  }

  return false;
}

void Safe::clearCode() {
  _storage.clearCode();
}
