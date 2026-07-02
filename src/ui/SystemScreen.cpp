#include "SystemScreen.h"
#include "../display/display.h"
#include "../config.h"

void SystemScreen_draw() {
    Display.header("SYSTEM", "Device Info");

    Display.textRow(92,  "Board",   "ESP32 CYD");
    Display.textRow(122, "Display", "ST7789");
    Display.textRow(152, "Touch",   "XPT2046");
    Display.textRow(182, "Version", FW_VERSION);

    Display.footer("SYSTEM", 4, 5);
}
