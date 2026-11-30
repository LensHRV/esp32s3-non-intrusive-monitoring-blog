#pragma once
#include <stdint.h>

class MqttManager {
public:
    static void connect();
    static bool isConnected();
    static void update();
    static bool publish(const char* topic, const char* payload);
    static bool publishPzemData(float voltage, float current, float power, float energy, float frequency, float pf, uint64_t timestamp);
    static bool publishFridgeState(int state, uint64_t timestamp);
};
