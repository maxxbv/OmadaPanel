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
    void centerText(int y, const char* text, uint8_t size, uint16_t color);
    void centerTextInRect(int x, int w, int y, const char* text, uint8_t size, uint16_t color);
    void rect(int x, int y, int w, int h, uint16_t color);
    void fillRect(int x, int y, int w, int h, uint16_t color);
    void setupFooter(const char* left, const char* right);

    void textRow(int y, const char* label, const char* value);
    void statusValueRow(int y, const char* label, const char* value, uint16_t color);

    void statusRow(int y, const char* label, bool ok);

    bool touchPoint(uint16_t& x, uint16_t& y);
    bool touched();

private:
    unsigned long lastTouchMs = 0;
};

extern DisplayClass Display;
