# XW-Drone — ESP32 Mini Quadcopter Flight Controller

[中文](README.MD) | **English**

Arduino-based flight controller firmware for ESP32 mini quadcopters, with SBUS, browser-based remote control, and MAVLink ground station support.

## Project origin and license

- This project comes from the **XW-Drone source code distributed with the ESP32 mini drone kit materials**.
- The original README identifies compatibility with the **ChenGuang E1 drone series** and links to its [hardware project on OSHWHub](https://oshwhub.com/songge8/project_qqqyfdkm).
- The supplied materials do not explicitly identify an upstream software repository. The link above is a hardware project, not a software repository.
- [LICENSE](LICENSE) contains **GNU GPL v3** with the **Commons Clause v1.0** condition and identifies **琛光 / ChenGuang** as the licensor. Selling the software or hardware products incorporating it, among other commercial activities covered by the condition, requires prior written authorization. Refer to the license for the exact terms.

## Features

- **Hardware:** ESP32 / ESP32-S3 / ESP32-C3 and MPU6500 / MPU9250 SPI IMUs. Default pins are selected by chip target in `board_config.h`.
- **Estimation and control:** quaternion attitude estimation, gyro bias calibration, six-position accelerometer calibration, cascaded attitude/rate PID, and X-quad motor mixing.
- **Flight modes:** RAW, ACRO, STAB (default), and AUTO. AUTO handles externally supplied targets and automatic descent. ALTHOLD is a placeholder, not implemented altitude hold; autonomous navigation is not provided.
- **Three control inputs:** SBUS, embedded browser joysticks (approximately 20 Hz), and MAVLink over UDP, including use with QGroundControl.
- **Wi-Fi:** AP / STA modes, a captive portal in default AP mode, and a web interface for status, arming/disarming, emergency stop, and console commands.
- **Protection:** control-link failsafe, inverted-flight shutdown, staged low-battery warnings/arming inhibition/automatic descent, and status LED indications (LED disabled by default on C3). Automatic descent reduces thrust; it is not a precision landing system using an altitude sensor.
- **Diagnostics:** persistent NVS parameters, a shared serial/web/MAVLink CLI, telemetry, and RAM flight logs. Parameter changes are synchronized to flash only when the motors are stopped.

## Hardware and build requirements

| Item | Requirement |
| --- | --- |
| Hardware | ESP32, ESP32-S3, or ESP32-C3 flight controller, MPU6500/9250, compatible four-motor drivers, and battery voltage sensing circuit |
| IDE | **Arduino IDE 2.3.x or later**; Arduino IDE 1.8.19 is not supported |
| Board core | **esp32 by Espressif Systems**, using **3.x** APIs; the existing build record uses **3.3.8** |
| Third-party libraries | **FlixPeriph**, **SBUS**, and **MAVLink**; see compatibility notes below |
| Bundled libraries | SPI, WiFi, WiFiUDP, WebServer, DNSServer, ESPmDNS, and Preferences, supplied by the ESP32 core |
| Connection | A USB data cable and any USB-to-serial driver required by your board |

Dependencies must provide `FlixPeriph.h`, `SBUS.h`, and `MAVLink.h`. The code uses interfaces such as `MPU9250(SPI, cs)`, `SBUS(serial)`, and `SBUSData`; other libraries with similar names may not be compatible. Prefer the dependencies supplied with the kit. If a compatible library is unavailable in Library Manager, use **Sketch → Include Library → Add .ZIP Library**, or install it in your Arduino sketchbook's `libraries/` directory. This directory does not include dependency source code or a dependency version lockfile.

> `motors.ino` uses ESP32 core 3.x APIs such as `ledcAttach` and `ledcChangeFrequency`. Core 2.x cannot compile this code without changes.

## Build and upload

1. Install Arduino IDE and add this URL under **Preferences → Additional Boards Manager URLs**:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
2. Install **esp32 by Espressif Systems** in Boards Manager. Start with **3.3.8**, the version recorded in the existing build, and install the three third-party libraries listed above.
3. Open **`XW-Drone.ino`** in this directory. Keep the folder name **`XW-Drone`** and all `.ino` / `.h` files together. Arduino combines the `.ino` files during compilation; copying only the main file is insufficient.
4. Select a board matching your chip:
   - ESP32: **ESP32 Dev Module** or **WeMOS D1 MINI ESP32**.
   - ESP32-C3: the appropriate C3 board, for example **ESP32C3 Dev Module**.
   - ESP32-S3: the appropriate S3 board, for example **ESP32S3 Dev Module**.
   - Match flash size, PSRAM, USB, and partition settings to your hardware. Do not reuse ESP32 settings blindly for C3/S3.
5. Check the motor, IMU SPI, SBUS, and battery ADC pins in `board_config.h` against your wiring. The default motor output is **MOSFET drive with 78 kHz, 10-bit PWM**. For ESCs, adjust frequency and pulse-width parameters as described in `motors.ino`.
6. Click **Verify** and resolve any errors. Connect the board, select its serial port, and click **Upload**. If download mode does not start, follow the board's BOOT / RESET procedure.
7. Open Serial Monitor at **115200 baud**, with a newline line ending, and check the initialization messages.

`build/esp32.esp32.esp32/` contains existing ESP32 build artifacts, not source code or universal binaries. Rebuild for your actual hardware and leave this directory unchanged.

### Common build issues

- **Missing headers:** check that dependencies are installed in the active IDE's sketchbook and expose the correct header names.
- **SBUS / MPU9250 API errors:** check for an incompatible similarly named library; use a kit-compatible implementation with the interfaces above.
- **`ledcAttach` not declared:** check that the ESP32 core is 3.x and the selected board belongs to the correct ESP32 family.
- **Sketch too large:** choose a partition scheme with more application space if supported by your hardware, then rebuild.

## First use

1. **Remove all propellers first.** Check motor order, rotation directions, and IMU orientation. Keep the drone stationary after power-up for gyro bias calibration.
2. Connect to the default Wi-Fi network:
   - SSID: `XW_Drone_WiFi`
   - Password: `12345678`
   - Web controller: <http://192.168.4.1:8080/>; open it manually if the captive portal does not appear.
   - These are default AP settings. Settings already saved in NVS take precedence; in STA mode, use the assigned IP address.
3. Enter `help` in the serial or web console. Inspect status with `imu`, `ps`, `rc`, `mot`, and `wifi`; run `ca` for six-position accelerometer calibration and `cr` for SBUS calibration as needed.
4. MAVLink uses UDP port **14550** by default. Connect the ground station to the same network and configure a UDP connection.
5. Recheck parameters and calibration after changing hardware or IMU orientation. `preset` resets parameter storage; it is not a save command. Record your configuration before using it.

> **Safety:** `mfr` / `mfl` / `mrr` / `mrl` run the selected motor at full power. Always remove propellers for calibration, debugging, and motor tests. Verify failsafe behavior, voltage readings, and motor directions before flying. This project should not be treated as a certified flight safety system.

## Source layout

| File | Purpose |
| --- | --- |
| `XW-Drone.ino` | Initialization and main loop |
| `board_config.h` | Default pin assignments per chip |
| `imu.ino` / `estimate.ino` | IMU driver, calibration, and attitude estimation |
| `control.ino` / `motors.ino` | PID, motor mixing, and PWM output |
| `safety.ino` / `battery.ino` | Failsafe and battery protection |
| `rc.ino` / `web_rc.ino` / `web_rc_html.h` | SBUS and browser remote control |
| `wifi.ino` / `mavlink.ino` | Wi-Fi, captive portal, and MAVLink |
| `parameters.ino` / `cli.ino` / `log.ino` | Parameters, console, and logging |

## Changelog

Translated from the existing Chinese README.

### 2026-05-15
- Improved battery voltage measurement accuracy.
- Refined low-battery protection thresholds.

### 2026-04-30
- Improved battery warning logic: arming inhibition, automatic disarming, and automatic descent.
- Improved throttle/thrust control and added `MOT_THR_MIN` / `MOT_THR_MAX`.
- Improved the web remote-control interface.

### 2026-04-28
- Added ESP32-C3 and ESP32-S3 support.

### 2026-04-17
- Fixed incomplete debug log display and improved command prompts.

### 2026-04-16
- Reduced routine RC debug logging frequency.
- Removed redundant server-side network monitoring; signal quality monitoring is handled by the frontend.

### 2026-04-15
- Added LED status indications: slow flashing when armed and fast flashing for low battery, link loss, and other warnings.
- Made motor pins and Wi-Fi credentials configurable through the console.
- Fixed network latency calculation.
- Increased web RC packet frequency to 20 Hz; exceeding 20 Hz is not recommended for performance.
- Updated general functionality.

### 2026-03-28
- Refactored web RC internals and removed redundant server code.

### 2026-03-27
- Significantly improved web RC and added debugging features.
- Added inverted-flight protection to stop motors after prolonged inversion.
