# 🚀 LUSY ROBOTCHA - TEZKOR BOSHLASH YO'RIQNOMASI

## ⚡ 5 DAQIQADA ISHGA TUSHIRISH!

---

## 📦 1-QADAM: Kutubxonalarni o'rnatish (5 daqiqa)

### Arduino IDE ni oching va quyidagilarni o'rnating:

**A) ESP32 Board Manager:**
1. `File → Preferences`
2. **Additional Board Manager URLs** ga qo'shing:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. `Tools → Board → Board Manager`
4. "ESP32" ni qidiring va o'rnating

**B) Kutubxonalar (`Tools → Manage Libraries`):**
```
✓ Adafruit GFX Library
✓ Adafruit SH110X
✓ ESP32Servo
✓ UniversalTelegramBot
✓ Adafruit AHTX0
✓ Adafruit BMP280 Library
✓ Adafruit Unified Sensor
```

> **💡 Maslahat:** Har bir kutubxonani qidiruv qismiga yozib, birinchi natijani o'rnating!

---

## 🔌 2-QADAM: Ulanishlar (10 daqiqa)

### ANIQ PIN ULANISHLARI:

```
┌─────────────────────┬──────────────┐
│  KOMPONENT          │  ESP32 PIN   │
├─────────────────────┼──────────────┤
│  OLED SDA           │   GPIO 21    │
│  OLED SCL           │   GPIO 22    │
│  OLED VCC           │   3.3V       │
│  OLED GND           │   GND        │
├─────────────────────┼──────────────┤
│  Touch OUT          │   GPIO 4     │
│  Touch VCC          │   3.3V       │
│  Touch GND          │   GND        │
├─────────────────────┼──────────────┤
│  Servo Signal (🟠)  │   GPIO 15    │
│  Servo VCC (🔴)     │   5V         │
│  Servo GND (🟤)     │   GND        │
├─────────────────────┼──────────────┤
│  Buzzer (+)         │   GPIO 5     │
│  Buzzer (-)         │   GND        │
├─────────────────────┼──────────────┤
│  AHT+BMP SDA        │   GPIO 19    │
│  AHT+BMP SCL        │   GPIO 18    │
│  AHT+BMP VCC        │   3.3V       │
│  AHT+BMP GND        │   GND        │
└─────────────────────┴──────────────┘
```

⚠️ **MUHIM:** Barcha GND larni bitta umumiy GND ga ulang!

---

## 🧪 3-QADAM: Testlar (har biri 2 daqiqa)

### Har bir komponentni alohida test qiling:

**1️⃣ OLED Test:**
```
Test_OLED.ino faylini yuklang
Serial Monitor da "✅ OLED ishlayapti!" ko'rishing kerak
```

**2️⃣ Touch Sensor Test:**
```
Test_Touch_Sensor.ino faylini yuklang
Sensorga qo'l tekkizganda "👆 Teginish aniqlandi!" ko'rining
```

**3️⃣ Servo Test:**
```
Test_Servo.ino faylini yuklang
Servo o'ngga-chapga harakatlanishi kerak
⚠️ Agar qimirlamasa - 5V quvvat ulang!
```

**4️⃣ Buzzer Test:**
```
Test_Buzzer.ino faylini yuklang
Melodi eshitilishi kerak 🎵
```

**5️⃣ Sensorlar Test:**
```
Test_Sensors_AHT_BMP.ino faylini yuklang
Harorat, namlik va bosim ko'rsatiladi
```

**6️⃣ WiFi & Telegram Test:**
```
Test_WiFi_Telegram.ino faylini yuklang
1. Serial Monitor da "✅ WiFi ulandi!" ko'ring
2. Telegram da botingizni qidiring
3. /start yuboring
4. Bot javob berishi kerak! 🎉
```

---

## 🤖 4-QADAM: Telegram Bot sozlash (3 daqiqa)

### A) Bot yaratish:
1. Telegram da `@BotFather` ni toping
2. `/newbot` buyrug'ini yuboring
3. Bot nomi: **Lusy Robot**
4. Username: **LusyRobot123_bot** (yoki boshqa noyob nom)
5. **TOKEN** ni nusxalang!

### B) Bot buyruqlarini sozlash:
```
@BotFather ga: /setcommands

Keyin quyidagini yuboring:

start - Botni ishga tushirish
list - Barcha yuz ifodalari
face0 - Xursand yuz 😊
face5 - Sevgi yuz 😍
alarm - Budinlik (masalan: /alarm 07:30)
alarm_off - Budinlikni o'chirish
weather - Ob-havo ma'lumotlari
time - Hozirgi vaqt
```

