# 🤖 LUSY ROBOTCHA - O'RNATISH YO'RIQNOMASI

## 📋 Kerakli kutubxonalar

Arduino IDE da quyidagi kutubxonalarni o'rnatish kerak:

### 1️⃣ Library Manager orqali o'rnatish:
**Tools → Manage Libraries** ga o'ting va quyidagilarni qidiring:

```
1. ESP32 by Espressif Systems (Board Manager dan)
2. Adafruit GFX Library
3. Adafruit SH110X
4. ESP32Servo by Kevin Harrington
5. UniversalTelegramBot by Brian Lough
6. Adafruit AHTX0
7. Adafruit BMP280 Library
8. Adafruit Unified Sensor
```

### 2️⃣ ESP32 Board qo'shish:

1. **File → Preferences** ga o'ting
2. **Additional Board Manager URLs** ga quyidagini qo'shing:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. **Tools → Board → Board Manager** ga o'ting
4. **"ESP32"** ni qidiring va **"esp32 by Espressif Systems"** ni o'rnating
5. **Tools → Board → ESP32 Arduino** dan **"ESP32 Dev Module"** yoki **"DOIT ESP32 DEVKIT V1"** ni tanlang

---

## 🔧 Kod sozlamalari

### 1. WiFi sozlamalari:
```cpp
const char* ssid = "YOUR_WIFI_SSID";        // WiFi nomingizni kiriting
const char* password = "YOUR_WIFI_PASSWORD"; // WiFi parolingizni kiriting
```

### 2. Telegram Bot yaratish:

1. **Telegram** da **@BotFather** ni toping
2. `/newbot` buyrug'ini yuboring
3. Bot uchun nom kiriting (masalan: **Lusy Robot**)
4. Bot uchun username kiriting (masalan: **@LusyRobot123_bot**)
5. Sizga **TOKEN** beriladi, uni nusxalang
6. Kodda quyidagi qatorni o'zgartiring:
   ```cpp
   #define BOT_TOKEN "1234567890:ABCdefGHIjklMNOpqrsTUVwxyz"
   ```

### 3. Bot sozlamalari:
Bot yaratilgandan so'ng:
- `/setcommands` buyrug'ini @BotFather ga yuboring
- Botingizni tanlang
- Quyidagi buyruqlarni kiriting:
```
start - Botni ishga tushirish
list - Yuz ifodalari ro'yxati
face0 - Xursand yuz
face5 - Sevgi yuz
alarm - Budinlik o'rnatish (format: /alarm 07:30)
alarm_off - Budinlikni o'chirish
weather - Ob-havo ma'lumotlari
time - Hozirgi vaqt
```

---

## 📤 Kodini yuklash

1. **Arduino IDE** da `Lusy_Robot.ino` faylini oching
2. **Tools** menyusida quyidagilarni sozlang:
   - **Board**: "ESP32 Dev Module" yoki "DOIT ESP32 DEVKIT V1"
   - **Upload Speed**: 115200
   - **CPU Frequency**: 240MHz
   - **Flash Frequency**: 80MHz
   - **Flash Mode**: QIO
   - **Flash Size**: 4MB
   - **Partition Scheme**: Default 4MB
   - **Port**: ESP32 ulangan portni tanlang (masalan: COM3, /dev/ttyUSB0)

3. **Verify** (✓) tugmasini bosing - kodda xato yo'qligini tekshirish uchun
4. **Upload** (→) tugmasini bosing - kodini ESP32 ga yuklash uchun

---

## 🧪 Test qilish

### Touch sensor test:
- **1 marta bosish**: Soat ko'rsatiladi
- **1 soniya bosib turish**: Sevgi yuz va bosh harakati
- **2 marta tez bosish**: Ob-havo ma'lumotlari

### Telegram bot test:
1. Telegram da botingizni qidiring (username orqali)
2. `/start` buyrug'ini yuboring
3. `/list` bilan barcha yuz ifodalari ro'yxatini ko'ring
4. `/face0` dan `/face14` gacha turli yuz ifodalari sinab ko'ring
5. `/alarm 07:30` bilan budinlik o'rnating

### Alarm test:
1. `/alarm 07:30` buyrug'ini yuboring (yoki hozirgi vaqtdan 1-2 daqiqa keyin)
2. Belgilangan vaqt kelganda buzzer jiringlashi kerak
3. Touch sensorga tegib alarm o'chiring

---

## 🐛 Muammolarni hal qilish

### ❌ "OLED init failed!" xatosi:
- OLED ning SDA va SCL pinlari to'g'ri ulanganini tekshiring
- I2C manzilini tekshiring (ba'zi OLED lar 0x3D da bo'ladi)
- Kodda `0x3C` ni `0x3D` ga o'zgartiring:
  ```cpp
  if (!display.begin(0x3D, true)) {
  ```

