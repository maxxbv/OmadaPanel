#include "NetworkMonitor.h"
#include "../config.h"
#include "../config/ConfigManager.h"

NetworkMonitorClass NetworkMonitor;

void NetworkMonitorClass::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ConfigManager.wifiSsid().c_str(), ConfigManager.wifiPassword().c_str());
}

void NetworkMonitorClass::update() {
    if (millis() - _lastCheck < 10000) return;
    _lastCheck = millis();

    if (!wifiOnline()) {
        _gatewayOnline = false;
        _internetOnline = false;
        _controllerOnline = false;
        return;
    }

    const String gatewayAddress = WiFi.gatewayIP().toString();
    _gatewayOnline = checkTcp(gatewayAddress.c_str(), 80);
    _internetOnline = checkTcp("1.1.1.1", 80);
    _controllerOnline = checkTcp(OMADA_CONTROLLER_IP, OMADA_CONTROLLER_PORT);
}

bool NetworkMonitorClass::checkTcp(const char* host, uint16_t port) {
    WiFiClient client;
    client.setTimeout(2);
    bool ok = client.connect(host, port);
    client.stop();
    return ok;
}

bool NetworkMonitorClass::wifiOnline() {
    return WiFi.status() == WL_CONNECTED;
}

bool NetworkMonitorClass::gatewayOnline() {
    return _gatewayOnline;
}

bool NetworkMonitorClass::internetOnline() {
    return _internetOnline;
}

bool NetworkMonitorClass::controllerOnline() {
    return _controllerOnline;
}

String NetworkMonitorClass::ip() {
    if (!wifiOnline()) return "-";
    return WiFi.localIP().toString();
}

String NetworkMonitorClass::mac() {
    return WiFi.macAddress();
}

String NetworkMonitorClass::rssi() {
    if (!wifiOnline()) return "-";
    return String(WiFi.RSSI()) + " dBm";
}

String NetworkMonitorClass::gateway() {
    if (!wifiOnline()) return "-";
    return WiFi.gatewayIP().toString();
}
