# My Little Environment

An IoT project on the Arduino UNO R4 WiFi board. It notifies the user if a measured sensor data goes out of desired range chosen by the user. It features a web dashboard server, a Telegram bot, and Google Sheets integration.

Hardware
The Arduino UNO R4 WiFi reads three sensors every two seconds. A DHT22 measures temperature (°C) and humidity (%), an MQ-135 provides a carbon dioxide estimate (ppm), and a photoresistor measures brightness.

The SH1106 I2C OLED cycles through the readings and shows which are in range. The RGB LED shows green when all readings are in range, red when one is outside its range, and blue when the room is dark. Pin assignments are in config.h

## Files

| File | Role |
|------|------|
| `my_little_environment.ino` | setup and the main loop |
| `config.h` | pins, WiFi, tokens, constants |
| `monitor.h` | shared structs and function declarations |
| `sensors.cpp` | sensor reading, CO₂ calibration |
| `alerts.cpp` | range checks, LED, buzzer, notifications |
| `display.cpp` | OLED drawing |
| `history.cpp` | clock, rolling history, EEPROM |
| `network.cpp` | WiFi, Telegram, Google Sheets |
| `webserver.cpp` | web server and JSON API |
| `dashboard.cpp` | the dashboard page itself |

## Circuit

![Circuit diagram](circuit_diagram.jpg)

| Part | Job |
|------|-----|
| Arduino UNO R4 WiFi | runs everything |
| DHT22 | temperature and humidity |
| MQ-135 gas sensor | air quality / CO₂ estimate |
| LDR (photoresistor) | light level |
| SH1106 OLED (I²C) | shows readings |
| RGB LED | status color (green / red / blue) |
| Buzzer | sound alert |

All pins are defined in `config.h`; hence, rewiring is easy.

## Connected features

- **Web dashboard** — open `http://<device-ip>` in a browser. Live values, history graphs (last hour / day / week or a custom window, with the average as a dashed line), inputs for the desired ranges, and checkboxes for buzzer/Telegram per reading. The page polls `/api` every few seconds.
- **Telegram bot** — send `/status` for the current readings, `/calibrate` to redo the fresh-air calibration of MQ135, `/help` for the command list. Alerts are automatically sent to chat.
- **Google Sheets** — readings are sent every 5 minutesviato an Apps Script web app.
- **OLED screen** — cycles between the current readings and their range status.
- **Persistent memory** — settings and history are written to EEPROM every 30 minutes and restored after a power cut.

## Setup & Reproducibility
1. In the Arduino IDE, install the Arduino UNO R4 Boards package and the DHT sensor library, Adafruit Unified Sensor, and U8g2 libraries.
2. Open my_little_environment.ino and enter your WiFi name and password in config.h.
   - For Telegram, create a bot and add its token and your chat ID to config.h.
   - For Google Sheets, deploy an Apps Script web app that appends the incoming readings to a sheet using the URL parameters. Set SHEETS_PATH to its /exec URL. The board sends readings every five minutes.
3. Select Arduino UNO R4 WiFi and upload the sketch. Open the Serial Monitor at 115200 baud, then open the dashboard address it prints.
On first boot, the MQ-135 warms up for three minutes before fresh-air calibration. On restart with saved state, warm-up takes 20 seconds. In Telegram, use /calibrate to repeat calibration in fresh air, /status for current readings, or /help for the command list.
Dashboard and history
The dashboard polls /api every few seconds. Choose a preset or custom time window to plot readings. A dashed line marks the average over the selected window.
History buffers overwrite its oldest sample when they are full. The board saves settings and history to EEPROM every 30 minutes and restores the last save on startup.
