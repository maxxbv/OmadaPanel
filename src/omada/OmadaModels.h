#pragma once

#include <Arduino.h>

struct GatewayInfo
{
    bool online = false;

    String name = "";
    String model = "";
    String ip = "";
    String uptime = "";
    String firmware = "";

    int cpu = 0;
    int ram = 0;
};

struct SwitchInfo
{
    bool online = false;

    String name = "";
    String model = "";
    String ip = "";
    String uptime = "";
    String firmware = "";

    int cpu = 0;
    int ram = 0;
};

struct APInfo
{
    bool online = false;

    String name = "";
    String model = "";
    String ip = "";
    String uptime = "";
    String firmware = "";

    int cpu = 0;
    int ram = 0;
    int clients = 0;
};

struct ClientStats
{
    int total = 0;
    int wireless = 0;
    int wired = 0;
    int guests = 0;
    int offline = 0;

    int band24 = 0;
    int band5 = 0;
    int band6 = 0;
};