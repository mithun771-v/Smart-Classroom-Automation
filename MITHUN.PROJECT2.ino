#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// WIFI
const char* ssid = "MITHUN";
const char* password = "mithun12";

// PINS
#define DHTPIN 4
#define DHTTYPE DHT11
#define LDR_PIN 0
#define PIR_PIN 1
#define FAN_RELAY 5
#define LIGHT_RELAY 6

#define RELAY_ON LOW
#define RELAY_OFF HIGH

// SETTINGS
const int DARK_ON = 2500;
const int BRIGHT_OFF = 1500;

const float TEMP_ON = 30.0;
const float TEMP_OFF = 28.0;

const unsigned long EMPTY_TIMEOUT = 300000;

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

// VARIABLES
bool lightOn = false;
bool fanOn = false;
bool occupied = false;
bool dhtOK = false;

float temp = 0;
float hum = 0;

int lightRaw = 0;
int motion = 0;

unsigned long lastMotion = 0;
unsigned long lastDht = 0;
unsigned long lastWifiCheck = 0;

// LIGHT INTENSITY
int getLightPercent() {
  return constrain(map(lightRaw, 4095, 0, 0, 100), 0, 100);
}

// API: SENSOR DATA
void handleData() {

  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-store");

  String json = "{";

  json += "\"temperature\":";
  json += dhtOK ? String(temp, 1) : "null";

  json += ",\"humidity\":";
  json += dhtOK ? String(hum, 1) : "null";

  json += ",\"lightRaw\":";
  json += String(lightRaw);

  json += ",\"lightPercent\":";
  json += String(getLightPercent());

  json += ",\"motion\":";
  json += motion == HIGH ? "true" : "false";

  json += ",\"occupied\":";
  json += occupied ? "true" : "false";

  json += ",\"fan\":";
  json += fanOn ? "true" : "false";

  json += ",\"light\":";
  json += lightOn ? "true" : "false";

  json += ",\"wifi\":true";

  json += "}";

  server.send(200, "application/json", json);
}

// API: ROOT
void handleRoot() {
  server.send(200, "text/plain",
              "ClassPilot ESP32 Smart Classroom API is running");
}

// WIFI CONNECTION
void connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  WiFi.begin(ssid, password);

  Serial.println("Connecting to MITHUN...");

  unsigned long start = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - start < 25000) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WIFI CONNECTED!");

    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println("WIFI CONNECTION FAILED");

  }
}

// SETUP
void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(PIR_PIN, INPUT);

  pinMode(FAN_RELAY, OUTPUT);
  pinMode(LIGHT_RELAY, OUTPUT);

  digitalWrite(FAN_RELAY, RELAY_OFF);
  digitalWrite(LIGHT_RELAY, RELAY_OFF);

  analogReadResolution(12);

  Serial.println("SMART CLASSROOM STARTING");

  connectWiFi();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/data", HTTP_GET, handleData);

  server.on("/api/data", HTTP_OPTIONS, []() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
    server.send(204);
  });

  server.begin();

  Serial.println("ClassPilot API SERVER STARTED");

}

// MAIN LOOP
void loop() {

  unsigned long now = millis();

  // WIFI RECONNECTION
  if (WiFi.status() != WL_CONNECTED &&
      now - lastWifiCheck >= 10000) {

    lastWifiCheck = now;

    Serial.println("WiFi reconnecting...");
    WiFi.reconnect();

  }

  // WEB SERVER
  if (WiFi.status() == WL_CONNECTED) {
    server.handleClient();
  }

  // PIR
  motion = digitalRead(PIR_PIN);

  if (motion == HIGH) {
    lastMotion = now;
  }

  occupied =
    (lastMotion != 0) &&
    (now - lastMotion < EMPTY_TIMEOUT);

  // LDR
  lightRaw = analogRead(LDR_PIN);

  // DHT11
  if (now - lastDht >= 2000) {

    lastDht = now;

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    dhtOK = !isnan(t) && !isnan(h);

    if (dhtOK) {
      temp = t;
      hum = h;
    }

  }

  // AUTOMATION
  if (!occupied) {

    lightOn = false;
    fanOn = false;

  } else {

    if (lightRaw > DARK_ON) {
      lightOn = true;
    }
    else if (lightRaw < BRIGHT_OFF) {
      lightOn = false;
    }

    if (dhtOK) {

      if (temp > TEMP_ON) {
        fanOn = true;
      }
      else if (temp < TEMP_OFF) {
        fanOn = false;
      }

    } else {
      fanOn = false;
    }

  }

  // RELAYS
  digitalWrite(
    LIGHT_RELAY,
    lightOn ? RELAY_ON : RELAY_OFF
  );

  digitalWrite(
    FAN_RELAY,
    fanOn ? RELAY_ON : RELAY_OFF
  );

  // SERIAL MONITOR
  Serial.print("Temperature: ");
  if (dhtOK) Serial.println(temp);
  else Serial.println("ERROR");

  Serial.print("Humidity: ");
  if (dhtOK) Serial.println(hum);
  else Serial.println("ERROR");

  Serial.print("LDR: ");
  Serial.println(lightRaw);

  Serial.print("Occupancy: ");
  Serial.println(occupied ? "YES" : "NO");

  Serial.print("Fan: ");
  Serial.println(fanOn ? "ON" : "OFF");

  Serial.print("Light: ");
  Serial.println(lightOn ? "ON" : "OFF");

  delay(500);
}