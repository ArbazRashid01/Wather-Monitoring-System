/*
  ============================================================
  SMART WEATHER STATION - SUPER SIMPLE VERSION (no WiFi)
  ------------------------------------------------------------
  Use this FIRST to test your wiring.
  It just prints readings to the Serial Monitor.
  Once this works, switch to the full version with the web page.

  Library needed:  "DHT sensor library" by Adafruit
                   "Adafruit Unified Sensor" by Adafruit
  ============================================================

  WIRING:
    DHT11 DATA -> GPIO 4
    Rain  AO   -> GPIO 34
    Rain  DO   -> GPIO 5
    All VCC -> 3V3 , all GND -> GND
*/

#include "DHT.h"

#define DHTPIN  4
#define DHTTYPE DHT11      // use DHT22 if that's what you bought
#define RAIN_AO 34
#define RAIN_DO 5

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(RAIN_DO, INPUT);
  dht.begin();
  Serial.println("Weather Station starting...");
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int rainRaw = analogRead(RAIN_AO);
  bool raining = (digitalRead(RAIN_DO) == LOW);

  if (isnan(t) || isnan(h)) {
    Serial.println("DHT sensor not read - check wiring!");
  } else {
    Serial.print("Temperature: "); Serial.print(t); Serial.print(" C   ");
    Serial.print("Humidity: ");    Serial.print(h); Serial.print(" %   ");
    Serial.print("Rain: ");
    Serial.print(raining ? "YES" : "NO");
    Serial.print("  (sensor value: "); Serial.print(rainRaw); Serial.println(")");
  }

  delay(2000);  // wait 2 seconds
}
