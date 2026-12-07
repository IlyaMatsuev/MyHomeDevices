# MyHome Devices

Custom ESP32 microcontroller devices for my MyHome ecosystem, controlled by [MyHomeHub](https://github.com/IlyaMatsuev/MyHomeHub).

- ✅ Self-made ESP32 devices built with PlatformIO and the Arduino framework
- ✅ Pair with the hub automatically over MQTT on startup
- ✅ Shared [`MyHomeDevice`](./devices/common/MyHomeDevice) framework handles Wi-Fi, MQTT, pairing and state sync
- ✅ Device settings (thresholds, timeouts, on/off) can be changed remotely from the hub

> This project does not work standalone. The devices need a running [MyHomeHub](https://github.com/IlyaMatsuev/MyHomeHub) instance and an MQTT broker

![My Home Banner](./docs/assets/banner.png)

## 🔍 Overview

Each device is an independent [PlatformIO](https://platformio.org/) project under [`devices/`](./devices). They all build on the shared libraries in [`devices/common/`](./devices/common):

- [**MyHomeDevice**](./devices/common/MyHomeDevice): the base framework. A device provides its own `ControlsProvider` (settings the hub can change) and `MeasurementsProvider` (data the device reports), and the framework does the rest.
- [**Secrets**](./devices/common/Secrets): Wi-Fi and MQTT credentials. You'll need to create `secrets.cpp` with all the relevant values.

Devices talk to the hub over MQTT with JSON payloads:

1. The device sends a pair request to `home/devices/pair` and gets its ID and config from `home/devices/pair/reply`.
2. It listens for control changes from the hub on `home/devices/{id}/controls/update`.
3. It publishes its readings to `home/devices/{id}/measurements/update`.
4. It reports its current controls to `home/devices/{id}/controls/sync` whenever they change.

## 📟 Devices

| Device                                               | Board               | What it does                                                                                                                                                                                                      |
| ---------------------------------------------------- | ------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [ps-fans](./devices/ps-fans)                         | ESP32 DevKit        | Temperature-controlled PWM fan. Reads a DS18B20 sensor and steps the fan speed up and down (25% / 50% / 100%), with a few degrees of hysteresis so it doesn't flap. Speed thresholds can be changed from the hub. |
| [door-lock](./devices/door-lock)                     | M5Stack AtomS3 Lite | Electric door lock controller. Unlocks on command from the hub and locks again after a timeout (1-30 s, 5 s by default).                                                                                          |
| [presence-pir-sensor](./devices/presence-pir-sensor) | MH-ET ESP32 DevKit  | Battery-friendly room presence sensor with an HC-SR501 PIR. Spends most of its time in deep sleep, wakes on motion or every 60 s, and reports `motion` to the hub.                                                |

## 🚀 Getting started

### Prerequisites

- [PlatformIO](https://platformio.org/) (CLI or the VS Code extension)
- A running [MyHomeHub](https://github.com/IlyaMatsuev/MyHomeHub) and an MQTT broker (explained in `MyHomeHub` repo)

### Secrets

Create `devices/common/Secrets/src/secrets.cpp` with the values declared in [`secrets.h`](./devices/common/Secrets/include/secrets.h). This file is gitignored.

```cpp
#include "secrets.h"

const char* NETWORK_SSID = "your-wifi";
const char* NETWORK_PASSWORD = "your-wifi-password";

const char* MQTT_HOSTNAME = "your-mqtt-host";
const int MQTT_PORT = 1883;
const char* MQTT_USERNAME = "your-mqtt-user";
const char* MQTT_PASSWORD = "your-mqtt-password";
```

### Build and flash

Run from the device folder, e.g. `devices/ps-fans/`:

```bash
# Build
pio run

# Upload to the connected board
pio run --target upload

# Serial monitor
pio device monitor --baud 115200
```

## ➕ Adding a new device

1. Create a folder under `devices/` with its own `platformio.ini`
   - Set `lib_extra_dirs = ../common`
2. Implement a `ControlsProvider` (`build()` and `onUpdate()`) and a `MeasurementsProvider` (`build()`)
3. Subclass `MyHomeDevice<YourControls, YourMeasurements>`, call `MyHomeDevice::setup()` and `MyHomeDevice::loop()` from your own `setup()` and `loop()`, and create the device in `main.cpp`.

## 🎫 License

[PolyForm Noncommercial 1.0.0](LICENSE)
