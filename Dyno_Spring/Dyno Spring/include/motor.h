#pragma once

void motorBegin();
void motorWrite(int microseconds);   // 1000 = full reverse, 1500 = stop, 2000 = full forward
int  motorRead();                    // last value sent