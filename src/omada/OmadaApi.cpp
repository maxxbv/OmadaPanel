#include "OmadaApi.h"

#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "../secrets.h"

OmadaApiClass OmadaApi;

bool OmadaApiClass::begin()
{
    Serial.println();
    Serial.println("========== OMADA API ==========");

    authenticated = false;
    siteLoaded = false;
    devicesLoaded = false;

    if (!login()) {
        Serial.println("Omada login FAILED");
        return false;
    }

    authenticated = true;
    Serial.println("Omada login OK");

    if (!loadSite()) {
        Serial.println("Load site FAILED");
        return false;
    }

    siteLoaded = true;
    Serial.println("Site loaded OK");

    if (!loadDevices()) {
        Serial.println("Load devices FAILED");
        return false;
    }

    devicesLoaded = true;
    Serial.println("Devices loaded OK");

    Serial.println("========== OMADA READY ==========");
    return true;
}

bool OmadaApiClass::login()
{
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url =
        "https://192.168.1.200:443/openapi/authorize/token?grant_type=client_credentials";

    Serial.print("Auth URL: ");
    Serial.println(url);

    if (!https.begin(client, url)) {
        Serial.println("[ERROR] HTTPS begin auth");
        return false;
    }

    https.addHeader("Content-Type", "application/json");

    JsonDocument doc;
    doc["omadacId"] = OMADA_ID;
    doc["client_id"] = OMADA_CLIENT_ID;
    doc["client_secret"] = OMADA_CLIENT_SECRET;

    String body;
    serializeJson(doc, body);

    int httpCode = https.POST(body);
    String response = https.getString();
    https.end();

    Serial.print("Auth HTTP: ");
    Serial.println(httpCode);

    Serial.println("Auth response:");
    Serial.println(response);

    if (httpCode != 200) {
        return false;
    }

    JsonDocument json;
    DeserializationError err = deserializeJson(json, response);

    if (err) {
        Serial.print("[ERROR] Auth JSON: ");
        Serial.println(err.c_str());
        return false;
    }

    int errorCode = json["errorCode"] | -1;

    if (errorCode != 0) {
        Serial.print("[ERROR] Auth API errorCode: ");
        Serial.println(errorCode);
        return false;
    }

    accessToken = json["result"]["accessToken"].as<String>();

    Serial.print("Token prefix: ");
    Serial.println(accessToken.substring(0, 12));

    return accessToken.length() > 0;
}

bool OmadaApiClass::loadSite()
{
    if (accessToken.length() == 0) {
        Serial.println("[ERROR] Missing access token");
        return false;
    }

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = "https://192.168.1.200:443/openapi/v1/";
    url += OMADA_ID;
    url += "/sites?page=1&pageSize=20";

    Serial.print("Sites URL: ");
    Serial.println(url);

    if (!https.begin(client, url)) {
        Serial.println("[ERROR] HTTPS begin sites");
        return false;
    }

    https.addHeader("Authorization", "AccessToken=" + accessToken);

    int httpCode = https.GET();
    String response = https.getString();
    https.end();

    Serial.print("Sites HTTP: ");
    Serial.println(httpCode);

    Serial.println("Sites response:");
    Serial.println(response);

    if (httpCode != 200) {
        return false;
    }

    JsonDocument json;
    DeserializationError err = deserializeJson(json, response);

    if (err) {
        Serial.print("[ERROR] Sites JSON: ");
        Serial.println(err.c_str());
        return false;
    }

    int errorCode = json["errorCode"] | -1;

    if (errorCode != 0) {
        Serial.print("[ERROR] Sites API errorCode: ");
        Serial.println(errorCode);
        return false;
    }

    siteId = json["result"]["data"][0]["siteId"].as<String>();

    Serial.print("Site ID: ");
    Serial.println(siteId);

    return siteId.length() > 0;
}

bool OmadaApiClass::loadDevices()
{
    if (accessToken.length() == 0 || siteId.length() == 0) {
        Serial.println("[ERROR] Missing token or siteId");
        return false;
    }

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = "https://192.168.1.200:443/openapi/v1/";
    url += OMADA_ID;
    url += "/sites/";
    url += siteId;
    url += "/devices?page=1&pageSize=50";

    Serial.print("Devices URL: ");
    Serial.println(url);

    if (!https.begin(client, url)) {
        Serial.println("[ERROR] HTTPS begin devices");
        return false;
    }

    https.addHeader("Authorization", "AccessToken=" + accessToken);

    int httpCode = https.GET();
    String response = https.getString();
    https.end();

    Serial.print("Devices HTTP: ");
    Serial.println(httpCode);

    Serial.println("Devices response:");
    Serial.println(response);

    if (httpCode != 200) {
        return false;
    }

    JsonDocument json;
    DeserializationError err = deserializeJson(json, response);

    if (err) {
        Serial.print("[ERROR] Devices JSON: ");
        Serial.println(err.c_str());
        return false;
    }

    int errorCode = json["errorCode"] | -1;

    if (errorCode != 0) {
        Serial.print("[ERROR] Devices API errorCode: ");
        Serial.println(errorCode);
        return false;
    }

    gateways = 0;
    switches = 0;
    apsOnline = 0;
    apsTotal = 0;

    JsonArray devices = json["result"]["data"].as<JsonArray>();

    for (JsonObject dev : devices) {
        const char* type = dev["type"] | "";
        int status = dev["status"] | 0;

        if (strcmp(type, "gateway") == 0) {
            gateways++;
        } else if (strcmp(type, "switch") == 0) {
            switches++;
        } else if (strcmp(type, "ap") == 0) {
            apsTotal++;

            if (status == 1) {
                apsOnline++;
            }
        }
    }

    Serial.println("Device summary:");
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

bool OmadaApiClass::isAuthenticated() const
{
    return authenticated;
}

bool OmadaApiClass::hasSite() const
{
    return siteLoaded;
}

bool OmadaApiClass::hasDevices() const
{
    return devicesLoaded;
}

String OmadaApiClass::getSiteId() const
{
    return siteId;
}

int OmadaApiClass::gatewayCount() const
{
    return gateways;
}

int OmadaApiClass::switchCount() const
{
    return switches;
}

int OmadaApiClass::apOnlineCount() const
{
    return apsOnline;
}

int OmadaApiClass::apTotalCount() const
{
    return apsTotal;
}