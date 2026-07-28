#include "ConfigManager.h"

#include <Preferences.h>

#include "../config.h"

ConfigManagerClass ConfigManager;

namespace
{
    const char* CONFIG_NAMESPACE = "omadapanel";
    const char* CONTROLLER_IP_KEY = "ctrl_ip";
    const char* LEGACY_BASE_URL_KEY = "omada_base_url";

    String trimmed(String value)
    {
        value.trim();
        return value;
    }

    bool logMissingRequiredFields(const AppConfig& config)
    {
        bool complete = true;

        if (config.wifiSsid.length() == 0) {
            Serial.println("Missing configuration field: wifi_ssid");
            complete = false;
        }
        if (config.wifiPassword.length() == 0) {
            Serial.println("Missing configuration field: wifi_password");
            complete = false;
        }
        if (config.omadaControllerIp.length() == 0) {
            Serial.println("Missing configuration field: omada_controller_ip");
            complete = false;
        }
        if (config.omadaId.length() == 0) {
            Serial.println("Missing configuration field: omada_id");
            complete = false;
        }
        if (config.omadaClientId.length() == 0) {
            Serial.println("Missing configuration field: omada_client_id");
            complete = false;
        }
        if (config.omadaClientSecret.length() == 0) {
            Serial.println("Missing configuration field: omada_client_secret");
            complete = false;
        }

        return complete;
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

    bool hasInvalidControllerChars(const String& value)
    {
        return value.indexOf("://") >= 0 ||
               value.indexOf('/') >= 0 ||
               value.indexOf('\\') >= 0 ||
               value.indexOf(':') >= 0;
    }

    String extractHostFromUrl(String value)
    {
        value = trimmed(value);

        int scheme = value.indexOf("://");
        if (scheme >= 0) value = value.substring(scheme + 3);

        int slash = value.indexOf('/');
        if (slash >= 0) value = value.substring(0, slash);

        int query = value.indexOf('?');
        if (query >= 0) value = value.substring(0, query);

        int colon = value.indexOf(':');
        if (colon >= 0) value = value.substring(0, colon);

        return trimmed(value);
    }
}

bool ConfigManagerClass::begin()
{
    configured = load();
    return configured;
}

bool ConfigManagerClass::load()
{
    currentConfig = AppConfig();

    Preferences prefs;
    if (!prefs.begin(CONFIG_NAMESPACE, true)) {
        Serial.println("Configuration incomplete, starting setup portal");
        return false;
    }

    if (prefs.isKey("wifi_ssid")) {
        currentConfig.wifiSsid = trimmed(prefs.getString("wifi_ssid", ""));
    }
    if (prefs.isKey("wifi_pass")) {
        currentConfig.wifiPassword = prefs.getString("wifi_pass", "");
    }
    if (prefs.isKey(CONTROLLER_IP_KEY)) {
        currentConfig.omadaControllerIp = trimmed(prefs.getString(CONTROLLER_IP_KEY, ""));
    }
    if (prefs.isKey("omada_id")) {
        currentConfig.omadaId = trimmed(prefs.getString("omada_id", ""));
    }
    if (prefs.isKey("client_id")) {
        currentConfig.omadaClientId = trimmed(prefs.getString("client_id", ""));
    }
    if (prefs.isKey("client_secret")) {
        currentConfig.omadaClientSecret = prefs.getString("client_secret", "");
    }

    String oldBaseUrl;
    if (currentConfig.omadaControllerIp.length() == 0 &&
        prefs.isKey(LEGACY_BASE_URL_KEY)) {
        oldBaseUrl = trimmed(prefs.getString(LEGACY_BASE_URL_KEY, ""));
    }

    prefs.end();

    bool migratedLegacyBaseUrl = false;
    if (currentConfig.omadaControllerIp.length() == 0 && oldBaseUrl.length() > 0) {
        currentConfig.omadaControllerIp = extractHostFromUrl(oldBaseUrl);

        Preferences writePrefs;
        if (currentConfig.omadaControllerIp.length() > 0 && writePrefs.begin(CONFIG_NAMESPACE, false)) {
            migratedLegacyBaseUrl =
                writePrefs.putString(CONTROLLER_IP_KEY, currentConfig.omadaControllerIp) > 0;
            writePrefs.end();
        }

        if (!migratedLegacyBaseUrl) {
            currentConfig.omadaControllerIp = "";
        }
    }

    if (migratedLegacyBaseUrl) {
        Serial.println("Migrated legacy Omada base URL");
    }

    if (currentConfig.omadaControllerIp.length() > 0) {
        Serial.print("Controller IP: ");
        Serial.println(currentConfig.omadaControllerIp);
    }

    if (!logMissingRequiredFields(currentConfig)) {
        Serial.println("Configuration incomplete, starting setup portal");
        return false;
    }

    Serial.println("Configuration complete");
    return true;
}

bool ConfigManagerClass::save(const AppConfig& nextConfig)
{
    configured = false;

    AppConfig sanitized = nextConfig;
    sanitized.wifiSsid = trimmed(sanitized.wifiSsid);
    sanitized.omadaControllerIp = trimmed(sanitized.omadaControllerIp);
    sanitized.omadaId = trimmed(sanitized.omadaId);
    sanitized.omadaClientId = trimmed(sanitized.omadaClientId);

    if (!hasRequiredFields(sanitized) || hasInvalidControllerChars(sanitized.omadaControllerIp)) {
        return false;
    }

    Preferences prefs;
    if (!prefs.begin(CONFIG_NAMESPACE, false)) {
        return false;
    }

    bool ok = prefs.putString("wifi_ssid", sanitized.wifiSsid) > 0;
    ok = prefs.putString("wifi_pass", sanitized.wifiPassword) > 0 && ok;
    ok = prefs.putString(CONTROLLER_IP_KEY, sanitized.omadaControllerIp) > 0 && ok;
    ok = prefs.putString("omada_id", sanitized.omadaId) > 0 && ok;
    ok = prefs.putString("client_id", sanitized.omadaClientId) > 0 && ok;
    ok = prefs.putString("client_secret", sanitized.omadaClientSecret) > 0 && ok;

    prefs.end();

    if (ok) {
        currentConfig = sanitized;
        configured = true;
    }

    return ok;
}

bool ConfigManagerClass::clear()
{
    Preferences prefs;
    if (!prefs.begin(CONFIG_NAMESPACE, false)) {
        return false;
    }

    bool ok = prefs.clear();
    prefs.end();

    if (ok) {
        currentConfig = AppConfig();
        configured = false;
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
    return currentConfig.omadaControllerIp.length() > 0
        ? currentConfig.omadaControllerIp
        : String(OMADA_CONTROLLER_IP);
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
