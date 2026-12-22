#include <Arduino.h>
#include "motor.h"
#include "config.h"

// The Koors40 wants a servo-style pulse every 20 ms.
// Timer4 makes it in hardware on pin 6, so the pulse never wobbles,
// even while the HX711 library briefly pauses interrupts.
// Side effect: analogWrite() no longer works on pins 7 and 8.

static int currentUs = MOTOR_US_NEUTRAL;

void motorBegin() {
  pinMode(PIN_MOTOR, OUTPUT);
  TCCR4A = _BV(COM4A1) | _BV(WGM41);              // output on pin 6, fast PWM mode 14 (part 1)
  TCCR4B = _BV(WGM43) | _BV(WGM42) | _BV(CS41);   // mode 14 (part 2), clock / 8 = 0.5 us per tick
  ICR4   = 40000 - 1;                             // 40000 ticks x 0.5 us = 20 ms frame
  motorWrite(MOTOR_US_NEUTRAL);                   // start at stop
}

void motorWrite(int microseconds) {
  currentUs = constrain(microseconds, MOTOR_US_MIN, MOTOR_US_MAX);
  OCR4A = currentUs * 2;                          // 2 ticks per microsecond
}

int motorRead() { return currentUs; }