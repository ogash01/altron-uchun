/*
 * LUSY ROBOTCHA - ESP32 DevKit V1
 * Interactive robot with face expressions, touch control, and Telegram bot
 * 
 * PIN CONNECTIONS:
 * ================
 * OLED (1.3" IIC):  SDA=21, SCL=22
 * Touch Sensor:     Signal=4
 * Servo Motor:      Signal=15
 * Buzzer:           Positive=5
 * AHT20+BMP280:     SDA=19, SCL=18
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>
#include <time.h>

// ==================== PIN DEFINITIONS ====================
#define OLED_SDA 21
#define OLED_SCL 22
#define TOUCH_PIN 4
#define SERVO_PIN 15
#define BUZZER_PIN 5
#define SENSOR_SDA 19
#define SENSOR_SCL 18

// ==================== OLED SETUP ====================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ==================== WIFI & TELEGRAM ====================
const char* ssid = "Ogash";                    // WiFi nomingiz
const char* password = "12345678";             // WiFi parolingiz
#define BOT_TOKEN "8663428368:AAE1n7czujPuck-ezU7XwfsokWTAe9XIEYk"
WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

// ==================== SENSORS ====================
Servo headServo;
TwoWire I2C_Sensors = TwoWire(1);
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;

// ==================== VARIABLES ====================
unsigned long lastTouchTime = 0;
unsigned long touchStartTime = 0;
int touchCount = 0;
bool isTouching = false;
bool isHolding = false;
int currentExpression = 0;  // 0-14: turli yuz ifodalari
unsigned long lastBlinkTime = 0;
unsigned long lastCheckTime = 0;
bool eyesOpen = true;
int boredLevel = 0;  // zerikish darajasi

// Alarm settings
bool alarmEnabled = false;
int alarmHour = 7;
int alarmMinute = 0;
bool alarmTriggered = false;

// ==================== TIME SETUP ====================
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 18000;  // UTC+5 (O'zbekiston)
const int daylightOffset_sec = 0;

// ==================== 15 YUZ IFODALARI ====================
enum FaceExpression {
  HAPPY,          // 0
  SAD,            // 1
  ANGRY,          // 2
  SURPRISED,      // 3
  SLEEPY,         // 4
  LOVE,           // 5
  WINK,           // 6
  CONFUSED,       // 7
  EXCITED,        // 8
  BORED,          // 9
  CRYING,         // 10
  LAUGHING,       // 11
  NEUTRAL,        // 12
  SHY,            // 13
  THINKING        // 14
};

void setup() {
  Serial.begin(115200);
  
  // ==================== PIN MODES ====================
  pinMode(TOUCH_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  
  // ==================== OLED INIT ====================
  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(0x3C, true)) {
    Serial.println("OLED init failed!");
    while (1);
  }
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  display.display();
  
  // ==================== SERVO INIT ====================
  headServo.attach(SERVO_PIN);
  headServo.write(90);  // Markazga qo'yish
  
  // ==================== SENSORS INIT ====================
  I2C_Sensors.begin(SENSOR_SDA, SENSOR_SCL);
  
  Serial.print("AHT20 tekshirilmoqda... ");
  if (!aht.begin(&I2C_Sensors)) {
    Serial.println("AHT20 topilmadi!");
  } else {
    Serial.println("OK!");
  }
  
  Serial.print("BMP280 tekshirilmoqda... ");
  // BMP280 kutubxonasi yangi versiyada I2C ni boshqacha qabul qiladi
  unsigned bmpStatus = bmp.begin(0x76);
  if (!bmpStatus) {
    Serial.println("0x76 da topilmadi!");
    bmpStatus = bmp.begin(0x77);
    if (!bmpStatus) {
      Serial.println("0x77 da ham topilmadi!");
    } else {
      Serial.println("0x77 da topildi!");
    }
  } else {
    Serial.println("0x76 da topildi!");
  }
  
  if (bmpStatus) {
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16,
                    Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
  }
  
  // ==================== WIFI CONNECTION ====================
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("WiFi ulanmoqda...");
  display.display();
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi ulandi!");
    // SSL sertifikatni tekshirmaslik (soddaroq usul)
    secured_client.setInsecure();
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  } else {
    Serial.println("\nWiFi ulanmadi! Offline rejimda ishlaydi.");
  }
  
  delay(1000);
  drawFace(HAPPY);
}

void loop() {
  unsigned long currentTime = millis();
  
  // ==================== TELEGRAM BOT CHECK ====================
  if (WiFi.status() == WL_CONNECTED && currentTime - lastCheckTime > 1000) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    while (numNewMessages) {
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    lastCheckTime = currentTime;
  }
  
  // ==================== ALARM CHECK ====================
  checkAlarm();
  
  // ==================== TOUCH SENSOR CHECK ====================
  int touchValue = digitalRead(TOUCH_PIN);
  
  if (touchValue == HIGH && !isTouching) {
    // Touch boshlandi
    isTouching = true;
    touchStartTime = currentTime;
    touchCount++;
    
    if (touchCount > 1 && currentTime - lastTouchTime < 500) {
      // 2 marta tez bosish - Ob-havo
      showWeather();
      touchCount = 0;
    }
    
    lastTouchTime = currentTime;
    
  } else if (touchValue == HIGH && isTouching) {
    // Touch davom etmoqda
    if (currentTime - touchStartTime > 1000 && !isHolding) {
      // 1 soniya bosib turish - Erkalash
      isHolding = true;
      showLoveAndMove();
      touchCount = 0;
    }
    
  } else if (touchValue == LOW && isTouching) {
    // Touch tugadi
    isTouching = false;
    isHolding = false;
    
    if (alarmTriggered) {
      // Alarm o'chirish
      stopAlarm();
    } else if (currentTime - touchStartTime < 1000 && touchCount == 1) {
      // 1 marta bosish - Soat
      delay(500);  // 2-chi bosilishni kutamiz
      if (touchCount == 1) {
        showTime();
        touchCount = 0;
      }
    }
  }
  
  // Touch count reset
  if (currentTime - lastTouchTime > 1000) {
    touchCount = 0;
  }
  
  // ==================== IDLE ANIMATION ====================
  if (!isTouching && !alarmTriggered && currentTime - lastTouchTime > 5000) {
    animateIdle(currentTime);
  }
}

// ==================== YUZ IFODALARI ====================
void drawFace(int expression) {
  display.clearDisplay();
  
  switch (expression) {
    case HAPPY:
      drawEyes(30, 20, 68, 20, true, true);
      drawMouth(40, 45, 8, true);  // Kulib turgan
      break;
      
    case SAD:
      drawEyes(30, 20, 68, 20, true, true);
      drawMouth(40, 50, 8, false);  // Qayg'uli
      break;
      
    case ANGRY:
      // Jahl chiqish
      display.drawLine(25, 15, 40, 22, SH110X_WHITE);  // Chap qosh
      display.drawLine(88, 15, 73, 22, SH110X_WHITE);  // O'ng qosh
      drawEyes(30, 25, 68, 25, true, true);
      display.drawLine(45, 50, 73, 50, SH110X_WHITE);  // To'g'ri og'iz
      break;
      
    case SURPRISED:
      drawEyes(30, 20, 68, 20, true, true);
      display.drawCircle(56, 48, 8, SH110X_WHITE);  // Dumaloq og'iz
      break;
      
    case SLEEPY:
      // Uyqusirash
      display.drawLine(20, 25, 40, 25, SH110X_WHITE);  // Yopiq ko'z
      display.drawLine(73, 25, 93, 25, SH110X_WHITE);
      display.setCursor(40, 45);
      display.print("Zzz...");
      break;
      
    case LOVE:
      // Sevgi ko'zlari (yurak)
      display.fillTriangle(25, 25, 30, 15, 35, 25, SH110X_WHITE);
      display.fillTriangle(35, 25, 40, 15, 45, 25, SH110X_WHITE);
      display.fillTriangle(68, 25, 73, 15, 78, 25, SH110X_WHITE);
      display.fillTriangle(78, 25, 83, 15, 88, 25, SH110X_WHITE);
      drawMouth(40, 45, 10, true);
      break;
      
    case WINK:
      drawEyes(30, 20, 68, 20, true, false);  // Bir ko'z yumiq
      display.drawLine(73, 20, 93, 20, SH110X_WHITE);
      drawMouth(40, 45, 8, true);
      break;
      
    case CONFUSED:
      drawEyes(30, 20, 68, 20, true, true);
      display.drawLine(40, 48, 50, 52, SH110X_WHITE);  // Qiyshiq og'iz
      display.drawLine(50, 52, 65, 48, SH110X_WHITE);
      display.setCursor(90, 10);
      display.print("?");
      break;
      
    case EXCITED:
      // Hayajonli
      display.fillCircle(35, 20, 10, SH110X_WHITE);  // Katta ko'zlar
      display.fillCircle(78, 20, 10, SH110X_WHITE);
      display.fillCircle(35, 20, 5, SH110X_BLACK);
      display.fillCircle(78, 20, 5, SH110X_BLACK);
      display.fillCircle(56, 50, 10, SH110X_WHITE);  // Katta og'iz
      break;
      
    case BORED:
      drawEyes(30, 20, 68, 20, false, false);  // Yarim ochiq
      display.drawLine(45, 50, 68, 50, SH110X_WHITE);
      display.setCursor(10, 50);
      display.print("...");
      break;
      
    case CRYING:
      drawEyes(30, 20, 68, 20, true, true);
      drawMouth(40, 50, 8, false);
      display.drawLine(35, 30, 35, 40, SH110X_WHITE);  // Ko'z yoshi
      display.drawLine(78, 30, 78, 40, SH110X_WHITE);
      break;
      
    case LAUGHING:
      // Kulish
      display.drawLine(25, 20, 35, 25, SH110X_WHITE);
      display.drawLine(35, 25, 45, 20, SH110X_WHITE);
      display.drawLine(68, 20, 78, 25, SH110X_WHITE);
      display.drawLine(78, 25, 88, 20, SH110X_WHITE);
      display.fillCircle(56, 48, 12, SH110X_WHITE);  // Katta tabassum
      display.fillCircle(56, 45, 8, SH110X_BLACK);
      break;
      
    case NEUTRAL:
      drawEyes(30, 20, 68, 20, true, true);
      display.drawLine(45, 50, 68, 50, SH110X_WHITE);
      break;
      
    case SHY:
      drawEyes(30, 20, 68, 20, true, true);
      drawMouth(40, 48, 6, true);
      display.setCursor(10, 50);
      display.print("^_^");
      break;
      
    case THINKING:
      drawEyes(30, 20, 68, 20, true, true);
      display.drawCircle(56, 50, 5, SH110X_WHITE);
      display.setCursor(85, 5);
      display.setTextSize(2);
      display.print("?");
      display.setTextSize(1);
      break;
  }
  
  display.display();
  currentExpression = expression;
}

void drawEyes(int leftX, int leftY, int rightX, int rightY, bool leftOpen, bool rightOpen) {
  if (leftOpen) {
    display.fillCircle(leftX, leftY, 8, SH110X_WHITE);
    display.fillCircle(leftX, leftY, 4, SH110X_BLACK);
  } else {
    display.drawLine(leftX - 8, leftY, leftX + 8, leftY, SH110X_WHITE);
  }
  
  if (rightOpen) {
    display.fillCircle(rightX, rightY, 8, SH110X_WHITE);
    display.fillCircle(rightX, rightY, 4, SH110X_BLACK);
  } else {
    display.drawLine(rightX - 8, rightY, rightX + 8, rightY, SH110X_WHITE);
  }
}

void drawMouth(int x, int y, int radius, bool happy) {
  if (happy) {
    // Kulib turgan og'iz (yarim doira yuqoriga)
    for (int i = 0; i <= 180; i += 10) {
      float angle = i * 3.14159 / 180.0;
      int x1 = x + radius + radius * cos(angle);
      int y1 = y - radius * sin(angle);
      int x2 = x + radius + radius * cos((i + 10) * 3.14159 / 180.0);
      int y2 = y - radius * sin((i + 10) * 3.14159 / 180.0);
      display.drawLine(x1, y1, x2, y2, SH110X_WHITE);
    }
  } else {
    // Qayg'uli og'iz (yarim doira pastga)
    for (int i = 0; i <= 180; i += 10) {
      float angle = i * 3.14159 / 180.0;
      int x1 = x + radius + radius * cos(angle);
      int y1 = y + radius + radius * sin(angle);
      int x2 = x + radius + radius * cos((i + 10) * 3.14159 / 180.0);
      int y2 = y + radius + radius * sin((i + 10) * 3.14159 / 180.0);
      display.drawLine(x1, y1, x2, y2, SH110X_WHITE);
    }
  }
}

// ==================== ANIMATSIYALAR ====================
void animateIdle(unsigned long currentTime) {
  // Ko'z qisish animatsiyasi
  if (currentTime - lastBlinkTime > 3000) {
    blinkEyes();
    lastBlinkTime = currentTime;
    
    // Zerikish darajasini oshirish
    if (currentTime - lastTouchTime > 30000) {
      boredLevel++;
      if (boredLevel > 5) {
        drawFace(BORED);
      }
    } else {
      boredLevel = 0;
      if (currentExpression != HAPPY && currentExpression != NEUTRAL) {
        drawFace(NEUTRAL);
      }
    }
  }
}

void blinkEyes() {
  int savedExpression = currentExpression;
  
  // Ko'zlarni yum
  display.clearDisplay();
  drawEyes(30, 20, 68, 20, false, false);
  if (savedExpression == HAPPY) {
    drawMouth(40, 45, 8, true);
  } else {
    drawMouth(40, 45, 8, false);
  }
  display.display();
  delay(150);
  
  // Ko'zlarni och
  drawFace(savedExpression);
}

void showLoveAndMove() {
  drawFace(LOVE);
  
  // Boshni harakatlantirish (o'ngga va chapga)
  for (int i = 0; i < 2; i++) {
    headServo.write(110);  // 20° o'ngga
    delay(500);
    headServo.write(70);   // 20° chapga
    delay(500);
  }
  headServo.write(90);  // Markazga qaytarish
  
  delay(2000);
  drawFace(HAPPY);
}

void showTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    display.clearDisplay();
    display.setCursor(10, 20);
    display.setTextSize(1);
    display.println("Vaqt aniqlanmadi!");
    display.display();
    delay(3000);
    drawFace(currentExpression);
    return;
  }
  
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(10, 15);
  display.printf("%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);
  display.setTextSize(1);
  display.setCursor(10, 35);
  display.printf("%02d/%02d/%04d", 
                 timeinfo.tm_mday, 
                 timeinfo.tm_mon + 1, 
                 timeinfo.tm_year + 1900);
  
  // Kichik ko'zlar
  display.fillCircle(100, 50, 4, SH110X_WHITE);
  display.fillCircle(115, 50, 4, SH110X_WHITE);
  
  display.display();
  delay(3000);
  drawFace(currentExpression);
}

void showWeather() {
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp);
  float temperature = temp.temperature;
  float hum = humidity.relative_humidity;
  float pressure = bmp.readPressure() / 100.0F;  // hPa
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 5);
  display.println("OB-HAVO:");
  display.setCursor(0, 20);
  display.printf("Harorat: %.1fC", temperature);
  display.setCursor(0, 32);
  display.printf("Namlik: %.1f%%", hum);
  display.setCursor(0, 44);
  display.printf("Bosim: %.0fhPa", pressure);
  
  // Yuz ifodasi (haroratga qarab)
  int faceX = 100;
  int faceY = 25;
  if (temperature > 30) {
    display.fillCircle(faceX, faceY, 8, SH110X_WHITE);  // Issiq
    display.setTextSize(2);
    display.setCursor(95, 35);
    display.print(":)");
  } else if (temperature < 15) {
    display.fillCircle(faceX, faceY, 8, SH110X_WHITE);  // Sovuq
    display.setTextSize(2);
    display.setCursor(95, 35);
    display.print(":(");
  }
  display.setTextSize(1);
  
  display.display();
  delay(5000);
  drawFace(currentExpression);
}

// ==================== ALARM ====================
void checkAlarm() {
  if (!alarmEnabled || alarmTriggered) return;
  
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return;
  
  if (timeinfo.tm_hour == alarmHour && timeinfo.tm_min == alarmMinute) {
    triggerAlarm();
  }
}

void triggerAlarm() {
  alarmTriggered = true;
  drawFace(EXCITED);
  
  // Buzzer jiringlashi
  for (int i = 0; i < 10; i++) {
    tone(BUZZER_PIN, 1000, 200);
    delay(300);
    tone(BUZZER_PIN, 1500, 200);
    delay(300);
  }
}

void stopAlarm() {
  alarmTriggered = false;
  noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);
  drawFace(HAPPY);
}

// ==================== TELEGRAM BOT ====================
void handleNewMessages(int numNewMessages) {
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = bot.messages[i].chat_id;
    String text = bot.messages[i].text;
    String from_name = bot.messages[i].from_name;
    
    if (text == "/start") {
      String welcome = "Salom " + from_name + "! Men Lusy robotchaman! 🤖\n\n";
      welcome += "Buyruqlar:\n";
      welcome += "/face0 - /face14 - Yuz ifodasini o'zgartirish\n";
      welcome += "/alarm HH:MM - Budinlik o'rnatish\n";
      welcome += "/alarm_off - Budinlikni o'chirish\n";
      welcome += "/weather - Ob-havo\n";
      welcome += "/time - Vaqt\n";
      welcome += "/list - Barcha yuz ifodalari";
      bot.sendMessage(chat_id, welcome, "");
      
    } else if (text == "/list") {
      String faces = "Yuz ifodalari ro'yxati:\n\n";
      faces += "0 - HAPPY (Xursand)\n";
      faces += "1 - SAD (Qayg'uli)\n";
      faces += "2 - ANGRY (Jahldor)\n";
      faces += "3 - SURPRISED (Hayratda)\n";
      faces += "4 - SLEEPY (Uyqusirab)\n";
      faces += "5 - LOVE (Sevgi)\n";
      faces += "6 - WINK (Ko'z qisish)\n";
      faces += "7 - CONFUSED (Chalkash)\n";
      faces += "8 - EXCITED (Hayajonli)\n";
      faces += "9 - BORED (Zerikkan)\n";
      faces += "10 - CRYING (Yig'layapti)\n";
      faces += "11 - LAUGHING (Kulyapti)\n";
      faces += "12 - NEUTRAL (Oddiy)\n";
      faces += "13 - SHY (Uyatchan)\n";
      faces += "14 - THINKING (O'ylayapti)";
      bot.sendMessage(chat_id, faces, "");
      
    } else if (text.startsWith("/face")) {
      int faceNum = text.substring(5).toInt();
      if (faceNum >= 0 && faceNum <= 14) {
        drawFace(faceNum);
        bot.sendMessage(chat_id, "Yuz ifodasi o'zgartirildi! 😊", "");
      } else {
        bot.sendMessage(chat_id, "0-14 oralig'ida raqam kiriting!", "");
      }
      
    } else if (text.startsWith("/alarm ")) {
      String timeStr = text.substring(7);
      int colonPos = timeStr.indexOf(':');
      if (colonPos > 0) {
        alarmHour = timeStr.substring(0, colonPos).toInt();
        alarmMinute = timeStr.substring(colonPos + 1).toInt();
        alarmEnabled = true;
        String msg = "Budinlik o'rnatildi: " + String(alarmHour) + ":" + String(alarmMinute) + " ⏰";
        bot.sendMessage(chat_id, msg, "");
      } else {
        bot.sendMessage(chat_id, "Format: /alarm HH:MM", "");
      }
      
    } else if (text == "/alarm_off") {
      alarmEnabled = false;
      alarmTriggered = false;
      stopAlarm();
      bot.sendMessage(chat_id, "Budinlik o'chirildi ✅", "");
      
    } else if (text == "/weather") {
      showWeather();
      bot.sendMessage(chat_id, "Ob-havo ko'rsatildi! 🌤", "");
      
    } else if (text == "/time") {
      showTime();
      bot.sendMessage(chat_id, "Vaqt ko'rsatildi! 🕐", "");
    }
  }
}

// ==================== TONE FUNCTION for ESP32 ====================
// ESP32 Arduino Core 3.0+ uchun yangilangan tone funksiyasi
void tone(uint8_t pin, unsigned int frequency, unsigned long duration) {
  ledcAttach(pin, frequency, 8);
  ledcWriteTone(pin, frequency);
  delay(duration);
  ledcWriteTone(pin, 0);
}

void noTone(uint8_t pin) {
  ledcWriteTone(pin, 0);
  ledcDetach(pin);
}
