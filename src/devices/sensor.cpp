#include <Arduino.h>
#include "config/config.h"
#include "devices/sensor.h"
#include <SHT1x.h>
#include <math.h>

static SHT1x sht(PIN_SHT11_SDA, PIN_SHT11_SCL);
void sensorInit(void) {
    pinMode(PIN_LIGHT_SENSOR, INPUT);
    pinMode(PIN_SOIL_SENSOR, INPUT);
    pinMode(PIN_WATER_LEVEL_SENSOR, OUTPUT);
    pinMode(GAS_SENSOR_PIN, OUTPUT);
}

int sensorReadLight(void) {
    int raw = analogRead(PIN_LIGHT_SENSOR);
    int percent = map(raw, 0, 4095, 0, 100);
    return constrain(percent, 0, 100);
}

int sensorReadSoil(void) {
    int raw = analogRead(PIN_SOIL_SENSOR);
    int percent = map(raw, 0, 4095, 0, 100);
    return constrain(percent, 0, 100);

}

SHTData sensorReadSHT(void){
    SHTData data;
    data.temperature = sht.readTemperatureC();
    data.humidity = sht.readHumidity();
    data.valid = !isnan(data.temperature) && !isnan(data.humidity);
    return data;
}

int sensorReadWater(void){
    int raw = analogRead(PIN_WATER_LEVEL_SENSOR);
    int percent = map(raw, 0, 409, 0, 100);
    return constrain(percent, 0, 100);
}

int sensorReadGas(void){
    int raw = analogRead(GAS_SENSOR_PIN);
    int percent = map(raw, 0, 4095, 0, 100);
    return constrain(percent, 0, 100);
}