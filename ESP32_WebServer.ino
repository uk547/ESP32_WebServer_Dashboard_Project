#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include "DHT.h"

#define LED_PIN 2
#define DHT_PIN 4
#define DHT_TYPE DHT11

WebServer server(80);
DHT dht(DHT_PIN, DHT_TYPE);

bool ledState = false;
String ssid = "", password = "";
bool isConnected = false;
unsigned long lastSensorRead = 0;
float temperature = 0, humidity = 0;

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>ESP32 Dashboard</title>
<style>
body {font-family: Arial; text-align:center; background:#f4f4f4;}
.card {background:white; padding:20px; margin:20px; border-radius:10px; box-shadow:0 0 10px gray;}
button {padding:10px 20px; margin:10px;}
</style>
<script>
function updateStatus(){
  fetch('/api/status').then(r=>r.json()).then(data=>{
    document.getElementById('mode').innerText=data.mode;
    document.getElementById('ssid').innerText=data.ssid;
    document.getElementById('ip').innerText=data.ip;
    document.getElementById('rssi').innerText=data.rssi;
    document.getElementById('temp').innerText=data.temp;
    document.getElementById('hum').innerText=data.hum;
    document.getElementById('led').innerText=data.led ? "ON":"OFF";
  });
}
function toggleLED(state){
  fetch('/api/led',{method:'POST',body:state});
}
function connectWiFi(){
  var s=document.getElementById('ssidIn').value;
  var p=document.getElementById('passIn').value;
  fetch('/api/connect',{method:'POST',body:JSON.stringify({ssid:s,pass:p})});
}
setInterval(updateStatus,2000);
</script>
</head>
<body onload="updateStatus()">
<div class="card">
<h2>ESP32 Web Dashboard</h2>
<p>Mode: <span id="mode"></span></p>
<p>SSID: <span id="ssid"></span></p>
<p>IP: <span id="ip"></span></p>
<p>RSSI: <span id="rssi"></span></p>
<p>Temperature: <span id="temp"></span> °C</p>
<p>Humidity: <span id="hum"></span> %</p>
<p>LED State: <span id="led"></span></p>
<button onclick="toggleLED('on')">LED ON</button>
<button onclick="toggleLED('off')">LED OFF</button>
<br><br>
<h3>Wi-Fi Connect</h3>
<input id="ssidIn" placeholder="SSID">
<input id="passIn" placeholder="Password">
<button onclick="connectWiFi()">Connect</button>
</div>
</body></html>
)rawliteral";

void handleRoot(){ server.send(200, "text/html", webpage); }

void handleStatus(){
  StaticJsonDocument<256> doc;
  doc["mode"] = (isConnected ? "STA" : "AP");
  doc["ssid"] = (isConnected ? ssid : "HF-Setup");
  doc["ip"] = WiFi.localIP().toString();
  doc["rssi"] = WiFi.RSSI();
  doc["led"] = ledState;
  doc["temp"] = temperature;
  doc["hum"] = humidity;
  String out;
  serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleLED(){
  String body = server.arg("plain");
  if (body == "on") { digitalWrite(LED_PIN, HIGH); ledState = true; }
  else if (body == "off") { digitalWrite(LED_PIN, LOW); ledState = false; }
  server.send(200, "text/plain", "OK");
}

void handleConnect(){
  DynamicJsonDocument doc(256);
  deserializeJson(doc, server.arg("plain"));
  ssid = doc["ssid"].as<String>();
  password = doc["pass"].as<String>();
  WiFi.mode(WIFI_OFF);
  WiFi.begin(ssid.c_str(), password.c_str());
  unsigned long start = millis();
  server.send(200, "text/plain", "Connecting...");
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) delay(500);
  if (WiFi.status() == WL_CONNECTED) isConnected = true;
}

void setup(){
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  WiFi.mode(WIFI_AP);
  String apName = "HF-Setup-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  WiFi.softAP(apName.c_str(), "hardfault123");
  Serial.println("AP started: " + apName);
  Serial.println(WiFi.softAPIP());
  server.on("/", handleRoot);
  server.on("/api/status", handleStatus);
  server.on("/api/led", HTTP_POST, handleLED);
  server.on("/api/connect", HTTP_POST, handleConnect);
  server.begin();
}

void loop(){
  server.handleClient();
  if (millis() - lastSensorRead > 2000) {
    lastSensorRead = millis();
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();
  }
}
