# Changelog

All notable changes to this project are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Build option `PANEL_PROTOTYPE_I2C_PINS` for the prototype board that wires the I2C LCD to SDA GPIO26 and SCL GPIO27; the yellow and red LEDs move to GPIO32 and GPIO33. The Wokwi build keeps SDA 21, SCL 22.

## [1.0.0] - 2026-12-04

### Added

- Build option `PANEL_PARALLEL_LCD` for the prototype 1602A LCD without an I2C backpack, wired in 4-bit mode (RS 19, E 23, D4 18, D5 5, D6 13, D7 32). The Wokwi build keeps the I2C LCD.

### Changed

- The end-to-end Wokwi job reaches the Edge API through a Pinggy tunnel.

## [0.2.0] - 2026-11-25

### Added

- Published Wokwi web project, linked from `wokwi-project.txt` and the README.

### Changed

- Migrated to the Modest IoT Nano Framework v1.3.0: `AlertPanel` is a `Device` mediator, and the LEDs, buzzer, LCD, Wi-Fi and NTP use framework components.
- The panel authenticates to the Edge API with `Authorization: ApiKey <key>` instead of `X-API-Key`.

### Removed

- The custom LCD, LED, buzzer, Wi-Fi and NTP classes, and the `LiquidCrystal I2C` library.

## [0.1.1] - 2026-11-14

### Added

- Wokwi CI scenario `tests/panel-offline.test.yaml`, run on every pull request, which checks that the panel joins Wi-Fi and stays in NO CONNECTION with its LEDs off when no Edge API answers.
- End-to-end Wokwi job `end-to-end` in the Git Flow checks, which runs the panel against a real Edge API and checks that a Critical alert shows `URGENT`, sounds the buzzer and lights the red LED.

## [0.1.0] - 2026-11-14

### Added

- Firmware for the local alert panel on an ESP32 DevKitC, which polls the Edge API alert listing every 3 s.
- Panel states Normal, Attention, Urgent and NoConnection, driven by the alerts that are still active.
- 16x2 LCD with the state text and the alert that caused it, three state LEDs and an active buzzer.
- Buzzer alarm for 30 s each time a new Critical alert appears.
- Wokwi simulation with the LCD, the three LEDs and the buzzer.
- Host test of the alert state rules in `tests/`, runnable without the Arduino core.
- `build` job in the Git Flow checks workflow, which compiles the firmware on every pull request.

[Unreleased]: https://github.com/five-smart-farm-creators/ichu-alert-panel-embedded-app/compare/v0.1.1...develop
[0.1.1]: https://github.com/five-smart-farm-creators/ichu-alert-panel-embedded-app/compare/v0.1.0...v0.1.1
[0.1.0]: https://github.com/five-smart-farm-creators/ichu-alert-panel-embedded-app/releases/tag/v0.1.0
