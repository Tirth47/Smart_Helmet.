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

  sendAlert();
}

// ===== Loop =====
void loop() {}