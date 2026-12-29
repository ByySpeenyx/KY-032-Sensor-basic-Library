#include "KY-032.hpp"

KY_032::KY_032(uint8_t p)
    : out_pin(p),
      en_pin(0),
      hasEnPin(false),
      detected(false), initialized(false),
      lastRead(HIGH),
      lastStable(HIGH),
      lastChange(0),
      filterTime(50) {}

KY_032::KY_032(uint8_t p, uint8_t en)
    : out_pin(p),
      en_pin(en),
      hasEnPin(true),
      detected(false),initialized(false),
      lastRead(HIGH),
      lastStable(HIGH),
      lastChange(0),
      filterTime(50)  {}

void KY_032::begin() {
    pinMode(out_pin, INPUT_PULLUP);
    if (hasEnPin) {
        pinMode(en_pin, OUTPUT);
        digitalWrite(en_pin, HIGH);
    }

    lastRead = digitalRead(out_pin);
    lastChange = millis();
    initialized = true;
}

bool KY_032::isObstacle() {
    if (!initialized) return false;
    return detected;
}

bool KY_032::isClear() {
    if (!initialized) return false;
    return !detected;
}

bool KY_032::hasEnablePin() {
    return hasEnPin;
}

bool KY_032::isInitialized() {
    return initialized;
}

bool KY_032::enable() {
    if (!initialized) return false;

    if (!KY_032::hasEnablePin()) {
        return false;
    }

    digitalWrite(en_pin, HIGH);

    lastRead = digitalRead(out_pin);
    lastChange = millis();

    return true;
}

bool KY_032::disable() {
    if (!initialized) return false;

    if (!KY_032::hasEnablePin()) {
        return false;
    }

    digitalWrite(en_pin, LOW);

    return true;
}

void KY_032::setFilterTime(unsigned long ms) {
    filterTime = ms;
}

void KY_032::update() {
    if (!initialized) return;
    bool currentRead = digitalRead(out_pin);
    unsigned long now = millis();

    if (currentRead != lastRead) {
        lastRead = currentRead;
        lastChange = now;
    }

    if (now - lastChange >= filterTime &&
        lastStable != lastRead) {

        lastStable = lastRead;
        detected = (lastStable == LOW);
    }
}
