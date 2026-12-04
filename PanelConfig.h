#ifndef PANEL_CONFIG_H
#define PANEL_CONFIG_H

#include <stddef.h>
#include <stdint.h>

// A fresh clone builds with the development values until PanelSecrets.h exists.
#if __has_include("PanelSecrets.h")
#include "PanelSecrets.h"
#else
#include "PanelSecrets.example.h"
#endif

// The Wokwi diagram uses an LCD with an I2C backpack; the prototype LCD has none and is wired
// in 4-bit parallel mode. Build the prototype with -DPANEL_PARALLEL_LCD=1.
#ifndef PANEL_PARALLEL_LCD
#define PANEL_PARALLEL_LCD 0
#endif

// The prototype board wires its I2C LCD backpack to GPIO26/27. Build it with -DPANEL_PROTOTYPE_I2C_PINS=1.
#ifndef PANEL_PROTOTYPE_I2C_PINS
#define PANEL_PROTOTYPE_I2C_PINS 0
#endif
#if PANEL_PARALLEL_LCD && PANEL_PROTOTYPE_I2C_PINS
#error "PANEL_PARALLEL_LCD and PANEL_PROTOTYPE_I2C_PINS both claim GPIO32"
#endif

// Values that differ between the simulation and the hardware prototype live here.
namespace PanelConfig {

// Development panel that the Edge API seeds with DEVELOPMENT_DEVICE_API_KEY.
constexpr char kDeviceId[] = "bf6c7b5d-5c8a-4ba6-8fcc-6a7b8c9daeb5";
constexpr char kAlertsPath[] = "/api/v1/monitoring/alerts";
constexpr char kNtpServer[] = "pool.ntp.org";
// The framework embeds this version in telemetry envelopes, which the panel never sends.
constexpr char kFirmwareVersion[] = "1.0.0";

// Many backpacks ship with 0x3F; change the address when the LCD does not answer.
constexpr uint8_t kLcdAddress = 0x27;
// Parallel LCD pins avoid the LED and buzzer pins and GPIO 34-39, which are input only.
constexpr uint8_t kLcdRsPin = 19;
constexpr uint8_t kLcdEnablePin = 23;
constexpr uint8_t kLcdD4Pin = 18;
constexpr uint8_t kLcdD5Pin = 5;
constexpr uint8_t kLcdD6Pin = 13;
constexpr uint8_t kLcdD7Pin = 32;
constexpr uint8_t kGreenLedPin = 25;
#if PANEL_PROTOTYPE_I2C_PINS
// The LCD takes GPIO26/27 on the prototype, so the yellow and red LEDs move to 32/33.
constexpr uint8_t kLcdSdaPin = 26;
constexpr uint8_t kLcdSclPin = 27;
constexpr uint8_t kYellowLedPin = 32;
constexpr uint8_t kRedLedPin = 33;
#else
// ESP32 default I2C bus, as in the Wokwi diagram.
constexpr uint8_t kLcdSdaPin = 21;
constexpr uint8_t kLcdSclPin = 22;
constexpr uint8_t kYellowLedPin = 26;
constexpr uint8_t kRedLedPin = 27;
#endif
constexpr uint8_t kBuzzerPin = 14;

constexpr uint32_t kPollIntervalMs = 3000;
constexpr uint32_t kHttpTimeoutMs = 5000;
// The sampler task refreshes the outputs at this period, so an LED or buzzer change waits at most this long.
constexpr uint32_t kRefreshIntervalMs = 250;
// Past this age the last listing is no longer trusted, so the panel shows NO CONNECTION.
constexpr uint32_t kStaleAfterMs = 30000;
// NTP is requested again at this period while the framework reports no synchronized clock.
constexpr uint32_t kClockRetryMs = 60000;
// J.3: an alert is active for this long after its raised_at.
constexpr int64_t kAlertWindowSeconds = 600;

constexpr uint32_t kBuzzerPulseMs = 1000;
constexpr uint32_t kBuzzerAlarmMs = 30000;

// The query asks for this many alerts, so the listing never holds more.
constexpr size_t kAlertLimit = 20;
// A UUID has 36 characters; the extra byte holds the terminator.
constexpr size_t kAlertIdCapacity = 37;
// The LCD shows 16 characters per row, so a longer type name cannot be displayed anyway.
constexpr size_t kAlertTypeCapacity = 16;

}  // namespace PanelConfig

#endif  // PANEL_CONFIG_H
