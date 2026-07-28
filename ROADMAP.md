# Roadmap

This roadmap describes potential work after v1.0.0. It is directional rather than a release commitment.

## Near Term

- Add sanitized screenshots and hardware photos.
- Add host-side tests for parsing, validation, and state transitions.
- Document supported Omada controller and firmware versions.
- Improve setup and controller error feedback.

## Future

- Add OTA firmware updates with an explicit security model.
- Add dedicated gateway, access point, and switch dashboards.
- Improve touch calibration and UI polish.
- Evaluate configurable refresh intervals and controller ports.
- Evaluate certificate validation for controller HTTPS connections.

## Guiding Principles

- Preserve readability on the 320 × 240 ESP32 CYD display.
- Keep credentials and environment-specific values out of source control.
- Keep OpenAPI behavior isolated from display code.
- Prefer small, reviewable changes suitable for constrained hardware.
- Avoid dependencies unless their maintenance and memory costs are justified.
