/*
  ============================================================
  SMART WEATHER STATION - WOKWI SIMULATOR VERSION
  ------------------------------------------------------------
  Test the WHOLE project in your browser - no hardware needed!
  Simulator:  https://wokwi.com

  What it simulates:
    - DHT22  -> Temperature + Humidity  (right-click sensor to change values)
    - Potentiometer -> stands in for the RAIN sensor (turn knob = more rain)
    - OLED display -> shows live readings
    - LED  -> turns ON when humidity is high
    - Buzzer -> beeps when it is "raining"
    - Serial Monitor -> prints everything

  HOW TO USE (see the README in the wokwi_simulation folder):
    1. Go to wokwi.com -> New Project -> ESP32
    2. Paste THIS file into the code tab
    3. Open diagram.json tab -> paste the diagram.json from this folder
    4. In the Library Manager add: DHT sensor library, Adafruit Unified Sensor,
       Adafruit SSD1306, Adafruit GFX Library
    5. Press the green PLAY button
  ============================================================
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ----- PINS (must match diagram.json) -----
#define DHTPIN   4
#define DHTTYPE  DHT22       // Wokwi uses DHT22
#define RAIN_POT 34          // potentiometer = fake rain sensor
#define LED_PIN  2           // high-humidity warning light
#define BUZZER   18          // rain alarm

DHT dht(DHTPIN, DHTTYPE);

float g_temp = 0, g_hum = 0;
int   g_rainRaw = 0;
int   g_rainPct = 0;
bool  g_isRaining = false;

void readSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) g_temp = t;
  if (!isnan(h)) g_hum  = h;

  // potentiometer 0..4095 -> rain 0..100%. Knob up = heavier rain.
  g_rainRaw   = analogRead(RAIN_POT);
  g_rainPct   = map(g_rainRaw, 0, 4095, 0, 100);
  g_isRaining = (g_rainPct > 20);
}

String rainLevel() {
  if (!g_isRaining)     return "No Rain";
  if (g_rainPct < 50)   return "Light Rain";
  if (g_rainPct < 80)   return "Moderate";
  return "Heavy Rain";
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Weather Station");
  display.println("Starting...");
  display.display();
  delay(1000);
}

void loop() {
  readSensors();

  // ----- Serial Monitor -----
  Serial.print("Temp: ");  Serial.print(g_temp, 1); Serial.print(" C   ");
  Serial.print("Humidity: "); Serial.print(g_hum, 1); Serial.print(" %   ");
  Serial.print("Rain: "); Serial.print(rainLevel());
  Serial.print(" ("); Serial.print(g_rainPct); Serial.println("%)");

  // ----- LED: warn when humidity is high -----
  digitalWrite(LED_PIN, (g_hum > 70) ? HIGH : LOW);

  // ----- Buzzer: beep when raining -----
  if (g_isRaining) {
    tone(BUZZER, 1000, 150);   // short beep
  }

  // ----- OLED display -----
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Smart Weather");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 16); display.print("Temp : "); display.print(g_temp, 1); display.println(" C");
  display.setCursor(0, 30); display.print("Humid: "); display.print(g_hum, 1);  display.println(" %");
  display.setCursor(0, 44); display.print("Rain : "); display.println(rainLevel());
  if (g_hum > 70) { display.setCursor(0, 56); display.print("** HIGH HUMIDITY **"); }
  display.display();

  delay(1000);
}
