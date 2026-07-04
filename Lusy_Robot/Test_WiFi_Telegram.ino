/*
 * WIFI & TELEGRAM BOT TEST
 * WiFi ulanish va Telegram bot ishlashini test qilish
 * 
 * SOZLAMALAR:
 * WiFi: Ogash
 * Parol: 12345678
 * Bot Token: 8663428368:AAE1n7czujPuck-ezU7XwfsokWTAe9XIEYk
 */

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* ssid = "Ogash";
const char* password = "12345678";
#define BOT_TOKEN "8663428368:AAE1n7czujPuck-ezU7XwfsokWTAe9XIEYk"

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

unsigned long lastCheckTime = 0;
bool botReady = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║    WIFI & TELEGRAM BOT TEST          ║");
  Serial.println("╚═══════════════════════════════════════╝\n");
  
  // WiFi ga ulanish
  Serial.println("📡 WiFi ga ulanmoqda...");
  Serial.print("   SSID: ");
  Serial.println(ssid);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("✅ WiFi ulandi!");
    Serial.print("   IP manzil: ");
    Serial.println(WiFi.localIP());
    Serial.print("   Signal kuchi: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    
    // SSL sertifikatni o'chirish (soddaroq)
    secured_client.setInsecure();
    
    Serial.println("\n🤖 Telegram bot tekshirilmoqda...");
    Serial.println("   Botga /start yuboring: @YourBotUsername");
    Serial.println("   (Telegram da botingizni qidiring)\n");
    
    botReady = true;
    
  } else {
    Serial.println("❌ WiFi ulanmadi!");
    Serial.println("\n🔧 Tekshiring:");
    Serial.println("   1. WiFi nomi to'g'rimi? (Ogash)");
    Serial.println("   2. Parol to'g'rimi? (12345678)");
    Serial.println("   3. Router 2.4GHz bandida ishlaydimi?");
    Serial.println("   4. ESP32 routerga yaqinmi?");
  }
}

void loop() {
  if (!botReady) {
    Serial.println("❌ Bot tayyor emas. ESP32 ni qayta ishga tushiring.");
    delay(5000);
    return;
  }
  
  unsigned long currentTime = millis();
  
  if (currentTime - lastCheckTime > 2000) {
    Serial.println("📥 Yangi xabarlar tekshirilmoqda...");
    
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    
    if (numNewMessages > 0) {
      Serial.print("✅ ");
      Serial.print(numNewMessages);
      Serial.println(" ta yangi xabar topildi!\n");
      
      for (int i = 0; i < numNewMessages; i++) {
        String chat_id = bot.messages[i].chat_id;
        String text = bot.messages[i].text;
        String from_name = bot.messages[i].from_name;
        
        Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
        Serial.print("👤 Foydalanuvchi: ");
        Serial.println(from_name);
        Serial.print("💬 Xabar: ");
        Serial.println(text);
        Serial.print("🆔 Chat ID: ");
        Serial.println(chat_id);
        Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
        
        // Javob berish
        if (text == "/start") {
          String welcome = "✅ TELEGRAM BOT TEST MUVAFFAQIYATLI!\n\n";
          welcome += "Salom " + from_name + "! 👋\n";
          welcome += "Men Lusy robotchaman! 🤖\n\n";
          welcome += "Test buyruqlari:\n";
          welcome += "/test - Test xabari\n";
          welcome += "/status - WiFi holati\n";
          welcome += "/ping - Ping javob\n";
          
          bot.sendMessage(chat_id, welcome, "");
          Serial.println("📤 /start javob yuborildi!");
          
        } else if (text == "/test") {
          bot.sendMessage(chat_id, "✅ Test muvaffaqiyatli! Bot ishlayapti! 🎉", "");
          Serial.println("📤 /test javob yuborildi!");
          
        } else if (text == "/status") {
          String status = "📊 WiFi holati:\n\n";
          status += "Signal: " + String(WiFi.RSSI()) + " dBm\n";
          status += "IP: " + WiFi.localIP().toString() + "\n";
          status += "Ishlash vaqti: " + String(millis() / 1000) + " s";
          
          bot.sendMessage(chat_id, status, "");
          Serial.println("📤 /status javob yuborildi!");
          
        } else if (text == "/ping") {
          bot.sendMessage(chat_id, "🏓 Pong!", "");
          Serial.println("📤 /ping javob yuborildi!");
          
        } else {
          String reply = "Sizning xabaringiz: \"" + text + "\"\n";
          reply += "Men sizni eshitdim! ✅";
          bot.sendMessage(chat_id, reply, "");
          Serial.println("📤 Echo javob yuborildi!");
        }
      }
      
    } else {
      Serial.println("   Yangi xabar yo'q");
    }
    
    lastCheckTime = currentTime;
    Serial.println();
  }
}
