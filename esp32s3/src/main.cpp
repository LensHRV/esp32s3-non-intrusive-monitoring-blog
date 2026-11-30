#include <Arduino.h>
#include "WifiManager.h"
#include "MqttManager.h"
#include "PzemManager.h"
#include "OtaManager.h"
#include <TelnetStream.h>
#include "NtpManager.h"
#include "AiManager.h"

// [TESTED] OTA over WiFi: upload, software restart and reconnection.
// [TESTED] WiFi/MQTT recover on their own after the router is turned off and on.
// [DO NOT CHANGE] loop() must never block: OTA and MQTT depend on it running often.
// [DO NOT CHANGE] OtaManager::update() must run on every pass, right after WiFi.

void setup()
{
    WifiManager::startWifi();
}

void loop()
{    // [DO NOT CHANGE] Without WiFi, OTA/MQTT/PZEM are not touched.
    if (!WifiManager::isConnected())
    {
        return;
    }

    static bool welcomeSent = false;

    if (!welcomeSent)
    {
        TelnetStream.begin();
        delay(3000);
        TelnetStream.println(" Successfully connected to Telnet! ");
        welcomeSent = true;
    }
    OtaManager::update();
    // [DO NOT CHANGE]

    static unsigned long lastHeartbeat = 0;
    if (millis() - lastHeartbeat >= 60000)
    {
        lastHeartbeat = millis();
        TelnetStream.println("[HB] alive");
    }

    static bool timeSynced = false;
    if (!timeSynced)
    {
        if (!NtpManager::syncTimeBlocking(5000))
        {
            TelnetStream.println("[NTP] Time sync failed");
            return;
        }
        timeSynced = true;
        TelnetStream.println("[NTP] Connected successfully!");
    }

    static bool aiStarted = false;
    if (!aiStarted)
    {
        if (AiManager::begin())
        {
            TelnetStream.println("[AI]: Engine started successfully!");
        }
        else
        {
            TelnetStream.println("[AI]: Failed to initialize the model");
        }
        aiStarted = true;
    }

    // [TEMP-ARENA] remove this whole block once the size is confirmed
    {
        static unsigned long lastArenaReport = 0;
        static unsigned long bootTime = millis();
        if (millis() - bootTime < 60000 && millis() - lastArenaReport >= 5000)
        {
            lastArenaReport = millis();
            TelnetStream.printf("[AI]: Arena used: %u of %d bytes\n",
                                AiManager::getArenaUsed(), 6 * 1024);
        }
    }

    if (PzemManager::sample())
    {
        if (AiManager::process())
        {
            int currentState = AiManager::getCurrentState();
            uint64_t lastChangeTime = AiManager::getLastChangeTimestamp();
            MqttManager::publishFridgeState(currentState, lastChangeTime);
        }

        MqttManager::publishPzemData(
            PzemManager::getVoltage(),
            PzemManager::getCurrent(),
            PzemManager::getPower(),
            PzemManager::getEnergy(),
            PzemManager::getFrequency(),
            PzemManager::getPf(),
            PzemManager::getTimestamp()
        );
    }

    if (!MqttManager::isConnected())
    {
        MqttManager::connect();
    }
    else
    {
        MqttManager::update();
    }
}
