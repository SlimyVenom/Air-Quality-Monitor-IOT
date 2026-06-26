/*****************************************************
 * ESP32-S3 + LVGL + DHT11 + PM2.5 Sensor Project
 * + Google Sheets Logging
 * Nilay Shende | 2025
 *****************************************************/

#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

const char* googleScriptURL =
"https://script.google.com/macros/s/YOUR_SCRIPT_ID/exec";

// ------------------ LVGL CONFIG ------------------
#define LV_CONF_INCLUDE_SIMPLE
#include <lvgl.h>

// ------------------ HARDWARE ------------------
#include "Display_ST7789.h"
#include "Audio_PCM5101.h"
#include "RTC_PCF85063.h"
#include "Gyro_QMI8658.h"
#include "LVGL_Driver.h"
#include "PWR_Key.h"
#include "SD_Card.h"
#include "LVGL_Example.h"
#include "BAT_Driver.h"
#include "Wireless.h"

// ------------------ UI & SENSORS ------------------
#include "ui.h"
#include "ui_Home.h"
#include "ui_Secondary.h"
#include "ui_Final.h"
#include <Wire.h>
#include "DHT.h"
#include "DFRobot_AirQualitySensor.h"

// ---------- EXTERNAL SENSOR VARIABLES ----------
extern float g_temperature, g_humidity;
extern float g_pm1, g_pm25, g_pm10;
extern float g_aqi;
extern String g_category;
extern unsigned long g_lastSensorUpdate;

extern void initSensors();
extern void updateSensors();


// ---------------- TIME FUNCTIONS ----------------
String getTimeString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "--:--";
  char buffer[10];
  snprintf(buffer, sizeof(buffer), "%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);
  return String(buffer);
}

String getDateString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "--/--/----";
  char buffer[16];
  snprintf(buffer, sizeof(buffer), "%02d-%02d-%04d",
           timeinfo.tm_mday, timeinfo.tm_mon + 1, timeinfo.tm_year + 1900);
  return String(buffer);
}


/*****************************************************
 * GOOGLE SHEETS LOGGING
 *****************************************************/
void logToGoogle(float aqi, float pm1, float pm25, float pm10, float temp, float hum) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = String(googleScriptURL) +
                 "?aqi=" + aqi +
                 "&pm1=" + pm1 +
                 "&pm25=" + pm25 +
                 "&pm10=" + pm10 +
                 "&temp=" + temp +
                 "&hum=" + hum;

    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.print("📤 Google Sheets update: ");
      Serial.println(httpCode == 200 ? "✅ Success" : String("Error ") + httpCode);
    } else {
      Serial.println("❌ HTTP connection failed.");
    }
    http.end();
  } else {
    Serial.println("⚠️ WiFi not connected, cannot log to Sheets.");
  }
}


/*****************************************************
 * UI Data Updater
 *****************************************************/
