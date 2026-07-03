# Architecture

OmadaPanel is split into small firmware modules so display code, controller access, and first-run configuration can evolve independently.

## Runtime Overview

At boot, the firmware loads configuration from ESP32 Preferences/NVS. If required settings are missing, the device enters setup mode and shows the setup screen while the protected setup portal is active. If configuration exists, the setup access point is disabled, Wi-Fi connects in station mode, and the dashboard screens begin using Omada API data.

## Main Components

### Configuration

`ConfigManager` owns reading and writing persisted settings through ESP32 Preferences/NVS. Stored values include Wi-Fi credentials, Omada controller host, Omada ID, OAuth client ID, and OAuth client secret.

`SetupPortal` starts only when configuration is missing. It provides a protected setup access point, scans nearby Wi-Fi networks, serves the setup form, validates the controller host field, saves configuration, and reboots after a successful save.

### Omada API

`OmadaApi` handles controller communication through the TP-Link Omada OpenAPI. It performs OAuth authentication, loads the selected site, refreshes device and client data, and exposes typed model getters for the UI.

The UI reads API data through models such as gateway, switch, access point, and client statistics objects. Existing count-based getters remain available for screens that still use compact summary values.

### Display And Screens

The display layer uses the project theme and LovyanGFX access pattern. Screen classes are responsible for drawing one dashboard view each, while `ScreenManager` controls the cyclic navigation order.

Current dashboard screens include:

- Rack Health
- Home
- Clients
- Network
- System
- About

The setup screen is separate from the dashboard cycle and is shown only while the setup portal is active.

### Touch Navigation

Touch input advances through the screen cycle. The dashboard layout stays intentionally compact because the target display is 320x240 landscape.

## Data Flow

1. Configuration is loaded from NVS.
2. Normal mode connects to Wi-Fi and initializes Omada API access.
3. Omada API authenticates with OAuth and retrieves site, device, and client data.
4. Screens request data through Omada API getters.
5. The display redraws the active screen using the latest cached values.
6. Periodic refresh keeps device and client statistics current without requiring a fresh login every cycle.

## Security Notes

- Do not commit `src/secrets.h` with real values.
- Do not publish OAuth client secrets, tokens, Omada IDs, controller addresses, or Wi-Fi credentials.
- Public examples should use placeholders only.
- Setup mode should run only when configuration is missing.
- Normal mode should not leave the setup access point running.

## External Services

OmadaPanel talks to a TP-Link Omada controller through the Omada OpenAPI. It is not affiliated with TP-Link.
