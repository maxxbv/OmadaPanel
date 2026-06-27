#include "display.h"
#include "../config.h"

class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789 _panel;
    lgfx::Bus_SPI _bus;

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

void DisplayClass::drawBoot() {
    lcd.fillScreen(0x18E3);

    lcd.setTextColor(0x3666, 0x18E3);
    lcd.setTextSize(3);
    lcd.setCursor(28, 70);
    lcd.println("OMADA PANEL");

    lcd.setTextColor(0xFFFF, 0x18E3);
    lcd.setTextSize(2);
    lcd.setCursor(72, 112);
    lcd.println("Network Monitor");

    lcd.setTextColor(0x9CF3, 0x18E3);
    lcd.setCursor(122, 160);
    lcd.println("v0.1.0");
}

DisplayClass Display;