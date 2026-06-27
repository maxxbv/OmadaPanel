#include <Arduino.h>
#include "display/display.h"
#include "core/PageManager.h"

void setup()
{
    Serial.begin(115200);

    Display.begin();

    PageManager.begin();
    PageManager.draw();
}

void loop()
{
    delay(1000);
}