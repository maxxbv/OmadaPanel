#pragma once

#include <Arduino.h>

class OmadaApiClass {
public:
    bool begin();

    bool isAuthenticated() const;
    bool hasSite() const;
    bool hasDevices() const;

    String getSiteId() const;

    int gatewayCount() const;
    int switchCount() const;
    int apOnlineCount() const;
    int apTotalCount() const;

private:
    bool login();
    bool loadSite();
    bool loadDevices();

    String accessToken;
    String siteId;

    bool authenticated = false;
    bool siteLoaded = false;
    bool devicesLoaded = false;

    int gateways = 0;
    int switches = 0;
    int apsOnline = 0;
    int apsTotal = 0;
};

extern OmadaApiClass OmadaApi;