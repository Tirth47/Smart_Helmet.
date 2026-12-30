#include <WiFiClientSecure.h>

WiFiClientSecure client;

String BOT_TOKEN = "YOUR_BOT_TOKEN";
String CHAT_ID = "YOUR_CHAT_ID";

void sendTelegram(String message) {
  client.setInsecure(); // skip certificate verification

  String url = "/bot" + BOT_TOKEN + "/sendMessage?chat_id=" + CHAT_ID + "&text=" + message;

  if (client.connect("api.telegram.org", 443)) {
    client.print(String("GET ") + url + " HTTP/1.1\r\n" +
                 "Host: api.telegram.org\r\n" +
                 "Connection: close\r\n\r\n");
  }
}

void sendAlert() {
  String mapsLink = "https://maps.google.com/?q=" + lat + "," + lon;

  String message = "🚨 Accident detected!\n" + mapsLink;

  sendTelegram(message);

  Serial.println("Telegram alert sent!");
}

