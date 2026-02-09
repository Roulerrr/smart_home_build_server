#include <Arduino.h>
#include "app.h"
#include "config/config.h"
#include "devices/sensor.h"
#include "devices/actuator.h"
#include <WiFi.h>

static bool lightOn = false;
static bool pumpOn = false;
static bool fanOn = false;

static WebSocketsClient webSocket;
static unsigned long lastSend = 0;
static String deviceToken = "";

void appInit() {
    Serial.begin(115200);

    // Setup Hardware
    sensorInit();
    actuatorInit();
    // Setup WiFi
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connect");


    // Create Token for MAC Arddress
    deviceToken = WiFi.macAddress();
    deviceToken.replace(":", "");
    Serial.println("[Device] Token: " + deviceToken);

    // Setup Websocket
    webSocket.begin(WS_HOST, WS_PORT, "/");
    webSocket.onEvent(handleWebSocketEvent);
    webSocket.setReconnectInterval(5000);

}

void handleWebSocketEvent(WStype_t type, uint8_t * payload, size_t length){
    switch(type){
        case WStype_CONNECTED: {
            Serial.println("[WS] Connect");

            // Send Auth 
            StaticJsonDocument<200> authDoc;
            authDoc["type"] = "auth";
            authDoc["Device_token"] = deviceToken;

            String authMsg;
            serializeJson(authDoc, authMsg);
            webSocket.sendTXT(authMsg);
            break;
        }

        case WStype_DISCONNECTED:
            Serial.println("[WS] Disconnected from server");
            break;

        case WStype_TEXT:
            Serial.printf("[WS] Received %s\n", payload);
            break;
    }
}


void sendDataToServer() {
    SHTData sht = sensorReadSHT();
    int light = sensorReadLight();
    int soil = sensorReadSoil();
    int water = sensorReadWater();
    int gas = sensorReadGas();

    // Create JSON send to Server
    StaticJsonDocument<512> doc;
    doc["type"] = "sensor_reading";
    doc["temperature"] = sht.valid ? sht.temperature : 0;
    doc["humidity"] = sht.valid ? sht.humidity : 0;
    doc["light_level"] = light;
    doc["soil_moisture"] = soil;
    doc["co2_ppm"] = gas;
    doc["rain_analog"] = water;
    doc["relay_status"] = lightOn ? "ON" : "OFF";

    String json;
    serializeJson(doc, json);
    webSocket.sendTXT(json);
    Serial.println("Sent: " + json);
}

void appLoop() {

    webSocket.loop();


    int light = sensorReadLight();
    int soil = sensorReadSoil();
    SHTData sht = sensorReadSHT();
    int waterlevel = sensorReadWater();
    int gasleval = sensorReadGas();

    // -- Logic Control

    if (!lightOn && light < LIGHT_ON && waterlevel >= WATER_MIN_LEVEL){
        RelayOn(1); // RELAY_LAMP_CH1_PIN
        lightOn = true;
    }else if (!lightOn && light > LIGHT_OFF && waterlevel <= WATER_MIN_LEVEL){
        RelayOff(1); // RELAY_LAMP_CH1_PIN
        lightOn = false;
    }       

    if (!pumpOn && soil < SOIL_ON){
        RelayOn(2);  // RELAY_PUMP_CH2_PIN
        pumpOn = true;
    } else if (!pumpOn && soil > SOIL_OFF){
        RelayOff(2);  // RELAY_PUMP_CH2_PIN
        pumpOn = false;
    }

    if (!sht.valid){
        if(!fanOn && sht.temperature > TEMP_ON){
            RelayOn(3); // RELAY_FAN_CH3_PIN
            fanOn = true;
        }
        else if(!fanOn && sht.temperature < TEMP_OFF){
            RelayOff(3);  // RELAY_FAN_CH3_PIN
            fanOn = false;
        }
    }

    if (!pumpOn && gasleval > GAS_ON){
        RelayOn(2); // RELAY_PUMP_CH2_PIN
        pumpOn = true;
    }
    else if(!pumpOn && gasleval < GAS_OFF){
        RelayOff(2); // RELAY_PUMP_CH2_PIN
        pumpOn = false;
    }

    unsigned long now = millis();
    if (now - lastSend > 1000) {
        lastSend = now;
        if (WiFi.status() == WL_CONNECTED) {
            sendDataToServer();
        }
    }
}