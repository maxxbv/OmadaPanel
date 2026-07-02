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
    clientsLoaded = false;

    if (!login()) return false;
    authenticated = true;

    if (!loadSite()) return false;
    siteLoaded = true;

    if (!loadDevices()) return false;
    devicesLoaded = true;

    if (!loadClients()) return false;
    clientsLoaded = true;

    Serial.println("========== OMADA READY ==========");
    return true;
}

bool OmadaApiClass::login()
{
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = "https://192.168.1.200:443/openapi/authorize/token?grant_type=client_credentials";

    if (!https.begin(client, url)) return false;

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
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = "https://192.168.1.200:443/openapi/v1/";
    url += OMADA_ID;
    url += "/sites?page=1&pageSize=20";

    if (!https.begin(client, url)) return false;

    https.addHeader("Authorization", "AccessToken=" + accessToken);

    int httpCode = https.GET();
    String response = https.getString();
    https.end();

    Serial.print("Sites HTTP: ");
    Serial.println(httpCode);

    if (httpCode != 200) return false;

    JsonDocument json;
    if (deserializeJson(json, response)) return false;

    if ((json["errorCode"] | -1) != 0) return false;

    siteId = json["result"]["data"][0]["siteId"].as<String>();

    Serial.print("Site ID: ");
    Serial.println(siteId);

    return siteId.length() > 0;
}

bool OmadaApiClass::loadDevices()
{
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = "https://192.168.1.200:443/openapi/v1/";
    url += OMADA_ID;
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

    if (httpCode != 200) return false;

    JsonDocument json;
    if (deserializeJson(json, response)) return false;

    if ((json["errorCode"] | -1) != 0) return false;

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
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    String url = "https://192.168.1.200:443/openapi/v1/";
    url += OMADA_ID;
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

    if (httpCode != 200) return false;

    JsonDocument json;
    if (deserializeJson(json, response)) return false;

    if ((json["errorCode"] | -1) != 0) return false;

    clientsTotal = json["result"]["clientStat"]["total"] | 0;
    clientsWireless = json["result"]["clientStat"]["wireless"] | 0;
    clientsWired = json["result"]["clientStat"]["wired"] | 0;
    clientsGuests = json["result"]["clientStat"]["numGuest"] | 0;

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