#include <Arduino.h>
#include "display/display.h"
#include "core/ScreenManager.h"

void setup() {
    Serial.begin(115200);

    Display.begin();
    ScreenManager.begin();
}

void loop() {
    ScreenManager.update();
    delay(20);
}