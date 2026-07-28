#pragma once

#include <Arduino.h>
#include <WebServer.h>

class SetupPortalClass
{
public:
    SetupPortalClass();

    void begin();
    void update();
    bool isRunning() const;

private:
    void scanNetworks();
    void handleRoot();
    void handleSave();
    void handleRefresh();

    WebServer server;
    bool running = false;

    struct WifiNetwork
    {
        String ssid;
        int32_t rssi = 0;
    };

    WifiNetwork networks[20];
    int networkCount = 0;
};

extern SetupPortalClass SetupPortal;
