#include "OmadaApi.h"

#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "../config/ConfigManager.h"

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

    String redactJsonStringValue(String content, const char* key)
    {
        String marker = "\"";
        marker += key;
        marker += "\"";

        int searchFrom = 0;
        while (true) {
            int keyPosition = content.indexOf(marker, searchFrom);
            if (keyPosition < 0) break;

            int colon = content.indexOf(':', keyPosition + marker.length());
            if (colon < 0) break;

            int openingQuote = content.indexOf('\"', colon + 1);
            if (openingQuote < 0) break;

            int closingQuote = openingQuote + 1;
            while (closingQuote < static_cast<int>(content.length())) {
                if (content[closingQuote] == '\"' && content[closingQuote - 1] != '\\') break;
                closingQuote++;
            }
            if (closingQuote >= static_cast<int>(content.length())) break;

            content = content.substring(0, openingQuote + 1) +
                      "[REDACTED]" +
                      content.substring(closingQuote);
            searchFrom = openingQuote + 11;
        }

        return content;
    }

    String safeAuthResponse(const String& response)
    {
        String safe = redactJsonStringValue(response, "accessToken");
        safe = redactJsonStringValue(safe, "client_secret");
        safe = redactJsonStringValue(safe, "clientSecret");
        return safe;
    }
}

bool OmadaApiClass::begin()
{
    Serial.println();
    Serial.println("========== OMADA API ==========");

    authenticated = false;
    apiOnline = false;
    siteLoaded = false;
    devicesLoaded = false;
    clientsLoaded = false;
    tokenInvalid = false;
    dataChangedFlag = false;
    lastRefreshMs = 0;

    accessToken = "";
    siteId = "";

    gateways = 0;
    switchesOnline = 0;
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

    if (!loginAndLoadAll()) {
        markControllerOffline();
        return false;
    }

    Serial.println("========== OMADA READY ==========");
    return true;
}

bool OmadaApiClass::update()
{
    dataChangedFlag = false;

    unsigned long now = millis();
    if (lastRefreshMs != 0 && now - lastRefreshMs < OMADA_REFRESH_INTERVAL_MS) {
        return false;
    }

    lastRefreshMs = now;

    Serial.println("Omada refresh started");
    String before = dataSignature();
    bool refreshOk = false;

    if (!authenticated || !siteLoaded) {
        refreshOk = loginAndLoadAll();
    } else {
        refreshOk = refreshData();
    }

    if (!refreshOk && tokenInvalid) {
        Serial.println("Omada token invalid, logging in again");
        refreshOk = loginAndLoadAll();
    }

    if (refreshOk) {
        apiOnline = true;
        Serial.println("Omada refresh OK");
    } else {
        markControllerOffline();
        Serial.println("Omada refresh failed");
    }

    dataChangedFlag = (before != dataSignature());
    if (dataChangedFlag) {
        Serial.println("Omada data changed");
    }

    return dataChangedFlag;
}

bool OmadaApiClass::login()
{
    tokenInvalid = false;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String baseUrl = buildOmadaBaseUrl();
    String url = baseUrl + "/openapi/authorize/token?grant_type=client_credentials";

    Serial.print("Auth URL: ");
    Serial.println(url);

    if (!https.begin(client, url)) {
        Serial.println("Login failed: unable to initialize HTTPS request");
        return false;
    }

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

    Serial.print("Auth response: ");
    Serial.println(safeAuthResponse(response));

    if (httpCode <= 0) {
        Serial.print("Login failed: HTTPS POST transport error ");
        Serial.println(httpCode);
        return false;
    }

    JsonDocument json;
    DeserializationError parseError = deserializeJson(json, response);
    if (parseError) {
        Serial.print("Auth JSON parse error: ");
        Serial.println(parseError.c_str());
        Serial.println("Login failed: authentication response is not valid JSON");
        return false;
    }

    int errorCode = json["errorCode"] | -1;
    String message = json["msg"] | "";

    Serial.print("Auth API errorCode: ");
    Serial.println(errorCode);
    Serial.print("Auth API msg: ");
    Serial.println(message);

    JsonVariant tokenValue = json["result"]["accessToken"];
    bool tokenExists = !tokenValue.isNull();
    String returnedToken = tokenExists ? tokenValue.as<String>() : String();

    Serial.print("Auth accessToken exists: ");
    Serial.println(tokenExists ? "yes" : "no");
    Serial.print("Auth accessToken length: ");
    Serial.println(returnedToken.length());

    if (httpCode != 200) {
        Serial.print("Login failed: unexpected HTTP status ");
        Serial.println(httpCode);
        return false;
    }

    if (errorCode != 0) {
        Serial.print("Login failed: API error ");
        Serial.print(errorCode);
        Serial.print(" - ");
        Serial.println(message);
        return false;
    }

    if (!tokenExists || returnedToken.length() == 0) {
        Serial.println("Login failed: result.accessToken is missing or empty");
        return false;
    }

    accessToken = returnedToken;

    Serial.println("Login OK");
    return true;
}

