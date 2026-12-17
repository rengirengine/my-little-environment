# My Little Environment

An indoor climate monitor working on the Arduino UNO R4 WiFi board. Temperature and relative humidity are measured together with the ambient light level and an estimate of the CO2 concentration. Readings are displayed on an OLED display and a web dashboard, hosted on the Arduino. When the readings are outside of the range defined by the user, the board issues Telegram alerts.

This project was developed for the Embedded Software for IoT course instructed at the University of Trento in the A.Y. 2025/26.

## Hardware

### Circuit diagram

<p align="center">
  <img src="circuit_diagram.jpg" alt="Circuit diagram" width="600">
</p>

### Circuit diagram description

| Component | Function |
| --- | --- |
| Arduino UNO R4 WiFi | Main controller and host of the web server |
| DHT22 | Temperature in degrees Celsius and relative humidity in percentage |
| MQ-135 gas sensor | Estimated CO2 concentration in ppm |
| Photoresistor (LDR) | Ambient light level |
| SH1106 OLED display (I2C) | Current readings and their range status |
| RGB LED | Status indication by color |
| Buzzer | Audible alert |

The sensors are sampled at two-second intervals. The LED is set green normally, set red when at least one of the readings is out of range, and set blue in dark environments. The pin assignments are defined in `config.h`.

## Features

Users can view the current values on the web dashboard at `http://<device-ip>`, together with graphs. On the input side of the dashboard, the user can set ranges, and disable buzzer and Telegram alerts for individual readings. The displayed values are refreshed every few seconds by polling a JSON API on the board.

Through the Telegram bot, users can request the current readings with `/status` or recalibrate the MQ-135 in fresh air with `/calibrate`, and available commands are listed in response to `/help`.

The readings can be sent at five-minute intervals to a Google Apps Script web app to be appended to a spreadsheet.

Arduino's EEPROM is used to save the settings and the history. The measurements are stored in ring buffers at a different resolutions indicated in the source code.

## Setup

1. Install the Arduino UNO R4 Boards package, the DHT sensor library, the Adafruit Unified Sensor library and the U8g2 library in the Arduino IDE.
2. Enter the name and password of the WiFi network in `config.h`.
3. Create a Telegram bot and add its token together with your chat ID to `config.h`.
4. Deploy a Google Apps Script web app for appending the URL parameters `temp`, `humid`, `co2` and `light` to a sheet. Assign the `/exec` URL of the deployment to `SHEETS_PATH` in `config.h`.
5. Select the Arduino UNO R4 WiFi board and upload `my_little_environment.ino`. Open the Serial Monitor at 115200 baud to read the address of the dashboard.

Expose your Arduino to fresh air during the first boot. It will take three minutes to preheat the MQ-135 sensor. After restarting, e.g. when you press the reset button, the sensor will be preheated only for 20 seconds.

## Code

| File | Contents |
| --- | --- |
| `my_little_environment.ino` | Setup routine and main loop, including the timing of all tasks |
| `config.h` | Configuration constants, including pins and credentials |
| `monitor.h` | Shared data structures and function declarations |
| `sensors.cpp` | Sensor readout and CO2 calibration |
| `alerts.cpp` | Range checks, LED control, buzzer control and notifications |
| `display.cpp` | OLED screen layouts |
| `history.cpp` | Timekeeping and data storage in ring buffers and the EEPROM |
| `network.cpp` | WiFi connection and communication with Telegram and Google Sheets |
| `webserver.cpp` | HTTP server and JSON API |
| `dashboard.cpp` | Dashboard page |
