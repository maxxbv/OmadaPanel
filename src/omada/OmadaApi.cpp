#include "OmadaApi.h"

#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "../config/ConfigManager.h"
#include "../secrets.h"

OmadaApiClass OmadaApi;

namespace
{
    const unsigned long OMADA_REFRESH_INTERVAL_MS = 120000UL;

    String jsonString(JsonObject obj, const char* key)
    {
        if (obj[key].isNull()) return "";
        return obj[key].as<String>();
    }

    int jsonInt(JsonObject obj, const char* key)
    {
        return obj[key] | 0;
    }

    String firstString(JsonObject obj, const char* first, const char* second)
    {
        String value = jsonString(obj, first);
        if (value.length() > 0) return value;
        return jsonString(obj, second);
    }

    int firstInt(JsonObject obj, const char* first, const char* second)
    {
        if (!obj[first].isNull()) return obj[first] | 0;
        return obj[second] | 0;
    }

    void populateDeviceInfo(JsonObject dev, GatewayInfo& info)
    {
        info.online = (jsonInt(dev, "status") == 1);
        info.name = jsonString(dev, "name");
        info.model = jsonString(dev, "model");
        info.ip = firstString(dev, "ip", "ipAddress");
        info.uptime = jsonString(dev, "uptime");
        info.firmware = firstString(dev, "firmware", "firmwareVersion");
        info.cpu = firstInt(dev, "cpu", "cpuUtil");
        info.ram = firstInt(dev, "ram", "memUtil");
    }

    void populateDeviceInfo(JsonObject dev, SwitchInfo& info)
    {
        info.online = (jsonInt(dev, "status") == 1);
        info.name = jsonString(dev, "name");
        info.model = jsonString(dev, "model");
        info.ip = firstString(dev, "ip", "ipAddress");
        info.uptime = jsonString(dev, "uptime");
        info.firmware = firstString(dev, "firmware", "firmwareVersion");
        info.cpu = firstInt(dev, "cpu", "cpuUtil");
        info.ram = firstInt(dev, "ram", "memUtil");
    }

    void populateDeviceInfo(JsonObject dev, APInfo& info)
    {
        info.online = (jsonInt(dev, "status") == 1);
        info.name = jsonString(dev, "name");
        info.model = jsonString(dev, "model");
        info.ip = firstString(dev, "ip", "ipAddress");
        info.uptime = jsonString(dev, "uptime");
        info.firmware = firstString(dev, "firmware", "firmwareVersion");
        info.cpu = firstInt(dev, "cpu", "cpuUtil");
        info.ram = firstInt(dev, "ram", "memUtil");
        info.clients = firstInt(dev, "clients", "clientNum");
    }

    bool isAuthHttpCode(int httpCode)
    {
        return httpCode == 401 || httpCode == 403;
    }

    bool isAuthApiError(JsonDocument& json)
    {
        int errorCode = json["errorCode"] | 0;
        if (errorCode == 401 || errorCode == 403) return true;

        String message = json["msg"] | "";
        if (message.length() == 0) message = json["message"] | "";
        if (message.length() == 0) message = json["errorMsg"] | "";

        message.toLowerCase();
        return message.indexOf("token") >= 0 ||
               message.indexOf("auth") >= 0 ||
               message.indexOf("login") >= 0 ||
               message.indexOf("expired") >= 0;
    }

    String buildOmadaBaseUrl()
    {
        String url = "https://";
        url += ConfigManager.omadaControllerIp();
        url += ":443";
        return url;
    }
}

bool OmadaApiClass::begin()
{
    Serial.println();
    Serial.println("========== OMADA API ==========");

    authenticated = false;
    siteLoaded = false;
    devicesLoaded = false;
    clientsLoaded = false;
    tokenInvalid = false;
    lastRefreshMs = 0;

    accessToken = "";
    siteId = "";

    gateways = 0;
    switches = 0;
    apsOnline = 0;
    apsTotal = 0;

    clientsTotal = 0;
    clientsWireless = 0;
    clientsWired = 0;
    clientsGuests = 0;

    gatewayInfo = GatewayInfo();
    switchInfo = SwitchInfo();
    for (int i = 0; i < 8; i++) {
        apList[i] = APInfo();
    }
    clientStats = ClientStats();

    if (!loginAndLoadAll()) return false;

    Serial.println("========== OMADA READY ==========");
    return true;
}

