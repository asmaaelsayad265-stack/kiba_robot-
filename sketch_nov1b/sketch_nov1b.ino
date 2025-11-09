#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

#define DHTPIN 4       // البن المتوصل عليه حساس الحرارة
#define DHTTYPE DHT11  // لو عندك DHT22 اكتبي DHT22 بدل DHT11
#define MQ2_PIN 34     // البن المتوصل عليه حساس الغاز
#define FLAME_PIN 35   // البن المتوصل عليه حساس النار

const char* ssid = "sandy";       // اسم شبكة الواي فاي
const char* password = "00000000"; // الباسورد

WebServer server(80);
DHT dht(DHTPIN, DHTTYPE);

void handleRoot() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int gasValue = analogRead(MQ2_PIN);
  int flameValue = analogRead(FLAME_PIN);

  // تحويل القيم إلى JSON
  String message = "{";
  message += "\"temperature\":" + String(temperature) + ",";
  message += "\"humidity\":" + String(humidity) + ",";
  message += "\"gas\":" + String(gasValue) + ",";
  message += "\"flame\":" + String(flameValue);
  message += "}";

  server.send(200, "application/json", message);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected ✅");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
  Serial.println("HTTP server started 🚀");
}

void loop() {
  server.handleClient();
}

