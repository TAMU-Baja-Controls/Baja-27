#pragma once

void  loadcellBegin();
void  loadcellUpdate();   // call every loop; grabs a new reading when one is ready
void  loadcellTare();
float loadcellValue();