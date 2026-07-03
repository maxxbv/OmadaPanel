#include "ClientsScreen.h"

#include "../display/display.h"
#include "../omada/OmadaApi.h"

void ClientsScreen_draw()
{
    const ClientStats& clients = OmadaApi.clients();

    char total[8];
    sprintf(total, "%d", clients.total);

    char wireless[8];
    sprintf(wireless, "%d", clients.wireless);

    char wired[8];
    sprintf(wired, "%d", clients.wired);

    char guests[8];
    sprintf(guests, "%d", clients.guests);

    Display.header("CLIENTS", "Omada Stats");

    Display.textRow(92,  "Total", total);
    Display.textRow(122, "Wireless", wireless);
    Display.textRow(152, "Wired", wired);
    Display.textRow(182, "Guests", guests);

    Display.footer("CLIENTS", 3, 6);
}
