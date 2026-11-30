#include "PzemManager.h"
#include "NtpManager.h"
#include <PZEM004Tv30.h>
#include <TelnetStream.h>

static const int PZEM_RX_PIN = 4;
static const int PZEM_TX_PIN = 5;

static PZEM004Tv30 pzem(Serial2, PZEM_RX_PIN, PZEM_TX_PIN);
static unsigned long lastReconnectAttempt = 0;
static const unsigned long RECONNECT_INTERVAL_MS = 1000;

static float lastVoltage   = 0;
static float lastCurrent   = 0;
static float lastPower     = 0;
static float lastEnergy    = 0;
static float lastFrequency = 0;
static float lastPf        = 0;
static uint64_t lastTimestamp = 0;

bool PzemManager::sample() {
    unsigned long now = millis();

    if (now - lastReconnectAttempt < RECONNECT_INTERVAL_MS) {
        return false;
    }

    float voltage   = pzem.voltage();
    float current   = pzem.current();
    float power     = pzem.power();
    float energy    = pzem.energy();
    float frequency = pzem.frequency();
    float pf        = pzem.pf();

    if (isnan(voltage)) {
        return false;
    }

    lastReconnectAttempt = now;
    lastVoltage   = voltage;
    lastCurrent   = current;
    lastPower     = power;
    lastEnergy    = energy;
    lastFrequency = frequency;
    lastPf        = pf;
    lastTimestamp = NtpManager::getEpochMillis();
    return true;
}

uint64_t PzemManager::getTimestamp() {
    return lastTimestamp;
}

float PzemManager::getVoltage() {
    return lastVoltage;
}

float PzemManager::getCurrent() {
    return lastCurrent;
}

float PzemManager::getPower() {
    return lastPower;
}

float PzemManager::getEnergy() {
    return lastEnergy;
}

float PzemManager::getFrequency() {
    return lastFrequency;
}

float PzemManager::getPf() {
    return lastPf;
}
