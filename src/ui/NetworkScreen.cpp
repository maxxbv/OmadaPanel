#include "NetworkScreen.h"
#include "../display/display.h"

void NetworkScreen_draw() {
    Display.header("NETWORK", "Local Status");

    Display.textRow(92,  "IP",      "192.168.30.10");
    Display.textRow(122, "Gateway", "192.168.30.1");
    Display.textRow(152, "RSSI",    "-72 dBm");
    Display.textRow(182, "MAC",     "B4:BF:E9");

    Display.footer("NETWORK", 2, 4);
}