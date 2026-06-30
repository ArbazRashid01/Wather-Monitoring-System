# 🌦️ Smart Weather Monitoring System (ESP32)

A cheap, beginner-friendly weather station that measures **Temperature**, **Humidity**,
and detects **Rain**. Readings show on the Serial Monitor, a phone web page, and an
optional small OLED screen.

---

## 🛒 What to Buy (Shopping List)

| # | Part | Why | Approx. Price (₹) |
|---|------|-----|-------------------|
| 1 | **ESP32 DevKit V1** (38-pin) | The brain + built-in WiFi | 350–450 |
| 2 | **DHT11** sensor (module, 3-pin) | Temperature + Humidity | 60–90 |
| 3 | **Rain sensor module** (FC-37 / YL-83) — comes with a raindrop board + small comparator board | Detects rain | 50–80 |
| 4 | **Breadboard** (half-size) | Connect without soldering | 60–80 |
| 5 | **Male-to-female jumper wires** (pack of 40) | Wiring | 50–70 |
| 6 | **Micro-USB cable** (data cable, not charge-only) | Upload code + power | 50 (or reuse one) |
| 7 | *(Optional)* **0.96" OLED display SSD1306 (I2C)** | Shows readings without phone | 130–180 |

**Total: roughly ₹650–₹900** (under ₹1000 even with the optional display).

> 💡 Tip: Buy DHT11 (cheapest). If you want better accuracy, get **DHT22** instead and
> change one line in the code (`DHT11` → `DHT22`).

---

## 🔌 Wiring / Circuit

All sensors use **3V3** and **GND**. Connect data pins as below:

```
        ESP32                       SENSOR
   ┌──────────────┐
   │          3V3 ├───────┬─────────► DHT11  VCC
   │          GND ├──────┬┼─────────► DHT11  GND
   │       GPIO 4 ├──────┼┼─────────► DHT11  DATA
   │              │      ││
   │      GPIO 34 ├──────┼┼─────────► Rain   AO  (analog)
   │       GPIO 5 ├──────┼┼─────────► Rain   DO  (digital)
   │          3V3 ├──────┼┴─────────► Rain   VCC
   │          GND ├──────┴──────────► Rain   GND
   │              │
   │  (optional OLED)
   │      GPIO 21 ├─────────────────► OLED  SDA
   │      GPIO 22 ├─────────────────► OLED  SCL
   │          3V3 ├─────────────────► OLED  VCC
   │          GND ├─────────────────► OLED  GND
   └──────────────┘
```

**Connection Table**

| ESP32 Pin | Connects to        |
|-----------|--------------------|
| 3V3       | DHT11 VCC, Rain VCC, OLED VCC |
| GND       | DHT11 GND, Rain GND, OLED GND |
| GPIO 4    | DHT11 DATA         |
| GPIO 34   | Rain sensor **AO** |
| GPIO 5    | Rain sensor **DO** |
| GPIO 21   | OLED SDA (optional)|
| GPIO 22   | OLED SCL (optional)|

> The rain sensor has **two boards**: the flat raindrop plate, and a tiny board with a
> blue potentiometer. The flat plate plugs into the tiny board with 2 wires. The 4 pins
> (VCC, GND, DO, AO) are on the tiny board.

---

## 💻 Software Setup (Arduino IDE)

1. Install the **Arduino IDE** (free) from arduino.cc.
2. Add ESP32 support:
   - File → Preferences → *Additional Boards Manager URLs*, paste:
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Tools → Board → Boards Manager → search **esp32** → Install.
3. Tools → Board → **ESP32 Dev Module**.
4. Install libraries (Sketch → Include Library → Manage Libraries):
   - `DHT sensor library` (Adafruit)
   - `Adafruit Unified Sensor`
   - `Adafruit SSD1306` + `Adafruit GFX Library` *(only if using OLED)*

---

## 🚀 Steps to Run

1. **Test wiring first** → open `weather_station_SIMPLE.ino`, upload, open
   Serial Monitor (115200 baud). You should see Temp/Humidity/Rain values.
   - Touch the DHT11 with warm fingers → temperature rises.
   - Put a few drops of water on the rain plate → Rain shows **YES**.
2. **Full version with phone dashboard** → open `weather_station.ino`,
   put your WiFi name + password at the top, upload.
3. Open Serial Monitor — it prints an address like `http://192.168.1.45`.
4. Type that address in your **phone browser** (phone must be on the same WiFi).
   You'll see a live dashboard that refreshes every 3 seconds. 🎉

---

## 🧪 How It Works (explain this in your exhibition)

- **DHT11** has a tiny humidity sensor + a thermistor. It sends temp & humidity to the
  ESP32 as digital data on one wire.
- **Rain sensor**: rain drops bridge the metal tracks on the plate, lowering its
  resistance. The **AO** pin gives a number (how wet), and **DO** gives a simple
  rain / no-rain signal (you set the threshold with the blue knob).
- **ESP32** reads all sensors and runs a tiny **web server**, so any phone on the same
  WiFi can see the readings — like a real weather website.

---

## 🛠️ Troubleshooting

| Problem | Fix |
|---------|-----|
| DHT reads `nan` / not read | Check DATA on GPIO 4 and power on 3V3. Wait 2s between reads. |
| Rain always says YES or NO | Turn the blue knob on the rain board to adjust sensitivity. |
| Can't open web page | Phone and ESP32 must be on the **same WiFi**; re-check SSID/password. |
| Upload fails | Use a **data** USB cable; hold the **BOOT** button while uploading if needed. |
| OLED blank | It's optional — set `#define USE_OLED false` if you don't have one. |

---

## ✨ Ideas to Make It Cooler (bonus marks!)

- Add a **buzzer** that beeps when rain is detected.
- Add an **LED** that turns on when humidity is very high.
- Log data to **Google Sheets** or **Blynk/ThingSpeak** to see graphs over time.
- 3D print or use a plastic box as a weatherproof case.
