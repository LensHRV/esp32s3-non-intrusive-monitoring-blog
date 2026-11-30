#pragma once
#include <stdint.h>
#include <stddef.h>

class AiManager {
public:
    static bool begin();
    static bool process();
    static float getLastPrediction();
    static int getBufferCount();
    static void resetBuffer();
    static uint64_t getLastChangeTimestamp();
    static int getCurrentState();
    static size_t getArenaUsed();   // [TEMP-ARENA]
};
