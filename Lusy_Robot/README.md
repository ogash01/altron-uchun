# 🤖 LUSY ROBOTCHA

**ESP32 asosida interaktiv robotcha - yuz ifodalari, touch boshqaruvi va Telegram bot integratsiyasi bilan!**

---

## 📸 Loyiha Haqida

Lusy - bu ESP32 DevKit V1 asosida qurilgan interaktiv robotcha bo'lib, 15 xil yuz ifodasi, sensorlar va Telegram bot boshqaruvi bilan jihozlangan.

### ✨ Imkoniyatlar:

- 🎭 **15 xil yuz ifodasi** - OLED ekranda turli emotsiyalar
- 👆 **Touch boshqaruv** - 3 xil rejim (1 bosish, 1 son. ushlab turish, 2 marta tez)
- 🤖 **Telegram bot** - Masofadan boshqarish
- ⏰ **Budinlik** - Telegram orqali sozlanadi
- 🌡️ **Ob-havo sensori** - Harorat, namlik va bosim
- 🕐 **Real vaqt** - WiFi orqali avtomatik yangilanadi
- 🔊 **Buzzer** - Alarm va ovozli signallar
- 🎯 **Servo bosh** - ±20° harakat

---

## 📦 Kerakli Komponentlar

| # | Komponent | Miqdor | Izoh |
|---|-----------|--------|------|
| 1 | ESP32 DevKit V1 | 1 | Asosiy kontroler |
| 2 | 1.3" IIC OLED (SH1106/SH1107) | 1 | 128x64 piksel |
| 3 | Touch Sensor (Capacitive) | 1 | Teginish sensori |
| 4 | SG90 Servo Motor | 1 | Bosh harakati |
| 5 | Passive Buzzer | 1 | Ovozli signal |
| 6 | AHT20 + BMP280 | 1 | Harorat/Namlik/Bosim |
| 7 | Jumper Wires | ~ | Ulanish simlari |
| 8 | Breadboard | 1 | Montaj taxtasi |
| 9 | 5V Power Adapter | 1 | Servo uchun |

---

## 🗂️ Fayllar Strukturasi

```
📁 Lusy_Robot/
├── 🤖 Lusy_Robot.ino              # ASOSIY KOD (buni yuklang!)
├── 📘 README.md                   # Bu fayl
├── 🚀 BOSHLASH_YORIQNOMASI.md     # Tezkor boshlash (5 daqiqa!)
├── 🔧 ORNATISH_YORIQNOMASI.md     # To'liq o'rnatish yo'riqnomasi
├── 📱 TELEGRAM_BOT_SOZLASH.md     # Telegram bot qo'llanma
├── 📐 PIN_DIAGRAM.txt             # Pin ulanish diagrammasi
├── 🔌 ULANISH_SXEMASI.txt         # Batafsil ulanish sxemasi
│
└── 🧪 Test Dasturlari:
    ├── Test_OLED.ino              # OLED ekran test
    ├── Test_Touch_Sensor.ino      # Touch sensor test
    ├── Test_Servo.ino             # Servo motor test
    ├── Test_Buzzer.ino            # Buzzer test
    ├── Test_Sensors_AHT_BMP.ino   # Ob-havo sensorlari test
    └── Test_WiFi_Telegram.ino     # WiFi va Telegram test
```

---

## ⚡ TEZKOR BOSHLASH (5 DAQIQA!)

### 1️⃣ Kutubxonalarni o'rnating
Arduino IDE → `Tools → Manage Libraries`:
- Adafruit GFX Library
- Adafruit SH110X
- ESP32Servo
- UniversalTelegramBot
- Adafruit AHTX0
- Adafruit BMP280 Library

### 2️⃣ Ulanishlarni bajaring
```
OLED:        SDA→21, SCL→22
Touch:       OUT→4
Servo:       Signal→15
Buzzer:      (+)→5
AHT+BMP280:  SDA→19, SCL→18
```
📄 To'liq: **PIN_DIAGRAM.txt** ga qarang

### 3️⃣ Telegram bot yarating
1. @BotFather da `/newbot`
2. TOKEN ni oling
3. Kodda TOKEN ni kiriting

### 4️⃣ WiFi sozlang
```cpp
const char* ssid = "Sizning_WiFi";
const char* password = "Sizning_Parol";
```

### 5️⃣ Yuklang va ishga tushiring!
```
Arduino IDE → Upload → Serial Monitor (115200 baud)
```

📘 **Batafsil:** `BOSHLASH_YORIQNOMASI.md` ni o'qing!

