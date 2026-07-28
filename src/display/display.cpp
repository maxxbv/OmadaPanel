#include "display.h"
#include "Theme.h"
#include "../config.h"

class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789 _panel;
    lgfx::Bus_SPI _bus;
    lgfx::Touch_XPT2046 _touch;

public:
    LGFX() {
        auto cfg = _bus.config();
        cfg.spi_host = HSPI_HOST;
        cfg.spi_mode = 0;
        cfg.freq_write = 40000000;
        cfg.freq_read = 16000000;
        cfg.pin_sclk = 14;
        cfg.pin_mosi = 13;
        cfg.pin_miso = 12;
        cfg.pin_dc = 2;
        _bus.config(cfg);
        _panel.setBus(&_bus);

        auto pcfg = _panel.config();
        pcfg.pin_cs = 15;
        pcfg.pin_rst = -1;
        pcfg.panel_width = 240;
        pcfg.panel_height = 320;
        pcfg.invert = false;
        _panel.config(pcfg);

        auto tcfg = _touch.config();
        tcfg.spi_host = VSPI_HOST;
        tcfg.freq = 1000000;
        tcfg.pin_sclk = 25;
        tcfg.pin_mosi = 32;
        tcfg.pin_miso = 39;
        tcfg.pin_cs = 33;
        tcfg.pin_int = 36;
        tcfg.x_min = 300;
        tcfg.x_max = 3750;
        tcfg.y_min = 300;
        tcfg.y_max = 3750;
        _touch.config(tcfg);
        _panel.setTouch(&_touch);

        setPanel(&_panel);
    }
};

static LGFX lcd;

void DisplayClass::begin() {
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    lcd.init();
    lcd.setRotation(1);
    lcd.setBrightness(220);
}

void DisplayClass::clear() {
    lcd.fillScreen(Theme::Background);
}

void DisplayClass::header(const char* title, const char* subtitle) {
    clear();

    lcd.setTextSize(3);
    lcd.setTextColor(Theme::Primary, Theme::Background);
    lcd.setCursor(14, 14);
    lcd.print(title);

    lcd.setTextSize(2);
    lcd.setTextColor(Theme::Text);
    lcd.setCursor(14, 44);
    lcd.print(subtitle);

    lcd.drawFastHLine(14, 70, 292, Theme::Primary);
}

void DisplayClass::footer(const char* screenName, int page, int total) {
    lcd.drawFastHLine(14, 210, 292, Theme::Divider);

    lcd.setTextSize(1);
    lcd.setTextColor(Theme::SubText, Theme::Background);

    lcd.setCursor(18, 220);
    lcd.print(screenName);

    lcd.setCursor(132, 220);
    lcd.print("Page ");
    lcd.print(page);
    lcd.print("/");
    lcd.print(total);

    lcd.setCursor(226, 220);
    lcd.print("Tap");
}

void DisplayClass::centerTitle(const char* title) {
    lcd.setTextSize(3);
    lcd.setTextColor(Theme::Text);

    int x = (320 - (strlen(title) * 18)) / 2;
    if (x < 0) x = 0;

    lcd.setCursor(x, 120);
    lcd.print(title);
}

void DisplayClass::centerText(int y, const char* text, uint8_t size, uint16_t color) {
    lcd.setTextSize(size);
    lcd.setTextColor(color, Theme::Background);

    int textWidth = strlen(text) * 6 * size;
    int x = (320 - textWidth) / 2;
    if (x < 0) x = 0;

    lcd.setCursor(x, y);
    lcd.print(text);
}

void DisplayClass::centerTextInRect(int x, int w, int y, const char* text, uint8_t size, uint16_t color) {
    lcd.setTextSize(size);
    lcd.setTextColor(color, Theme::Background);

    int textWidth = strlen(text) * 6 * size;
    int textX = x + ((w - textWidth) / 2);
    if (textX < x) textX = x;

    lcd.setCursor(textX, y);
    lcd.print(text);
}

void DisplayClass::rect(int x, int y, int w, int h, uint16_t color) {
    lcd.drawRect(x, y, w, h, color);
}

void DisplayClass::fillRect(int x, int y, int w, int h, uint16_t color) {
    lcd.fillRect(x, y, w, h, color);
}

void DisplayClass::setupFooter(const char* left, const char* right) {
    lcd.drawFastHLine(14, 222, 292, Theme::Divider);

    lcd.setTextSize(1);
    lcd.setTextColor(Theme::SubText, Theme::Background);

    lcd.setCursor(18, 229);
    lcd.print(left);

    int rightWidth = strlen(right) * 6;
    int x = 302 - rightWidth;
    if (x < 18) x = 18;

    lcd.setCursor(x, 229);
    lcd.print(right);
}

void DisplayClass::textRow(int y, const char* label, const char* value) {
    lcd.setTextSize(2);

    lcd.setTextColor(Theme::SubText, Theme::Background);
    lcd.setCursor(24, y);
    lcd.print(label);

    lcd.setTextColor(Theme::Text);
    lcd.setCursor(145, y);
    lcd.print(value);
}

void DisplayClass::statusValueRow(int y, const char* label, const char* value, uint16_t color) {
    lcd.setTextSize(2);

    lcd.setTextColor(Theme::Text, Theme::Background);
    lcd.setCursor(24, y);
    lcd.print(label);

    if (value != nullptr && value[0] != '\0') {
        lcd.setTextColor(Theme::Text, Theme::Background);
        lcd.setCursor(145, y);
        lcd.print(value);
    }

    lcd.fillCircle(285, y + 8, 7, color);
    lcd.drawCircle(285, y + 8, 8, Theme::SubText);
}

void DisplayClass::statusRow(int y, const char* label, bool ok) {
    statusValueRow(y, label, "", ok ? Theme::Success : Theme::Error);
}

bool DisplayClass::touchPoint(uint16_t& x, uint16_t& y) {
    if (!lcd.getTouch(&x, &y)) {
        return false;
    }

    unsigned long now = millis();

    if (now - lastTouchMs < 500) {
        return false;
    }

    lastTouchMs = now;
    return true;
}

bool DisplayClass::touched() {
    uint16_t x, y;
    return touchPoint(x, y);
}

DisplayClass Display;
