#include <Arduino.h>
#include <HX711.h>
#include "loadcell.h"
#include "config.h"

static HX711 scale;
static float latest = 0;

void loadcellBegin() {
  scale.begin(PIN_HX711_DT, PIN_HX711_SCK);   // channel A, gain 128
  scale.set_scale(LOAD_CALIBRATION);
  loadcellTare();
}

void loadcellTare() {
  // The timeout stops the Mega from freezing if the HX711 is unplugged.
  if (scale.wait_ready_timeout(1000)) {
    scale.tare(10);   // averages 10 readings, about 1 second
  }
}

void loadcellUpdate() {
  if (scale.is_ready()) {
    latest = scale.get_units(1);
  }
}

float loadcellValue() { return latest; }