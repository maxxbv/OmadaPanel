# Publishing Checklist

Use this checklist before making OmadaPanel public.

## Critical security actions

- [ ] Rotate the Wi-Fi password that previously appeared in `src/secrets.h`.
- [ ] Revoke and recreate the Omada OAuth client secret.
- [ ] Consider recreating the OAuth client ID and Omada application if supported.
- [ ] Confirm that the old controller identifiers no longer grant access.
- [ ] Do not reuse the old `.git` directory or its history.

The sanitized public package intentionally excludes `.git`, `.pio`, and `src/secrets.h`. A `.gitignore` entry is not sufficient when a secret has already existed in Git history.

## Local verification

- [ ] Copy `src/secrets.h.example` to `src/secrets.h` locally.
- [ ] Add newly rotated credentials only to the ignored local file or through the setup portal.
- [ ] Run `pio run -e esp32_cyd`.
- [ ] Upload and test every screen on the physical device.
- [ ] Confirm setup-mode and recovery behavior.
- [ ] Review serial output for secrets, tokens, private IPs, and identifiers.

## GitHub repository

- [ ] Create a new empty public repository named `OmadaPanel` under `maxxbv`.
- [ ] Do not initialize it with a README, license, or `.gitignore`; those files are already included.
- [ ] Initialize Git from this sanitized folder.
- [ ] Review `git status` before the first commit.
- [ ] Confirm `.pio/`, `.git/`, and `src/secrets.h` are absent.
- [ ] Push the `main` branch.
- [ ] Check that GitHub Actions completes successfully.

## Repository settings

Suggested description:

> ESP32 touchscreen dashboard for monitoring TP-Link Omada networks through OpenAPI.

Suggested topics:

`esp32`, `platformio`, `arduino`, `iot`, `embedded`, `dashboard`, `network-monitoring`, `omada`, `openapi`, `touchscreen`

## Presentation

- [ ] Add sanitized photos to `assets/screenshots/`.
- [ ] Add a short demo GIF when available.
- [ ] Pin the repository on the GitHub profile.
- [ ] Create the first release only after the public build succeeds.
