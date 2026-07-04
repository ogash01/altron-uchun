/*
 * SERVO MOTOR TEST
 * SG90 Servo motorni test qilish
 * 
 * PIN ULANISH:
 * Signal (Orange) -> GPIO 15
 * VCC (Red)       -> 5V (tashqi adapter tavsiya)
 * GND (Brown)     -> GND
 */

#include <ESP32Servo.h>

#define SERVO_PIN 15

Servo headServo;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║     SERVO MOTOR TEST BOSHLANDI       ║");
  Serial.println("╚═══════════════════════════════════════╝\n");
  
  // Servoni ulash
  headServo.attach(SERVO_PIN);
  
  Serial.println("✅ Servo ulandi (GPIO 15)");
  Serial.println("⚠️  Agar servo qimirlamasa:");
  Serial.println("   - 5V quvvat manbai ulangan bo'lishi kerak");
  Serial.println("   - GND pinlar umumiy bo'lishi kerak\n");
  
  // Markazga qo'yish
  Serial.println("📍 Markazga qo'yilmoqda (90°)...");
  headServo.write(90);
  delay(2000);
  
  Serial.println("✅ Tayyor! Testlar boshlanadi...\n");
}

void loop() {
  // Test 1: Chapga burilish
  Serial.println("⬅️  Chapga burilish (70°)...");
  headServo.write(70);
  delay(1000);
  
  // Test 2: Markazga qaytish
  Serial.println("📍 Markazga qaytish (90°)...");
  headServo.write(90);
  delay(1000);
  
  // Test 3: O'ngga burilish
  Serial.println("➡️  O'ngga burilish (110°)...");
  headServo.write(110);
  delay(1000);
  
  // Test 4: Markazga qaytish
  Serial.println("📍 Markazga qaytish (90°)...");
  headServo.write(90);
  delay(1000);
  
  // Test 5: Lusy erkalash harakati (20° chap/o'ng)
  Serial.println("\n💚 Lusy erkalash harakati:");
  for (int i = 0; i < 3; i++) {
    Serial.println("   ➡️  O'ngga...");
    headServo.write(110);  // 20° o'ngga
    delay(500);
    
    Serial.println("   ⬅️  Chapga...");
    headServo.write(70);   // 20° chapga
    delay(500);
  }
  
  Serial.println("   📍 Markazga...");
  headServo.write(90);
  delay(2000);
  
  Serial.println("\n🎉 Test tugadi! 5 soniyadan keyin qayta boshlanadi...\n");
  delay(5000);
}
