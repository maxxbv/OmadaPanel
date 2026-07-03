#pragma once

#include <Arduino.h>
#include <WebServer.h>

class SetupPortalClass
{
public:
    SetupPortalClass();

    void begin();
    void update();
    bool isRunning() const;

private:
    void handleRoot();
    void handleSave();

    WebServer server;
    bool running = false;
};

extern SetupPortalClass SetupPortal;
