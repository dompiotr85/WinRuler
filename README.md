# WinRuler

**Project Overview**

| Property | Value |
|---|---|
| Document ID | WR-PRJ-001 |
| Document title | Project Overview |
| Document version | 0.3 |
| Category | PRJ |
| Target audiences | ALL |
| Status | Approved |
| Priority | Not assigned |
| Distribution targets | source-code, release |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## Overview

WinRuler is an independently developed desktop ruler. WinRuler is currently developed primarily for Windows. Its C++, wxWidgets and SQLite architecture is oriented toward cross-platform portability, with Linux and macOS as portability targets. Adaptation is expected to require relatively limited platform-specific modifications; the actual effort and compatibility must be established through implementation and verification. It is intended for developers, designers and other users who need to measure distances on screen.

- Horizontal and vertical on-screen ruler with centimeters, inches, picas and pixel units.
- Adjustable length, measurement markers, calibration, appearance and Windows snapping.
- Dynamic Localization Engine (DLE) with American English, British English and Polish packages.
- Settings Persistence Engine (SPE) for application preferences.

Physical accuracy depends on display density and calibration; verify against a known reference. The current drawing logic uses the first display's PPI entry and is not an automatic per-monitor calibration system.

## Use WinRuler

- [Platform Support Matrix](Documentation/Project/platform-support-matrix.md)
- [Application Installation Guide](Documentation/User/installation-guide.md)
- [User Guide and Troubleshooting](Documentation/User/user-guide.md)
- [Release Notes and Changelog](CHANGELOG.md)
- [Official GitHub Releases](https://github.com/dompiotr85/WinRuler/releases)

The source baseline reviewed declares version 0.2.1. The GitHub Releases collection was empty on 2026-12-21, so this README does not claim that a downloadable binary exists. Windows is the primary development platform; Linux targets are declared but unverified, macOS has no active workspace. Use a release's documented working directory; copying only the executable is insufficient for the current resource layout.

## Development and source documentation

`develop` is the active development branch and `main` is the release branch. Source checkout and dependency preparation are described in the [Development Guide](https://github.com/dompiotr85/WinRuler/blob/af62fc5fa7ae849b00b6fb189ee92642a833deaf/Documentation/Development/development-guide.md) and [Third-Party Dependency and Build Guide](https://github.com/dompiotr85/WinRuler/blob/af62fc5fa7ae849b00b6fb189ee92642a833deaf/Documentation/Development/third-party-build-guide.md). The full [Documentation Index](https://github.com/dompiotr85/WinRuler/blob/af62fc5fa7ae849b00b6fb189ee92642a833deaf/Documentation/README.md) is in the source repository. These online references identify the reviewed source snapshot; maintainers should update them to the associated release revision when distributing a new binary. The internal documentation is not required to be present in a compiled release.

Use the [project repository](https://github.com/dompiotr85/WinRuler) and [issues](https://github.com/dompiotr85/WinRuler/issues) for contributions and ordinary reports. See [Contribution and Branch Workflow](https://github.com/dompiotr85/WinRuler/blob/af62fc5fa7ae849b00b6fb189ee92642a833deaf/CONTRIBUTING.md) and [Code of Conduct](https://github.com/dompiotr85/WinRuler/blob/af62fc5fa7ae849b00b6fb189ee92642a833deaf/CODE_OF_CONDUCT.md) in the source. Report vulnerabilities according to [SECURITY.md](SECURITY.md).

## License

WinRuler is distributed under the [MIT License](LICENSE). Preserve applicable third-party notices when distributing builds.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Restored project branding and actual features, corrected binary-release broken local links, stated absence of published releases. |
| 0.3 | 2026-12-25 | Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed. |