void OmadaApiClass::update()
{
    unsigned long now = millis();
    if (lastRefreshMs != 0 && now - lastRefreshMs < OMADA_REFRESH_INTERVAL_MS) {
        return;
    }

    lastRefreshMs = now;

    if (!authenticated || !siteLoaded) {
        loginAndLoadAll();
        return;
    }

    if (refreshData()) {
        return;
    }

    if (tokenInvalid) {
        Serial.println("Omada token invalid, logging in again");
        loginAndLoadAll();
    }
}

bool OmadaApiClass::login()
{
    tokenInvalid = false;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = buildOmadaBaseUrl();
    url += "/openapi/authorize/token?grant_type=client_credentials";

    if (!https.begin(client, url)) return false;

    https.addHeader("Content-Type", "application/json");

    JsonDocument doc;
    doc["omadacId"] = ConfigManager.omadaId();
    doc["client_id"] = ConfigManager.omadaClientId();
    doc["client_secret"] = ConfigManager.omadaClientSecret();

    String body;
    serializeJson(doc, body);

    int httpCode = https.POST(body);
    String response = https.getString();
    https.end();

    Serial.print("Auth HTTP: ");
    Serial.println(httpCode);

    if (httpCode != 200) return false;

    JsonDocument json;
    if (deserializeJson(json, response)) return false;

    if ((json["errorCode"] | -1) != 0) return false;

    accessToken = json["result"]["accessToken"].as<String>();

    Serial.println("Login OK");
    return accessToken.length() > 0;
}

bool OmadaApiClass::loadSite()
{
    tokenInvalid = false;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = buildOmadaBaseUrl();
    url += "/openapi/v1/";
    url += ConfigManager.omadaId();
    url += "/sites?page=1&pageSize=20";

    if (!https.begin(client, url)) return false;

    https.addHeader("Authorization", "AccessToken=" + accessToken);

    int httpCode = https.GET();
    String response = https.getString();
    https.end();

    Serial.print("Sites HTTP: ");
    Serial.println(httpCode);

    if (httpCode != 200) {
        tokenInvalid = isAuthHttpCode(httpCode);
        return false;
    }

    JsonDocument json;
    if (deserializeJson(json, response)) return false;

    if ((json["errorCode"] | -1) != 0) {
        tokenInvalid = isAuthApiError(json);
        return false;
    }

    siteId = json["result"]["data"][0]["siteId"].as<String>();

    Serial.print("Site ID: ");
    Serial.println(siteId);

    return siteId.length() > 0;
}

bool OmadaApiClass::loadDevices()
{
    tokenInvalid = false;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = buildOmadaBaseUrl();
    url += "/openapi/v1/";
    url += ConfigManager.omadaId();
    url += "/sites/";
    url += siteId;
    url += "/devices?page=1&pageSize=50";

    if (!https.begin(client, url)) return false;

    https.addHeader("Authorization", "AccessToken=" + accessToken);

    int httpCode = https.GET();
    String response = https.getString();
    https.end();

    Serial.print("Devices HTTP: ");
    Serial.println(httpCode);

    if (httpCode != 200) {
        tokenInvalid = isAuthHttpCode(httpCode);
        return false;
    }

    JsonDocument json;
    if (deserializeJson(json, response)) return false;

    if ((json["errorCode"] | -1) != 0) {
        tokenInvalid = isAuthApiError(json);
        return false;
    }

    gateways = 0;
    switches = 0;
    apsOnline = 0;
    apsTotal = 0;

    gatewayInfo = GatewayInfo();
    switchInfo = SwitchInfo();
    for (int i = 0; i < 8; i++) {
        apList[i] = APInfo();
    }

    JsonArray devices = json["result"]["data"].as<JsonArray>();

    for (JsonObject dev : devices) {
        const char* type = dev["type"] | "";
        int status = dev["status"] | 0;

        if (strcmp(type, "gateway") == 0) {
            if (gateways == 0) {
                populateDeviceInfo(dev, gatewayInfo);
            }
            gateways++;
        } else if (strcmp(type, "switch") == 0) {
            if (switches == 0) {
                populateDeviceInfo(dev, switchInfo);
            }
            switches++;
        } else if (strcmp(type, "ap") == 0) {
            if (apsTotal < 8) {
                populateDeviceInfo(dev, apList[apsTotal]);
            }
            apsTotal++;
            if (status == 1) apsOnline++;
        }
    }

    Serial.print("Gateways: ");
    Serial.println(gateways);
    Serial.print("Switches: ");
    Serial.println(switches);
    Serial.print("APs: ");
    Serial.print(apsOnline);
    Serial.print("/");
    Serial.println(apsTotal);

    return true;
}

