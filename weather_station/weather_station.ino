/*
  ============================================================
  SMART WEATHER MONITORING SYSTEM  (ESP32)
  ------------------------------------------------------------
  Measures:  Temperature, Humidity, and Rain (yes/no + intensity)
  Shows on:  1) Serial Monitor
             2) A web page (open it on your phone over WiFi)
             3) (optional) 0.96" OLED display

  Board:     ESP32 Dev Module
  Author:    Beginner-friendly project
  ============================================================

  ---------- WIRING ----------
  DHT11 sensor:
      VCC  -> 3V3
      GND  -> GND
      DATA -> GPIO 4

  Rain sensor module (the board with the comparator + LM393):
      VCC  -> 3V3
      GND  -> GND
      AO   -> GPIO 34   (analog: tells how heavy the rain is)
      DO   -> GPIO 5    (digital: rain / no rain)

  OLED display (OPTIONAL - delete OLED parts if you don't use it):
      VCC  -> 3V3
      GND  -> GND
      SDA  -> GPIO 21
      SCL  -> GPIO 22
  ----------------------------

  ---------- LIBRARIES TO INSTALL (Arduino IDE > Library Manager) ----------
  1. "DHT sensor library"           by Adafruit
  2. "Adafruit Unified Sensor"      by Adafruit  (needed by the one above)
  3. "Adafruit SSD1306"             by Adafruit  (only if using OLED)
  4. "Adafruit GFX Library"         by Adafruit  (only if using OLED)
  --------------------------------------------------------------------------
*/

#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

// ===== OPTIONAL OLED — set USE_OLED to false if you don't have a display =====
#define USE_OLED true
#if USE_OLED
  #include <Wire.h>
  #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>
  #define SCREEN_WIDTH 128
  #define SCREEN_HEIGHT 64
  Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
#endif

// ===== CHANGE THESE TO YOUR WIFI =====
const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ===== PINS =====
#define DHTPIN   4
#define DHTTYPE  DHT11      // change to DHT22 if you bought a DHT22
#define RAIN_AO  34         // analog rain pin
#define RAIN_DO  5          // digital rain pin

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

// global readings (updated in loop, used by web page)
float g_temp = 0;
float g_hum  = 0;
int   g_rainRaw = 4095;     // 4095 = bone dry, smaller = wetter
bool  g_isRaining = false;

// ---------- read all sensors ----------
void readSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) g_temp = t;          // keep last good value if read fails
  if (!isnan(h)) g_hum  = h;

  g_rainRaw   = analogRead(RAIN_AO);  // 0..4095
  // DO pin goes LOW when rain is detected on most of these modules
  g_isRaining = (digitalRead(RAIN_DO) == LOW);
}

// turn the raw analog value into a friendly label
String rainLevel() {
  if (!g_isRaining) return "No Rain";
  if (g_rainRaw > 2500) return "Light Rain";
  if (g_rainRaw > 1200) return "Moderate Rain";
  return "Heavy Rain";
}

// ---------- the web page ----------
void handleRoot() {
  String html = R"=====(
<!DOCTYPE html><html><head>
<meta charset='utf-8'>
<meta name='viewport' content='width=device-width, initial-scale=1'>
<meta http-equiv='refresh' content='3'>
<title>Smart Weather Station</title>
<style>
  body{font-family:Arial;background:#0f172a;color:#e2e8f0;text-align:center;margin:0;padding:20px}
  h1{color:#38bdf8}
  .card{background:#1e293b;border-radius:16px;padding:20px;margin:14px auto;max-width:340px;
        box-shadow:0 4px 14px rgba(0,0,0,.4)}
  .label{font-size:18px;color:#94a3b8}
  .value{font-size:42px;font-weight:bold;margin-top:6px}
  .rain{color:#facc15}
</style></head><body>
<h1>Smart Weather Station</h1>
)=====";

  html += "<div class='card'><div class='label'>Temperature</div><div class='value'>" + String(g_temp,1) + " &deg;C</div></div>";
  html += "<div class='card'><div class='label'>Humidity</div><div class='value'>" + String(g_hum,1) + " %</div></div>";
  html += "<div class='card'><div class='label'>Rain</div><div class='value rain'>" + rainLevel() + "</div></div>";
  html += "<p style='color:#64748b'>Page refreshes every 3 seconds</p>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(RAIN_DO, INPUT);
  dht.begin();

#if USE_OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found - continuing without it");
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0,0);
    display.println("Weather Station");
    display.println("Starting...");
    display.display();
  }
#endif

  // connect to WiFi
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 30) {
    delay(500); Serial.print("."); tries++;
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Connected!  Open this address in your phone browser:  http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi failed - sensors still work on Serial Monitor + OLED");
  }

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  static unsigned long last = 0;
  if (millis() - last > 2000) {   // update every 2 seconds
    last = millis();
    readSensors();

    // ---- Serial Monitor ----
    Serial.print("Temp: ");  Serial.print(g_temp,1); Serial.print(" C   ");
    Serial.print("Humidity: "); Serial.print(g_hum,1); Serial.print(" %   ");
    Serial.print("Rain: "); Serial.print(rainLevel());
    Serial.print(" (raw "); Serial.print(g_rainRaw); Serial.println(")");

#if USE_OLED
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0,0);
    display.println("Smart Weather");
    display.drawLine(0,10,127,10,SSD1306_WHITE);
    display.setCursor(0,16); display.print("Temp : "); display.print(g_temp,1); display.println(" C");
    display.setCursor(0,30); display.print("Humid: "); display.print(g_hum,1);  display.println(" %");
    display.setCursor(0,44); display.print("Rain : "); display.println(rainLevel());
    display.display();
#endif
  }
}
