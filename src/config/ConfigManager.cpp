#include "ConfigManager.h"

#include <Preferences.h>

#include "../config.h"
#include "../secrets.h"

ConfigManagerClass ConfigManager;

namespace
{
    const char* CONFIG_NAMESPACE = "omadapanel";

    String trimmed(String value)
    {
        value.trim();
        return value;
    }

    bool hasRequiredFields(const AppConfig& config)
    {
        return config.wifiSsid.length() > 0 &&
               config.wifiPassword.length() > 0 &&
               config.omadaBaseUrl.length() > 0 &&
               config.omadaId.length() > 0 &&
               config.omadaClientId.length() > 0 &&
               config.omadaClientSecret.length() > 0;
    }
}

bool ConfigManagerClass::begin()
{
    configured = load();
    return configured;
}

bool ConfigManagerClass::load()
{
    Preferences prefs;
    if (!prefs.begin(CONFIG_NAMESPACE, true)) {
        return false;
    }

    currentConfig.wifiSsid = trimmed(prefs.getString("wifi_ssid", ""));
    currentConfig.wifiPassword = prefs.getString("wifi_password", "");
    currentConfig.omadaBaseUrl = trimmed(prefs.getString("omada_base_url", ""));
    currentConfig.omadaId = trimmed(prefs.getString("omada_id", ""));
    currentConfig.omadaClientId = trimmed(prefs.getString("omada_client_id", ""));
    currentConfig.omadaClientSecret = prefs.getString("omada_client_secret", "");

    prefs.end();

    return hasRequiredFields(currentConfig);
}

bool ConfigManagerClass::save(const AppConfig& nextConfig)
{
    AppConfig sanitized = nextConfig;
    sanitized.wifiSsid = trimmed(sanitized.wifiSsid);
    sanitized.omadaBaseUrl = trimmed(sanitized.omadaBaseUrl);
    sanitized.omadaId = trimmed(sanitized.omadaId);
    sanitized.omadaClientId = trimmed(sanitized.omadaClientId);

    if (!hasRequiredFields(sanitized)) {
        return false;
    }

    Preferences prefs;
    if (!prefs.begin(CONFIG_NAMESPACE, false)) {
        return false;
    }

    bool ok = prefs.putString("wifi_ssid", sanitized.wifiSsid) > 0;
    ok = prefs.putString("wifi_password", sanitized.wifiPassword) > 0 && ok;
    ok = prefs.putString("omada_base_url", sanitized.omadaBaseUrl) > 0 && ok;
    ok = prefs.putString("omada_id", sanitized.omadaId) > 0 && ok;
    ok = prefs.putString("omada_client_id", sanitized.omadaClientId) > 0 && ok;
    ok = prefs.putString("omada_client_secret", sanitized.omadaClientSecret) > 0 && ok;

    prefs.end();

    if (ok) {
        currentConfig = sanitized;
        configured = true;
    }

    return ok;
}

bool ConfigManagerClass::isConfigured() const
{
    return configured;
}

const AppConfig& ConfigManagerClass::config() const
{
    return currentConfig;
}

String ConfigManagerClass::wifiSsid() const
{
    return configured ? currentConfig.wifiSsid : String(WIFI_SSID);
}

String ConfigManagerClass::wifiPassword() const
{
    return configured ? currentConfig.wifiPassword : String(WIFI_PASS);
}

String ConfigManagerClass::omadaBaseUrl() const
{
    return currentConfig.omadaBaseUrl.length() > 0
        ? currentConfig.omadaBaseUrl
        : String("https://") + OMADA_CONTROLLER_IP + ":" + String(OMADA_CONTROLLER_PORT);
}

String ConfigManagerClass::omadaId() const
{
    return currentConfig.omadaId.length() > 0 ? currentConfig.omadaId : String(OMADA_ID);
}

String ConfigManagerClass::omadaClientId() const
{
    return currentConfig.omadaClientId.length() > 0 ? currentConfig.omadaClientId : String(OMADA_CLIENT_ID);
}

String ConfigManagerClass::omadaClientSecret() const
{
    return currentConfig.omadaClientSecret.length() > 0 ? currentConfig.omadaClientSecret : String(OMADA_CLIENT_SECRET);
}
