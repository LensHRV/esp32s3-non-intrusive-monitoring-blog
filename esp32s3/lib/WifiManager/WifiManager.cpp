#include "WifiManager.h"
#include <WiFi.h>

// [TESTED] WiFi reconnection and forced retry every 10 s on site.
// [DO NOT CHANGE] isConnected() retries WiFi on purpose; it is not just a query.
// [DO NOT CHANGE] Real router credentials; update only if they change.
static const char* WIFI_SSID     = "YOUR_WIFI_SSID";
static const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

static unsigned long lastReconnectAttempt = 0;
// [TESTED] 10 s recovers a stuck WiFi after cold boot. Do not lower it without testing.
static const unsigned long RECONNECT_INTERVAL_MS = 10000;

void WifiManager::startWifi(){
    WiFi.persistent(false);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_STA);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    lastReconnectAttempt = millis();
}

bool WifiManager::isConnected() {

    if (WiFi.status() == WL_CONNECTED) {
        return true;
    }

    unsigned long currentMillis = millis();

    // [DO NOT CHANGE] Explicit retry: this is what pulls WiFi out of the stuck state.
    if (currentMillis - lastReconnectAttempt >= RECONNECT_INTERVAL_MS) {
        lastReconnectAttempt = currentMillis;

        WiFi.disconnect();
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }

    return false;
}
