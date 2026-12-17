#pragma once

// Pins on the Arduino UNO R4 WiFi
#define DHT_PIN     4
#define MQ135_PIN   A0
#define LDR_PIN     A1
#define BUZZER_PIN  7
#define LED_R       9
#define LED_G       10
#define LED_B       11

// Fill your WIFI and Telegram credentials in before uploading.
#define WIFI_SSID   ""
#define WIFI_PASS   ""
#define BOT_TOKEN   ""
#define CHAT_ID     ""

// Replace SHEETS_PATH with the /exec URL of your deployment.
#define SHEETS_HOST "script.google.com"
#define SHEETS_PATH "https://script.google.com/macros/s/"

const long  TZ_OFFSET_HOURS = 2;      // UTC+2
const float RL_VALUE        = 10.0;   // load resistor in the MQ-135
const float CO2_BASELINE    = 415.0;  // outdoor CO2 in ppm (assumed to be) 
