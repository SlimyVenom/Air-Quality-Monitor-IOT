#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <Wire.h>
#include "DHT.h"
#include "DFRobot_AirQualitySensor.h"

// ---------- CONFIGURATION ----------
#define DHTPIN 15
#define DHTTYPE DHT11
#define I2C_ADDR 0x19

// ---------- SENSOR OBJECTS ----------
extern DHT dht;
extern DFRobot_AirQualitySensor particle;

// ---------- GLOBAL SENSOR DATA ----------
extern float g_temperature;
extern float g_humidity;
extern float g_pm1;
extern float g_pm25;
extern float g_pm10;
extern float g_aqi;
extern unsigned long g_lastSensorUpdate;

// ---------- FUNCTION DECLARATIONS ----------
void initSensors();
void updateSensors();
float calculateAQI(float pm25);

#endif // SENSORS_H
