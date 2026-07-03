#include <Arduino.h>
#include <WiFi.h>

#include "display/display.h"
#include "core/ScreenManager.h"
#include "config/ConfigManager.h"
#include "config/SetupPortal.h"
#include "network/NetworkMonitor.h"
#include "omada/OmadaApi.h"
#include "ui/SetupScreen.h"

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("====================================");
    Serial.println("      OMADA PANEL v0.1");
    Serial.println("====================================");

    Display.begin();

    bool configured = ConfigManager.begin();

    if (!configured)
    {
        Serial.println("No saved config. Starting setup portal.");
        SetupPortal.begin();
        SetupScreen_draw();
        return;
    }

    Serial.println("Config found, setup portal disabled");
    WiFi.softAPdisconnect(true);
    NetworkMonitor.begin();

    ScreenManager.begin();

    Serial.println("Waiting network...");
    delay(5000);

    Serial.println("Trying Omada API authentication...");

    if (OmadaApi.begin())
    {
        Serial.println("====================================");
        Serial.println("OMADA LOGIN OK");
        Serial.print("Site ID: ");
        Serial.println(OmadaApi.getSiteId());
        Serial.println("====================================");
    }
    else
    {
        Serial.println("====================================");
        Serial.println("OMADA LOGIN FAILED");
        Serial.println("====================================");
    }
}

void loop()
{
    SetupPortal.update();

    if (SetupPortal.isRunning())
    {
        delay(20);
        return;
    }

    if (ConfigManager.isConfigured())
    {
        NetworkMonitor.update();
        OmadaApi.update();
    }

    ScreenManager.update();

    delay(20);
}