---

## 🎮 Qanday Ishlatish?

### 👆 Touch Sensor Boshqaruvi:

| Harakat | Natija |
|---------|--------|
| **1 marta bosish** | 🕐 Soat ko'rsatadi |
| **1 soniya ushlab turish** | 😍 Erkalash rejimi (sevgi yuz + bosh harakat) |
| **2 marta tez bosish** | 🌤️ Ob-havo ma'lumotlari |
| **5 soniya kutish** | 👁️ Ko'z qisish animatsiyasi |
| **30+ soniya kutish** | 😑 Zerikish rejimi |

### 📱 Telegram Bot Buyruqlari:

```
/start         - Bot haqida ma'lumot
/list          - 15ta yuz ifodalari ro'yxati

/face0         - 😊 Xursand yuz
/face1         - 😢 Qayg'uli yuz
/face2         - 😠 Jahl chiqgan
/face3         - 😲 Hayratda
/face4         - 😴 Uyqusirayapti
/face5         - 😍 Sevgi yuz
/face6         - 😉 Ko'z qisib
/face7         - 😕 Chalkashgan
/face8         - 🤩 Hayajonli
/face9         - 😑 Zerikkan
/face10        - 😭 Yig'layapti
/face11        - 😂 Kulayapti
/face12        - 😐 Oddiy yuz
/face13        - 😊 Uyatchan
/face14        - 🤔 O'ylayapti

/alarm 07:30   - ⏰ Budinlik o'rnatish
/alarm_off     - 🔕 Budinlikni o'chirish
/weather       - 🌤️ Ob-havo ma'lumoti
/time          - 🕐 Hozirgi vaqt
```

### ⏰ Budinlik (Alarm) Ishlashi:

1. Telegram: `/alarm 07:30` yuboring
2. Belgilangan vaqt kelganda:
   - 🔊 Buzzer jiringlaydi
   - 🤩 Ekranda hayajonli yuz paydo bo'ladi
3. O'chirish: **Touch sensorga teging**

---

## 🔌 PIN Ulanishlari

### QISQACHA JADVAL:

```
┌──────────────────┬─────────────┐
│  KOMPONENT       │  ESP32 PIN  │
├──────────────────┼─────────────┤
│  OLED SDA        │   GPIO 21   │
│  OLED SCL        │   GPIO 22   │
│  Touch OUT       │   GPIO 4    │
│  Servo Signal    │   GPIO 15   │
│  Buzzer (+)      │   GPIO 5    │
│  AHT+BMP SDA     │   GPIO 19   │
│  AHT+BMP SCL     │   GPIO 18   │
└──────────────────┴─────────────┘

Barcha VCC → 3.3V (Servo: 5V)
Barcha GND → GND (umumiy!)
```

📄 **To'liq diagramma:** `PIN_DIAGRAM.txt` va `ULANISH_SXEMASI.txt`

---

## 🧪 Test Qilish

Har bir komponentni alohida test qiling:

1. **OLED:** `Test_OLED.ino` - Ekran ishlashini tekshirish
2. **Touch:** `Test_Touch_Sensor.ino` - Sensor sezgirligini test
3. **Servo:** `Test_Servo.ino` - Motor harakatini ko'rish
4. **Buzzer:** `Test_Buzzer.ino` - Ovoz chiqarishni sinash
5. **Sensorlar:** `Test_Sensors_AHT_BMP.ino` - Ob-havo o'qish
6. **WiFi/Bot:** `Test_WiFi_Telegram.ino` - Bot ulanishini test

---

## 🎨 15 Yuz Ifodasi

| # | Nom | Tavsif | Telegram |
|---|-----|--------|----------|
| 0 | HAPPY | Xursand 😊 | `/face0` |
| 1 | SAD | Qayg'uli 😢 | `/face1` |
| 2 | ANGRY | Jahl chiqgan 😠 | `/face2` |
| 3 | SURPRISED | Hayratda 😲 | `/face3` |
| 4 | SLEEPY | Uyqusirayapti 😴 | `/face4` |
| 5 | LOVE | Sevgi 😍 | `/face5` |
| 6 | WINK | Ko'z qisib 😉 | `/face6` |
| 7 | CONFUSED | Chalkashgan 😕 | `/face7` |
| 8 | EXCITED | Hayajonli 🤩 | `/face8` |
| 9 | BORED | Zerikkan 😑 | `/face9` |
| 10 | CRYING | Yig'layapti 😭 | `/face10` |
| 11 | LAUGHING | Kulayapti 😂 | `/face11` |
| 12 | NEUTRAL | Oddiy yuz 😐 | `/face12` |
| 13 | SHY | Uyatchan 😊 | `/face13` |
| 14 | THINKING | O'ylayapti 🤔 | `/face14` |

