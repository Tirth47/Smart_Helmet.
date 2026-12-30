#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WebServer.h>
#include <Wire.h>

ESP8266WebServer server(80);

const char* ssid = "Vatsal iPhone";
const char* password = "vatsal06";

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

    String url = "http://172.20.10.3:8000/send-email";
    http.begin(client, url);
    http.addHeader("Content-Type", "application/json");

    String mapsLink = "https://maps.google.com/?q=" + lat + "," + lon;

    String json = "{";
    json += "\"to\":\"receiver@gmail.com\",";
    json += "\"subject\":\"Accident Alert 🚨\",";
    json += "\"message\":\"Accident detected! Location: " + mapsLink + "\"";
    json += "}";

    int code = http.POST(json);

    Serial.println("HTTP Code: " + String(code));
    Serial.println("Response: " + http.getString());

    http.end();
  } else {
    Serial.println("WiFi not connected!");
  }
}

// ===== Setup =====
void setup() {
  Serial.begin(115200);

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

  // Simulate accident detection (replace with actual MPU6050 logic)
//   if (!accidentSent) {
//     // Here you would read from the MPU6050 and determine if an accident occurred
//     // For demonstration, we'll just send an alert after 10 seconds
//     delay(10000);
//     sendAlert();
//     accidentSent = true;

//   }
}