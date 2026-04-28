#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// ===== CONFIG =====
const char* ssid     = "YOUR_WIFI_SSID";     // Ganti dengan SSID Wi‑Fi kamu
const char* password = "YOUR_WIFI_PASSWORD"; // Ganti dengan password
// Ganti dengan IP atau hostname mesin yang menjalankan backend Express.
// Contoh: "http://192.168.1.10:4000/api/sensor"
const char* serverUrl = "http://192.168.1.10:4000/api/sensor";

// ===== DHT SETUP =====
#define DHTPIN 4     // Data pin DHT terhubung ke GPIO4 (ubah sesuai wiring)
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ===== TIMING =====
const unsigned long INTERVAL_MS = 60u * 1000u; // kirim tiap 60 detik
unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);
  delay(500);

  dht.begin();

  Serial.println();
  Serial.print("Connecting to WiFi ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
    if (millis() - start > 20000) {
      Serial.println("\nFailed to connect to WiFi (timeout). Restarting...");
      ESP.restart();
    }
  }

  Serial.println();
  Serial.print("Connected, IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  unsigned long now = millis();
  if (now - lastSend < INTERVAL_MS) return;
  lastSend = now;

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // default Celsius

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor");
    return;
  }

  // Build JSON payload
  String payload = "{";
  payload += "\"temperature\": ";
  payload += String(temperature, 1);
  payload += ", ";
  payload += "\"humidity\": ";
  payload += String(humidity, 1);
  payload += "}";

  Serial.print("Payload: ");
  Serial.println(payload);

  if ((WiFi.status() == WL_CONNECTED)) {
    HTTPClient http;

    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(payload);

    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
      String response = http.getString();
      Serial.print("Response body: ");
      Serial.println(response);
    } else {
      Serial.print("Error on sending POST: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("WiFi not connected");
  }
}
