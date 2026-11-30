#pragma once
#include <Arduino.h>

class NtpManager {
public:
    static bool syncTimeBlocking(uint32_t timeout_ms = 5000);
    static uint64_t getEpochMillis();
};