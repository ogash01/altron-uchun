/*
 * AHT20 + BMP280 SENSORS TEST
 * Harorat, Namlik va Bosim sensorlarini test qilish
 * 
 * PIN ULANISH:
 * SDA -> GPIO 19
 * SCL -> GPIO 18
 * VCC -> 3.3V
 * GND -> GND
 */

#include <Wire.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>

#define SENSOR_SDA 19
#define SENSOR_SCL 18

TwoWire I2C_Sensors = TwoWire(1);
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║   SENSOR TEST (AHT20 + BMP280)      ║");
  Serial.println("╚═══════════════════════════════════════╝\n");
  
  // I2C ni boshlash
  I2C_Sensors.begin(SENSOR_SDA, SENSOR_SCL);
  delay(100);
  
  // AHT20 ni tekshirish
  Serial.print("AHT20 sensorini tekshirish... ");
  if (!aht.begin(&I2C_Sensors)) {
    Serial.println("❌ TOPILMADI!");
    Serial.println("   Ulanishni tekshiring:");
    Serial.println("   - SDA -> GPIO 19");
    Serial.println("   - SCL -> GPIO 18");
    Serial.println("   - VCC -> 3.3V");
    Serial.println("   - GND -> GND");
  } else {
    Serial.println("✅ AHT20 topildi!");
  }
  
  delay(500);
  
  // BMP280 ni tekshirish
  Serial.print("BMP280 sensorini tekshirish... ");
  if (!bmp.begin(0x76, &I2C_Sensors)) {
    Serial.println("❌ 0x76 manzilida topilmadi!");
    Serial.print("   0x77 manzilini tekshirish... ");
    if (!bmp.begin(0x77, &I2C_Sensors)) {
      Serial.println("❌ 0x77 da ham topilmadi!");
      Serial.println("   Ulanishni tekshiring!");
    } else {
      Serial.println("✅ BMP280 topildi (0x77)!");
    }
  } else {
    Serial.println("✅ BMP280 topildi (0x76)!");
  }
  
  // BMP280 sozlamalari
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                  Adafruit_BMP280::SAMPLING_X2,
                  Adafruit_BMP280::SAMPLING_X16,
                  Adafruit_BMP280::FILTER_X16,
                  Adafruit_BMP280::STANDBY_MS_500);
  
  Serial.println("\n✅ Sensorlar tayyor! O'qish boshlanadi...\n");
  delay(2000);
}

void loop() {
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
  
  // AHT20 dan harorat va namlik o'qish
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp);
  
  float temperature = temp.temperature;
  float hum = humidity.relative_humidity;
  
  // BMP280 dan bosim o'qish
  float pressure = bmp.readPressure() / 100.0F;  // hPa ga o'zgartirish
  float altitude = bmp.readAltitude(1013.25);     // Dengiz sathidan balandlik
  
  // Natijalarni ko'rsatish
  Serial.println("📊 SENSOR MA'LUMOTLARI:");
  Serial.println();
  
  Serial.println("🌡️  HARORAT (AHT20):");
  Serial.print("   ");
  Serial.print(temperature, 1);
  Serial.println(" °C");
  
  Serial.println();
  Serial.println("💧 NAMLIK (AHT20):");
  Serial.print("   ");
  Serial.print(hum, 1);
  Serial.println(" %");
  
  Serial.println();
  Serial.println("🌤️  ATMOSFERA BOSIMI (BMP280):");
  Serial.print("   ");
  Serial.print(pressure, 0);
  Serial.println(" hPa");
  
  Serial.println();
  Serial.println("⛰️  BALANDLIK (BMP280):");
  Serial.print("   ");
  Serial.print(altitude, 0);
  Serial.println(" m");
  
  Serial.println();
  
  // Haroratga qarab xulosa
  Serial.print("💬 HOLAT: ");
  if (temperature > 30) {
    Serial.println("Issiq! 🥵");
  } else if (temperature > 25) {
    Serial.println("Iliq 😊");
  } else if (temperature > 20) {
    Serial.println("Qulay 👍");
  } else if (temperature > 15) {
    Serial.println("Salqin 🧥");
  } else {
    Serial.println("Sovuq 🥶");
  }
  
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
  
  delay(5000);  // 5 soniyada bir o'qish
}
