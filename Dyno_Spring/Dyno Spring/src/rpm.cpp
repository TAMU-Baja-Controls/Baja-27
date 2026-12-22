#include <Arduino.h>
#include <util/atomic.h>
#include "rpm.h"
#include "config.h"

// One of these per RPM sensor.
struct RpmSensor {
  // Settings (filled in by rpmBegin)
  float    pulsesPerRev;
  uint32_t debounceUs;   // pulses closer together than this are noise
  uint32_t timeoutUs;    // no pulse for this long means stopped

  // Written by the interrupt
  volatile uint32_t lastPulseUs;
  volatile uint32_t gapSumUs;     // sum of gaps since the last rpmCompute()
  volatile uint16_t gapCount;
  volatile bool     running;      // false until the first pulse after a stop

  // Result
  float rpm;
};

static RpmSensor engine;
static RpmSensor shaft;

// ---------- Interrupt side ----------

static void onPulse(RpmSensor &s) {
  uint32_t now = micros();
  uint32_t gap = now - s.lastPulseUs;

  if (s.running) {
    if (gap < s.debounceUs) return;   // too soon: noise or bounce, ignore it
    if (gap < s.timeoutUs) {          // a real gap: add it to the average
      s.gapSumUs += gap;
      s.gapCount++;
    }
  }
  s.lastPulseUs = now;
  s.running = true;
}

static void engineIsr() { onPulse(engine); }
static void shaftIsr()  { onPulse(shaft); }

// ---------- Main-loop side ----------

static void configure(RpmSensor &s, float pulsesPerRev, float rpmMax, uint32_t timeoutMs) {
  s.pulsesPerRev = pulsesPerRev;
  float shortestGapUs = 60e6 / (rpmMax * pulsesPerRev);
  s.debounceUs = shortestGapUs * RPM_DEBOUNCE_FRACTION;
  s.timeoutUs  = timeoutMs * 1000UL;
}

static void compute(RpmSensor &s) {
  uint32_t sum;
  uint16_t count;
  bool running;

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {   // pause interrupts while copying
    sum   = s.gapSumUs;
    count = s.gapCount;
    s.gapSumUs = 0;
    s.gapCount = 0;
    if (s.running && micros() - s.lastPulseUs > s.timeoutUs) {
      s.running = false;                // no pulse for too long: stopped
    }
    running = s.running;
  }

  if (count > 0) {
    float avgGapUs = (float)sum / count;
    s.rpm = 60e6 / (avgGapUs * s.pulsesPerRev);
  } else if (!running) {
    s.rpm = 0;
  }
  // else: no pulse this period but not timed out yet -> keep the last value
}

void rpmBegin() {
  configure(engine, ENGINE_PULSES_PER_REV, ENGINE_RPM_MAX, ENGINE_TIMEOUT_MS);
  configure(shaft,  SHAFT_PULSES_PER_REV,  SHAFT_RPM_MAX,  SHAFT_TIMEOUT_MS);

  pinMode(PIN_ENGINE_RPM, INPUT);   // R3 (10k) is the pull-up
  pinMode(PIN_SHAFT_RPM,  INPUT);   // R4 (1k) is the pull-up

  // D2 jumps HIGH at each spark. D3 changes at each tooth (either edge works).
  attachInterrupt(digitalPinToInterrupt(PIN_ENGINE_RPM), engineIsr, RISING);
  attachInterrupt(digitalPinToInterrupt(PIN_SHAFT_RPM),  shaftIsr,  FALLING);
}

void rpmCompute() {
  compute(engine);
  compute(shaft);
}

float engineRpm() { return engine.rpm; }
float shaftRpm()  { return shaft.rpm; }