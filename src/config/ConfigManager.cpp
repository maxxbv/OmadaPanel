#include "ConfigManager.h"

#include <Preferences.h>

#include "../config.h"
#include "../secrets.h"

ConfigManagerClass ConfigManager;

namespace
{
    const char* CONFIG_NAMESPACE = "omadapanel";
    const char* KEY_WIFI_SSID = "wifi_ssid";
    const char* KEY_WIFI_PASSWORD = "wifi_pass";
    const char* KEY_OMADA_CONTROLLER = "ctrl_ip";
    const char* KEY_OLD_OMADA_BASE_URL = "omada_base_url";
    const char* KEY_OMADA_ID = "omada_id";
    const char* KEY_OMADA_CLIENT_ID = "client_id";
    const char* KEY_OMADA_CLIENT_SECRET = "client_secret";

    String trimmed(String value)
    {
        value.trim();
        return value;
    }

    String extractControllerHost(String value)
    {
        value = trimmed(value);

        if (value.startsWith("http://")) {
            value.remove(0, 7);
        } else if (value.startsWith("https://")) {
            value.remove(0, 8);
        }

        int slash = value.indexOf('/');
        if (slash >= 0) {
            value = value.substring(0, slash);
        }

        int colon = value.indexOf(':');
        if (colon >= 0) {
            value = value.substring(0, colon);
        }

        return trimmed(value);
    }

    bool isValidControllerHost(const String& value)
    {
        if (value.length() == 0) return false;
        if (value.indexOf("://") >= 0) return false;
        if (value.indexOf('/') >= 0) return false;
        if (value.indexOf('\\') >= 0) return false;
        if (value.indexOf(':') >= 0) return false;
        if (value.indexOf(' ') >= 0) return false;

        String lower = value;
        lower.toLowerCase();
        if (lower.indexOf("openapi") >= 0) return false;

        for (unsigned int i = 0; i < value.length(); i++) {
            char c = value.charAt(i);
            bool ok = isAlphaNumeric(c) || c == '.' || c == '-';
            if (!ok) return false;
        }

        return true;
    }

    bool hasRequiredFields(const AppConfig& config)
    {
        return config.wifiSsid.length() > 0 &&
               config.wifiPassword.length() > 0 &&
               config.omadaControllerIp.length() > 0 &&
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

    currentConfig.wifiSsid = trimmed(prefs.getString(KEY_WIFI_SSID, ""));
    currentConfig.wifiPassword = prefs.getString(KEY_WIFI_PASSWORD, "");
    currentConfig.omadaControllerIp = trimmed(prefs.getString(KEY_OMADA_CONTROLLER, ""));
    String oldBaseUrl = prefs.getString(KEY_OLD_OMADA_BASE_URL, "");
    currentConfig.omadaId = trimmed(prefs.getString(KEY_OMADA_ID, ""));
    currentConfig.omadaClientId = trimmed(prefs.getString(KEY_OMADA_CLIENT_ID, ""));
    currentConfig.omadaClientSecret = prefs.getString(KEY_OMADA_CLIENT_SECRET, "");

    prefs.end();

    bool migratedController = false;
    if (currentConfig.omadaControllerIp.length() == 0 && oldBaseUrl.length() > 0) {
        String migratedHost = extractControllerHost(oldBaseUrl);
        if (isValidControllerHost(migratedHost)) {
            currentConfig.omadaControllerIp = migratedHost;
            migratedController = true;
        }
    }

    if (migratedController && hasRequiredFields(currentConfig)) {
        Preferences writePrefs;
        if (writePrefs.begin(CONFIG_NAMESPACE, false)) {
            writePrefs.putString(KEY_OMADA_CONTROLLER, currentConfig.omadaControllerIp);
            writePrefs.end();
        }
    }

    return hasRequiredFields(currentConfig);
}

bool ConfigManagerClass::save(const AppConfig& nextConfig)
{
    AppConfig sanitized = nextConfig;
    sanitized.wifiSsid = trimmed(sanitized.wifiSsid);
    sanitized.omadaControllerIp = trimmed(sanitized.omadaControllerIp);
    sanitized.omadaId = trimmed(sanitized.omadaId);
    sanitized.omadaClientId = trimmed(sanitized.omadaClientId);

    if (!isValidControllerHost(sanitized.omadaControllerIp) || !hasRequiredFields(sanitized)) {
        return false;
    }

    Preferences prefs;
    if (!prefs.begin(CONFIG_NAMESPACE, false)) {
        return false;
    }

    bool ok = prefs.putString(KEY_WIFI_SSID, sanitized.wifiSsid) > 0;
    ok = prefs.putString(KEY_WIFI_PASSWORD, sanitized.wifiPassword) > 0 && ok;
    ok = prefs.putString(KEY_OMADA_CONTROLLER, sanitized.omadaControllerIp) > 0 && ok;
    ok = prefs.putString(KEY_OMADA_ID, sanitized.omadaId) > 0 && ok;
    ok = prefs.putString(KEY_OMADA_CLIENT_ID, sanitized.omadaClientId) > 0 && ok;
    ok = prefs.putString(KEY_OMADA_CLIENT_SECRET, sanitized.omadaClientSecret) > 0 && ok;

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

String ConfigManagerClass::omadaControllerIp() const
{
    return currentConfig.omadaControllerIp.length() > 0 ? currentConfig.omadaControllerIp : String(OMADA_CONTROLLER_IP);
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
