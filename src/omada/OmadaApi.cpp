#include "OmadaApi.h"

#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "../secrets.h"

OmadaApiClass OmadaApi;

bool OmadaApiClass::begin()
{
    Serial.println();
    Serial.println("========== OMADA ==========");

    if (!login())
    {
        Serial.println("Login FAILED");
        return false;
    }

    Serial.println("Login OK");

    if (!loadSite())
    {
        Serial.println("Load Site FAILED");
        return false;
    }

    Serial.println("Site loaded OK");
    Serial.println("===========================");

    return true;
}

bool OmadaApiClass::login()
{
    Serial.println("[1] Creating HTTPS client...");

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url =
        "https://192.168.1.200:443/openapi/authorize/token?grant_type=client_credentials";

    Serial.print("[2] URL: ");
    Serial.println(url);

    if (!https.begin(client, url))
    {
        Serial.println("[ERROR] https.begin()");
        return false;
    }

    https.addHeader("Content-Type", "application/json");

    JsonDocument doc;

    doc["omadacId"]     = OMADA_ID;
    doc["client_id"]    = OMADA_CLIENT_ID;
    doc["client_secret"]= OMADA_CLIENT_SECRET;

    String body;
    serializeJson(doc, body);

    Serial.println("[3] JSON:");
    Serial.println(body);

    Serial.println("[4] POST...");

    int httpCode = https.POST(body);

    Serial.print("[5] HTTP Code: ");
    Serial.println(httpCode);

    String response = https.getString();

    Serial.println("[6] Response:");
    Serial.println(response);

    https.end();

    if (httpCode != 200)
    {
        Serial.println("[ERROR] HTTP");
        return false;
    }

    JsonDocument json;

    auto err = deserializeJson(json, response);

    if (err)
    {
        Serial.println("[ERROR] JSON Parse");
        Serial.println(err.c_str());
        return false;
    }

    int errorCode = json["errorCode"] | -1;

    Serial.print("[7] API ErrorCode: ");
    Serial.println(errorCode);

    if (errorCode != 0)
    {
        return false;
    }

    accessToken = json["result"]["accessToken"].as<String>();

    Serial.println("[8] Access Token OK");

    Serial.print("[9] Token: ");
    Serial.println(accessToken.substring(0, 12));

    return true;
}

bool OmadaApiClass::loadSite()
{
    Serial.println();
    Serial.println("Loading Site...");

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url =
        "https://192.168.1.200:443/openapi/v1/";

    url += OMADA_ID;
    url += "/sites?page=1&pageSize=20";

    Serial.print("URL: ");
    Serial.println(url);

    if (!https.begin(client, url))
    {
        Serial.println("[ERROR] begin()");
        return false;
    }

    https.addHeader(
        "Authorization",
        "AccessToken=" + accessToken);

    int httpCode = https.GET();

    Serial.print("HTTP: ");
    Serial.println(httpCode);

    String response = https.getString();

    Serial.println("Response:");
    Serial.println(response);

    https.end();

    if (httpCode != 200)
    {
        return false;
    }

    JsonDocument json;

    if (deserializeJson(json, response))
    {
        Serial.println("[ERROR] JSON");
        return false;
    }

    if ((json["errorCode"] | -1) != 0)
    {
        Serial.println("[ERROR] API");
        return false;
    }

    siteId =
        json["result"]["data"][0]["siteId"].as<String>();

    Serial.print("Site ID: ");
    Serial.println(siteId);

    return siteId.length() > 0;
}

bool OmadaApiClass::isAuthenticated() const
{
    return accessToken.length() > 0;
}

String OmadaApiClass::getSiteId() const
{
    return siteId;
}