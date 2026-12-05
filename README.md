# My Little Environment

An indoor climate monitor on the Arduino UNO R4 WiFi, built for the Embedded Software for IoT course (2025/26). It measures temperature, humidity, a CO₂ estimate and the light level, and it sends a notification when a reading leaves the range set by the user. The readings appear on a small OLED screen and on a web dashboard served by the board itself.

## Hardware

![Circuit diagram](circuit_diagram.jpg)

| Part | Purpose |
|---|---|
| Arduino UNO R4 WiFi | runs everything, including the web server |
| DHT22 | temperature (°C) and relative humidity (%) |
| MQ-135 gas sensor | CO₂ estimate in ppm |
| Photoresistor (LDR) | light level |
| SH1106 OLED, I²C | current readings and their range status |
| RGB LED | green when everything is in range, red when a reading is out of range, blue in the dark |
| Buzzer | sound alert |

The sensors are read every two seconds. All pin assignments are in `config.h`.

## Features

The web dashboard at `http://<device-ip>` shows the current values and plots their history for the last hour, day or week, or for a custom time window, with the average of the window as a dashed line. It also has the inputs for the allowed ranges and, for each reading, switches for the buzzer and Telegram alerts. The page polls a small JSON API on the board every few seconds.

A Telegram bot sends an alert when a watched reading leaves its range and answers three commands: `/status` for the current readings, `/calibrate` to repeat the fresh-air calibration of the MQ-135, and `/help`. Every five minutes the board also sends the readings to a Google Apps Script web app, which appends them to a spreadsheet.

The history is kept in three ring buffers: the last hour at one-minute intervals, the last day at 15 minutes and the last week at two hours. Settings and history are written to the EEPROM every 30 minutes and restored after a power cut.

## Setup

1. In the Arduino IDE, install the Arduino UNO R4 Boards package and the libraries DHT sensor library, Adafruit Unified Sensor and U8g2.
2. Enter the WiFi name and password in `config.h`. For Telegram, create a bot and add its token and your chat ID. For Google Sheets, deploy an Apps Script web app that appends the URL parameters `temp`, `humid`, `co2` and `light` to a sheet, and set `SHEETS_PATH` to its `/exec` URL.
3. Select the Arduino UNO R4 WiFi board and upload `my_little_environment.ino`. The Serial Monitor (115200 baud) prints the address of the dashboard.

On the first boot the MQ-135 warms up for three minutes and is then calibrated in fresh air, assuming 415 ppm of CO₂. After a restart with saved state the warm-up takes 20 seconds and the saved calibration is used.

## Code

| File | Contents |
|---|---|
| `my_little_environment.ino` | setup, main loop and the timing of all tasks |
| `config.h` | pins, credentials and constants |
| `monitor.h` | shared data structures and function declarations |
| `sensors.cpp` | sensor reading and the CO₂ calibration |
| `alerts.cpp` | range checks, LED, buzzer and notifications |
| `display.cpp` | OLED screens |
| `history.cpp` | clock, ring buffers and EEPROM storage |
| `network.cpp` | WiFi, Telegram and Google Sheets |
| `webserver.cpp` | HTTP server and JSON API |
| `dashboard.cpp` | the dashboard page |

`presentation.pdf` contains the slides of the project presentation.
