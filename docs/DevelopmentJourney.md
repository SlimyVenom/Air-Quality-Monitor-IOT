# Development Journey

Initially, the project was intended to be developed directly on the ESP32-S3 platform. However, due to compatibility issues while initializing a fresh project for the Waveshare board, the official Waveshare demonstration firmware was adopted as the project baseline.

The existing firmware was then extensively customized by:

* Removing unnecessary demonstration modules such as speaker demonstrations and SD-card examples.
* Integrating environmental sensors for AQI, PM, temperature, humidity, and CO₂ monitoring.
* Designing a custom multi-screen graphical interface using SquareLine Studio and LVGL.
* Implementing Wi-Fi connectivity.
* Integrating Blynk IoT for remote monitoring.
* Implementing Google Sheets logging through HTTP requests.
* Configuring NTP-based date and time synchronization.
* Managing periodic sensor updates using FreeRTOS tasks.

The final system evolved from a demonstration firmware into a fully functional IoT-based Air Quality Monitoring System.

