#include <KY-032.hpp>
KY_032 sensor(2, 3);

void setup() {
    Serial.begin(9600);

    sensor.begin();

    if (!sensor.hasEnablePin()) {
        Serial.println("EN pin is not configured!");
        return;
    }

    if (!sensor.isObstacle() && !sensor.isClear()) {
        Serial.println("Sensor is not initialized!");
    }

    sensor.setFilterTime(100);

    if (sensor.enable()) {
        Serial.println("Sensor enabled");
    } else {
        Serial.println("Failed to enable sensor");
    }
}

void loop() {
    sensor.update();

    if (sensor.isObstacle()) {
        Serial.println("Obstacle detected!");
    }

    if (sensor.isClear()) {
        Serial.println("Path is clear.");
    }

    // Example: disable sensor after 5 seconds
    static unsigned long startTime = millis();
    static bool disabled = false;

    if (!disabled && millis() - startTime >= 5000) {
        if (sensor.disable()) {
            Serial.println("Sensor disabled");
            disabled = true;
        }
    }

    // Example: enable sensor after 8 seconds
    if (disabled && millis() - startTime >= 8000) {
        if (sensor.enable()) {
            Serial.println("Sensor enabled again");
            disabled = false;
            startTime = millis();
        }
    }
}
