#pragma once

#include <OneWire.h>
#include <DallasTemperature.h>
#include "SmartHomeDevice.h"
#include "PsFansControls.h"
#include "PsFansMeasurements.h"


class PsFansDevice : public SmartHomeDevice<PsFansControls, PsFansMeasurements> {
public:
    PsFansDevice(const char* deviceName, const char* deviceType) : SmartHomeDevice(
        deviceName,
        deviceType,
        new PsFansControls(),
        new PsFansMeasurements()
    ) {}

    virtual void setup(const uint8_t fanPowerPin, const uint8_t tempSensorPin);
    virtual void loop() override;
protected:
    void updateFanSpeed();

    void onConnecting() override;
private:
    OneWire oneWire;
    DallasTemperature sensors;
    unsigned long lastFanUpdate = 0;
};
