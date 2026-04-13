#ifndef THINGSBOARD_H
#define THINGSBOARD_H

#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

bool setup_thingsboard();
void connect_mqtt();
void send_telemetry(float temp, float hum, int co2);
void tb_loop(); // Hàm này để duy trì kết nối MQTT

extern PubSubClient client;
extern const char* mqtt_server;
extern const char* access_token;

#endif