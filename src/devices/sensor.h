#include <stdbool.h>

#ifndef SENSOR_H
#define SENSOR_H
void sensorInit(void);

typedef struct{
    float temperature;
    float humidity;
    bool valid;
} SHTData;

int sensorReadLight(void);
int sensorReadSoil(void);                
SHTData sensorReadSHT(void);

int sensorReadWater(void);
int sensorReadGas(void);

#endif