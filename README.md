# ESP32 Smart Hub

A small ESP32 based smart display designed as a personal desktop display. The device uses a 2.8" TFT display to cycle through a clock, a days together counter, and personalised messages.

## Features

* Digital clock with 24-hour time
* Current date display
* Days together counter
* Rotating personalised messages
* Automatic Wi-Fi configuration using WiFiManager
* Internet time synchronisation using NTP
* Boot screen with ESP32 CPU temperature
* Automatic switching between display screens
* Minimal black, magenta and white interface
* Wokwi-compatible test version

## Hardware

The project is designed around an ESP32 with a 320 × 240 TFT display.

### Main hardware

* ESP32
* 2.8" 320 × 240 TFT display
* ILI9341 display controller
* Wi-Fi connectivity

The current physical implementation uses an ESP32 CYD-style board with an integrated TFT display.

## Software

The project is written using the Arduino framework for ESP32.

### Main libraries

* `Arduino`
* `WiFi`
* `WiFiManager`
* `TFT_eSPI`
* `time`
* `esp_system`

The display is controlled using `TFT_eSPI`, while WiFiManager provides the Wi-Fi configuration portal and the ESP32 synchronises its clock using NTP servers.

## Display

The display cycles through three screens.

### 1. Clock

The main clock displays:

* Current time in `HH:MM` format
* Current date in `DD/MM/YYYY` format

The time is displayed prominently in magenta, with the date displayed underneath in white.

The clock is only redrawn when the minute changes to reduce unnecessary display updates and flickering.

### 2. Days Together

The second screen displays the number of days since the configured start date.

The number is displayed prominently in magenta with a "Days Together" heading above it.

The start date is stored in the include/secrets.h file using the following format:

```cpp
#ifndef SECRETS_H
#define SECRETS_H

#define START_YEAR YYYY
#define START_MONTH MM
#define START_DAY DD

#endif
```

These values are used to calculate the elapsed number of days using the ESP32's system time.

### 3. Messages

The third screen displays personalised messages which rotate automatically.

Messages can be changed by editing the `phrases` array in the source code.

## Screen Timing

The display automatically switches between the three screens.

Current timings:

| Screen        |   Duration |
| ------------- | ---------: |
| Clock         | 15 seconds |
| Days Together | 15 seconds |
| Messages      | 15 seconds |

Messages are also changed automatically while the message screen is active.

The timings are controlled by:

```cpp
#define CLOCK_SCREEN_TIME 15000
#define MESSAGE_SCREEN_TIME 12000
```

## Wi-Fi Setup

On startup, the ESP32 uses WiFiManager to connect to a previously configured Wi-Fi network.

If no saved network is available, the ESP32 creates a configuration access point:

```text
ESP32 Smart Hub
```

The user can connect to this network and configure the Wi-Fi connection through the WiFiManager portal.

Once connected, the device displays a connection status before synchronising the time.

Wi-Fi settings can be cleared during development by uncommenting:

```cpp
wm.resetSettings();
```

This should normally remain commented out so that saved Wi-Fi credentials are retained between restarts.

## Time Synchronisation

The ESP32 obtains the current time from NTP servers after connecting to Wi-Fi.

The current configuration uses:

```cpp
"pool.ntp.org"
"time.nist.gov"
```

The device uses UTC with a daylight-saving offset configured in the source.

```cpp
#define GMT_OFFSET 0
#define DAYLIGHT_OFFSET 3600
```

## Startup Sequence

When the device starts, it follows this sequence:

1. Initialise the TFT display
2. Display the Smart Hub boot screen
3. Display the ESP32 CPU temperature
4. Connect to Wi-Fi
5. Synchronise the system time
6. Start the display cycle

If Wi-Fi connection fails, the device displays an error and restarts.

If time synchronisation fails after multiple attempts, the device displays a time synchronisation error.

## Colour Scheme

The interface intentionally uses only three colours:

| Purpose           | Colour  |
| ----------------- | ------- |
| Background        | Black   |
| Primary content   | Magenta |
| Secondary content | White   |

The primary colour is used for the main information on each screen:

* Time
* Days together
* Personalised messages
* Smart Hub title

The secondary colour is used for supporting information such as the date and CPU temperature.

## Project Structure

The repository is intended to separate the main firmware from supporting development and testing files.

```text
ESP32 Smart Hub/
├── src/
│   └── main firmware
├── test/
│   └── test files
├── res/
│   └── project resources
├── wokwi/
│   └── Wokwi testing files
├── README.md
└── ...
```

The exact structure may vary depending on the development environment being used.

## Wokwi

A separate version of the code is included for testing the display behaviour in Wokwi.

The Wokwi version contains additional display configuration and pin definitions required for the simulated hardware.

Wi-FiManager functionality may require additional configuration or bypassing when running inside the simulator.

## Development

The firmware can be developed and uploaded using the Arduino IDE with an ESP32 board package installed.

The project has also been prepared for development using VS Code and PlatformIO.

### Serial Monitor

The ESP32 serial output uses:

```text
115200 baud
```

This can be used for debugging during development.

## Configuration

The following values can be changed to customise the device:

### Screen timing

```cpp
#define CLOCK_SCREEN_TIME 15000
#define MESSAGE_SCREEN_TIME 12000
```

### Colours

```cpp
#define BACKGROUND TFT_BLACK
#define PRIMARY TFT_MAGENTA
#define SECONDARY TFT_WHITE
```

## Current Status

The core Smart Hub functionality is implemented:

* [x] ESP32 display initialisation
* [x] Boot screen
* [x] CPU temperature display
* [x] Wi-Fi configuration
* [x] NTP time synchronisation
* [x] Digital clock
* [x] Date display
* [x] Days together counter
* [x] Personalised messages
* [x] Automatic screen switching
* [x] Reduced clock redraws to minimise flickering
* [x] Wokwi test version

Further development can focus on improving the user interface, configuration, reliability and hardware enclosure.

## Privacy

Wi-Fi configuration and other private configuration values should not be committed to the public repository.

Sensitive or personal configuration should be stored locally and excluded using `.gitignore`.

## License

This project is currently intended as a personal project.
