#include <Arduino.h>
#include "app.h"
#include "config/config.h"
#include "devices/sensor.h"
#include "devices/actuator.h"

static bool lightOn = false;
static bool pumpOn = false;
static bool fanOn = false;

void appInit() {
    sensorInit();
    actuatorInit();
}

void appLoop() {
    int light = sensorReadLight();
    int soil = sensorReadSoil();
    SHTData sht = sensorReadSHT();
    int waterlevel = sensorReadWater();

    if (!lightOn && light < LIGHT_ON && waterlevel >= WATER_MIN_LEVEL){
        RelayOn(RELAY_LAMP_CH1_PIN);
        lightOn = true;
    }else if (!lightOn && light > LIGHT_OFF && waterlevel <= WATER_MIN_LEVEL){
        RelayOff(RELAY_LAMP_CH1_PIN);
        lightOn = false;
    }       

    if (!pumpOn && soil < SOIL_ON){
        RelayOn(RELAY_PUMP_CH2_PIN);
        pumpOn = true;
    } else if (!pumpOn && soil > SOIL_OFF){
        RelayOff(RELAY_PUMP_CH2_PIN);
        pumpOn = false;
    }

    if (!sht.valid){
        if(!fanOn && sht.temperature > TEMP_ON){
            RelayOn(RELAY_FAN_CH3_PIN);
            fanOn = true;
        }
        else if(!fanOn && sht.temperature < TEMP_OFF){
            RelayOff(RELAY_FAN_CH3_PIN);
            fanOn = false;
        }
    }
}