---

## 🎮 5-QADAM: Asosiy kodini yuklash (2 daqiqa)

### Lusy_Robot.ino faylini oching:

**A) Board sozlamalari:**
```
Tools → Board → ESP32 Dev Module
Tools → Upload Speed → 115200
Tools → CPU Frequency → 240MHz
Tools → Port → (ESP32 ulangan port)
```

**B) Kodda allaqachon sozlangan:**
```cpp
✅ WiFi: Ogash
✅ Parol: 12345678
✅ Bot Token: 8663428368:AAE1n7czujPuck-ezU7XwfsokWTAe9XIEYk
```

**C) Upload qiling!**
```
1. Verify (✓) tugmasini bosing
2. Upload (→) tugmasini bosing
3. Serial Monitor ni oching (115200 baud)
```

---

## 🎉 6-QADAM: Ishlatish!

### Touch sensor:

| Harakat              | Natija                        |
|----------------------|-------------------------------|
| **1 marta bosish**   | 🕐 Soat ko'rsatadi           |
| **1 son. bosish**    | 😍 Erkalash (bosh harakat)   |
| **2 marta tez**      | 🌤️ Ob-havo ma'lumotlari     |
| **5 son. kutish**    | 👀 Ko'z qisadi (animatsiya)  |
| **30+ son. kutish**  | 😑 Zerikish (bored mode)     |

### Telegram bot:

```
/start         - Ma'lumot olish
/list          - 15ta yuz ro'yxati
/face0         - Xursand yuz 😊
/face5         - Sevgi yuz 😍
/face11        - Kulyapti 😂
/alarm 07:30   - Budinlik o'rnatish
/alarm_off     - Budinlikni o'chirish
/weather       - Ob-havo
/time          - Soat
```

### Budinlik (Alarm):

1. Telegram: `/alarm 07:30` yuboring
2. Belgilangan vaqtda buzzer jiringlaydi 🔊
3. O'chirish: Touch sensorga teging!

---

## ❗ Tezkor Muammolar va Yechimlar

### ❌ OLED ishlamayapti
```
✅ 0x3C manzilini 0x3D ga o'zgartiring:
   display.begin(0x3D, true)
```

### ❌ Servo qimirlamayapti
```
✅ Tashqi 5V adapter ulang
✅ GND pinlar umumiy bo'lishi kerak
```

### ❌ WiFi ulanmayapti
```
✅ SSID va parol to'g'rimi?
✅ Router 2.4GHz rejimidami?
✅ ESP32 yaqinmi?
```

### ❌ Bot javob bermayapti
```
✅ TOKEN to'g'rimi?
✅ WiFi ulandimi?
✅ Botga /start yuborilganmi?
```

### ❌ Sensorlar o'qimayapti
```
✅ 3.3V ga ulanganmi? (5V emas!)
✅ SDA/SCL to'g'ri pinlardami?
✅ I2C Scanner ishlatib tekshiring
```

---

## 📊 Serial Monitor da ko'rish kerak:

```
WiFi ulanmoqda...
.....
WiFi ulandi!
IP: 192.168.x.x
OLED initialized
Sensors ready
Bot started
```

✅ Agar bularni ko'rsangiz - **HAMMASI TAYYOR!** 🎉

---

## 💡 Foydali Maslahatlar

1. **Quvvat:** USB yetmasligi mumkin, tashqi 5V adapter ulang
2. **Test:** Avval har bir komponentni alohida test qiling
3. **Serial Monitor:** Doim ochib turing, muammolarni tezroq topish uchun
4. **Telegram:** Bot public, har kim ishlatishi mumkin
5. **Kod:** Xatolik bo'lsa Serial Monitor ni o'qing!

---

## 🔥 Keyingi Qadamlar

- [ ] Yana 15ta yuz ifodasi qo'shish
- [ ] Ovozli javob (DFPlayer Mini)
- [ ] Ultrasonic sensor (odamni sezish)
- [ ] RGB LED ko'zlar
- [ ] Batareya quvvat
- [ ] Web interfeys qo'shish

---

## 📞 Yordam Kerakmi?

1. Serial Monitor da xatolarni o'qing
2. Test fayllarini ishga tushiring
3. PIN_DIAGRAM.txt ni qayta ko'rib chiqing
4. TELEGRAM_BOT_SOZLASH.md ni o'qing

---

**🎊 LUSY BILAN ZAVQLANING! 🤖💚**

*Savol yoki muammo bo'lsa - Serial Monitor ni tekshiring!*
