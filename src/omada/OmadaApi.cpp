#include "OmadaApi.h"

#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "../secrets.h"

OmadaApiClass OmadaApi;

bool OmadaApiClass::login() {
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    const char* url =
        "https://192.168.1.200:443/openapi/authorize/token?grant_type=client_credentials";

    if (!https.begin(client, url)) {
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

    if (httpCode != 200) {
        return false;
    }

    JsonDocument result;
    DeserializationError err = deserializeJson(result, response);

    if (err) {
        return false;
    }

    int errorCode = result["errorCode"] | -1;

    if (errorCode != 0) {
        return false;
    }

    accessToken = result["result"]["accessToken"].as<String>();

    return accessToken.length() > 0;
}

bool OmadaApiClass::isAuthenticated() const {
    return accessToken.length() > 0;
}