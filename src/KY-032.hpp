#pragma once
#include <Arduino.h>

class KY_032 {
private:
    uint8_t out_pin; // IR recieving LED (sensor)
    uint8_t en_pin; // IR diode pin
    bool hasEnPin; // check of enabled pin EN in order to control IR diode if it is plugged
    bool detected; // if there is an obstacle or not
    bool initialized; // prevent work with sensor, if it was not initialized
    // for filtration:
    bool lastRead; // last read state of sensor
    bool lastStable; // last commited state of sensor
    unsigned long lastChange; // time for filter 
    unsigned long filterTime; // filter time that you can edit if you want

public:

    KY_032(uint8_t p); // constructor
    KY_032(uint8_t p, uint8_t en); // constructor
    void begin(); // starts sensor's work

    bool isObstacle(); // returns 'true' if there is an obstacle
    bool isClear(); // // returns 'true' if there is no obstacle

    // for less power consumption:
    bool enable(); // enable of IR diode and returns 'true'. If EN-pin is not plugged - returns 'false'.
    bool disable(); // disable of IR diode and returns 'true'. If EN-pin is not plugged - returns 'false'.

    bool hasEnablePin(); // checks if EN-pin is plugged
    bool isInitialized(); // checks if sensor initialized

    void setFilterTime(unsigned long ms); // allow to edit filter time

    void update(); // read value of recieving LED and switch value of 'detected', if there is an obstacle
};
