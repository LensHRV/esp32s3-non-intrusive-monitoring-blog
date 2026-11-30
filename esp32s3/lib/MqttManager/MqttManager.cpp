#include "MqttManager.h"
#include "MqttCerts.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

static const char* MQTT_BROKER    = "YOUR_BROKER_IP_OR_HOST";
static const int   MQTT_PORT      = 8883;
static const char* MQTT_CLIENT_ID = "ESP32S3_Monitor";
static const char* MQTT_USER      = "YOUR_MQTT_USER";
static const char* MQTT_PASS      = "YOUR_MQTT_PASSWORD";
static WiFiClientSecure wifiClient;
static PubSubClient mqttClient(wifiClient);

static bool         mqtt_connected = false;

static unsigned long lastReconnectAttempt = 0;
static const unsigned long RECONNECT_INTERVAL_MS = 5000;


void MqttManager::connect() {
    unsigned long now = millis();

    if (now - lastReconnectAttempt < RECONNECT_INTERVAL_MS) {
        return;
    }

    lastReconnectAttempt = now;

    wifiClient.setCACert(MQTT_CA_CERT);
    wifiClient.setCertificate(MQTT_CLIENT_CERT);
    wifiClient.setPrivateKey(MQTT_CLIENT_KEY);
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
    mqtt_connected = mqttClient.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASS);
}

void MqttManager::update() {
    if (!mqttClient.connected()) {
        mqtt_connected = false;
        return;
    }
    mqttClient.loop();
}

bool MqttManager::publish(const char* topic, const char* payload) {
    if (mqtt_connected) {
        return mqttClient.publish(topic, payload);
    }
    return false;
}

bool MqttManager::publishPzemData(float voltage, float current, float power, float energy, float frequency, float pf, uint64_t timestamp) {
    char payload[160];
    snprintf(payload, sizeof(payload),
        "{\"v\":%.1f,\"c\":%.2f,\"p\":%.1f,\"e\":%.3f,\"f\":%.1f,\"pf\":%.2f,\"ts\":%llu}",
        voltage, current, power, energy, frequency, pf, timestamp
    );
    return publish("pzem", payload);
}

bool MqttManager::isConnected(){
    return mqtt_connected;
}

bool MqttManager::publishFridgeState(int state, uint64_t timestamp) {
    char payload[64];
    snprintf(payload, sizeof(payload),
        "{\"state\":%d,\"ts\":%llu}",
        state, timestamp
    );
    return publish("fridge", payload);
}
