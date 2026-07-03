# OmadaPanel

OmadaPanel is a compact ESP32 dashboard for TP-Link Omada environments. It runs on an ESP32 Cheap Yellow Display and shows controller-backed network status using the TP-Link Omada OpenAPI.

The project is designed for a small always-on rack or desk display: quick health checks, client counts, touch navigation, and first-run configuration without hardcoding production credentials.

> OmadaPanel is an independent community project and is not affiliated with, endorsed by, or sponsored by TP-Link.

## Hardware Required

- ESP32 CYD / ESP32-2432S028
- USB cable for flashing and power
- TP-Link Omada controller with OpenAPI access enabled
- PlatformIO-compatible development environment

## Features

- TP-Link Omada OpenAPI integration
- OAuth authentication
- Rack Health screen
- Clients screen
- Touch navigation
- Setup Portal
- Wi-Fi QR Code provisioning
- NVS configuration storage
- Optional local development fallback through `src/secrets.h`

## Screens

The current dashboard cycle includes rack health, home, clients, network, system, and about screens. The display layout is intentionally simple so it remains readable on a 320x240 landscape screen.

## Installation With PlatformIO

1. Install [PlatformIO](https://platformio.org/).
2. Clone this repository.
3. Open the project folder in PlatformIO.
4. Connect the ESP32 CYD / ESP32-2432S028 over USB.
5. Build the firmware:

```bash
platformio run
```

6. Upload the firmware:

```bash
platformio run --target upload
```

7. Open the serial monitor if you want to watch setup and connection logs:

```bash
platformio device monitor
```

## First Setup

On first boot, OmadaPanel checks for saved configuration in ESP32 NVS storage.

If configuration is missing, the device starts the protected setup access point named `OmadaPanel-Setup`. Connect to that network, open the setup portal address shown by the device, and enter only placeholder-style values like these:

- Wi-Fi network: `<wifi-ssid>`
- Wi-Fi password: `<wifi-password>`
- Controller IP or hostname: `<controller-host-or-ip>`
- Omada ID: `<omada-id>`
- Client ID: `<client-id>`
- Client Secret: `<client-secret>`

The controller field should contain only a host name or IP-style value. Do not include `http://`, `https://`, `/openapi`, or any path.

After saving, the configuration is stored in NVS and the device reboots. On the next boot, the setup access point remains disabled and OmadaPanel connects using the saved Wi-Fi and Omada settings.

## Development Fallback

`src/secrets.h` is supported only as an optional local development fallback.

Do not commit `src/secrets.h`.

Keep real Wi-Fi credentials, Omada IDs, OAuth client IDs, OAuth client secrets, tokens, and controller addresses out of Git history. Use placeholders in documentation, examples, screenshots, and issues.

## Documentation

- [Setup Guide](docs/setup.md)
- [Architecture](docs/architecture.md)
- [Roadmap](ROADMAP.md)
- [Changelog](CHANGELOG.md)

## License

OmadaPanel is released under the MIT License. See [LICENSE](LICENSE).
