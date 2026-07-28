#include <Arduino.h>
#include <WiFi.h>

#include "display/display.h"
#include "core/ScreenManager.h"
#include "config/ConfigManager.h"
#include "config/SetupPortal.h"
#include "network/NetworkMonitor.h"
#include "omada/OmadaApi.h"
#include "ui/SetupScreen.h"

namespace
{
    constexpr uint8_t BOOT_BUTTON_PIN = 0;
    constexpr unsigned long RECOVERY_HOLD_MS = 5000;

    void checkRecoveryMode()
    {
        pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);

        if (digitalRead(BOOT_BUTTON_PIN) != LOW) {
            return;
        }

        Serial.println("BOOT pressed at startup");
        Serial.println("Hold BOOT to reset config...");

        unsigned long heldSince = millis();
        while (digitalRead(BOOT_BUTTON_PIN) == LOW) {
            if (millis() - heldSince >= RECOVERY_HOLD_MS) {
                Serial.println("Recovery confirmed");
                Serial.println("Clearing configuration");
                ConfigManager.clear();
                Serial.println("Restarting");
                delay(1000);
                ESP.restart();
            }
            delay(20);
        }
    }
}

void setup()
{
    Serial.begin(115200);
    checkRecoveryMode();

    delay(1000);

    Serial.println();
    Serial.println("====================================");
    Serial.println("      OMADA PANEL v0.1");
    Serial.println("====================================");

    Display.begin();

    bool configured = ConfigManager.begin();

    if (!configured)
    {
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
        if (OmadaApi.update())
        {
            ScreenManager.draw();
        }
    }

    ScreenManager.update();

    delay(20);
}
