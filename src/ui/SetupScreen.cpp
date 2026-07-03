#include "SetupScreen.h"

#include <qrcode.h>

#include "../display/display.h"
#include "../display/Theme.h"

namespace
{
    const char* WIFI_QR_TEXT = "WIFI:T:WPA;S:OmadaPanel-Setup;P:OmadaPanel2026;;";

    const int LEFT_X = 16;
    const int LEFT_W = 168;
    const int RIGHT_X = 190;
    const int RIGHT_W = 116;

    const uint8_t QR_VERSION = 6;
    const uint8_t QR_ECC = ECC_LOW;
    const int QR_SCALE = 2;
    const int QR_QUIET_MODULES = 4;
    const int QR_MODULES = 17 + (QR_VERSION * 4);
    const int QR_TOTAL_SIZE = (QR_MODULES + (QR_QUIET_MODULES * 2)) * QR_SCALE;

    void drawLeftText(int y, const char* label, const char* value, uint8_t valueSize)
    {
        Display.centerTextInRect(LEFT_X, LEFT_W, y, label, 1, Theme::SubText);
        Display.centerTextInRect(LEFT_X, LEFT_W, y + 12, value, valueSize, Theme::Text);
    }

    void drawSetupQr()
    {
        QRCode qrcode;
        uint8_t qrcodeData[qrcode_getBufferSize(QR_VERSION)];

        qrcode_initText(&qrcode, qrcodeData, QR_VERSION, QR_ECC, WIFI_QR_TEXT);

        const int x = RIGHT_X + ((RIGHT_W - QR_TOTAL_SIZE) / 2);
        const int y = 68;
        const int moduleStart = QR_QUIET_MODULES * QR_SCALE;

        Display.fillRect(x, y, QR_TOTAL_SIZE, QR_TOTAL_SIZE, Theme::Text);

        for (uint8_t row = 0; row < qrcode.size; row++) {
            for (uint8_t col = 0; col < qrcode.size; col++) {
                if (qrcode_getModule(&qrcode, col, row)) {
                    Display.fillRect(
                        x + moduleStart + (col * QR_SCALE),
                        y + moduleStart + (row * QR_SCALE),
                        QR_SCALE,
                        QR_SCALE,
                        Theme::Background);
                }
            }
        }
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

    drawSetupQr();

    Display.centerTextInRect(RIGHT_X, RIGHT_W, 174, "ESCANEIE", 1, Theme::SubText);
    Display.centerTextInRect(RIGHT_X, RIGHT_W, 185, "O QR CODE", 1, Theme::SubText);

    Display.setupFooter("Aguardando configuração...", "OmadaPanel v0.3.0");
}
