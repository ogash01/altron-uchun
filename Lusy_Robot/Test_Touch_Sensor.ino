/*
 * TOUCH SENSOR TEST
 * Capacitive Touch Sensor ni test qilish
 * 
 * PIN ULANISH:
 * OUT -> GPIO 4
 * VCC -> 3.3V
 * GND -> GND
 */

#define TOUCH_PIN 4

unsigned long lastTouchTime = 0;
unsigned long touchStartTime = 0;
int touchCount = 0;
bool isTouching = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  pinMode(TOUCH_PIN, INPUT);
  
  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║   TOUCH SENSOR TEST BOSHLANDI        ║");
  Serial.println("╚═══════════════════════════════════════╝");
  Serial.println("\n📝 Sensorga qo'lingizni yaqinlashtiring...\n");
}

void loop() {
  unsigned long currentTime = millis();
  int touchValue = digitalRead(TOUCH_PIN);
  
  if (touchValue == HIGH && !isTouching) {
    // Touch boshlandi
    isTouching = true;
    touchStartTime = currentTime;
    touchCount++;
    
    Serial.println("👆 Teginish aniqlandi!");
    Serial.print("   Vaqt: ");
    Serial.print(currentTime / 1000.0, 2);
    Serial.println(" s");
    
    lastTouchTime = currentTime;
    
  } else if (touchValue == HIGH && isTouching) {
    // Touch davom etmoqda
    unsigned long holdTime = currentTime - touchStartTime;
    
    if (holdTime > 1000 && holdTime < 1100) {
      Serial.println("⏱️  1 soniya bosib turildi! (Erkalash rejimi)");
    }
    
  } else if (touchValue == LOW && isTouching) {
    // Touch tugadi
    isTouching = false;
    unsigned long holdTime = currentTime - touchStartTime;
    
    Serial.print("✋ Teginish tugadi. Davomiyligi: ");
    Serial.print(holdTime);
    Serial.println(" ms");
    
    // 2 marta tez bosilishni tekshirish
    if (currentTime - lastTouchTime < 500 && touchCount >= 2) {
      Serial.println("⚡ 2 marta tez bosildi! (Ob-havo rejimi)");
      touchCount = 0;
    }
  }
  
  // Touch count reset
  if (currentTime - lastTouchTime > 1000) {
    if (touchCount > 0 && !isTouching) {
      if (touchCount == 1) {
        Serial.println("🕐 1 marta bosildi! (Soat rejimi)");
      }
      touchCount = 0;
    }
  }
  
  delay(10);
}
