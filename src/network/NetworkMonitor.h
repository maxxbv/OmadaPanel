#pragma once

#include <Arduino.h>
#include <WiFi.h>

class NetworkMonitorClass {
public:
    void begin();
    void update();

    bool wifiOnline();
    bool gatewayOnline();
    bool internetOnline();
    bool controllerOnline();

    String ip();
    String mac();
    String rssi();
    String gateway();

private:
    bool _gatewayOnline = false;
    bool _internetOnline = false;
    bool _controllerOnline = false;
    unsigned long _lastCheck = 0;

    bool checkTcp(const char* host, uint16_t port);
};

extern NetworkMonitorClass NetworkMonitor;