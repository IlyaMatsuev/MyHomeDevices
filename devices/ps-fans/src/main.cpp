#include <Arduino.h>
#include "PsFansDevice.h"

const char* DEVICE_NAME = "ps-fans";
const char* DEVICE_TYPE = "fans";

const uint8_t FAN_POWER_PIN = 18;
const uint8_t TEMP_SENSOR_PIN = 19;

PsFansDevice device(DEVICE_NAME, DEVICE_TYPE);


void setup() {
    Serial.begin(115200);
    device.setup(FAN_POWER_PIN, TEMP_SENSOR_PIN);
}

void loop() {
    device.loop();
    delay(500);
}