---

## ⚙️ Arduino IDE Sozlamalari

```
Board:           ESP32 Dev Module (yoki DOIT ESP32 DEVKIT V1)
Upload Speed:    115200
CPU Frequency:   240MHz
Flash Frequency: 80MHz
Flash Mode:      QIO
Flash Size:      4MB
Partition:       Default 4MB
Port:            ESP32 ulangan COM port
```

---

## 🐛 Muammolarni Hal Qilish

### ❌ OLED ko'rinmayapti
```
✅ I2C manzilini o'zgartiring: 0x3C → 0x3D
✅ Ulanishni tekshiring: SDA=21, SCL=22
```

### ❌ Servo qimirlamayapti
```
✅ 5V tashqi quvvat ulang
✅ GND umumiy bo'lishi kerak
✅ Signal pin: GPIO 15
```

### ❌ WiFi ulanmayapti
```
✅ SSID/parol to'g'rimi?
✅ 2.4GHz WiFi ishlatilganmi?
✅ ESP32 routerga yaqinmi?
```

### ❌ Bot javob bermayapti
```
✅ TOKEN to'g'ri kiritilganmi?
✅ WiFi ulandimi?
✅ /start yuborilganmi?
✅ Serial Monitor tekshiring
```

### ❌ Sensorlar o'qimayapti
```
✅ 3.3V ga ulanganmi?
✅ I2C pinlari to'g'rimi?
✅ Test dasturini ishlating
```

---

## 📚 Qo'shimcha Resurslar

- **Tezkor boshlash:** `BOSHLASH_YORIQNOMASI.md` - 5 daqiqada ishga tushirish
- **O'rnatish:** `ORNATISH_YORIQNOMASI.md` - To'liq yo'riqnoma
- **Telegram:** `TELEGRAM_BOT_SOZLASH.md` - Bot sozlash qo'llanma
- **Pinlar:** `PIN_DIAGRAM.txt` - Visual pin diagramma
- **Sxema:** `ULANISH_SXEMASI.txt` - Batafsil ulanish

---

## 💡 Qo'shimcha G'oyalar

Loyihani yanada yaxshilash uchun:

- [ ] Ultrasonic sensor (odamni sezish)
- [ ] RGB LED ko'zlar
- [ ] MP3 player modul (ovozli javoblar)
- [ ] Li-ion batareya (portativ qilish)
- [ ] Web interfeys (brauzerdan boshqarish)
- [ ] Yana 10ta yuz ifodasi
- [ ] Haroratga qarab avtomatik yuz o'zgarishi
- [ ] Telegram orqali foto yuborish (ESP32-CAM bilan)

---

## 📊 Texnik Xususiyatlar

| Parametr | Qiymat |
|----------|--------|
| Kontroler | ESP32 DevKit V1 |
| WiFi | 2.4GHz 802.11 b/g/n |
| Display | 128x64 OLED (I2C) |
| Yuz ifodalari | 15 ta |
| Servo harakat | ±20° |
| Sensorlar | Harorat, Namlik, Bosim |
| Quvvat | 5V USB / 5-12V VIN |
| Dasturlash | Arduino IDE / C++ |

---

## 🤝 Hissa Qo'shish

Loyihani yaxshilash g'oyalaringiz bo'lsa:
1. Yangi yuz ifodalari qo'shing
2. Qo'shimcha funksiyalar yarating
3. Kod optimizatsiyasini amalga oshiring
4. Hujjatlarni to'ldiring

---

## 📝 Litsenziya

Bu loyiha ochiq kodli va ta'lim maqsadida yaratilgan.
O'zgartirishingiz, rivojlantirishingiz va tarqatishingiz mumkin!

---

## 📞 Qo'llab-quvvatlash

Muammo yoki savol bo'lsa:
1. **Serial Monitor** ni tekshiring (115200 baud)
2. **Test dasturlari** ni ishlating
3. **Yo'riqnomalar** ni qayta o'qing
4. **Pin ulanishlar** ni tekshiring

---

## 🎊 Muvaffaqiyatli Ishlatish!

**Lusy robotcha bilan zavqlaning! 🤖💚**

---

*Yaratilgan sana: 2024*  
*Versiya: 1.0*  
*ESP32 + Arduino IDE*
