#include "inputs.h"
#include "config.h"

// Every switch connects its pin to GND, so closed = LOW.
static bool isClosed(uint8_t pin) { return digitalRead(pin) == LOW; }

void inputsBegin() {
  pinMode(PIN_KN3C_UP,   INPUT_PULLUP);
  pinMode(PIN_KN3C_DOWN, INPUT_PULLUP);
  pinMode(PIN_SWITCH_1,  INPUT_PULLUP);
  pinMode(PIN_SWITCH_2,  INPUT_PULLUP);
  pinMode(PIN_SWITCH_3,  INPUT_PULLUP);
}

Inputs inputsRead() {
  Inputs in;
  if (isClosed(PIN_KN3C_UP))        in.kn3c = "UP";
  else if (isClosed(PIN_KN3C_DOWN)) in.kn3c = "DOWN";
  else                              in.kn3c = "CENTER";

  in.switch1 = isClosed(PIN_SWITCH_1);
  in.switch2 = isClosed(PIN_SWITCH_2);
  in.switch3 = isClosed(PIN_SWITCH_3);
  in.pot     = analogRead(PIN_POT);
  return in;
}