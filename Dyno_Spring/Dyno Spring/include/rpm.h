#pragma once

void  rpmBegin();
void  rpmCompute();   // call once per telemetry period
float engineRpm();
float shaftRpm();