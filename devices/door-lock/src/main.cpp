#include <Arduino.h>
#include "DoorLockDevice.h"

const char* DEVICE_NAME = "door-lock";
const char* DEVICE_TYPE = "lock";
const uint64_t DEFAULT_OPEN_TIMEOUT_MS = 5000;

const gpio_num_t LOCK_GATE_PIN = GPIO_NUM_6;
const gpio_num_t STATUS_LED_PIN = GPIO_NUM_35;
// AtomS3 Lite front button, active LOW
const gpio_num_t STATUS_BUTTON_PIN = GPIO_NUM_41;

DoorLockDevice device(DEVICE_NAME, DEVICE_TYPE, DEFAULT_OPEN_TIMEOUT_MS);


void setup() {
    Serial.begin(115200);
    device.setup(LOCK_GATE_PIN, STATUS_LED_PIN, STATUS_BUTTON_PIN);
}

void loop() {
    device.loop();
    delay(50);
}
