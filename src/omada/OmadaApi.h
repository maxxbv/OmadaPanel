#pragma once

#include <Arduino.h>

class OmadaApiClass {
public:
    bool begin();
    bool login();
    bool loadSite();

    bool isAuthenticated() const;
    String getSiteId() const;

private:
    String accessToken;
    String siteId;
};

extern OmadaApiClass OmadaApi;