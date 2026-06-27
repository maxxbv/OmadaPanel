#include "HomeScreen.h"
#include "../display/display.h"

void HomeScreen_draw() {
    Display.header("OMADA PANEL", "Network Monitor");

    Display.textRow(92,  "Wi-Fi",      "Online");
    Display.textRow(122, "Gateway",    "Online");
    Display.textRow(152, "Internet",   "Online");
    Display.textRow(182, "Controller", "Online");

    Display.footer("HOME", 1, 4);
}