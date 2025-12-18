#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <PubSubClient.h>

namespace MqttSettings {
  constexpr const char* BROKER_HOST = "broker.hivemq.com";
  constexpr const int BROKER_PORT = 1883;
  constexpr const char* CLIENT_ID = "SAFETY_IOT_ESP32";
}

void mqttInit();
void mqttLoop();
void mqttPublishStatus(const char* status);

#endif
