# Contributing to OmadaPanel

Thank you for helping improve OmadaPanel. Keep contributions focused, reviewable, and compatible with the project's constrained ESP32 target.

## Before You Start

- Search existing issues before opening a new one.
- Discuss large features or behavior changes in an issue first.
- Never publish credentials, tokens, SSIDs, IP addresses, MAC addresses, controller IDs, or unsanitized logs.
- Keep unrelated cleanup out of feature and bug-fix pull requests.

## Development Workflow

1. Fork the repository and create a branch from the default branch.
2. Make the smallest change that solves the issue.
3. Build the `esp32_cyd` environment with `pio run -e esp32_cyd`.
4. Test hardware-dependent changes on an ESP32 CYD when possible.
5. Update documentation and `CHANGELOG.md` when the public behavior changes.
6. Open a pull request using the repository template.

## Code Style

- Follow the style of the surrounding C++ code.
- Keep hardware access inside its existing module boundary.
- Avoid dynamic allocation in frequently executed paths when practical.
- Prefer clear names and small functions over clever abstractions.
- Do not add a dependency without explaining its memory, maintenance, and licensing impact.
- Treat compiler warnings as issues to investigate, not suppress by default.

## Pull Request Checklist

- The firmware builds without new warnings introduced by the change.
- Existing behavior is preserved unless the pull request explicitly documents a change.
- No secrets or environment-specific values are included.
- Documentation and examples use placeholders.
- The pull request explains testing performed and hardware used.