void update_ui_data() {
  static char buf[64];

  // TIME + DATE
  String ts = getTimeString();
  String ds = getDateString();

  if (ui_TIME1) lv_label_set_text(ui_TIME1, ts.c_str());
  if (ui_DATA1) lv_label_set_text(ui_DATA1, ds.c_str());
  if (ui_TIME2) lv_label_set_text(ui_TIME2, ts.c_str());
  if (ui_DATE2) lv_label_set_text(ui_DATE2, ds.c_str());
  if (ui_TIME3) lv_label_set_text(ui_TIME3, ts.c_str());
  if (ui_DATE3) lv_label_set_text(ui_DATE3, ds.c_str());

  // HOME SCREEN
  if (ui_AQI_GUAGE && ui_AQI_DATA && ui_AQI_TEXT) {
    int aqi_int = (int)g_aqi;
    lv_arc_set_value(ui_AQI_GUAGE, aqi_int);
    snprintf(buf, sizeof(buf), "%d", aqi_int);
    lv_label_set_text(ui_AQI_DATA, buf);
    lv_label_set_text(ui_AQI_TEXT, g_category.c_str());
  }

  // SECONDARY SCREEN
  if (ui_TEMP_DATA && ui_HUMIDITY_DATA) {
    snprintf(buf, sizeof(buf), "%.1f °C", g_temperature);
    lv_label_set_text(ui_TEMP_DATA, buf);

    snprintf(buf, sizeof(buf), "%.1f %%", g_humidity);
    lv_label_set_text(ui_HUMIDITY_DATA, buf);
  }

  // FINAL SCREEN
  if (ui_PM1_DATA && ui_PM25_DATA && ui_PM10_DATA) {
    snprintf(buf, sizeof(buf), "%.1f", g_pm1);
    lv_label_set_text(ui_PM1_DATA, buf);

    snprintf(buf, sizeof(buf), "%.1f", g_pm25);
    lv_label_set_text(ui_PM25_DATA, buf);

    snprintf(buf, sizeof(buf), "%.1f", g_pm10);
    lv_label_set_text(ui_PM10_DATA, buf);
  }

  if (ui_PM1_BAR && ui_PM25_BAR && ui_PM10_BAR) {
    lv_bar_set_value(ui_PM1_BAR, (int)g_pm1, LV_ANIM_OFF);
    lv_bar_set_value(ui_PM25_BAR, (int)g_pm25, LV_ANIM_OFF);
    lv_bar_set_value(ui_PM10_BAR, (int)g_pm10, LV_ANIM_OFF);
  }


  /*****************************************************
   * 🔥 BLYNK UPDATE EVERY 10 SECONDS
   *****************************************************/
  static unsigned long lastBlynkUpdate = 0;

  if (millis() - lastBlynkUpdate > 10000) {  // 10 sec
    lastBlynkUpdate = millis();

    if (Blynk.connected()) {
      Blynk.virtualWrite(V3, g_temperature);
      Blynk.virtualWrite(V4, g_humidity);
      Blynk.virtualWrite(V0, g_pm25);
      Blynk.virtualWrite(V6, g_aqi);
      Blynk.virtualWrite(V1, g_pm10);
      Blynk.virtualWrite(V2, g_pm1);

      Serial.println("📡 Blynk update sent (every 10 sec)");
    }
  }


  /*****************************************************
   * Google Sheets update every 5 minutes
   *****************************************************/
  static unsigned long lastSheetsUpdate = 0;

  if (millis() - lastSheetsUpdate > 300000) { // 5 minutes
    lastSheetsUpdate = millis();
    logToGoogle(g_aqi, g_pm1, g_pm25, g_pm10, g_temperature, g_humidity);
  }
}


/*****************************************************
 * FreeRTOS Driver Task
 *****************************************************/
void DriverTask(void *parameter) {
  while (1) {
    PWR_Loop();
    BAT_Get_Volts();
    PCF85063_Loop();
    QMI8658_Loop();

    if (millis() - g_lastSensorUpdate > 5000) {
      updateSensors();
    }

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void Driver_Loop() {
  xTaskCreatePinnedToCore(
    DriverTask, "DriverTask", 8192,
    NULL, 3, NULL, 0
  );
}


/*****************************************************
 * SETUP
 *****************************************************/
void setup() {
  Serial.begin(115200);

  // WIFI
  Serial.println("🌐 Connecting to WiFi...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi connected!");


  // NON BLOCKING BLYNK
  Serial.println("🌐 Connecting to Blynk...");
  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect(5000);

  if (Blynk.connected()) Serial.println("✅ Blynk connected!");
  else Serial.println("❌ Blynk offline. UI running normally.");

  // INDIA TIME
  configTime(19800, 0, "pool.ntp.org", "time.nist.gov");
  delay(1500);

  // HARDWARE INIT
  Flash_test();
  PWR_Init();
  BAT_Init();
  I2C_Init();
  PCF85063_Init();
  QMI8658_Init();
  Backlight_Init();
  SD_Init();
  Audio_Init();
  LCD_Init();
  Lvgl_Init();

  // SENSORS
  initSensors();

  // RTOS DRIVERS
  Driver_Loop();

  // UI INIT
  ui_init();

  // UI UPDATE TIMER (1 sec)
  lv_timer_create([](lv_timer_t * timer){
    update_ui_data();
  }, 1000, NULL);

  Serial.println("✅ Setup complete. System running.");
}


/*****************************************************
 * MAIN LOOP
 *****************************************************/
void loop() {
  Blynk.run();
  Lvgl_Loop();
  vTaskDelay(pdMS_TO_TICKS(5));
}
