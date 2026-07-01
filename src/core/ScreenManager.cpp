#include "ScreenManager.h"
#include "../display/display.h"
#include "../ui/HomeScreen.h"
#include "../ui/NetworkScreen.h"
#include "../ui/SystemScreen.h"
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
        case 1: NetworkScreen_draw(); break;
        case 2: SystemScreen_draw(); break;
        case 3: AboutScreen_draw(); break;
        default: HomeScreen_draw(); break;
    }
}

void ScreenManagerClass::update() {
    static unsigned long lastRefresh = 0;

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