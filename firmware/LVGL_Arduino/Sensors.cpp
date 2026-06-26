#include "Sensors.h"

DHT dht(DHTPIN, DHTTYPE);
DFRobot_AirQualitySensor particle(&Wire, I2C_ADDR);

float g_temperature = 0;
float g_humidity = 0;
float g_pm1 = 0;
float g_pm25 = 0;
float g_pm10 = 0;
float g_aqi = 0;
String g_category = "Initializing...";

unsigned long g_lastSensorUpdate = 0;

// ---------- AQI CALCULATION ----------
float calculateAQI(float pm25) {
  float AQI, Clow, Chigh, Ilow, Ihigh;
  if (pm25 <= 12.0)      { Clow=0;    Chigh=12;   Ilow=0;   Ihigh=50; }
  else if (pm25 <= 35.4) { Clow=12.1; Chigh=35.4; Ilow=51;  Ihigh=100; }
  else if (pm25 <= 55.4) { Clow=35.5; Chigh=55.4; Ilow=101; Ihigh=150; }
  else if (pm25 <= 150.4){ Clow=55.5; Chigh=150.4;Ilow=151; Ihigh=200; }
  else if (pm25 <= 250.4){ Clow=150.5;Chigh=250.4;Ilow=201; Ihigh=300; }
  else                   { Clow=300.5;Chigh=500.4;Ilow=301; Ihigh=500; }
  AQI = ((Ihigh - Ilow) / (Chigh - Clow)) * (pm25 - Clow) + Ilow;
  return (AQI < 0) ? 0 : AQI;
}

// ---------- INITIALIZATION ----------
void initSensors() {
  dht.begin();
  Wire.begin(11, 10);
  Serial.println("Initializing sensors...");

  while (!particle.begin()) {
    Serial.println("❌ No PM sensor found! Retrying...");
    delay(1000);
  }
  Serial.println("✅ PM sensor connected!");
  updateSensors(); // First read
}

// ---------- SENSOR UPDATE ----------
void updateSensors() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (!isnan(h) && !isnan(t)) {
    g_humidity = h;
    g_temperature = t;
  }

  const int samples = 3;
  float pm1=0, pm25=0, pm10=0;
  for (int i=0; i<samples; i++) {
    pm1  += particle.gainParticleConcentration_ugm3(PARTICLE_PM1_0_STANDARD);
    pm25 += particle.gainParticleConcentration_ugm3(PARTICLE_PM2_5_STANDARD);
    pm10 += particle.gainParticleConcentration_ugm3(PARTICLE_PM10_STANDARD);
    delay(150);
  }

  g_pm1  = constrain(pm1/samples, 0, 999);
  g_pm25 = constrain(pm25/samples, 0, 999);
  g_pm10 = constrain(pm10/samples, 0, 999);
  g_aqi  = calculateAQI(g_pm25);

    // ---------- AQI Category ----------
  if (g_aqi <= 50) g_category = "Good";
  else if (g_aqi <= 100) g_category = "Moderate";
  else if (g_aqi <= 150) g_category = "Poor";
  else if (g_aqi <= 200) g_category = "Unhealthy";
  else if (g_aqi <= 300) g_category = "Hazardous";
  else g_category = "Deadly";


  g_lastSensorUpdate = millis();

  Serial.println("─────────────────────────────");
  Serial.printf("🌡 Temp: %.1f°C | 💧 Hum: %.1f%%\n", g_temperature, g_humidity);
  Serial.printf("🌫 PM1.0: %.1f | PM2.5: %.1f | PM10: %.1f\n", g_pm1, g_pm25, g_pm10);
  Serial.printf("📊 AQI: %.0f (%s)\n", g_aqi, g_category.c_str());

}
