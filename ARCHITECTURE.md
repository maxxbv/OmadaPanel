# Architecture

OmadaPanel is a modular ESP32 firmware project. Its boundaries keep hardware drawing, network state, Omada controller communication, configuration, and screen rendering separate without introducing a heavyweight application framework.

## Runtime Flow

1. `setup()` initializes serial output, checks the recovery button, and initializes the display.
2. `ConfigManager` loads settings from ESP32 Preferences/NVS.
3. If required settings are absent, `SetupPortal` starts and `SetupScreen` displays access instructions.
4. If settings exist, the setup access point is disabled and `NetworkMonitor` connects to Wi-Fi.
5. `OmadaApi` authenticates, selects the controller site, and caches device and client data.
6. `ScreenManager` dispatches drawing and touch events for the active dashboard screen.
7. The main loop refreshes networking, Omada data, the active screen, and touch handling.

## Components

### Entry Point

`src/main.cpp` coordinates startup and the main event loop. It does not contain screen drawing or controller request logic.

### Configuration

`src/config/ConfigManager.*` reads, validates, migrates, and persists settings. NVS is the normal configuration source. An ignored `src/secrets.h` file can provide a local development fallback; the tracked `src/secrets.h.example` contains placeholders only.

`src/config/SetupPortal.*` owns setup-mode Wi-Fi scanning, the configuration form, validation, persistence, and reboot.

### Networking

`src/network/NetworkMonitor.*` owns Wi-Fi connection state and lightweight TCP reachability checks for the active gateway, internet endpoint, and configured controller.

### Omada OpenAPI

`src/omada/OmadaApi.*` owns HTTPS requests, OAuth token handling, site discovery, periodic refresh, response parsing, and cached API state. `src/omada/OmadaModels.h` defines the data transferred to UI screens.

### Display and UI

`src/display/display.*` encapsulates LovyanGFX configuration, touch input, and reusable drawing primitives. `src/display/Theme.h` centralizes the color palette.

`src/ui/` contains screen-specific drawing functions. `src/core/ScreenManager.*` owns the active screen, navigation order, periodic redraw, and About-screen touch handling.

## Data Flow

```text
Preferences/NVS or local fallback
              |
        ConfigManager
          /       \
 SetupPortal   NetworkMonitor
                    |
                 OmadaApi
                    |
              ScreenManager
                    |
             Display + screens
```

## Design Constraints

- The target is a resource-constrained ESP32 with a 320 × 240 display.
- Drawing remains synchronous and screen-oriented.
- The setup portal runs only when required configuration is missing.
- Omada API details remain outside UI modules.
- LovyanGFX remains encapsulated by the display module.
- Public files and diagnostic output must not disclose credentials or access tokens.

## Security Boundaries

- OAuth credentials and Wi-Fi credentials are sensitive even when stored locally.
- `src/secrets.h` must never be committed.
- The setup access point is intended only for initial provisioning and is disabled in normal mode.
- The firmware redacts secret fields from authentication response logging.
- Published screenshots and logs must be sanitized for IP addresses, MAC addresses, SSIDs, controller IDs, and tokens.

## Current Limitations

- There is no automated unit-test harness for hardware-independent parsing and state transitions.
- Controller TLS currently relies on the firmware's existing connection implementation; certificate-validation hardening should be handled in a future behavior-changing release.
- UI functions and global service instances limit dependency injection and host-side testing.
