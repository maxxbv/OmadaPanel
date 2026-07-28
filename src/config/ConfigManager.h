#pragma once

#include <Arduino.h>

struct AppConfig
{
    String wifiSsid;
    String wifiPassword;
    String omadaControllerIp;
    String omadaId;
    String omadaClientId;
    String omadaClientSecret;
};

class ConfigManagerClass
{
public:
    bool begin();
    bool isConfigured() const;
    bool save(const AppConfig& nextConfig);
    bool clear();

    const AppConfig& config() const;

    String wifiSsid() const;
    String wifiPassword() const;
    String omadaControllerIp() const;
    String omadaId() const;
    String omadaClientId() const;
    String omadaClientSecret() const;

private:
    bool load();

    AppConfig currentConfig;
    bool configured = false;
};

extern ConfigManagerClass ConfigManager;
