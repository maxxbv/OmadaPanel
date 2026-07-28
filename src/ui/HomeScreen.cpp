#include "HomeScreen.h"

#include "../display/display.h"
#include "../display/Theme.h"
#include "../network/NetworkMonitor.h"
#include "../omada/OmadaApi.h"

namespace
{
    uint16_t aggregateColor(bool known, int online, int total)
    {
        if (!known || total == 0) return Theme::SubText;
        if (online == total) return Theme::Success;
        if (online > 0) return Theme::Warning;
        return Theme::Error;
    }
}

void HomeScreen_draw()
{
    Display.header("OMADA PANEL", "");

    char switches[16];
    sprintf(switches, "%d/%d",
            OmadaApi.switchOnlineCount(),
            OmadaApi.switchCount());

    char aps[16];
    sprintf(aps, "%d/%d",
            OmadaApi.apOnlineCount(),
            OmadaApi.apTotalCount());

    uint16_t gatewayColor = Theme::SubText;
    if (OmadaApi.isAuthenticated()) {
        gatewayColor = OmadaApi.gateway().online ? Theme::Success : Theme::Error;
    }

    Display.statusValueRow(92, "Gateway", "", gatewayColor);
    Display.statusValueRow(122, "Switches", switches,
                           aggregateColor(OmadaApi.isAuthenticated(),
                                          OmadaApi.switchOnlineCount(),
                                          OmadaApi.switchCount()));
    Display.statusValueRow(152, "APs", aps,
                           aggregateColor(OmadaApi.isAuthenticated(),
                                          OmadaApi.apOnlineCount(),
                                          OmadaApi.apTotalCount()));
    Display.statusValueRow(182, "WAN", "",
                           NetworkMonitor.internetOnline()
                               ? Theme::Success
                               : Theme::Error);

    Display.footer("HOME", 1, 5);
}
