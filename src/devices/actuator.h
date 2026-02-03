#ifndef ACTUATOR_H
#define ACTUATOR_H

void actuatorInit(void);
void RelayOn(int ch);
void RelayOff(int ch);

void BuzzerOn(void);
void BuzzerOff(void);

#endif