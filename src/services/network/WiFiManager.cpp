#include "WiFiManager.h"
#include "WiFiConfig.h"

void WiFiManager::begin() {
  Serial.print(F("[WIFI] Connecting to "));
  Serial.println(WiFiConfig::SSID);

  WiFi.mode(WIFI_STA);

  WiFi.begin(
    WiFiConfig::SSID,
    WiFiConfig::PASSWORD,
    WiFiConfig::CHANNEL
  );
}

void WiFiManager::loop() {
  bool connected = isConnected();

  if (connected && !_wasConnected) {
    Serial.print(F("[WIFI] Connected"));
  }

  if (!connected && _wasConnected) {
    Serial.println(F("[WIFI] Disconnected"));
  }

  _wasConnected = connected;

  if (!connected) {
    static unsigned long lastAttempt = 0;
    constexpr unsigned long retryInterval = 3000;

    unsigned long now = millis();
    if (now - lastAttempt >= retryInterval) {
      lastAttempt = now;
      Serial.println(F("[WIFI] Reconnecting..."));
      WiFi.reconnect();
    }
  }
}

bool WiFiManager::isConnected() const {
  return WiFi.status() == WL_CONNECTED;
}
