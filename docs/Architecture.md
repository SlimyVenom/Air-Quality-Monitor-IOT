# Software Architecture

The system is divided into independent modules.

```
Sensors
    │
    ▼
Sensor Drivers
    │
    ▼
ESP32-S3 Controller
    │
 ┌──┴──────────────┐
 ▼                 ▼
LVGL UI       Wi-Fi Module
 │                 │
 ▼                 ▼
Touchscreen     Blynk IoT
                     │
                     ▼
             Google Sheets
```

## Components

* Sensor Module
* Display Driver
* LVGL User Interface
* Wi-Fi Manager
* Cloud Logger
* Blynk Integration
* FreeRTOS Driver Task
* Time Synchronization