bool OmadaApiClass::loadClients()
{
    tokenInvalid = false;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = buildOmadaBaseUrl();
    url += "/openapi/v1/";
    url += ConfigManager.omadaId();
    url += "/sites/";
    url += siteId;
    url += "/clients?page=1&pageSize=100";

    if (!https.begin(client, url)) return false;

    https.addHeader("Authorization", "AccessToken=" + accessToken);

    int httpCode = https.GET();
    String response = https.getString();
    https.end();

    Serial.print("Clients HTTP: ");
    Serial.println(httpCode);

    if (httpCode != 200) {
        tokenInvalid = isAuthHttpCode(httpCode);
        return false;
    }

    JsonDocument json;
    if (deserializeJson(json, response)) return false;

    if ((json["errorCode"] | -1) != 0) {
        tokenInvalid = isAuthApiError(json);
        return false;
    }

    clientStats = ClientStats();

    JsonObject stats = json["result"]["clientStat"].as<JsonObject>();
    clientStats.total = stats["total"] | 0;
    clientStats.wireless = stats["wireless"] | 0;
    clientStats.wired = stats["wired"] | 0;
    clientStats.guests = stats["numGuest"] | 0;
    clientStats.offline = stats["offline"] | 0;
    clientStats.band24 = stats["wireless2g"] | 0;
    clientStats.band5 = stats["wireless5g"] | 0;
    clientStats.band6 = stats["wireless6g"] | 0;

    clientsTotal = clientStats.total;
    clientsWireless = clientStats.wireless;
    clientsWired = clientStats.wired;
    clientsGuests = clientStats.guests;

    Serial.print("Clients: ");
    Serial.println(clientsTotal);
    Serial.print("Wireless: ");
    Serial.println(clientsWireless);
    Serial.print("Wired: ");
    Serial.println(clientsWired);
    Serial.print("Guests: ");
    Serial.println(clientsGuests);

    return true;
}

bool OmadaApiClass::refreshData()
{
    Serial.println("Refreshing Omada data");

    if (!loadDevices()) return false;
    devicesLoaded = true;

    if (!loadClients()) return false;
    clientsLoaded = true;

    return true;
}

bool OmadaApiClass::loginAndLoadAll()
{
    authenticated = false;
    siteLoaded = false;
    devicesLoaded = false;
    clientsLoaded = false;
    tokenInvalid = false;

    if (!login()) return false;
    authenticated = true;

    if (!loadSite()) return false;
    siteLoaded = true;

    if (!loadDevices()) return false;
    devicesLoaded = true;

    if (!loadClients()) return false;
    clientsLoaded = true;

    lastRefreshMs = millis();
    return true;
}

bool OmadaApiClass::isAuthenticated() const { return authenticated; }
bool OmadaApiClass::hasSite() const { return siteLoaded; }
bool OmadaApiClass::hasDevices() const { return devicesLoaded; }
bool OmadaApiClass::hasClients() const { return clientsLoaded; }

String OmadaApiClass::getSiteId() const { return siteId; }

int OmadaApiClass::gatewayCount() const { return gateways; }
int OmadaApiClass::switchCount() const { return switches; }
int OmadaApiClass::apOnlineCount() const { return apsOnline; }
int OmadaApiClass::apTotalCount() const { return apsTotal; }

int OmadaApiClass::clientTotal() const { return clientsTotal; }
int OmadaApiClass::clientWireless() const { return clientsWireless; }
int OmadaApiClass::clientWired() const { return clientsWired; }
int OmadaApiClass::clientGuests() const { return clientsGuests; }

const GatewayInfo& OmadaApiClass::gateway() const { return gatewayInfo; }
const SwitchInfo& OmadaApiClass::networkSwitch() const { return switchInfo; }

const APInfo& OmadaApiClass::ap(int index) const
{
    static const APInfo emptyAp;
    if (index < 0 || index >= 8) return emptyAp;
    return apList[index];
}

const ClientStats& OmadaApiClass::clients() const { return clientStats; }
