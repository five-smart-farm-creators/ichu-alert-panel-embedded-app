# ICHU Alert Panel Embedded Application

Firmware of the ICHU alert panel, the local display that tells the ranch staff whether the herd needs attention. It runs on an ESP32 DevKitC, reads the alert listing of the Edge API every 3 seconds and shows the result on a 16x2 LCD, three LEDs and a buzzer.

---

## Overview

The panel is the local alert receiver of the ICHU solution (report, Annex J, section J.3). It does not receive pushes: each poll is a `GET /api/v1/monitoring/alerts` to the Edge API, which holds the alerts raised from the collars. The panel keeps only the alerts that are still active, chooses one of four states and shows it.

Wokwi cannot simulate the I2C level converter and the 5 V supply of the prototype, so the diagram powers the LCD directly from the board (see [Hardware](#hardware)).

---

## Architecture

The firmware is built on the [Modest IoT Nano Framework](https://github.com/modest-iot/modest-iot-nano-framework) v1.3.0 (Arduino library `Modest-IoT-Nano-Framework`, which needs `MQTT`).

- `AlertPanel` is a framework `Device` and the mediator. Its sampler task refreshes the outputs every 250 ms: it evaluates `AlertStatus` and drives the LEDs (`Led`), the buzzer (`Buzzer`, through `BuzzerAlarm`) and the LCD (`CharacterLcdDisplay`).
- The network task runs `maintainNetworkServices()`: it keeps the Wi-Fi connection (`WiFiConnectivityDriver`), requests NTP (`TimeSynchronizationDriver`) and polls the alert listing every 3 s. It hands each listing to the sampler under a mutex.
- `loop()` only yields to FreeRTOS.

The listing is read with a plain HTTP GET in `EdgeAlertClient`, not with `HttpGatewayClient`. The framework keeps only the first 511 bytes of a response, and a listing with two alerts is about 830 bytes.

---

## Hardware

| Part | Interface | ESP32 pin | Notes |
| --- | --- | --- | --- |
| 16x2 LCD with I2C backpack | I2C (SDA, SCL) | GPIO21, GPIO22 | Address 0x27, powered from 5 V |
| Green LED | Digital output | GPIO25 | 220 Ω in series, state Normal |
| Yellow LED | Digital output | GPIO26 | 220 Ω in series, state Attention |
| Red LED | Digital output | GPIO27 | 220 Ω in series, state Urgent |
| Active buzzer KY-012 | Digital output | GPIO14 | Driven by the framework `Buzzer` with `tone()` |

The prototype also needs an I2C level converter between the 3.3 V board and the 5 V LCD, and a regulated 5 V supply that shares ground with the board. Wokwi does not simulate either part, so the diagram connects the LCD to the board's 5 V pin.

### I2C LCD of the prototype

The current prototype board wires the LCD backpack to SDA GPIO26 and SCL GPIO27. Build it with `-DPANEL_PROTOTYPE_I2C_PINS=1`, which also moves the yellow LED to GPIO32 and the red LED to GPIO33. This option cannot be combined with `PANEL_PARALLEL_LCD`.

### Parallel LCD of the prototype

The physical prototype uses a 1602A LCD without an I2C backpack. Build it with `-DPANEL_PARALLEL_LCD=1` (see [Build](#build)) and wire it in 4-bit mode:

| LCD pin | Connects to | Notes |
| --- | --- | --- |
| 1 VSS, 5 RW, 16 K | GND | RW at GND, so the panel only writes |
| 2 VDD, 15 A | 5 V | Backlight anode through 220 Ω if the module has no resistor |
| 3 VO | GND through 220 Ω | Contrast; a 10 kΩ potentiometer gives finer control |
| 4 RS | GPIO19 | |
| 6 E | GPIO23 | |
| 11 D4, 12 D5, 13 D6, 14 D7 | GPIO18, GPIO5, GPIO13, GPIO32 | D0–D3 stay unconnected |

---

## Project Structure

```text
ichu-alert-panel-embedded-app/
├── sketch.ino                 composition root: framework Wi-Fi driver and AlertPanel
├── PanelConfig.h              identity, pins, intervals and the alert window
├── PanelSecrets.example.h     template for the git-ignored PanelSecrets.h
├── AlertStatus.h/.cpp         state rules: NoConnection, Normal, Attention, Urgent
├── AlertPanel.h/.cpp          Device mediator: outputs in the sampler, polling in the network task
├── BuzzerAlarm.h/.cpp         30 s alarm pulses for each new Critical alert
├── EdgeAlertClient.h/.cpp     HTTP GET and parsing of the alert listing
├── ParallelLcd.h/.cpp         4-bit HD44780 writer for the prototype LCD without I2C
├── diagram.json               Wokwi circuit
├── libraries.txt              Wokwi library list
├── wokwi.toml                 Wokwi for VS Code configuration
├── wokwi-project.txt          Wokwi project link
├── tests/alert_status_test.cpp host check of the state rules
├── CHANGELOG.md
├── CONTRIBUTING.md
├── LICENSE.md
└── README.md
```

The sources stay at the root so that the project also opens in the Wokwi web editor.

---

## Configuration

Copy `PanelSecrets.example.h` to `PanelSecrets.h` and set the values there. The copy is git-ignored, and a fresh clone builds with the example values, which target Wokwi.

- `kDeviceApiKey` must equal the `DEVELOPMENT_DEVICE_API_KEY` that the Edge API seeds for the display panel.
- `kWifiSsid` and `kWifiPassword` select the network. The ESP32 joins only 2.4 GHz networks.
- `kEdgeBaseUrl` points to the Edge API. The Wokwi value reaches the host through `host.wokwi.internal`. On hardware, set it to the PC LAN address, for example `http://192.168.1.20:5000`, and start the Edge API with `HOST=0.0.0.0` so that it listens on the LAN.

Edit `PanelConfig.h` for the rest:

- `kDeviceId` identifies the development panel, `bf6c7b5d-5c8a-4ba6-8fcc-6a7b8c9daeb5`.
- `kLcdAddress` is the I2C address of the LCD backpack; `kLcdRsPin` to `kLcdD7Pin` are the pins of the parallel LCD.
- The LED and buzzer pins, the poll interval, the HTTP timeout, the stale limit, the 600 s alert window and the 30 s alarm are in the same file.

---

## Build

Every change must compile for `esp32:esp32:esp32` without warnings from the project files. arduino-cli expects the main file to match its folder name, so the sources are copied into a folder named `sketch` outside the repository:

```sh
arduino-cli core install esp32:esp32@3.3.4
arduino-cli lib install ArduinoJson "Modest-IoT-Nano-Framework@1.3.0" MQTT
mkdir -p ../build-src/sketch
cp *.ino *.h *.cpp ../build-src/sketch/
arduino-cli compile --fqbn esp32:esp32:esp32 --warnings all --output-dir build ../build-src/sketch
```

For the prototype with the parallel LCD, add `--build-property "compiler.cpp.extra_flags=-DPANEL_PARALLEL_LCD=1"` to the compile command; for the prototype with the I2C LCD on GPIO26/27, use `-DPANEL_PROTOTYPE_I2C_PINS=1` instead.

To flash a board, run `arduino-cli upload --port <port> --fqbn esp32:esp32:esp32 ../build-src/sketch`. The `build/` folder is ignored by Git.

Flash and RAM use of the framework build is not recorded here yet; the compile log of the `build` job prints both.

---

## Tests

`tests/alert_status_test.cpp` checks the state rules of `AlertStatus` on the host, without the Arduino core. From the repository root:

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra -I. tests/alert_status_test.cpp AlertStatus.cpp -o build/alert_status_test
build/alert_status_test
```

The program prints `all alert status checks passed` and exits with 0 when every rule holds.

---

## Simulation in Wokwi

**Wokwi for VS Code.** `wokwi.toml` points to `build/sketch.ino.bin` and `build/sketch.ino.elf`, which the build above produces.

**Wokwi web editor.** Open the published project at <https://wokwi.com/projects/480787196915608577>. The web editor shows the circuit and runs the firmware, but it reaches a local Edge API only with a paid private gateway, so the connected demo runs in Wokwi for VS Code.

`diagram.json` wires the parts of the hardware table to the board. The LCD uses the I2C mode of the Wokwi part, whose default address is 0x27. The framework's `Buzzer` drives GPIO14 with `tone()` while the alarm sounds.

**Wokwi CI.** Every pull request simulates the panel with `tests/panel-offline.test.yaml`. No Edge API is reachable there, so the scenario checks the Wi-Fi connection, the retry and the NO CONNECTION state with its LEDs off.

**Wokwi CI, end to end.** The `end-to-end` job starts the Edge API on the runner with a throwaway device key, seeds the development rules and raises a Critical alert with the collar simulator. The simulated panel cannot reach the runner's localhost, so it connects through a public `bore.pub` TCP tunnel, and `tests/panel-urgent.test.yaml` checks that it shows `URGENT`, sounds the buzzer and lights the red LED.

**How to check the panel.** Start the Edge API locally with the development seed and run the collar simulator in fever mode from the `ichu-edge-service` folder:

```sh
python scripts/simulate_collar.py --mode fever
```

The Edge API raises a `Temperature/Critical` alert only when the collar has a synchronized assignment and rules (see the Edge API README). Within one poll the panel shows `URGENT` with `Temperature 9d4a` on the second row, the red LED lights and the buzzer sounds for 30 s.

---

## Edge Contract

The panel reads the alert listing of `ichu-edge-service`:

`GET {kEdgeBaseUrl}/api/v1/monitoring/alerts?device_id={kDeviceId}&limit=20` with the header `Authorization: ApiKey {kDeviceApiKey}`. The Edge API also accepts `X-API-Key`.

| Response | Panel behavior |
| --- | --- |
| `200 OK` | Replaces the listing and restarts the stale timer. |
| `400` or `401` | Logged as a configuration error. The listing and the stale timer are not changed. |
| Other code | Logged with the code. The last listing is kept until the stale limit. |
| No Wi-Fi | No request is made. The last listing is kept until the stale limit. |

From each alert the panel reads `alert_id`, `device_id`, `type`, `severity` and `raised_at`. Only `Warning` and `Critical` alerts count: J.3 defines no state for `Informative`, so those are skipped. `raised_at` is read from its first 19 characters, so the fractions of a second are ignored.

---

## States

An alert is active when `now - raised_at` is at most 600 s. Until the framework reports a synchronized clock, every alert the panel receives counts as active.

| State | Report name | Condition | LED | Buzzer | LCD row 1 | LCD row 2 |
| --- | --- | --- | --- | --- | --- | --- |
| `Normal` | Normal | Valid response without active alerts | Green | Off | `NORMAL` | `No active alerts` |
| `Attention` | Atención | The most severe active alert is a Warning | Yellow | Off | `ATTENTION` | `<Type> <tag>` |
| `Urgent` | Urgencia | At least one active Critical alert | Red | See below | `URGENT` | `<Type> <tag>` |
| `NoConnection` | Sin comunicación | No 200 response for more than 30 s, or none since boot | None | Off | `NO CONNECTION` | `Check edge/Wi-Fi` |

- The second row names the most severe active alert and, among equal severities, the newest one. It shows `<Type> <first four characters of device_id>`, for example `Temperature 9d4a`, cut to 16 characters.
- The buzzer pulses 1 s on and 1 s off for 30 s when the Urgent state shows an alert id that has not sounded yet. The same alert does not sound again, even while the state stays Urgent. Leaving Urgent turns the buzzer off at once.
- Only one LED is lit at a time. The LCD is rewritten only when its text changes, and the framework pads each row with spaces to 16 characters.

---

## Serial Output

```text
[wifi] connecting to Wokwi-GUEST
[wifi] connected, IP <address>
[clock] NTP sync started
[status] URGENT
[alarm] buzzer started for <alert id>
[edge] alert listing failed (<code>), retrying
```

The `[status]` line appears only when the state changes. A failed poll prints its HTTP code, and a `400` or `401` answer prints a hint to check the device id and API key. The key and the password are never printed.

---

## Known Limitations

- The panel polls every 3 s instead of receiving pushes, so a new alert appears after up to one poll interval plus the request time. This does not meet the J.7 target of 1 s p95 from Edge to the panel.
- A poll blocks the network task for at most `kHttpTimeoutMs`; the outputs keep updating meanwhile.
- The panel does not remember the alert that sounded before a reboot, so a Critical alert that is still active sounds once more after a restart.
- Informative alerts do not change the state.
- The LCD has no text scrolling and there is no button to silence the buzzer.
- The framework drives the buzzer with `tone()`, a square wave, not a steady HIGH. The KY-012 is an active buzzer, so its loudness and pitch on the prototype are not verified.
- The level converter and the 5 V supply are not part of the simulation.
- The physical prototype has not been tested yet.

---

## License

See [LICENSE.md](LICENSE.md).
