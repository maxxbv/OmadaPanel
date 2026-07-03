#include "NetworkScreen.h"
#include "../display/display.h"
#include "../network/NetworkMonitor.h"

void NetworkScreen_draw() {
    Display.header("NETWORK", "Local Status");

    Display.textRow(92,  "IP",      NetworkMonitor.ip().c_str());
    Display.textRow(122, "Gateway", NetworkMonitor.gateway().c_str());
    Display.textRow(152, "RSSI",    NetworkMonitor.rssi().c_str());
    Display.textRow(182, "MAC",     NetworkMonitor.mac().substring(0, 8).c_str());

    Display.footer("NETWORK", 4, 6);
}
