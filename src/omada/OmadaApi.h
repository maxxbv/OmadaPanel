#pragma once

#include <Arduino.h>

class OmadaApiClass {
public:
    bool login();
    bool isAuthenticated() const;

private:
    String accessToken;
};

extern OmadaApiClass OmadaApi;