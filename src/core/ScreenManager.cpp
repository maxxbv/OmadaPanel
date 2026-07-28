#include "ScreenManager.h"
#include "../display/display.h"
#include "../ui/HomeScreen.h"
#include "../ui/PerformanceScreen.h"
#include "../ui/ClientsScreen.h"
#include "../ui/NetworkScreen.h"
#include "../ui/AboutScreen.h"

ScreenManagerClass ScreenManager;

void ScreenManagerClass::begin() {
    currentScreen = 0;
    draw();
}

void ScreenManagerClass::next() {
    currentScreen++;
    if (currentScreen >= totalScreens) {
        currentScreen = 0;
    }
    draw();
}

void ScreenManagerClass::draw() {
    switch (currentScreen) {
        case 0: HomeScreen_draw(); break;
        case 1: PerformanceScreen_draw(); break;
        case 2: ClientsScreen_draw(); break;
        case 3: NetworkScreen_draw(); break;
        case 4: AboutScreen_draw(); break;
        default: HomeScreen_draw(); break;
    }
}

void ScreenManagerClass::update() {
    static unsigned long lastRefresh = 0;

    if (currentScreen == 4) {
        uint16_t x, y;
        if (Display.touchPoint(x, y)) {
            if (AboutScreen_handleTouch(x, y)) {
                lastRefresh = millis();
                return;
            }

            next();
            lastRefresh = millis();
            return;
        }
    }

    if (Display.touched()) {
        next();
        lastRefresh = millis();
        return;
    }

    if (millis() - lastRefresh > 5000) {
        lastRefresh = millis();
        draw();
    }
}
