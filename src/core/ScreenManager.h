#pragma once

class ScreenManagerClass {
public:
    void begin();
    void next();
    void draw();
    void update();

private:
    int currentScreen = 0;
    static const int totalScreens = 6;
};

extern ScreenManagerClass ScreenManager;
