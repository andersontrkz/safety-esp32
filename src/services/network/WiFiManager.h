#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

class WiFiManager {
    public:
        void begin();
        void loop();

        bool isConnected() const;

    private:
        bool _wasConnected = false;
};

#endif
