#include <Arduino.h>
#include "display/display.h"
#include "core/ScreenManager.h"
#include "network/NetworkMonitor.h"

void setup() {
    Serial.begin(115200);

    Display.begin();

    NetworkMonitor.begin();

    ScreenManager.begin();
}

void loop() {
    NetworkMonitor.update();
    ScreenManager.update();
    delay(20);
}