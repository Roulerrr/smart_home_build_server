#ifndef APP_H
#define APP_H
#include <WebSocketsClient.h>
#include <ArduinoJson.h>

void appInit();
void appLoop();
void handleWebSocketEvent(WStype_t type, uint8_t * payload, size_t
lebgth);

void sendDataToServer();

#endif