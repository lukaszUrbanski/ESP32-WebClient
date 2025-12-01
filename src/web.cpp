#include "web.h"

#include "WiFiManager.h"

WiFiManager wm; 

const uint8_t RST_BTN_PIN = 5;
const char* configPortalName = "TempDevice-Setup"; 

WebServer server(80); 
static float temperature; 

// put function declarations here:
String makeTempPage(float tempC) {
  String html = 
    "<!DOCTYPE html>"
    "<html>"
    "<head>"
      "<meta charset='UTF-8'>"
      "<meta http-equiv='refresh' content='5'>"
      "<title>ESP32 - Temperature</title>"
      "<style>"
        "body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; }"
        ".card { display: inline-block; padding: 20px 40px; border-radius: 10px; "
                 "box-shadow: 0 0 10px rgba(0,0,0,0.15); }"
        ".value { font-size: 48px; font-weight: bold; }"
        ".unit { font-size: 24px; }"
      "</style>"
    "</head>"
    "<body>"
      "<h1>ESP32 - Temperature</h1>"
      "<div class='card'>"
        "<div class='value'>" + String(tempC, 1) + "<span class='unit'>&deg;C</span></div>"
      "</div>"
      "<p>Page refreshes every 5 seconds.</p>"
    "</body>"
    "</html>";

  return html;
} 


void handleRoot() {

  String page = makeTempPage(temperature);
  server.send(200, "text/html", page);
}

void WebInit(){
    pinMode(RST_BTN_PIN, INPUT_PULLUP);

    Serial.println();
    Serial.println(F("System is starting.... Checking config button."));

    // Check if config button is pressed and hold for 3s after start 
    bool configButtonPressed = false;
    unsigned long startTime = millis();
    while (millis() - startTime < 3000) {  
        if (digitalRead(RST_BTN_PIN) == LOW) { 
            configButtonPressed = true;
            break;
        }
    }
        if (configButtonPressed) {
        Serial.println(F("Config button was pressed -> reset WiFi config and start config portal."));

        wm.resetSettings();

        // Start config portal
        bool res = wm.startConfigPortal(configPortalName);

        if (!res) {
            Serial.println(F("❌ Configuring failed! Try again"));
            ESP.restart();
        } else {
            Serial.println(F("✅ Configuration fished. Connected to WiFi"));
            Serial.print(F("IP: "));
            Serial.println(WiFi.localIP());
        }
    } else {
        Serial.println(F("Config buuton not preessed -> trying to normal connecting with saved WiFi"));

        bool res = wm.autoConnect(configPortalName);

        if (!res) {
            Serial.println(F("❌ Cannot connect to WiFi. Try configure WiFi again"));
            ESP.restart();
        } else {
            Serial.println(F("✅ Connected with WiFi"));
            Serial.print(F("IP: "));
        Serial.println(WiFi.localIP());
        
     
        }
    }
    server.on("/", HTTP_GET, handleRoot); 
    server.begin();
    Serial.println("HTTP server started");
   
}

void WebUpdateTemp(float temp) {
    temperature = temp; 
    server.handleClient(); 
}