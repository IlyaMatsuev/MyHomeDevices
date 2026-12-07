#pragma once

#include "MyHomeDevice.h"

class PsFansMeasurements : public MeasurementsProvider {
public:
    PsFansMeasurements();

    float setTemperature(float temperature);
    void setFanSpeedLevel(float speedPercentage);
protected:
    void build(JsonObject& measurements) override;
private:
    float temperature;
    float speedPercentage;
};
