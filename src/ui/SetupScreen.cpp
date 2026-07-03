#include "SetupScreen.h"

#include "../display/display.h"
#include "../display/Theme.h"

namespace
{
    const int LEFT_X = 16;
    const int LEFT_W = 168;
    const int RIGHT_X = 190;
    const int RIGHT_W = 116;

    void drawLeftText(int y, const char* label, const char* value, uint8_t valueSize)
    {
        Display.centerTextInRect(LEFT_X, LEFT_W, y, label, 1, Theme::SubText);
        Display.centerTextInRect(LEFT_X, LEFT_W, y + 12, value, valueSize, Theme::Text);
    }

    void drawQrPlaceholder()
    {
        const int size = 90;
        const int x = RIGHT_X + ((RIGHT_W - size) / 2);
        const int y = 76;

        Display.fillRect(x - 4, y - 4, size + 8, size + 8, Theme::Text);
        Display.fillRect(x, y, size, size, Theme::Background);
        Display.rect(x, y, size, size, Theme::Divider);

        Display.fillRect(x + 10, y + 10, 18, 18, Theme::Divider);
        Display.fillRect(x + size - 28, y + 10, 18, 18, Theme::Divider);
        Display.fillRect(x + 10, y + size - 28, 18, 18, Theme::Divider);
    }
}

void SetupScreen_draw()
{
    Display.clear();

    Display.centerText(10, "OMADA PANEL", 3, Theme::Primary);
    Display.centerText(42, "SETUP MODE", 2, Theme::Text);

    drawLeftText(74, "REDE (SSID)", "OmadaPanel-Setup", 1);
    drawLeftText(122, "SENHA", "OmadaPanel2026", 2);

    Display.centerTextInRect(LEFT_X, LEFT_W, 169, "ACESSE", 1, Theme::SubText);
    Display.centerTextInRect(LEFT_X, LEFT_W, 181, "http://192.168.4.1", 1, Theme::Text);

    drawQrPlaceholder();

    Display.centerTextInRect(RIGHT_X, RIGHT_W, 174, "ESCANEIE", 1, Theme::SubText);
    Display.centerTextInRect(RIGHT_X, RIGHT_W, 185, "O QR CODE", 1, Theme::SubText);

    Display.setupFooter("Aguardando configuração...", "OmadaPanel v0.3.0");
}
