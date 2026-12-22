#pragma once
#include <Arduino.h>

struct Inputs {
  const char *kn3c;   // "UP", "DOWN" or "CENTER"
  bool switch1;
  bool switch2;
  bool switch3;
  int  pot;           // 0..1023
};

void   inputsBegin();
Inputs inputsRead();