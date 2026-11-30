#include <DIYables_ESP32_WebServer.h>

#define RELAY_PIN 8 // ESP32 pin GPIO8 connected to Relay

int relay_state = LOW;

// WiFi credentials
const char WIFI_SSID[] = "YOUR_WIFI_SSID";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";

// Create web server instance
DIYables_ESP32_WebServer server;

String getHTML() {
  String html = "<!DOCTYPE HTML>";
  html += "<html>";
  html += "<head>";
  html += "<link rel='icon' href='data:,'>";
  html += "</head>";
  html += "<p>Relay state: <span style='color: red;'>";

  if (relay_state == LOW)
    html += "OFF";
  else
    html += "ON";

  html += "</span></p>";
  html += "<a href='/relay1/on'>Rele ON</a>";
  html += "<br><br>";
  html += "<a href='/relay1/off'>Rele OFF</a>";
  html += "</html>";

  return html;
}


// home page
void handleHome(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  Serial.println("ESP32 Web Server: New request received");
  server.sendResponse(client, getHTML().c_str());
}

// Route to control the Relay
void handleRelayOn(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  Serial.println("ESP32 Web Server: New request received");
  relay_state = HIGH;
  digitalWrite(RELAY_PIN, relay_state);
  server.sendResponse(client, getHTML().c_str());
}

void handleRelayOff(WiFiClient& client, const String& method, const String& request, const QueryParams& params, const String& jsonData) {
  Serial.println("ESP32 Web Server: New request received");
  relay_state = LOW;
  digitalWrite(RELAY_PIN, relay_state);
  server.sendResponse(client, getHTML().c_str());
}

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("ESP32 Web Server");

  // Configure routes
  server.addRoute("/", handleHome);
  server.addRoute("/relay1/on", handleRelayOn);
  server.addRoute("/relay1/off", handleRelayOff);

  // Start web server with WiFi connection
  server.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  server.handleClient();
}