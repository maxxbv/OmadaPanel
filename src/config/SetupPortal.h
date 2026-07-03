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
    struct WifiNetworkOption
    {
        String ssid;
        int32_t rssi = 0;
    };

    static const int MAX_WIFI_NETWORKS = 20;

    void scanNetworks();
    void handleRoot();
    void handleSave();
    void handleRefresh();

    WebServer server;
    bool running = false;
    WifiNetworkOption networks[MAX_WIFI_NETWORKS];
    int networkCount = 0;
};

extern SetupPortalClass SetupPortal;
