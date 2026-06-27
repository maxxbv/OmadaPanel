#pragma once

#include <Arduino.h>
#include <LovyanGFX.hpp>

class DisplayClass {
public:
    void begin();
    void clear();

    void header(const char* title, const char* subtitle);
    void footer(const char* screenName, int page, int total);
    void centerTitle(const char* title);
    void textRow(int y, const char* label, const char* value);
    bool touched();

private:
    unsigned long lastTouchMs = 0;
};

extern DisplayClass Display;