#ifndef MESSAGES_H
#define MESSAGES_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#include "icons.h"

extern LiquidCrystal_I2C lcd;

void showStartingMessage();
void showSetupMessage();

void showEnterCodeMessage();
void showConfirmCodeMessage();

void showLockedMessage();
void showUnlockedMessage(bool muted);

void showCodeMismatchMessage();
void showAccessDeniedMessage();

void showMutedMessage();
void showUnmutedMessage();

#endif
