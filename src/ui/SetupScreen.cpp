#include "SetupScreen.h"

#include <qrcode.h>

#include "../display/display.h"
#include "../display/Theme.h"
#include "../config.h"

namespace
{
    const int LEFT_X = 16;
    const int LEFT_W = 168;
    const int RIGHT_X = 190;
    const int RIGHT_W = 116;

    const char* WIFI_QR_PAYLOAD = "WIFI:T:WPA;S:OmadaPanel-Setup;P:OmadaPanel2026;;";

    void drawLeftText(int y, const char* label, const char* value, uint8_t valueSize)
    {
        Display.centerTextInRect(LEFT_X, LEFT_W, y, label, 1, Theme::SubText);
        Display.centerTextInRect(LEFT_X, LEFT_W, y + 12, value, valueSize, Theme::Text);
    }

    void drawSetupQr()
    {
        const int version = 4;
        const int moduleSize = 3;

        QRCode qrcode;
        uint8_t qrcodeData[qrcode_getBufferSize(version)];
        qrcode_initText(&qrcode, qrcodeData, version, ECC_LOW, WIFI_QR_PAYLOAD);

        const int qrSize = qrcode.size * moduleSize;
        const int x = RIGHT_X + ((RIGHT_W - qrSize) / 2);
        const int y = 72;

        Display.fillRect(x - 4, y - 4, qrSize + 8, qrSize + 8, 0xFFFF);

        for (uint8_t qrY = 0; qrY < qrcode.size; qrY++) {
            for (uint8_t qrX = 0; qrX < qrcode.size; qrX++) {
                uint16_t color = qrcode_getModule(&qrcode, qrX, qrY) ? 0x0000 : 0xFFFF;
                Display.fillRect(x + (qrX * moduleSize), y + (qrY * moduleSize), moduleSize, moduleSize, color);
            }
        }
    }
}

void SetupScreen_draw()
{
    Display.clear();

    Display.centerText(10, "OMADA PANEL", 3, Theme::Primary);
    Display.centerText(42, "SETUP MODE", 2, Theme::Text);

    drawLeftText(74, "NETWORK (SSID)", "OmadaPanel-Setup", 1);
    drawLeftText(122, "PASSWORD", "OmadaPanel2026", 2);

    Display.centerTextInRect(LEFT_X, LEFT_W, 169, "OPEN", 1, Theme::SubText);
    Display.centerTextInRect(LEFT_X, LEFT_W, 181, "http://192.168.4.1", 1, Theme::Text);

    drawSetupQr();

    Display.centerTextInRect(RIGHT_X, RIGHT_W, 174, "SCAN", 1, Theme::SubText);
    Display.centerTextInRect(RIGHT_X, RIGHT_W, 185, "QR CODE", 1, Theme::SubText);

    Display.setupFooter("Waiting for setup...", "OmadaPanel " FW_VERSION);
}
