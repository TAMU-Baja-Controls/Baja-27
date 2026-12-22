#pragma once
#include "inputs.h"

void telemetrySend(float engineRpm, float shaftRpm, float load,
                   const Inputs &in, int motorUs);