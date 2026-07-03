#include "HomeScreen.h"

#include "../display/display.h"
#include "../network/NetworkMonitor.h"
#include "../omada/OmadaApi.h"

void HomeScreen_draw()
{
    Display.header("OMADA PANEL", "Open API");

    char gateway[8];
    sprintf(gateway, "%d", OmadaApi.gatewayCount());

    char switches[8];
    sprintf(switches, "%d", OmadaApi.switchCount());

    char aps[16];
    sprintf(aps, "%d/%d",
            OmadaApi.apOnlineCount(),
            OmadaApi.apTotalCount());

    Display.textRow(92,  "Gateway", gateway);
    Display.textRow(122, "Switches", switches);
    Display.textRow(152, "APs", aps);

    Display.statusRow(
        182,
        "API",
        OmadaApi.isAuthenticated());

    Display.footer("HOME", 2, 6);
}
