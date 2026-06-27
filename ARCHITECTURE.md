\# OmadaPanel Architecture



\## Goal



OmadaPanel is a lightweight network monitor for TP-Link Omada environments, running on an ESP32 CYD display.



The device works as a dedicated status panel. It uses page-based navigation, where each touch advances to the next screen.



\## Hardware



\- ESP32 CYD / ESP32-2432S028

\- ST7789 320x240 display

\- XPT2046 resistive touch

\- Wi-Fi 2.4 GHz

\- PlatformIO

\- LovyanGFX



\## Navigation Model



The display does not scroll.



Navigation is cyclic:



Home -> Network -> System -> About -> Home



Any touch advances to the next screen.



\## Project Layers



main.cpp

\- Starts the application.

\- Initializes Display.

\- Initializes ScreenManager.

\- Handles touch events.

\- Does not draw UI directly.



Display

\- Owns LovyanGFX.

\- Initializes the screen and touch.

\- Provides drawing helpers:

&#x20; - clear()

&#x20; - header()

&#x20; - footer()

&#x20; - statusRow()

&#x20; - textRow()

&#x20; - touched()



ScreenManager

\- Tracks the current screen.

\- Switches to the next screen.

\- Calls the correct screen draw function.



UI Screens

\- HomeScreen

\- NetworkScreen

\- SystemScreen

\- AboutScreen



Each screen only draws its own content using Display helpers.



Network

\- Handles Wi-Fi connection.

\- Provides IP, RSSI, MAC and connectivity status.



Controller

\- Handles OC200 connectivity.

\- Later will handle Omada API integration.



\## Design Principles



\- No scrolling.

\- One touch = next screen.

\- Keep main.cpp small.

\- Keep hardware code inside Display.

\- Keep network logic outside UI.

\- Keep UI screens simple.

\- Prefer readable code over clever code.

\- Do not expose LovyanGFX outside the Display module.



\## Planned Versions



\### v0.1.0

\- Display boot screen

\- Modular project structure

\- Git repository initialized



\### v0.2.0

\- ScreenManager

\- Home, Network, System and About screens

\- Cyclic touch navigation



\### v0.3.0

\- Wi-Fi status

\- IP address

\- RSSI

\- Gateway check

\- Internet check

\- OC200 TCP check



\### v0.4.0

\- Web configuration page

\- Controller IP configuration

\- Brightness configuration



\### v1.0.0

\- Omada API integration

\- Clients

\- APs

\- WAN status

\- OTA updates