### ❌ "AHT20 topilmadi!" yoki "BMP280 topilmadi!" xatosi:
- Sensor ulanishini tekshiring
- VCC va GND to'g'ri ulanganini tasdiqlang
- I2C manzillarini skanerlash uchun **I2C Scanner** dasturini ishlating

### ❌ WiFi ulanmaydi:
- SSID va parol to'g'ri kiritilganini tekshiring
- WiFi 2.4GHz bandida ishlashi kerak (5GHz qo'llab-quvvatlanmaydi)
- Serial Monitor da xato xabarlarini ko'ring

### ❌ Servo ishlamayapti:
- Servo uchun alohida 5V quvvat manbai ulang
- Signal pini GPIO15 ga ulanganini tekshiring
- GND pinlar umumiy bo'lishi kerak

### ❌ Telegram bot javob bermayapti:
- WiFi ulangan bo'lishi kerak
- Bot TOKEN to'g'ri kiritilganini tekshiring
- Serial Monitor da "WiFi ulandi!" xabarini kutib turing
- Bot @BotFather da to'g'ri yaratilganini tasdiqlang

---

## 📊 Serial Monitor

**Tools → Serial Monitor** ni oching va **115200 baud** tanlang.

Quyidagi xabarlarni ko'rishingiz kerak:
```
WiFi ulanmoqda...
.....
WiFi ulandi!
OLED initialized
Sensors ready
Bot started
```

---

## 🎨 Yuz ifodalari ro'yxati

| Kod      | Nom         | Tavsif                    |
|----------|-------------|---------------------------|
| /face0   | HAPPY       | Xursand, kulimsirab       |
| /face1   | SAD         | Qayg'uli                  |
| /face2   | ANGRY       | Jahl chiqgan              |
| /face3   | SURPRISED   | Hayratda                  |
| /face4   | SLEEPY      | Uyqusirayapti             |
| /face5   | LOVE        | Sevgi yurak ko'zlari      |
| /face6   | WINK        | Ko'z qisib                |
| /face7   | CONFUSED    | Chalkashib qolgan         |
| /face8   | EXCITED     | Hayajonli                 |
| /face9   | BORED       | Zerikkan                  |
| /face10  | CRYING      | Yig'layapti               |
| /face11  | LAUGHING    | Kulayapti                 |
| /face12  | NEUTRAL     | Oddiy yuz                 |
| /face13  | SHY         | Uyatchan                  |
| /face14  | THINKING    | O'ylayapti                |

---

## 🚀 Qo'shimcha imkoniyatlar

### Vaqt zonasini o'zgartirish:
```cpp
const long gmtOffset_sec = 18000;  // UTC+5 (O'zbekiston)
```

Boshqa vaqt zonalari:
- UTC+0: 0
- UTC+1: 3600
- UTC+3: 10800
- UTC+6: 21600

### Ko'z qisish vaqtini o'zgartirish:
```cpp
if (currentTime - lastBlinkTime > 3000) {  // 3000 = 3 soniya
```

### Zerikish vaqtini o'zgartirish:
```cpp
if (currentTime - lastTouchTime > 30000) {  // 30000 = 30 soniya
```

---

## 📸 Loyiha strukturasi

```
Lusy_Robot/
├── Lusy_Robot.ino          # Asosiy kod
├── ULANISH_SXEMASI.txt     # Pin ulanish diagrammasi
└── ORNATISH_YORIQNOMASI.md # Bu fayl
```

---

## 💡 Maslahatlar

1. **Quvvat**: Servo motor ko'p tok iste'mol qiladi, USB quvvati yetmasligi mumkin. Tashqi 5V adapter ulang.

2. **Touch Sensor**: Agar sensor juda sezgir yoki kam sezgir bo'lsa, sensor modulida trim rezistor orqali sozlash mumkin.

3. **OLED ekran**: Uzoq vaqt bir xil tasvir ko'rsatilsa ekran "burn-in" muammosiga duch kelishi mumkin. Screensaver qo'shish tavsiya etiladi.

4. **WiFi**: ESP32 faqat 2.4GHz WiFi ni qo'llab-quvvatlaydi, 5GHz ishlamas.

5. **Bot**: Bot public, ya'ni har kim ishlatishi mumkin. Faqat o'zingiz ishlatsangiz, kodga chat_id tekshiruvi qo'shing.

---

## 🤝 Yordam

Savollaringiz bo'lsa yoki muammo yuzaga kelsa:
1. Serial Monitor ni tekshiring
2. Pin ulanishlarini qayta ko'rib chiqing
3. Kutubxonalar to'g'ri o'rnatilganini tasdiqlang

**Omad tilayman! Lusy robotchangiz bilan zavqlaning! 🤖💚**
