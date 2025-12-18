#include "services/network/WiFiManager.h"
#include "services/messaging/MqttClient.h"
#include "logic/app/Controller.h"

WiFiManager wifi;
Controller controller;

void setup() {
  Serial.begin(115200);
  delay(300);

  lcdInit();
  keypadInit();

  wifi.begin();
  mqttInit();

  controller.begin();
}

void loop() {
  wifi.loop();
  mqttLoop();
  controller.read();
}
