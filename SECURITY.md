# Security Policy

## Reporting a Vulnerability

Do not disclose exploitable vulnerabilities or credentials in a public issue. Contact the maintainer privately through the security contact configured on the GitHub repository. Include affected versions, reproduction steps, impact, and any suggested mitigation.

If private reporting has not yet been configured, open a public issue containing no sensitive details and ask the maintainer for a private contact channel.

## Supported Versions

Security fixes are targeted at the latest released version.

## Credential Handling

- Configure production devices through the setup portal and ESP32 NVS.
- Use `src/secrets.h` only for local development; it is ignored by Git.
- Keep `src/secrets.h.example` placeholder-only.
- Sanitize logs, screenshots, issue attachments, and build artifacts.
- Revoke and rotate any credential that has entered Git history, even if it was later deleted.
- Rewrite repository history before publication if secrets were committed, then invalidate all old clones and forks.
