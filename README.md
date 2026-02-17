# ESP32-WiFi-SD-Explorer
A portable ESP32 web server that enables wireless access and downloading of SD card photos directly to a smartphone via a local Access Point and a custom web interface.
## Overview
This project transforms an ESP32 into a Wireless Media Bridge. It was designed to solve a common problem: accessing photos from a digital camera's SD card on a smartphone without needing a laptop or removing the card. By creating a local WiFi Access Point, the ESP32 serves a custom web-based file explorer that allows users to browse directories and stream/download images in real-time.

## Key Features
WiFi Soft Access Point (AP): Operates as an independent network for field use.

Dynamic Web Server: Serves a responsive HTML/CSS interface optimized for mobile browsers.

Directory Navigation: Supports recursive folder browsing (e.g., navigating into /DCIM/100CANON).

Multi-Format Media Streaming: Handles various MIME types (.jpg, .png, .gif) for direct browser preview.

Real-time OLED Diagnostics: Displays IP address, WiFi SSID, and SD card health (Type and Capacity) via I2C.
