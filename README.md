# Wi-Fi Signal Sniffer
### DIY Elektronics

<img width="1280" height="720" alt="2026-11-28_12-47-13" src="https://github.com/user-attachments/assets/cd3c7387-2719-4887-8871-bde7b4f6c0fc" />

<img width="1280" height="720" alt="2026-11-28_12-47-23" src="https://github.com/user-attachments/assets/1b241c61-9d3b-4698-812b-66fb935758e0" />


A simple ESP32-based Wi-Fi signal scanner featuring a 2.8-inch ILI9341 TFT display.

This project scans for nearby Wi-Fi broadcasting networks without connecting to a router or requiring an internet connection.

## Features

- Detects nearby Wi-Fi networks.
- Displays network names (SSID).
- Shows signal strength in dBm.
- Displays Wi-Fi channel.
- Identifies open and secured networks.
- Highlights the strongest detected network.
- Displays the total number of networks found.
- Automatically rescans every 5 seconds.

## Hardware

- ESP32 Dev Module
- 2.8-inch ILI9341 TFT display
- ESP32 Wi-Fi radio

## Software

- PlatformIO
- Arduino Framework
- TFT_eSPI library

## Display

The dashboard displays detected Wi-Fi networks, their signal strength, channels, security status, and the strongest available signal.

## Important Notes

- The scanner does not connect to Wi-Fi networks.
- No internet connection is required.
- It does not reveal Wi-Fi passwords or monitor private network traffic.
- The classic ESP32 scans 2.4 GHz Wi-Fi networks only.

## Installation

1. Download or clone this repository.
2. Open the project in Visual Studio Code with PlatformIO installed.
3. Connect your ESP32.
4. Build and upload the firmware.

## Project Creator

**DIY Elektronics**

Created for educational electronics and ESP32 experimentation.

---

If you enjoy this project, support DIY Elektronics:

https://ko-fi.com/diyelektronics
