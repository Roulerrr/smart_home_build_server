#include <Arduino.h>
#include "config/config.h"
#include "devices/actuator.h"

static const int relayPins[4] = {
    RELAY_LAMP_CH1_PIN,
    RELAY_PUMP_CH2_PIN,
    RELAY_FAN_CH3_PIN,
    RELAY_CH4_PIN
};

void actuatorInit(void){
    for(int i = 0; i < 4; i++){
        pinMode(relayPins[i], OUTPUT);
        digitalWrite(relayPins[i], HIGH);
    }

    pinMode(BUZZER_PIN, OUTPUT);
    BuzzerOn();
    BuzzerOff();
}

void RelayOn(int ch) {
    if (ch < 1 || ch > 4)return;
    digitalWrite(relayPins[ch - 1], LOW);
}

void RelayOff(int ch){
    if(ch < 1 || ch > 4) return;
    digitalWrite(relayPins[ch - 1], HIGH);
}
void BuzzerOn(void){
    digitalWrite(BUZZER_PIN, HIGH);
}

void BuzzerOff(void){
    digitalWrite(BUZZER_PIN, LOW);
}