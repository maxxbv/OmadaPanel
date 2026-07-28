#include "PerformanceScreen.h"

#include "../display/display.h"
#include "../display/Theme.h"
#include "../omada/OmadaApi.h"

namespace
{
    void formatPercent(char* value, size_t size, int percent)
    {
        snprintf(value, size, "%d%%", percent);
    }

    void metricRow(int y, const char* label, const char* value)
    {
        Display.centerTextInRect(20, 115, y + 4, label, 1, Theme::SubText);
        Display.centerTextInRect(145, 100, y, value, 2, Theme::Text);
    }
}

void PerformanceScreen_draw()
{
    const GatewayInfo& gateway = OmadaApi.gateway();
    const SwitchInfo& networkSwitch = OmadaApi.networkSwitch();

    char gatewayCpu[8];
    char gatewayRam[8];
    char switchCpu[8];
    char switchRam[8];

    formatPercent(gatewayCpu, sizeof(gatewayCpu), gateway.cpu);
    formatPercent(gatewayRam, sizeof(gatewayRam), gateway.ram);
    formatPercent(switchCpu, sizeof(switchCpu), networkSwitch.cpu);
    formatPercent(switchRam, sizeof(switchRam), networkSwitch.ram);

    Display.header("PERFORMANCE", "Omada Devices");
    metricRow(92,  "Gateway CPU", gatewayCpu);
    metricRow(122, "Gateway RAM", gatewayRam);
    metricRow(152, "Switch CPU",  switchCpu);
    metricRow(182, "Switch RAM",  switchRam);
    Display.footer("PERFORMANCE", 2, 5);
}
