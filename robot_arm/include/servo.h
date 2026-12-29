#pragma once

#include <Arduino.h>

extern HardwareSerial servoBus;

void setServoID(uint8_t oldID, uint8_t newID);
bool readPosition(uint8_t id, int16_t &position);
