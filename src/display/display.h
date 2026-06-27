#pragma once

#include <LovyanGFX.hpp>

class DisplayClass {
public:
    void begin();
    void drawBoot();
    bool touched();
    void drawFooter(const char* pageName, int page, int total);
    void clear();
};

extern DisplayClass Display;