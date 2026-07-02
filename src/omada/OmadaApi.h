#pragma once

#include <Arduino.h>

class OmadaApiClass {
public:
    bool begin();

    bool isAuthenticated() const;
    bool hasSite() const;
    bool hasDevices() const;
    bool hasClients() const;

    String getSiteId() const;

    int gatewayCount() const;
    int switchCount() const;
    int apOnlineCount() const;
    int apTotalCount() const;

    int clientTotal() const;
    int clientWireless() const;
    int clientWired() const;
    int clientGuests() const;

private:
    bool login();
    bool loadSite();
    bool loadDevices();
    bool loadClients();

    String accessToken;
    String siteId;

    bool authenticated = false;
    bool siteLoaded = false;
    bool devicesLoaded = false;
    bool clientsLoaded = false;

    int gateways = 0;
    int switches = 0;
    int apsOnline = 0;
    int apsTotal = 0;

    int clientsTotal = 0;
    int clientsWireless = 0;
    int clientsWired = 0;
    int clientsGuests = 0;
};

extern OmadaApiClass OmadaApi;