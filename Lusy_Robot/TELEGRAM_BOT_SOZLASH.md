# 📱 TELEGRAM BOT SOZLASH - BATAFSIL YO'RIQNOMA

## 🤖 1. Bot yaratish

### Telegram da BotFather ni topish:
1. Telegram ilovasini oching
2. Qidiruv qismiga `@BotFather` deb yozing
3. **Tasdiqlangan** (ko'k galochka ✓) BotFather ni tanlang
4. **START** tugmasini bosing

### Bot yaratish bosqichlari:

#### **A) Yangi bot yaratish**
```
Sizning xabaringiz: /newbot

BotFather javobi:
"Alright, a new bot. How are we going to call it? 
Please choose a name for your bot."
```

#### **B) Bot nomini kiriting**
```
Sizning xabaringiz: Lusy Robot

BotFather javobi:
"Good. Now let's choose a username for your bot. 
It must end in `bot`. Like this, for example: TetrisBot or tetris_bot."
```

#### **C) Bot username ni kiriting**
```
Sizning xabaringiz: LusyRobot123_bot

⚠️ QOIDALAR:
- "_bot" yoki "Bot" bilan tugashi SHART
- Faqat harflar, raqamlar va pastki chiziq (_)
- Kamida 5 ta belgi
- Bu username umuman Telegram da noyob bo'lishi kerak

✅ To'g'ri misollar:
   - lusy_robot_bot
   - MyLusyBot
   - LusyHelper_bot
   
❌ Noto'g'ri misollar:
   - lusy (bot bilan tugamagan)
   - lusy-robot-bot (defis ishlatilgan)
   - LusyBot (agar band bo'lsa)
```

#### **D) TOKEN olish**
```
BotFather javobi:
"Done! Congratulations on your new bot. You will find it at 
t.me/LusyRobot123_bot. You can now add a description...

Use this token to access the HTTP API:
1234567890:ABCdefGHIjklMNOpqrsTUVwxyz12345678

For a description of the Bot API, see this page: 
https://core.telegram.org/bots/api"
```

**🔑 Bu TOKEN ni nusxalang va XAVFSIZ saqlang!**

---

## 🛠️ 2. Bot sozlamalarini o'zgartirish

### Bot uchun tavsif qo'shish:
```
/setdescription
→ Botingizni tanlang
→ Tavsif yozing:

"Men Lusy - ESP32 asosida qurilgan interaktiv robotchaman! 
Men yuz ifodalari bilan muloqot qilaman, ob-havo haqida 
ma'lumot beraman va sizning budinligingizman!"
```

### Bot haqida qisqa ma'lumot:
```
/setabouttext
→ Botingizni tanlang
→ Qisqa matn yozing:

"🤖 Lusy Robot - ESP32 powered interactive robot with face expressions"
```

### Bot uchun rasm qo'shish:
```
/setuserpic
→ Botingizni tanlang
→ Rasm yuklang (512x512 px tavsiya etiladi)
```

### Bot buyruqlarini sozlash:
```
/setcommands
→ Botingizni tanlang
→ Quyidagi formatda buyruqlar ro'yxatini yuboring:
```

**Nusxalang va yuboring:**
```
start - Botni ishga tushirish va ma'lumot
list - Barcha yuz ifodalari ro'yxati
face0 - Xursand yuz 😊
face1 - Qayg'uli yuz 😢
face2 - Jahl chiqqan yuz 😠
face3 - Hayratda qolgan yuz 😲
face4 - Uyqusirayapti 😴
face5 - Sevgi yuz 😍
face6 - Ko'z qisib 😉
face7 - Chalkashgan 😕
face8 - Hayajonli 🤩
face9 - Zerikkan 😑
face10 - Yig'layapti 😭
face11 - Kulayapti 😂
face12 - Oddiy yuz 😐
face13 - Uyatchan 😊
face14 - O'ylayapti 🤔
alarm - Budinlik o'rnatish (masalan: /alarm 07:30)
alarm_off - Budinlikni o'chirish
weather - Ob-havo ma'lumotlarini ko'rsatish
time - Hozirgi vaqtni ko'rsatish
```

---

## 💻 3. Kodga TOKEN ni qo'yish

### Arduino IDE da:

1. `Lusy_Robot.ino` faylini oching

2. Quyidagi qatorni toping:
```cpp
#define BOT_TOKEN "YOUR_BOT_TOKEN"
```

3. `YOUR_BOT_TOKEN` ni o'z TOKEN ingiz bilan almashtiring:
```cpp
#define BOT_TOKEN "1234567890:ABCdefGHIjklMNOpqrsTUVwxyz12345678"
```

4. WiFi ma'lumotlarini ham kiriting:
```cpp
const char* ssid = "Mening_WiFi";
const char* password = "MeningParolim123";
```

5. Verify va Upload qiling! ✅

---

## 🧪 4. Bot ishlashini test qilish

### A) Serial Monitor orqali:

1. **Tools → Serial Monitor** ni oching (115200 baud)
2. Quyidagi xabarlarni kutib turing:

```
WiFi ulanmoqda...
.....
WiFi ulandi!
Bot started
```

✅ Agar bu xabarlarni ko'rsangiz - bot tayyor!

### B) Telegram orqali:

1. **Telegram** ni oching
2. Qidiruv qismiga botingizning **username** ini yozing (masalan: `@LusyRobot123_bot`)
3. **START** tugmasini bosing

**Kutilgan javob:**
```
Salom [Sizning ismingiz]! Men Lusy robotchaman! 🤖

Buyruqlar:
/face0 - /face14 - Yuz ifodasini o'zgartirish
/alarm HH:MM - Budinlik o'rnatish
/alarm_off - Budinlikni o'chirish
/weather - Ob-havo
/time - Vaqt
/list - Barcha yuz ifodalari
```

4. Turli buyruqlarni sinab ko'ring:

```
/list     → Barcha yuz ro'yxatini ko'rsatadi
/face5    → Sevgi yuz ko'rsatadi
/time     → Hozirgi vaqtni ekranda ko'rsatadi
/weather  → Ob-havo ma'lumotlari
/alarm 14:30  → 14:30 ga budinlik o'rnatadi
```

---

## 🔐 5. Bot xavfsizligini ta'minlash

### A) Faqat o'zingiz uchun (Private):

Agar botni faqat siz ishlatasangiz, kodga chat_id filtri qo'shing:

1. Avval o'z chat_id ingizni bilib oling:
   - Botga `/start` yuboring
   - Serial Monitor da ko'ring: `Chat ID: 123456789`

2. Kodga qo'shing:
```cpp
void handleNewMessages(int numNewMessages) {
  String authorized_chat_id = "123456789";  // O'z chat_id ingiz
  
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = bot.messages[i].chat_id;
    
    // Faqat ruxsat etilgan foydalanuvchi
    if (chat_id != authorized_chat_id) {
      bot.sendMessage(chat_id, "Sizda ruxsat yo'q! ⛔", "");
      continue;
    }
    
    String text = bot.messages[i].text;
    // ... qolgan kod
  }
}
```

### B) Bir nechta foydalanuvchi uchun:

```cpp
String authorized_users[] = {"123456789", "987654321", "555555555"};
int num_authorized = 3;

bool isAuthorized(String chat_id) {
  for (int i = 0; i < num_authorized; i++) {
    if (chat_id == authorized_users[i]) {
      return true;
    }
  }
  return false;
}

void handleNewMessages(int numNewMessages) {
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = bot.messages[i].chat_id;
    
    if (!isAuthorized(chat_id)) {
      bot.sendMessage(chat_id, "Sizda ruxsat yo'q! ⛔", "");
      continue;
    }
    
    // ... qolgan kod
  }
}
```

---

## 📊 6. Bot statistikasini ko'rish

@BotFather orqali:
```
/mybots
→ Botingizni tanlang
→ Bot Settings
→ Statistics
```

Bu yerda ko'rishingiz mumkin:
- Foydalanuvchilar soni
- Yuborilgan xabarlar
- Faollik grafigi

---

## 🐛 7. Muammolarni hal qilish

### ❌ "Bot javob bermayapti"

**1-sabab: WiFi ulanmagan**
```
✅ Yechim:
- Serial Monitor ni tekshiring
- SSID va parol to'g'ri kiritilganini tasdiqlang
- Router 2.4GHz rejimda ekanini tekshiring
```

**2-sabab: TOKEN noto'g'ri**
```
✅ Yechim:
- TOKEN ni BotFather dan qayta nusxalang
- Qo'shimcha bo'shliqlar yo'qligini tekshiring
- Qo'shtirnoqlar ichida ekanini tasdiqlang
```

**3-sabab: Xavfsizlik sertifikat muammosi**
```
✅ Yechim:
Kodda quyidagi qator borligini tekshiring:
secured_client.setCACert(TELEGRAM_CERTIFICATE_ROOT);

Yoki soddaroq variant (kam xavfsiz):
secured_client.setInsecure();
```

### ❌ "429 Too Many Requests" xatosi

```
✅ Yechim:
Bot chastotasini kamaytiring:
- getUpdates intervalini oshiring (1000 ms → 2000 ms)
- Bir vaqtda ko'p xabar yubormaslik
```

### ❌ "Chat not found" xatosi

```
✅ Yechim:
- Avval botga /start yuboring
- Keyin ESP32 ni qayta ishga tushiring
```

---

## 🎯 8. Bot buyruqlari to'liq ro'yxati

### Asosiy buyruqlar:

| Buyruq       | Tavsif                                  | Misol                |
|--------------|----------------------------------------|----------------------|
| `/start`     | Bot haqida ma'lumot                    | `/start`             |
| `/list`      | Barcha yuz ifodalari                   | `/list`              |
| `/face0-14`  | Yuz ifodasini o'zgartirish             | `/face5`             |
| `/alarm`     | Budinlik o'rnatish                     | `/alarm 07:30`       |
| `/alarm_off` | Budinlikni o'chirish                   | `/alarm_off`         |
| `/weather`   | Ob-havo ma'lumotlari                   | `/weather`           |
| `/time`      | Hozirgi vaqt                           | `/time`              |

### Qo'shimcha buyruqlar (o'zingiz qo'shishingiz mumkin):

```cpp
else if (text == "/status") {
  String status = "📊 Status:\n";
  status += "WiFi: " + String(WiFi.RSSI()) + " dBm\n";
  status += "Uptime: " + String(millis()/1000) + " s\n";
  status += "Expression: " + String(currentExpression) + "\n";
  bot.sendMessage(chat_id, status, "");
}

else if (text == "/help") {
  String help = "ℹ️ Yordam:\n\n";
  help += "Touch sensor:\n";
  help += "• 1 marta - Vaqt\n";
  help += "• 1 son. bosish - Erkalash\n";
  help += "• 2 marta tez - Ob-havo\n\n";
  help += "Telegram buyruqlar:\n";
  help += "/face0-14 - Yuz ifodasi\n";
  help += "/alarm HH:MM - Budinlik\n";
  bot.sendMessage(chat_id, help, "");
}
```

---

## 💡 9. Foydali maslahatlar

### 🔥 Bot ishlashini yaxshilash:

1. **Keyboard qo'shish:**
```cpp
String keyboardJson = "[[\"/face0\",\"/face5\",\"/face11\"],[\"/time\",\"/weather\"],[\"/alarm_off\"]]";
bot.sendMessageWithReplyKeyboard(chat_id, "Tanlang:", "", keyboardJson, true);
```

2. **Emoji qo'shish:**
```cpp
bot.sendMessage(chat_id, "Yuz o'zgartirildi! 😊✨", "");
```

3. **Inline tugmalar:**
```cpp
String keyboard = "[[{ \"text\" : \"😊 Happy\", \"callback_data\" : \"/face0\" },";
keyboard += "{ \"text\" : \"😍 Love\", \"callback_data\" : \"/face5\" }]]";
bot.sendMessageWithInlineKeyboard(chat_id, "Yuz tanlang:", "", keyboard);
```

---

## 📱 10. Bot ni nashr qilish

### Bot ni ommaviy qilish:

1. **BotFather** ga o'ting
2. `/setprivacy` buyrug'ini yuboring
3. Botingizni tanlang
4. **Disable** ni tanlang (guruhlar uchun)

### Bot ni topish uchun:

```
/setabouttext - Bot haqida ma'lumot
/setdescription - To'liq tavsif
/setuserpic - Profil rasmi
```

---

## 🎓 Qo'shimcha resurslar

- **Telegram Bot API**: https://core.telegram.org/bots/api
- **UniversalTelegramBot kutubxonasi**: https://github.com/witnessmenow/Universal-Arduino-Telegram-Bot
- **BotFather buyruqlari**: @BotFather da `/help`

---

**Omad tilayman! Bot bilan ishlash juda qiziqarli! 🤖💬**
