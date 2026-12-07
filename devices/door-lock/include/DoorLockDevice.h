#pragma once

#include "SmartHomeDevice.h"
#include "DoorLockControls.h"
#include "DoorLockMeasurements.h"

// A press shorter than this triggers the status check
const unsigned long STATUS_BUTTON_SHORT_PRESS_MAX_MS = 1000;
// Holding the button this long toggles the lock on/off
const unsigned long STATUS_BUTTON_TOGGLE_HOLD_MS = 2000;
const unsigned long STATUS_CHECK_DURATION_MS = 2000;

enum class DeviceStatus {
    Booting,
    Connecting,
    Locked,
    Unlocked,
    StatusCheck,
    StatusCheckOff,
};

struct LedColor {
    uint8_t red, green, blue;
    uint64_t blinkIntervalMs;

    static LedColor of(DeviceStatus status) {
        switch (status)
        {
        case DeviceStatus::Booting:
            // Orange, no blink interval
            return { 40, 20, 0, 0 };
        case DeviceStatus::Connecting:
            // Yellow, 200ms blink interval
            return { 40, 40, 0, 200 };
        case DeviceStatus::Locked:
            // Locked == idle
            return { 0, 0, 0, 0 };
        case DeviceStatus::Unlocked:
            // Green, no blink interval
            return { 0, 40, 0, 0 };
        case DeviceStatus::StatusCheck:
            // White, 200ms blink interval
            return { 30, 30, 30, 200 };
        case DeviceStatus::StatusCheckOff:
            // Red, 200ms blink interval: device works, but the lock is turned off
            return { 40, 0, 0, 200 };
        }
        return { 0, 0, 0, 0 };
    }
};


class DoorLockDevice : public SmartHomeDevice<DoorLockControls, DoorLockMeasurements> {
public:
    DoorLockDevice(const char* deviceName, const char* deviceType, uint64_t defaultUnlockTimeout) : SmartHomeDevice(
        deviceName,
        deviceType,
        new DoorLockControls(defaultUnlockTimeout),
        new DoorLockMeasurements(),
        NO_UPDATE_INTERVAL
    ) {}

    virtual void setup(const gpio_num_t lockGatePin, const gpio_num_t statusLedPin, const gpio_num_t statusButtonPin);
    virtual void loop() override;
protected:
    void signal(const DeviceStatus& status);
    void updateLockState();
    void updateLockGatePin(bool unlocked);

    void onPair(JsonObject& payload) override;
    void onConnecting() override;
private:
    gpio_num_t lockGatePin;
    gpio_num_t statusLedPin;
    gpio_num_t statusButtonPin;
    bool statusButtonHeld = false;
    unsigned long statusButtonPressedAt = 0;
    unsigned long statusCheckAt = 0;

    void updateStatusButton();
    void updateStatus();
};
