# ⚡ ESP32 Power Alarm

An ESP32-based smart power outage notification system.

## 📖 About the project

**Power Alarm** is a DIY embedded system designed to monitor electricity outage schedules and notify the user before a scheduled power outage.

The project is built around the ESP32 microcontroller and uses Wi-Fi to retrieve outage information from an online data source.

The main goal is to create an autonomous device that helps users prepare for scheduled electricity outages.

## 🛠️ Hardware

- ESP32-WROOM-32
- Keyestudio 128×32 LCD display
- Wi-Fi connection
- Buzzer (planned)
- Additional components (planned)

## 💻 Technologies

- C++
- Arduino Framework
- PlatformIO
- ESP32
- ArduinoJson
- HTTP / HTTPS
- JSON
- Git / GitHub

## 🚀 Current features

- [x] ESP32 initialization
- [x] LCD display initialization
- [x] Wi-Fi connection
- [x] Internet time synchronization using NTP
- [x] HTTPS connection to GitHub
- [x] Downloading JSON data
- [x] Parsing JSON using ArduinoJson
- [x] Reading outage data for group GPV2.2
- [ ] Automatic detection of current date
- [ ] Automatic outage schedule processing
- [ ] Countdown to the next outage
- [ ] Buzzer notifications
- [ ] Improved error handling

## 📷 Project photos

Photos of the hardware and the working device will be added here.

## 📁 Project structure

- `src/` — main application source code
- `include/` — project header files
- `lib/` — external and local libraries
- `docs/` — documentation and project images

## 📊 Data source

Outage information is retrieved from:

[OE_OUTAGE_DATA](https://github.com/yaroslav2901/OE_OUTAGE_DATA)

Data is provided as-is and may be inaccurate or unavailable.

## 🎯 Project goals

The long-term goal is to develop a standalone power outage notification device with automatic schedule updates, a visual interface and audible alerts.

## 👨‍💻 Author

Created as a personal embedded systems learning project.

**Status:** Work in Progress 🚧