bool OmadaApiClass::loadSite()
{
    tokenInvalid = false;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String baseUrl = buildOmadaBaseUrl();
    String url = baseUrl + "/openapi/v1/";
    url += ConfigManager.omadaId();
    url += "/sites?page=1&pageSize=20";

    Serial.print("Sites URL: ");
    Serial.println(url);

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

    String baseUrl = buildOmadaBaseUrl();
    String url = baseUrl + "/openapi/v1/";
    url += ConfigManager.omadaId();
    url += "/sites/";
    url += siteId;
    url += "/devices?page=1&pageSize=50";

    Serial.print("Devices URL: ");
    Serial.println(url);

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
    switchesOnline = 0;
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
            if (status == 1) switchesOnline++;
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
    Serial.print(switchesOnline);
    Serial.print("/");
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

    String baseUrl = buildOmadaBaseUrl();
    String url = baseUrl + "/openapi/v1/";
    url += ConfigManager.omadaId();
    url += "/sites/";
    url += siteId;
    url += "/clients?page=1&pageSize=100";

    Serial.print("Clients URL: ");
    Serial.println(url);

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
    if (!loadDevices()) return false;
    devicesLoaded = true;

    if (!loadClients()) return false;
    clientsLoaded = true;

    return true;
}

bool OmadaApiClass::loginAndLoadAll()
{
    authenticated = false;
    apiOnline = false;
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
    apiOnline = true;
    return true;
}

void OmadaApiClass::markControllerOffline()
{
    apiOnline = false;
    devicesLoaded = false;
    clientsLoaded = false;
}

String OmadaApiClass::dataSignature() const
{
    String signature;
    signature.reserve(512);

    signature += apiOnline ? "1|" : "0|";
    signature += authenticated ? "1|" : "0|";
    signature += siteLoaded ? "1|" : "0|";
    signature += devicesLoaded ? "1|" : "0|";
    signature += clientsLoaded ? "1|" : "0|";
    signature += String(gateways) + "|";
    signature += String(switchesOnline) + "|";
    signature += String(switches) + "|";
    signature += String(apsOnline) + "|";
    signature += String(apsTotal) + "|";
    signature += gatewayInfo.online ? "1|" : "0|";
    signature += gatewayInfo.name + "|";
    signature += switchInfo.online ? "1|" : "0|";
    signature += switchInfo.name + "|";

    for (int i = 0; i < 8; i++) {
        signature += apList[i].online ? "1|" : "0|";
        signature += apList[i].name + "|";
        signature += String(apList[i].clients) + "|";
    }

    signature += String(clientStats.total) + "|";
    signature += String(clientStats.wireless) + "|";
    signature += String(clientStats.wired) + "|";
    signature += String(clientStats.guests) + "|";

    return signature;
}

bool OmadaApiClass::isAuthenticated() const { return authenticated && apiOnline; }
bool OmadaApiClass::hasSite() const { return siteLoaded; }
bool OmadaApiClass::hasDevices() const { return devicesLoaded; }
bool OmadaApiClass::hasClients() const { return clientsLoaded; }
bool OmadaApiClass::dataChanged() const { return dataChangedFlag; }

String OmadaApiClass::getSiteId() const { return siteId; }

int OmadaApiClass::gatewayCount() const { return gateways; }
int OmadaApiClass::switchOnlineCount() const { return switchesOnline; }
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
