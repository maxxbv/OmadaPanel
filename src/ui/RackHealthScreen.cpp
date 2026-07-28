#include "RackHealthScreen.h"

#include "../display/display.h"
#include "../omada/OmadaApi.h"

void RackHealthScreen_draw()
{
    Display.header("OMADA PANEL", "Rack Health");

    Display.statusRow(92,  "Gateway", OmadaApi.gateway().online);
    Display.statusRow(122, "Switch",  OmadaApi.networkSwitch().online);
    Display.statusRow(152, "AP.01",   OmadaApi.ap(0).online);
    Display.statusRow(182, "AP.02",   OmadaApi.ap(1).online);

    Display.footer("RACK", 1, 5);
}
