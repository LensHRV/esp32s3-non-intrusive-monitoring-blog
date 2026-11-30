#include "OtaManager.h"
#include <ArduinoOTA.h>
#include <TelnetStream.h>

static bool started = false;

void OtaManager::update() {
    if (!started) {
        ArduinoOTA.setPassword("YOUR_OTA_PASSWORD");
        ArduinoOTA.begin();
        started = true;
        TelnetStream.printf("[OTA] Started successfully! %s\n", started ? "true" : "false");
    }

    ArduinoOTA.handle();
}
