# 🖥️ Test the Weather Station Online (Wokwi Simulator)

Build and run the whole project in your browser — **no hardware needed.**

## Steps

1. Go to **https://wokwi.com** and click **Sign up** (free) so you can save your work.
2. Click **New Project** → choose **ESP32** → **Standard ESP32**.
3. You'll see two tabs: a **code tab** (`sketch.ino`) and a **`diagram.json`** tab.
4. Open `sketch.ino` from this folder → copy everything → paste it over the code tab.
5. Open the **`diagram.json`** tab in Wokwi → copy the `diagram.json` from this folder → paste it over what's there. The parts (ESP32, DHT22, potentiometer, OLED, LED, buzzer) will appear pre-wired.
6. Click the **Library Manager** (books icon on the left) and add these 4 (also listed in `libraries.txt`):
   - `DHT sensor library`
   - `Adafruit Unified Sensor`
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
7. Press the green **▶ Play** button.

## What you'll see

- The **OLED** shows live Temperature, Humidity, and Rain status.
- The **Serial Monitor** (bottom) prints the same readings.
- **Right-click the DHT22** → "Change values" → drag temperature/humidity sliders to test.
- **Turn the potentiometer knob** (it stands in for the rain sensor) → rain goes from
  "No Rain" → "Light" → "Moderate" → "Heavy", and the **buzzer beeps** when raining.
- Push humidity above 70% → the **red LED** turns on (high-humidity warning).

## Components used in the simulation

| Real project part | Wokwi stand-in | Pin |
|-------------------|----------------|-----|
| DHT11/DHT22 (temp + humidity) | wokwi DHT22 | GPIO 4 |
| Rain sensor (analog) | potentiometer (turn knob = more rain) | GPIO 34 |
| OLED display | SSD1306 OLED | SDA 21 / SCL 22 |
| High-humidity light | LED + 220Ω resistor | GPIO 2 |
| Rain alarm | buzzer | GPIO 18 |

## Note about the phone web dashboard

The live web page (from the real-hardware code) needs Wokwi's **IoT Gateway**, which
requires a paid **Wokwi Club** subscription. In the **free** simulator you test everything
through the **OLED + Serial Monitor** instead. The web dashboard works for free on the
real ESP32 hardware (see the main project README).
