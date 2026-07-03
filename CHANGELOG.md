# Changelog

All notable changes to OmadaPanel will be documented in this file.

## [0.3.0] - 2026-07-03

### Added

- First Public Preview.
- TP-Link Omada OpenAPI integration.
- OAuth authentication flow for controller access.
- Rack Health screen for gateway, switch, and access point status.
- Clients screen with total, wireless, wired, and guest counts.
- Touch-based cyclic screen navigation.
- Protected first-run Setup Portal.
- Wi-Fi QR Code provisioning screen.
- ESP32 Preferences/NVS configuration storage.
- Public release documentation, setup guide, architecture notes, roadmap, and MIT license.

### Notes

- `src/secrets.h` remains an optional local development fallback and must not be committed with real credentials.
- This preview is intended for testing on ESP32 CYD / ESP32-2432S028 hardware.
