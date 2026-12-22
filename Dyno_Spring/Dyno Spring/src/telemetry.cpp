#include <Arduino.h>
#include "telemetry.h"

// Sends one line like:
// ENGINE_RPM=3512,SHAFT_RPM=1204,LOAD=12.34,KN3C=UP,SW1=1,SW2=0,SW3=0,POT=512,MOTOR_US=1500
// The dashboard shows every NAME=value pair it receives,
// so to show a new value, just add one field() line here.

template <typename T>
static void field(const char *name, T value) {
  Serial.print(name);
  Serial.print('=');
  Serial.print(value);
  Serial.print(',');
}

void telemetrySend(float engineRpm, float shaftRpm, float load,
                   const Inputs &in, int motorUs) {
  field("ENGINE_RPM", (long)engineRpm);
  field("SHAFT_RPM",  (long)shaftRpm);
  field("LOAD",       load);
  field("KN3C",       in.kn3c);
  field("SW1",        in.switch1);
  field("SW2",        in.switch2);
  field("SW3",        in.switch3);
  field("POT",        in.pot);
  field("MOTOR_US",   motorUs);
  Serial.println();
}