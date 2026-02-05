#ifndef CONFIG_H
#define CONFIG_H
#include <Arduino.h>


// WiFi & Server
extern const char* WIFI_SSID;
extern const char* WIFI_PASS;
extern const char* WS_HOST;
extern const uint16_t WS_PORT;

// Sensor pins
#define PIN_LIGHT_SENSOR 35
#define PIN_SOIL_SENSOR 34
#define DHT_TYPE DHT22
#define DHT_PIN_SDA 4
#define DHT_PIN_SCL    
#define PIN_SHT11_SDA 5
#define PIN_SHT11_SCL 6
#define PIN_WATER_LEVEL_SENSOR 32
#define GAS_SENSOR_PIN 12

// Actuator
#define RELAY_LAMP_CH1_PIN 25
#define RELAY_PUMP_CH2_PIN 26
#define RELAY_FAN_CH3_PIN 27
#define RELAY_CH4_PIN 14
#define BUZZER_PIN 13

// Threshold/hysteresis
#define LIGHT_ON  30
#define LIGHT_OFF  50
#define SOIL_ON  30
#define SOIL_OFF  50
#define TEMP_ON 37
#define TEMP_OFF 28
#define WATER_MIN_LEVEL 20
#define GAS_ON 30
#define GAS_OFF 20

#endif