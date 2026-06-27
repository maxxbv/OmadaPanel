@echo off
chcp 65001 >nul
title Criar estrutura OmadaPanel

echo Criando estrutura do OmadaPanel...

mkdir src 2>nul
mkdir src\display 2>nul
mkdir src\network 2>nul
mkdir src\ui 2>nul
mkdir src\theme 2>nul
mkdir include 2>nul
mkdir lib 2>nul
mkdir assets 2>nul

echo Criando platformio.ini...
(
echo [env:esp32_cyd]
echo platform = espressif32
echo board = esp32dev
echo framework = arduino
echo.
echo monitor_speed = 115200
echo upload_speed = 921600
echo.
echo lib_deps =
echo     lovyan03/LovyanGFX
) > platformio.ini

echo Criando src\config.h...
(
echo #pragma once
echo.
echo #define WIFI_SSID "WNPRD_Maxxbv"
echo #define WIFI_PASS "IoT#Casa30!"
echo.
echo #define OMADA_CONTROLLER_IP "192.168.1.200"
echo #define OMADA_CONTROLLER_PORT 443
echo.
echo #define FW_VERSION "0.1.0"
echo #define DEVICE_NAME "OmadaPanel"
echo.
echo #define TFT_BL 21
) > src\config.h

echo Criando arquivos base...

type nul > src\main.cpp
type nul > src\display\display.h
type nul > src\display\display.cpp
type nul > src\network\wifi.h
type nul > src\network\wifi.cpp
type nul > src\network\controller.h
type nul > src\network\controller.cpp
type nul > src\ui\home.h
type nul > src\ui\home.cpp
type nul > src\ui\network.h
type nul > src\ui\network.cpp
type nul > src\ui\system.h
type nul > src\ui\system.cpp
type nul > src\ui\about.h
type nul > src\ui\about.cpp
type nul > src\theme\colors.h
type nul > src\theme\icons.h

echo Criando README.md...
(
echo # OmadaPanel
echo.
echo Network Monitor for TP-Link Omada using ESP32 CYD.
echo.
echo ## Hardware
echo - ESP32 CYD / ESP32-2432S028
echo - ST7789 Display
echo - XPT2046 Touch
echo.
echo ## Features
echo - WiFi status
echo - Gateway status
echo - Internet status
echo - OC200 status
echo - Page-based UI
echo - Touch navigation
) > README.md

echo.
echo Estrutura criada com sucesso!
echo.
dir
pause