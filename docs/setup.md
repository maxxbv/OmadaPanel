# Setup Guide

This guide explains how to flash OmadaPanel and complete first-run configuration without placing production credentials in source control.

## Requirements

- ESP32 CYD / ESP32-2432S028
- USB cable
- PlatformIO
- TP-Link Omada controller with OpenAPI enabled
- Omada OAuth client credentials created in your controller

## Build And Upload

Clone the repository and open it in PlatformIO.

Build the firmware:

```bash
pio run
```

Upload to the connected ESP32 board:

```bash
pio run --target upload
```

Optional serial monitor:

```bash
pio device monitor
```

## First Boot Setup Portal

When no saved configuration exists, OmadaPanel starts setup mode.

1. Connect your computer or phone to the protected setup network named `OmadaPanel-Setup`.
2. Open the setup portal address shown by the device.
3. Select your Wi-Fi network from the scanned list.
4. Enter the Wi-Fi password.
5. Enter the Omada controller host using a placeholder-style value such as `<controller-host-or-ip>`.
6. Enter Omada OpenAPI values using placeholders such as `<omada-id>`, `<client-id>`, and `<client-secret>`.
7. Save the form.

The device stores the configuration in ESP32 Preferences/NVS and reboots. After reboot, setup mode stays disabled because configuration now exists.

## Controller Host Format

The controller field accepts only a host name or IP-style value.

Use:

```text
<controller-host-or-ip>
```

Do not use:

```text
https://<controller-host-or-ip>
<controller-host-or-ip>/openapi
<controller-host-or-ip>/any/path
```

The firmware builds the Omada OpenAPI base URL internally.

## Optional Development Fallback

For local development only, copy `src/secrets.h.example` to `src/secrets.h`. The firmware can use it as a fallback when NVS configuration is unavailable.

If you create this file, keep every value local and private. Never commit real credentials, tokens, Omada IDs, client IDs, client secrets, controller addresses, Wi-Fi names, or Wi-Fi passwords.

Use placeholders in examples and support requests:

```cpp
#define WIFI_SSID "<wifi-ssid>"
#define WIFI_PASS "<wifi-password>"
#define OMADA_CONTROLLER_IP "<controller-host-or-ip>"
#define OMADA_ID "<omada-id>"
#define OMADA_CLIENT_ID "<client-id>"
#define OMADA_CLIENT_SECRET "<client-secret>"
```

## Resetting Configuration

To return the device to setup mode, hold the ESP32 BOOT button for five seconds during startup or confirm the reset action on the About screen. Both flows clear saved configuration and restart the device. Avoid publishing private configuration values while troubleshooting.

## Troubleshooting

- If the setup network does not appear, confirm the device has no saved configuration or clear NVS.
- If Omada authentication fails, verify OpenAPI is enabled and the OAuth credentials are active.
- If the controller cannot be reached, confirm the controller host field contains only a host name or IP-style value, with no scheme or path.
- If the screen remains on setup mode after saving, check serial logs and confirm the device rebooted successfully.

## Public Safety Checklist

Before publishing screenshots, logs, examples, or bug reports, remove:

- Real Wi-Fi network names and passwords
- Controller addresses
- Omada IDs
- OAuth client IDs
- OAuth client secrets
- Access tokens and refresh tokens
- Any personal or site-specific data
