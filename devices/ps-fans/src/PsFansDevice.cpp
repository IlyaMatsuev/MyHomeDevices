#include "secrets.h"
#include "PsFansDevice.h"


static const uint8_t FAN_PWM_CHANNEL = 0;
static const int FAN_PWM_FREQUENCY = 25000;
static const uint8_t FAN_PWM_RESOLUTION = 8;

static const uint8_t TEMP_SENSOR_RESOLUTION = 11;

// Reading the sensor blocks for ~375ms, so don't do it on every onConnecting() tick (each 100ms)
static const unsigned long CONNECTING_FAN_UPDATE_INTERVAL_MS = 1000;


void PsFansDevice::setup(const uint8_t fanPowerPin, const uint8_t tempSensorPin) {
    ledcSetup(FAN_PWM_CHANNEL, FAN_PWM_FREQUENCY, FAN_PWM_RESOLUTION);
    ledcAttachPin(fanPowerPin, FAN_PWM_CHANNEL);

    this->oneWire.begin(tempSensorPin);
    this->sensors.setOneWire(&this->oneWire);
    this->sensors.begin();
    this->sensors.setResolution(TEMP_SENSOR_RESOLUTION);

    // Run the fans at the speed for the current temperature before blocking on the WiFi/MQTT connection
    updateFanSpeed();

    Serial.println();

    NetworkSettings networkSettings(NETWORK_SSID, NETWORK_PASSWORD);
    MqttSettings mqttSettings(MQTT_HOSTNAME, MQTT_PORT, MQTT_USERNAME, MQTT_PASSWORD);
    SmartHomeDevice::setup(networkSettings, mqttSettings);
}

void PsFansDevice::loop() {
    updateFanSpeed();
    SmartHomeDevice::loop();
}

void PsFansDevice::onConnecting() {
    SmartHomeDevice::onConnecting();

    // Keep cooling while the WiFi/MQTT connection is down
    if (millis() - this->lastFanUpdate >= CONNECTING_FAN_UPDATE_INTERVAL_MS) {
        updateFanSpeed();
    }
}

void PsFansDevice::updateFanSpeed() {
    this->sensors.requestTemperatures();
    float temperature = this->measurementsProvider->setTemperature(this->sensors.getTempCByIndex(0));
    FanSpeedLevel fanSpeed = this->controlsProvider->getFanSpeedLevel(temperature);

    this->measurementsProvider->setFanSpeedLevel(fanSpeed.speedPercentage);

    Serial.printf("Temperature: %.2f C, fan speed: %.2f, fan duty: %d\n", temperature, fanSpeed.speedPercentage, fanSpeed.duty);

    ledcWrite(FAN_PWM_CHANNEL, fanSpeed.duty);
    this->lastFanUpdate = millis();
}
