# Security Policy

## Scope

This repository contains an educational, local C++17 console simulation. It is not a production port-management platform and must not be used as the source of truth for real cargo, shipping, customs, or safety decisions.

## Supported version

Security fixes are applied to the latest version on the default branch. There is no long-term support guarantee.

## Reporting a vulnerability

Please do not publish exploit details, private information, real container identifiers, credentials, or operational records in a public issue. Use GitHub's **Report a vulnerability** feature for this repository when it is enabled. If private vulnerability reporting is unavailable, contact the repository maintainer through the maintainer's GitHub profile before disclosing details publicly.

Include the affected version/commit, operating system, compiler, reproducible steps, and impact. Remove real personal or operational data from the report.

## Security design and limitations

- The program is local-only and does not open network connections or call external tracking APIs.
- The program does not request passwords, API keys, or access tokens.
- Runtime records are kept in memory and are not written to files.
- Interactive text input is bounded and rejects ASCII terminal-control characters.
- Container registration, ship count, and numeric weight input have documented application limits.
- GitHub workflows are configured to build/test the source and run CodeQL static analysis after the repository receives the relevant GitHub events; configuration does not mean a scan has already passed.
- No source-code or folder arrangement can prevent GitHub account takeover or malicious OAuth re-authorization. The account owner must protect authentication methods, recovery codes, sessions, tokens, OAuth applications, and repository permissions separately.
- Raw pointers are used intentionally to demonstrate the required linked structures. Their lifecycle is managed by the application, but this does not make the program suitable for hostile multi-user environments.

The safeguards above reduce common risks; they do not guarantee the absence of vulnerabilities. Do not enter real or confidential operational data.
