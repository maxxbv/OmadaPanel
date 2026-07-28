# Changelog

All notable changes to OmadaPanel are documented in this file. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project uses [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2026-07-28

### Added

- TP-Link Omada OpenAPI integration with OAuth authentication.
- Gateway, switch, access point, performance, and client dashboard data.
- Touch-based cyclic screen navigation.
- Protected first-run setup portal with Wi-Fi scanning and QR provisioning.
- ESP32 Preferences/NVS configuration storage and recovery reset flows.
- PlatformIO build workflow for GitHub Actions.
- Open source contribution, security, issue, and pull request documentation.

### Security

- Removed environment-specific Wi-Fi credentials and private network addresses from tracked source.
- Added a placeholder-only local secrets template and expanded Git ignore rules.
- Documented credential rotation and repository-history cleanup requirements.

### Changed

- Promoted the firmware version to 1.0.0.
- Enabled common compiler warnings for project code.
- Consolidated and standardized public documentation.

## [0.3.0] - 2026-07-03

### Added

- Initial public preview of Omada controller integration, dashboard screens, setup portal, and NVS configuration.

[1.0.0]: https://github.com/maxxbv/OmadaPanel/compare/v0.3.0...v1.0.0
[0.3.0]: https://github.com/maxxbv/OmadaPanel/releases/tag/v0.3.0
