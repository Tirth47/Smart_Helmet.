#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;
ESP8266WebServer server(80);

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

// IFTTT
String IFTTT_KEY = "YOUR_IFTTT_KEY";

// Location variables
String lat = "23.0225";   // default (in case phone not used)
String lon = "72.5714";

bool accidentSent = false;

// ===== Receive location from phone =====
void handleLocation() {
  lat = server.arg("lat");
  lon = server.arg("lon");

  Serial.println("Location updated:");
  Serial.println(lat + "," + lon);

  server.send(200, "text/plain", "OK");
}

// ===== Send Alert =====
void sendAlert() {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    String mapsLink = "https://maps.google.com/?q=" + lat + "," + lon;

    String url = "http://maker.ifttt.com/trigger/accident/with/key/" + IFTTT_KEY +
                 "?value1=" + mapsLink;

    http.begin(client, url);
    int code = http.GET();

    Serial.println("Alert Sent! HTTP Code: " + String(code));

    http.end();
  }
}

// ===== Setup =====
void setup() {
  Serial.begin(115200);

  Wire.begin(D2, D1);  // SDA, SCL
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 not connected!");
    while (1);
  }

  Serial.println("MPU6050 ready");

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("ESP IP: ");
  Serial.println(WiFi.localIP());

  // Start server
  server.on("/location", handleLocation);
  server.begin();
}

// ===== Loop =====
void loop() {
  server.handleClient();

  int16_t ax, ay, az;
  int16_t gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Convert to G-force approx
  float acc = sqrt(ax * ax + ay * ay + az * az) / 16384.0;

  Serial.println(acc);

  // ===== Accident Logic =====
  if (acc > 2.5 && !accidentSent) {
    Serial.println("🚨 ACCIDENT DETECTED!");

    sendAlert();
    accidentSent = true;

    delay(10000); // cooldown
    accidentSent = false;
  }

  delay(500);
}