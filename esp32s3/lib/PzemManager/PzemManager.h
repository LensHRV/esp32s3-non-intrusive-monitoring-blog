#pragma once
#include <stdint.h>

class PzemManager {
public:
    static bool sample();
    static float getVoltage();
    static float getCurrent();
    static float getPower();
    static float getEnergy();
    static float getFrequency();
    static float getPf();
    static uint64_t getTimestamp();
};