#include <Arduino.h>
#include "config.h"
#include "inputs.h"
#include "loadcell.h"
#include "motor.h"
#include "rpm.h"
#include "telemetry.h"

static void handleCommands() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 't') loadcellTare();   // "Tare" button on the dashboard
  }
}

void setup() {
  motorBegin();        // first, so the Koors40 sees "stop" immediately
  Serial.begin(SERIAL_BAUD);
  inputsBegin();
  rpmBegin();
  loadcellBegin();     // tares the load cell: keep it unloaded at startup
}

void loop() {
  loadcellUpdate();
  handleCommands();

  static uint32_t lastSendMs = 0;
  if (millis() - lastSendMs < TELEMETRY_PERIOD_MS) return;
  lastSendMs = millis();

  rpmCompute();
  Inputs in = inputsRead();

  // ----- Motor control: put your logic here -----
  // The motor stays at stop until you add something. Example:
  // pot sets speed while Switch 1 is on.
  // motorWrite(in.switch1 ? map(in.pot, 0, 1023, MOTOR_US_MIN, MOTOR_US_MAX) : MOTOR_US_NEUTRAL);

  telemetrySend(engineRpm(), shaftRpm(), loadcellValue(), in, motorRead());
}