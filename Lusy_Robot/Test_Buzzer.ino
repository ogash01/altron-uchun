/*
 * BUZZER TEST
 * Passive Buzzer ni test qilish
 * 
 * PIN ULANISH:
 * Positive (+) -> GPIO 5
 * Negative (-) -> GND
 */

#define BUZZER_PIN 5

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  
  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║       BUZZER TEST BOSHLANDI          ║");
  Serial.println("╚═══════════════════════════════════════╝\n");
  
  Serial.println("🔊 Buzzer testlari boshlanmoqda...\n");
  delay(1000);
}

void loop() {
  // Test 1: Oddiy ovoz
  Serial.println("🎵 Test 1: 1000 Hz - 1 soniya");
  tone(BUZZER_PIN, 1000, 1000);
  delay(1500);
  
  // Test 2: Yuqori ovoz
  Serial.println("🎵 Test 2: 2000 Hz - 500 ms");
  tone(BUZZER_PIN, 2000, 500);
  delay(1000);
  
  // Test 3: Past ovoz
  Serial.println("🎵 Test 3: 500 Hz - 500 ms");
  tone(BUZZER_PIN, 500, 500);
  delay(1000);
  
  // Test 4: Melodi (Do-Re-Mi)
  Serial.println("🎵 Test 4: Melodi");
  int melody[] = {262, 294, 330, 349, 392, 440, 494, 523};
  String notes[] = {"Do", "Re", "Mi", "Fa", "Sol", "La", "Si", "Do"};
  
  for (int i = 0; i < 8; i++) {
    Serial.print("   ♪ ");
    Serial.println(notes[i]);
    tone(BUZZER_PIN, melody[i], 300);
    delay(400);
  }
  
  delay(1000);
  
  // Test 5: Alarm ovozi (Lusy uchun)
  Serial.println("🎵 Test 5: Alarm ovozi (Lusy budilnik)");
  for (int i = 0; i < 5; i++) {
    tone(BUZZER_PIN, 1000, 200);
    delay(300);
    tone(BUZZER_PIN, 1500, 200);
    delay(300);
  }
  
  noTone(BUZZER_PIN);
  
  Serial.println("\n✅ Test tugadi! 3 soniyadan keyin qayta boshlanadi...\n");
  delay(3000);
}

// ESP32 uchun tone funksiyasi
void tone(uint8_t pin, unsigned int frequency, unsigned long duration) {
  ledcSetup(0, frequency, 8);
  ledcAttachPin(pin, 0);
  ledcWriteTone(0, frequency);
  delay(duration);
  ledcWriteTone(0, 0);
}

void noTone(uint8_t pin) {
  ledcWriteTone(0, 0);
  ledcDetachPin(pin);
}
