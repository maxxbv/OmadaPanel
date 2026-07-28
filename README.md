<p align="center">
  <img src="assets/banner.svg" alt="OmadaPanel — ESP32 network dashboard" width="100%">
</p>

<p align="center">
  <a href="https://platformio.org/"><img alt="PlatformIO" src="https://img.shields.io/badge/PlatformIO-ready-f5822a"></a>
  <a href="https://www.espressif.com/en/products/socs/esp32"><img alt="ESP32" src="https://img.shields.io/badge/ESP32-supported-e7352c"></a>
  <a href="https://www.arduino.cc/"><img alt="Arduino" src="https://img.shields.io/badge/Arduino-framework-00878f"></a>
  <a href="LICENSE"><img alt="MIT License" src="https://img.shields.io/badge/License-MIT-yellow"></a>
  <a href="https://github.com/maxxbv/OmadaPanel/actions/workflows/build.yml"><img alt="Build" src="https://github.com/maxxbv/OmadaPanel/actions/workflows/build.yml/badge.svg"></a>
</p>

<p align="center">
  <strong>An always-on ESP32 touchscreen dashboard for TP-Link Omada environments.</strong>
</p>

OmadaPanel turns an inexpensive ESP32 display into a dedicated network status console. It connects to an Omada Controller through OpenAPI, retrieves infrastructure and client data, and presents the information through a compact touch interface.

> OmadaPanel is an independent community project. It is not affiliated with, endorsed by, or sponsored by TP-Link.

## Why OmadaPanel?

Network dashboards usually require a browser, phone, or workstation. OmadaPanel provides a small, always-visible display for a desk, rack, lab, or network operations space—without keeping a full computer running.

It is also a practical embedded-systems project that combines networking, API integration, secure provisioning, persistent configuration, touch input, and UI design on resource-constrained hardware.

## Highlights

| Capability | Status |
|---|:---:|
| Omada OpenAPI authentication | ✅ |
| Gateway, switch, AP, and client views | ✅ |
| Touch-based screen navigation | ✅ |
| First-run Wi-Fi setup portal | ✅ |
| Configuration storage in NVS | ✅ |
| Recovery and configuration reset | ✅ |
| Automated PlatformIO build | ✅ |
| OTA firmware updates | Planned |
| Host-side automated tests | Planned |

## Hardware Preview

<p align="center">
  <img src="assets/Home.png" alt="OmadaPanel running on ESP32" width="700">
</p>

## Screens

The current firmware includes dedicated views for:

- Home overview
- Network status
- Connected clients
- Performance
- Rack health
- System information
- About and recovery controls
- First-run setup

Sanitized device photos and screen captures will be added under [`assets/screenshots`](assets/screenshots/README.md). Never publish screenshots containing SSIDs, IP addresses, MAC addresses, controller IDs, tokens, or credentials.

## Architecture

<p align="center">
  <img src="assets/diagrams/architecture.svg" alt="OmadaPanel architecture diagram" width="92%">
</p>

The firmware separates configuration, networking, Omada controller access, display primitives, and individual screens. At startup, it loads configuration from ESP32 Preferences/NVS. Missing configuration activates the setup portal; otherwise, the device connects to Wi-Fi and starts the dashboard refresh cycle.

See [`ARCHITECTURE.md`](ARCHITECTURE.md) for component boundaries, runtime flow, constraints, and security considerations.

## Hardware

- ESP32 CYD / ESP32-2432S028
- ST7789 320 × 240 display
- XPT2046 resistive touch controller
- USB cable for power and flashing
- 2.4 GHz Wi-Fi network
- TP-Link Omada Controller with OpenAPI enabled

## Software stack

- C++
- Arduino framework for ESP32
- PlatformIO
- LovyanGFX
- ArduinoJson
- QRCode by ricmoo
- TP-Link Omada OpenAPI

## Project structure

```text
OmadaPanel/
├── .github/                 # CI, issue templates, and PR template
├── assets/                  # Banner, diagrams, and screenshots
├── docs/                    # Setup documentation
├── src/
│   ├── config/              # NVS configuration and setup portal
│   ├── core/                # Screen lifecycle and navigation
│   ├── display/             # Display driver, touch, and theme
│   ├── network/             # Wi-Fi and reachability monitoring
│   ├── omada/               # OpenAPI client and data models
│   └── ui/                  # Dashboard screens
├── ARCHITECTURE.md
├── CHANGELOG.md
├── CONTRIBUTING.md
├── ROADMAP.md
├── SECURITY.md
└── platformio.ini
```

## Getting started

### Requirements

- Git
- PlatformIO CLI or PlatformIO IDE
- USB data cable
- Omada Controller with OpenAPI enabled

### Clone and build

```bash
git clone https://github.com/maxxbv/OmadaPanel.git
cd OmadaPanel
pio run -e esp32_cyd
```

### Upload

```bash
pio run -e esp32_cyd --target upload
```

### Serial monitor

```bash
pio device monitor
```

## Configuration

On first boot, connect to the `OmadaPanel-Setup` access point using the password displayed on the device. Open the portal address and provide:

- Wi-Fi SSID and password
- Controller hostname or IP address
- Omada ID
- OAuth client ID
- OAuth client secret

The controller value must not include `http://`, `https://`, `/openapi`, a port, or another path. The device stores the configuration in ESP32 Preferences/NVS and disables the setup access point after reboot.

For local development only, copy the placeholder file:

```bash
cp src/secrets.h.example src/secrets.h
```

`src/secrets.h` is ignored by Git. Never add real values to examples, documentation, screenshots, issues, logs, or commits. Read [`docs/setup.md`](docs/setup.md) and [`SECURITY.md`](SECURITY.md) before publishing changes.

## Continuous integration

GitHub Actions compiles the default PlatformIO environment on pushes and pull requests. The workflow validates that the firmware builds; it does not deploy or upload firmware.

## Roadmap

Planned work includes:

- Sanitized hardware photos and screen captures
- Automated tests for parsing and validation
- Improved setup and controller error feedback
- OTA firmware updates with an explicit security model
- Additional device-specific dashboards
- Stronger controller TLS certificate validation

See [`ROADMAP.md`](ROADMAP.md) for the maintained roadmap.

## Contributing

Focused pull requests, bug reports, and documentation improvements are welcome. Read [`CONTRIBUTING.md`](CONTRIBUTING.md) before contributing.

Do not attach unsanitized configuration, logs, screenshots, firmware binaries, or controller responses.

## Security

Security-sensitive reports should follow [`SECURITY.md`](SECURITY.md). Do not disclose credentials or exploitable details in public issues.

## License

Released under the [MIT License](LICENSE).

## Acknowledgements

- [PlatformIO](https://platformio.org/)
- [Espressif Arduino Core](https://github.com/espressif/arduino-esp32)
- [LovyanGFX](https://github.com/lovyan03/LovyanGFX)
- [ArduinoJson](https://arduinojson.org/)
- [QRCode](https://github.com/ricmoo/QRCode)
- TP-Link Omada OpenAPI
