# esp32-wifi-security-auditor
Non-associating Wi-Fi security auditor using an ESP32-S3 serial scanner and a Python Tkinter dashboard with CSV evidence logging and SHA-256 report digests.
# Wireless Network Security Auditor

Non-associating Wi-Fi security auditor using an ESP32-S3 serial scanner and a Python Tkinter dashboard with CSV evidence logging and SHA-256 report digests.

## Features
- Scans nearby 2.4 GHz Wi-Fi networks (including hidden SSIDs) every 10 seconds without associating.
- Streams newline-delimited JSON at 115200 baud over USB serial.
- Classifies advertised security into `CRITICAL` (`OPEN`, `WEP`), `REVIEW` (`WPA`, `WPA_WPA2`, `UNKNOWN`), or `LOW` (`WPA2`, `WPA3`, `WPA2_WPA3`).
- Logs observations to flushed CSV files and generates UTF-8 audit reports with `.sha256` sidecar digests.

## Requirements
- **Hardware:** ESP32-S3 board + USB data cable
- **Firmware:** Arduino IDE with ESP32 core (`WiFi.h`)
- **Host:** Python 3.9+ and `pyserial`

## Quick Start
1. Flash `wireless_network_security_auditor_v2.ino` to your ESP32-S3 (enable **USB CDC On Boot** for native USB), then close Serial Monitor.
2. Install `pyserial` and run the app:
   ```powershell
   py -m pip install pyserial
   py Wireless_Network_Security_Auditor_UI.py
