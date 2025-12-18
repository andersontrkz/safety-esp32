#ifndef SAFE_H
#define SAFE_H

#include <Arduino.h>

#include "storage/Storage.h"

class Safe {
  public:
    enum class State : uint8_t {
      Locked = 0,
      Unlocked = 1
    };

    explicit Safe(Storage& storage);

    void lock();
    void unlock();
    bool isLocked() const;

    bool hasCode();
    void setCode(const String& code);
    bool unlockWithCode(const String& code);
    void clearCode();

  private:
    static constexpr uint8_t CODE_LENGTH = 4;

    Storage& _storage;
    State _state;

    void setState(State state);
};

#endif
