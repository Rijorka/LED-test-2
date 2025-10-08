#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ArduinoJson.h>
#include <Adafruit_NeoPixel.h>
#include <LittleFS.h>

#include <WiFiClientSecure.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include "config.h"

#define LED_PIN     D5     // GPIO5 (D1 на NodeMCU)
#define LED_COUNT   50   // Количество светодиодов
uint16_t BRIGHTNESS = 100;

const char* ssid = SSID;

uint16_t R, G, B;
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_RGB + NEO_KHZ400);
AsyncWebServer server(80);  // створюємо сервер на порту 80

bool wifiConnected = false;
uint16_t St_LED; uint16_t Lst_LED;
uint16_t currentLED = 0;
uint32_t lastUpdate = 0;
const uint8_t updInterval = 100;
bool updLED = false;



/*
void section(uint16_t St_LED, uint16_t Lst_LED){
  strip.clear();
  Serial.println("start");
  int i;
  int ii = Lst_LED-1;
  if(Lst_LED<St_LED) return;
  for(i=St_LED-1; i<=ii; i++)
  {
    strip.fill(strip.Color(R,G,B), i, 1);
    strip.show();
    delay(50);
    
    Serial.println("step");
  }
}
*/
void setupWiFi() {
  delay(200);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 5) {
    delay(3000);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to WiFi");
  }
}















void setup() {
  Serial.begin(9600);
  delay(50);
  if (!LittleFS.begin()) 
  {
    Serial.println("Помилка ініціалізації LittleFS");
    return;
  } 
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  setupWiFi();
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String html = R"rawliteral(
        <!DOCTYPE html>
        <html>
        <body>
        <h2> JSON </h2>
        <form method="POST" action="/upload">
            <textarea name="json" rows="10" cols="30" placeholder='{"R","G","B","Start LED","Last LED"}'></textarea><br><br>
            <input type="submit" value="Відправити">
        </form>
        </body>
        </html>
    )rawliteral";
    request->send(200, "text/html", html);
});


  server.on("/upload", HTTP_POST, [](AsyncWebServerRequest *request){
    String jsonInput;
    if (request->hasParam("json", true)) {
        jsonInput = request->getParam("json", true)->value();
        Serial.println("Отриманий JSON:");
        Serial.println(jsonInput);
        StaticJsonDocument<200> doc;
        DeserializationError error = deserializeJson(doc, jsonInput);
        if (!error) {
            strip.clear();
            R = doc["R"] | 0;
            G = doc["G"] | 0;
            B = doc["B"] | 0;
            St_LED = doc["St_LED"];
            Lst_LED = doc["Lst_LED"];
            
            currentLED = St_LED;
            updLED = true;
            request->send(200, "text/plain", "json update");
        } else {
            request->send(400, "text/plain", "invalid JSON!");
        }
    } else {
        request->send(400, "text/plain", "JSON not found!");
    }
});

  server.begin();









}

void loop() {

  if(updLED && (millis() - lastUpdate >= updInterval)) {
    lastUpdate = millis();
    strip.fill(strip.Color(R,G,B), currentLED-1, 1);
    strip.show();
    currentLED++;
    if(currentLED > Lst_LED && currentLED < LED_COUNT) {
      updLED = false; 
    }
  }







}
