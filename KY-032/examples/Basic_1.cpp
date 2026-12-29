#include <KY-032.hpp>

KY_032 sensor(2);

void setup() {
    Serial.begin(9600);
    sensor.begin();
}

void loop() {
    sensor.update();

    if (sensor.isObstacle()) {
        Serial.println("Obstacle detected!");
    } else {
        Serial.println("Path is clear.");
    }

    delay(200);
}
