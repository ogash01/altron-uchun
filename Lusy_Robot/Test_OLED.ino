/*
 * OLED DISPLAY TEST
 * 1.3" IIC SH1106/SH1107 OLED ekranni test qilish
 * 
 * PIN ULANISH:
 * SDA -> GPIO 21
 * SCL -> GPIO 22
 * VCC -> 3.3V
 * GND -> GND
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_SDA 21
#define OLED_SCL 22

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("OLED Test boshlandi...");
  
  // I2C ni boshlash
  Wire.begin(OLED_SDA, OLED_SCL);
  
  // OLED ni ishga tushirish
  if (!display.begin(0x3C, true)) {
    Serial.println("❌ OLED topilmadi! Ulanishni tekshiring.");
    Serial.println("   Agar ishlamasa 0x3D manzilini sinab ko'ring.");
    while (1) {
      delay(1000);
    }
  }
  
  Serial.println("✅ OLED muvaffaqiyatli ishga tushdi!");
  
  // Ekranni tozalash
  display.clearDisplay();
  display.display();
  delay(500);
  
  // Test 1: Matn ko'rsatish
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(10, 10);
  display.println("LUSY");
  display.setTextSize(1);
  display.setCursor(10, 35);
  display.println("OLED ishlayapti!");
  display.display();
  
  Serial.println("✅ Matn ko'rsatildi");
  delay(3000);
  
  // Test 2: Ko'z chizish
  display.clearDisplay();
  
  // Chap ko'z
  display.fillCircle(35, 32, 15, SH110X_WHITE);
  display.fillCircle(35, 32, 8, SH110X_BLACK);
  
  // O'ng ko'z
  display.fillCircle(93, 32, 15, SH110X_WHITE);
  display.fillCircle(93, 32, 8, SH110X_BLACK);
  
  display.display();
  Serial.println("✅ Ko'zlar chizildi");
  delay(3000);
  
  // Test 3: Ko'z qisish animatsiyasi
  for (int i = 0; i < 5; i++) {
    // Ko'zlarni yum
    display.clearDisplay();
    display.drawLine(20, 32, 50, 32, SH110X_WHITE);
    display.drawLine(78, 32, 108, 32, SH110X_WHITE);
    display.display();
    delay(200);
    
    // Ko'zlarni och
    display.clearDisplay();
    display.fillCircle(35, 32, 15, SH110X_WHITE);
    display.fillCircle(35, 32, 8, SH110X_BLACK);
    display.fillCircle(93, 32, 15, SH110X_WHITE);
    display.fillCircle(93, 32, 8, SH110X_BLACK);
    display.display();
    delay(1000);
  }
  
  Serial.println("✅ Animatsiya tugadi");
  
  // Yakuniy xabar
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("OLED TEST");
  display.setCursor(10, 35);
  display.println("MUVAFFAQIYATLI!");
  display.display();
  
  Serial.println("\n🎉 OLED test yakunlandi!");
  Serial.println("📝 Agar hamma test o'tsa - OLED to'g'ri ishlayapti!");
}

void loop() {
  // Loop bo'sh - test faqat setup() da
}
