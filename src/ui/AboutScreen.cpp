#include "AboutScreen.h"
#include "../display/display.h"
#include "../display/Theme.h"
#include "../config/ConfigManager.h"
#include "../config.h"
#include "../omada/OmadaApi.h"

namespace
{
    constexpr int RESET_X = 250;
    constexpr int RESET_Y = 14;
    constexpr int RESET_W = 56;
    constexpr int RESET_H = 26;

    constexpr int DIALOG_X = 30;
    constexpr int DIALOG_Y = 54;
    constexpr int DIALOG_W = 260;
    constexpr int DIALOG_H = 132;

    constexpr int NO_X = 58;
    constexpr int YES_X = 188;
    constexpr int BUTTON_Y = 144;
    constexpr int BUTTON_W = 74;
    constexpr int BUTTON_H = 28;

    bool confirmDialogOpen = false;

    bool contains(uint16_t x, uint16_t y, int left, int top, int width, int height)
    {
        return x >= left && x < left + width && y >= top && y < top + height;
    }

    void drawButton(int x, int y, int w, int h, const char* label, uint16_t color)
    {
        Display.rect(x, y, w, h, color);
        Display.rect(x + 1, y + 1, w - 2, h - 2, color);
        Display.centerTextInRect(x, w, y + 8, label, 1, color);
    }

    void drawResetButton()
    {
        drawButton(RESET_X, RESET_Y, RESET_W, RESET_H, "RESET", Theme::Error);
    }

    void drawConfirmDialog()
    {
        Display.fillRect(DIALOG_X, DIALOG_Y, DIALOG_W, DIALOG_H, Theme::Background);
        Display.rect(DIALOG_X, DIALOG_Y, DIALOG_W, DIALOG_H, Theme::Error);
        Display.rect(DIALOG_X + 1, DIALOG_Y + 1, DIALOG_W - 2, DIALOG_H - 2, Theme::Divider);

        Display.centerText(70, "Factory Reset", 2, Theme::Error);
        Display.centerText(100, "This will erase all", 1, Theme::Text);
        Display.centerText(114, "saved Wi-Fi and Omada", 1, Theme::Text);
        Display.centerText(128, "configuration.", 1, Theme::Text);

        drawButton(NO_X, BUTTON_Y, BUTTON_W, BUTTON_H, "NO", Theme::SubText);
        drawButton(YES_X, BUTTON_Y, BUTTON_W, BUTTON_H, "YES", Theme::Error);
    }

    void showClearingAndRestart()
    {
        Display.clear();
        Display.centerText(96, "Clearing configuration...", 2, Theme::Warning);
        ConfigManager.clear();
        Display.centerText(130, "Restarting...", 2, Theme::Text);
        delay(1000);
        ESP.restart();
    }
}

void AboutScreen_draw() {
    Display.header("ABOUT", "OmadaPanel");
    drawResetButton();

    Display.textRow(92,  "Project", "OmadaPanel");
    Display.textRow(122, "Version", FW_VERSION);
    Display.textRow(152, "Board",   "ESP32 CYD");
    Display.statusValueRow(182, "API",
                           OmadaApi.isAuthenticated() ? "Online" : "Offline",
                           OmadaApi.isAuthenticated() ? Theme::Success : Theme::Error);

    Display.footer("ABOUT", 5, 5);

    if (confirmDialogOpen) {
        drawConfirmDialog();
    }
}

bool AboutScreen_handleTouch(uint16_t x, uint16_t y) {
    if (!confirmDialogOpen) {
        if (contains(x, y, RESET_X, RESET_Y, RESET_W, RESET_H)) {
            confirmDialogOpen = true;
            AboutScreen_draw();
            return true;
        }
        return false;
    }

    if (contains(x, y, NO_X, BUTTON_Y, BUTTON_W, BUTTON_H)) {
        confirmDialogOpen = false;
        AboutScreen_draw();
        return true;
    }

    if (contains(x, y, YES_X, BUTTON_Y, BUTTON_W, BUTTON_H)) {
        showClearingAndRestart();
        return true;
    }

    return true;
}
