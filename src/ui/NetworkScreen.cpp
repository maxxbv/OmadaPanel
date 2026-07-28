#include "NetworkScreen.h"
#include "../display/display.h"
#include "../display/Theme.h"
#include <WiFi.h>

void NetworkScreen_draw() {
    Display.header("NETWORK", "Local Status");

    String ip = WiFi.localIP().toString();
    String gateway = WiFi.gatewayIP().toString();
    String rssi = String(WiFi.RSSI()) + " dBm";
    String mac = WiFi.macAddress();

    Display.textRow(92,  "ESP32 IP",   ip.c_str());
    Display.textRow(122, "Gateway IP", gateway.c_str());
    Display.textRow(152, "RSSI",       rssi.c_str());
    Display.centerTextInRect(20, 115, 186, "MAC Address", 1, Theme::SubText);
    Display.centerTextInRect(145, 150, 186, mac.c_str(), 1, Theme::Text);

    Display.footer("NETWORK", 4, 5);
}
