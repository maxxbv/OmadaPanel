#pragma once

#include <Arduino.h>
#include "OmadaModels.h"

class OmadaApiClass {
public:
    bool begin();
    bool update();

    bool isAuthenticated() const;
    bool hasSite() const;
    bool hasDevices() const;
    bool hasClients() const;
    bool dataChanged() const;

    String getSiteId() const;

    int gatewayCount() const;
    int switchOnlineCount() const;
    int switchCount() const;
    int apOnlineCount() const;
    int apTotalCount() const;

    int clientTotal() const;
    int clientWireless() const;
    int clientWired() const;
    int clientGuests() const;

    const GatewayInfo& gateway() const;
    const SwitchInfo& networkSwitch() const;
    const APInfo& ap(int index) const;
    const ClientStats& clients() const;

private:
    bool login();
    bool loadSite();
    bool loadDevices();
    bool loadClients();
    bool refreshData();
    bool loginAndLoadAll();
    void markControllerOffline();
    String dataSignature() const;

    String accessToken;
    String siteId;

    bool authenticated = false;
    bool apiOnline = false;
    bool siteLoaded = false;
    bool devicesLoaded = false;
    bool clientsLoaded = false;
    bool tokenInvalid = false;
    bool dataChangedFlag = false;

    unsigned long lastRefreshMs = 0;

    int gateways = 0;
    int switchesOnline = 0;
    int switches = 0;
    int apsOnline = 0;
    int apsTotal = 0;

    int clientsTotal = 0;
    int clientsWireless = 0;
    int clientsWired = 0;
    int clientsGuests = 0;

    GatewayInfo gatewayInfo;
    SwitchInfo switchInfo;
    APInfo apList[8];
    ClientStats clientStats;
};

extern OmadaApiClass OmadaApi;
