# Air Quality Monitor IoT

An IoT-based Smart Air Quality Monitoring System developed using the **ESP32-S3**, **LVGL**, and **Blynk IoT** as part of **MEP1001 – Manufacturing for Product Innovation** at the **Indian Institute of Technology Delhi**.

**Project ID:** 2025EIOT53

---

## Overview

This project continuously monitors indoor environmental conditions and displays real-time sensor data on an embedded touchscreen display while simultaneously uploading the readings to cloud services for remote monitoring.

The firmware is built on top of the official Waveshare ESP32-S3 demonstration firmware, which was customized extensively to integrate environmental sensors, a custom LVGL user interface, Wi-Fi connectivity, Blynk IoT, NTP time synchronization, and Google Sheets logging.

---

## Features

* Real-time Air Quality Index (AQI)
* CO₂ Monitoring
* PM1.0 Monitoring
* PM2.5 Monitoring
* PM10 Monitoring
* Temperature Monitoring
* Humidity Monitoring
* Touchscreen Graphical User Interface (LVGL)
* Mobile Dashboard using Blynk IoT
* Automatic Google Sheets Data Logging
* NTP-based Date & Time Synchronization
* FreeRTOS Background Sensor Task

---

## Hardware

* ESP32-S3 Touch Display (Waveshare)
* PM Sensor
* DHT Sensor
* RTC Module
* Wi-Fi Connectivity

---

## Software Stack

* Arduino Framework
* ESP32-S3
* LVGL
* SquareLine Studio
* Blynk IoT
* FreeRTOS

---

## Project Structure

```text
firmware/
    Complete firmware source code

hardware/
    Circuit diagrams and hardware documentation

docs/
    Architecture and project documentation

images/
    Photographs and screenshots
```

---

## My Contributions

* Customized the official Waveshare ESP32-S3 firmware.
* Integrated environmental sensors into the embedded system.
* Designed a multi-screen graphical interface using SquareLine Studio and LVGL.
* Implemented Wi-Fi connectivity and cloud synchronization.
* Added Blynk IoT integration for remote monitoring.
* Implemented automatic Google Sheets data logging.
* Configured NTP-based date and time synchronization.
* Integrated FreeRTOS tasks for background sensor updates.

---

## Awards

🥇 First Prize — Air Quality Monitor Category

🥈 Second Prize — Embedded IoT (EIoT)

Won a Cash Prize.

---

## Future Improvements

* OTA Firmware Updates
* Historical Graph Visualization
* Battery Optimization
* Air Quality Prediction
* Offline Data Storage

---

## Author

Nilay Yogesh Shende

B.Tech Computer Science and Engineering

Indian Institute of Technology Delhi
