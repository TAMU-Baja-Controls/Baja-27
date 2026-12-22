#pragma once
#include <Arduino.h>

// ================= Pins =================
const uint8_t PIN_ENGINE_RPM = 2;    // ARP05 through the 2N3904 stage
const uint8_t PIN_SHAFT_RPM  = 3;    // GS100502 hall sensor
const uint8_t PIN_HX711_DT   = 4;
const uint8_t PIN_HX711_SCK  = 5;
const uint8_t PIN_MOTOR      = 6;    // Koors40 signal (must stay on 6, see motor.cpp)

const uint8_t PIN_KN3C_DOWN  = 24;
const uint8_t PIN_KN3C_UP    = 28;
const uint8_t PIN_SWITCH_1   = 32;
const uint8_t PIN_SWITCH_2   = 36;
const uint8_t PIN_SWITCH_3   = 40;
const uint8_t PIN_POT        = A15;

// ================= Engine RPM (ARP05) =================
const float    ENGINE_PULSES_PER_REV = 1.0;   // one spark per revolution (from your scope)
const float    ENGINE_RPM_MAX        = 5000;  // sets the debounce window
const uint32_t ENGINE_TIMEOUT_MS     = 250;   // no spark this long -> 0 RPM (2x the gap at 500 RPM)

// ================= Shaft RPM (GS100502) =================
const float    SHAFT_PULSES_PER_REV  = 6.0;   // 6 Teeth on the trigger wheel
const float    SHAFT_RPM_MAX         = 10000;
const uint32_t SHAFT_TIMEOUT_MS      = 1000;  // no tooth this long -> 0 RPM

// Pulses arriving sooner than this fraction of the shortest real gap
// (the gap at max RPM) are treated as noise. 0.5 = half.
const float    RPM_DEBOUNCE_FRACTION = 0.9;

// ================= Load cell (HX711) =================
const float LOAD_CALIBRATION = 1.0;  // 1.0 = raw counts. See calibration steps.

// ================= Motor (Koors40) =================
const int MOTOR_US_MIN     = 1000;   // full reverse
const int MOTOR_US_NEUTRAL = 1500;   // stop
const int MOTOR_US_MAX     = 2000;   // full forward

// ================= Telemetry =================
const uint32_t SERIAL_BAUD         = 115200;
const uint32_t TELEMETRY_PERIOD_MS = 100;    // 10 updates per second