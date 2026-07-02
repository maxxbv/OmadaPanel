#include "AboutScreen.h"
#include "../display/display.h"

void AboutScreen_draw() {
    Display.header("ABOUT", "OmadaPanel");

    Display.textRow(92,  "Project", "OmadaPanel");
    Display.textRow(122, "Type",    "Network Monitor");
    Display.textRow(152, "Author",  "maxxbv");
    Display.textRow(182, "Touch",   "Next screen");

    Display.footer("ABOUT", 5, 5);
}
