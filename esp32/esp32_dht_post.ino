#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// ===== CONFIG WIFI =====
const char* ssid = "Pucciri";
const char* password = "11111111";

// ===== CONFIG SERVER =====
// IP ini harus IP laptop yang menjalankan backend Express
const char* serverHost = "172.20.10.2";
const int serverPort = 4000;
const char* serverUrl = "http://172.20.10.2:4000/api/sensor";

// ===== DHT SETUP =====
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ===== TIMING =====
// DHT22 lebih aman dibaca tiap 2 detik
const unsigned long INTERVAL_MS = 2000u;
unsigned long lastSend = 0;

void connectWiFi() {
  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  unsigned long start = millis();

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");

    if (millis() - start > 20000) {
      Serial.println();
      Serial.println("Failed to connect WiFi. Restarting ESP32...");
      ESP.restart();
    }
  }

  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("Gateway IP: ");
  Serial.println(WiFi.gatewayIP());
  Serial.print("Server URL: ");
  Serial.println(serverUrl);
}

bool testTCPConnection() {
  WiFiClient testClient;

  Serial.println("Testing TCP connection to backend...");

  if (testClient.connect(serverHost, serverPort)) {
    Serial.println("TCP connect OK");
    testClient.stop();
    return true;
  } else {
    Serial.println("TCP connect FAILED");
    Serial.println("Kemungkinan penyebab:");
    Serial.println("- Firewall laptop blokir port 4000");
    Serial.println("- ESP32 dan laptop beda jaringan");
    Serial.println("- Hotspot HP memblokir antar device/client isolation");
    Serial.println("- IP laptop salah atau berubah");
    return false;
  }
}

void sendSensorData() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor");
    return;
  }

  String payload = "{";
  payload += "\"temperature\":";
  payload += String(temperature, 1);
  payload += ",";
  payload += "\"humidity\":";
  payload += String(humidity, 1);
  payload += "}";

  Serial.println();
  Serial.println("==============================");
  Serial.print("WiFi status: ");
  Serial.println(WiFi.status());

  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Gateway IP: ");
  Serial.println(WiFi.gatewayIP());

  Serial.print("POST to: ");
  Serial.println(serverUrl);

  Serial.print("Payload: ");
  Serial.println(payload);

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Reconnecting...");
    connectWiFi();
    return;
  }

  // Test koneksi TCP dulu
  if (!testTCPConnection()) {
    Serial.println("POST dibatalkan karena TCP gagal");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  bool beginOk = http.begin(client, serverUrl);

  if (!beginOk) {
    Serial.println("HTTP begin failed");
    return;
  }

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

    Serial.print("HTTP error: ");
    Serial.println(http.errorToString(httpResponseCode));
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  dht.begin();
  connectWiFi();
}

void loop() {
  unsigned long now = millis();

  if (now - lastSend >= INTERVAL_MS) {
    lastSend = now;
    sendSensorData();
  }
}