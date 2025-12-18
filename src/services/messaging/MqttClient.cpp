#include <WiFi.h>
#include <PubSubClient.h>

#include "MqttClient.h"
#include "MqttTopics.h"
#include "logic/app/Controller.h"

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

static void mqttConnect() {
  while (!mqttClient.connected()) {
    if (mqttClient.connect(MqttSettings::CLIENT_ID)) {
      Serial.println("[MQTT] Connected");
    } else {
      Serial.println("[MQTT] Connecting...");
      delay(2000);
    }
  }
}

void mqttInit() {
  mqttClient.setServer(MqttSettings::BROKER_HOST, MqttSettings::BROKER_PORT);
  mqttConnect();
}

void mqttLoop() {
  if (!mqttClient.connected()) {
    mqttConnect();
  }
  mqttClient.loop();
}

void mqttPublishStatus(const char* status) {
  mqttClient.publish(MqttTopics::STATUS, status, true);
}
