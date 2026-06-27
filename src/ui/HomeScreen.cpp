#include "HomeScreen.h"
#include "../display/display.h"
#include "../network/NetworkMonitor.h"

void HomeScreen_draw() {
    Display.header("OMADA PANEL", "Network Monitor");

    Display.statusRow(92,  "Wi-Fi",      NetworkMonitor.wifiOnline());
    Display.statusRow(122, "Gateway",    NetworkMonitor.gatewayOnline());
    Display.statusRow(152, "Internet",   NetworkMonitor.internetOnline());
    Display.statusRow(182, "Controller", NetworkMonitor.controllerOnline());

    Display.footer("HOME", 1, 4);
}