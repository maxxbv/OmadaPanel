#include "display.h"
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
        pcfg.invert = true;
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

static const uint16_t BG = 0x18E3;
static const uint16_t CARD = 0x2126;
static const uint16_t GREEN = 0x3666;
static const uint16_t WHITE = 0xFFFF;
static const uint16_t GRAY = 0x9CF3;
static const uint16_t BORDER = 0x31A8;

void DisplayClass::begin() {
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    lcd.init();
    lcd.setRotation(1);
    lcd.setBrightness(220);
}

void DisplayClass::clear() {
    lcd.fillScreen(BG);
}

void DisplayClass::header(const char* title, const char* subtitle) {
    clear();

    lcd.setTextSize(3);
    lcd.setTextColor(GREEN, BG);
    lcd.setCursor(14, 14);
    lcd.print(title);

    lcd.setTextSize(2);
    lcd.setTextColor(WHITE, BG);
    lcd.setCursor(14, 44);
    lcd.print(subtitle);

    lcd.drawFastHLine(14, 70, 292, GREEN);
}

void DisplayClass::footer(const char* screenName, int page, int total) {
    lcd.drawFastHLine(14, 210, 292, BORDER);

    lcd.setTextSize(1);
    lcd.setTextColor(GRAY, BG);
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
    lcd.setTextColor(WHITE, BG);
    int x = (320 - (strlen(title) * 18)) / 2;
    if (x < 0) x = 0;
    lcd.setCursor(x, 120);
    lcd.print(title);
}

void DisplayClass::textRow(int y, const char* label, const char* value) {
    lcd.setTextSize(2);

    lcd.setTextColor(GRAY, BG);
    lcd.setCursor(24, y);
    lcd.print(label);

    lcd.setTextColor(WHITE, BG);
    lcd.setCursor(145, y);
    lcd.print(value);
}

bool DisplayClass::touched() {
    uint16_t x, y;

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

DisplayClass Display;