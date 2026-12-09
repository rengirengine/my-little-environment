# My Little Environment

An indoor climate monitor based on the Arduino UNO R4 WiFi. The project was developed for the Embedded Software for IoT course in the 2025/26 academic year. Temperature and relative humidity are measured together with the ambient light level and an estimate of the CO2 concentration. Buzzer and Telegram alerts are issued when a reading is outside the range defined by the user. The current readings are shown on an OLED display and on a web dashboard hosted on the board.

## Hardware

### Circuit diagram

<p align="center">
  <img src="circuit_diagram.jpg" alt="Circuit diagram" width="600">
</p>

### Circuit diagram description

| Component | Function |
| --- | --- |
| Arduino UNO R4 WiFi | Main controller and host of the web server |
| DHT22 | Temperature in degrees Celsius and relative humidity in percent |
| MQ-135 gas sensor | Estimated CO2 concentration in ppm |
| Photoresistor (LDR) | Ambient light level |
| SH1106 OLED display (I2C) | Current readings and their range status |
| RGB LED | Status indication by color |
| Buzzer | Audible alert |

The RGB LED is green while all readings are within range and red when at least one reading is out of range. The LED is blue when the room is dark. The sensors are sampled at two-second intervals. The pin assignments are defined in `config.h`.

## Features

Users can view the current values on the web dashboard at `http://<device-ip>`, together with a plot of their history over the last hour, the last day, the last week or a custom time window. The average over the selected window is drawn as a dashed line. The allowed ranges are also set on the dashboard, where users can enable or disable buzzer and Telegram alerts for individual readings. The displayed values are refreshed every few seconds by polling a JSON API on the board.

Through the Telegram bot, users can also request the current readings with `/status` or recalibrate the MQ-135 in fresh air with `/calibrate`. The available commands are listed in response to `/help`.

The readings are transmitted at five-minute intervals to a Google Apps Script web app, where they are appended to a spreadsheet.

The measurement history is stored in ring buffers at a resolution of one minute for the last hour and 15 minutes for the last day. Values from the last week are retained at a resolution of two hours. The settings and the history are saved to the EEPROM every 30 minutes and restored after a power outage.

## Setup

1. Install the Arduino UNO R4 Boards package, the DHT sensor library, the Adafruit Unified Sensor library and the U8g2 library in the Arduino IDE.
2. Enter the name and password of the WiFi network in `config.h`.
3. Create a Telegram bot and add its token together with your chat ID to `config.h`.
4. Deploy a Google Apps Script web app for appending the URL parameters `temp`, `humid`, `co2` and `light` to a sheet. Assign the `/exec` URL of the deployment to `SHEETS_PATH` in `config.h`.
5. Select the Arduino UNO R4 WiFi board and upload `my_little_environment.ino`. Open the Serial Monitor at 115200 baud to read the address of the dashboard.

Keep the device in fresh air during the first boot. The MQ-135 is preheated for three minutes and then calibrated at an assumed CO2 concentration of 415 ppm. After a restart with saved data in the EEPROM, the sensor is preheated for 20 seconds and calibrated with the stored values.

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

The slides of the project presentation are provided in [presentation.pdf](presentation.pdf).
