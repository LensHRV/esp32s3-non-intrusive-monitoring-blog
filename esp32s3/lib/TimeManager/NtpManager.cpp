#include "NtpManager.h"
#include <WiFi.h>
#include <time.h>
#include <sys/time.h>

bool NtpManager::syncTimeBlocking(uint32_t timeout_ms) {
    configTime(0, 0, "time.google.com", "time.cloudflare.com", "pool.ntp.org");
    uint32_t start = millis();
    while (time(nullptr) < 1704067200) {
        if (millis() - start >= timeout_ms) {
            return false;
        }
        delay(50);
    }

    return true;
}

uint64_t NtpManager::getEpochMillis() {
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    return ((uint64_t)tv.tv_sec * 1000ULL) + ((uint64_t)tv.tv_usec / 1000ULL);
}
