# Project Overview

| Property | Value |
|---|---|
| Document ID | WR-PRJ-001 |
| Document version | 0.1 |
| Category | PRJ |
| Target audiences | ALL |
| Status | Approved |
| Priority | Not assigned |
| Distribution targets | source-code, release |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Overview
WinRuler is a Windows desktop ruler application written in C++ using wxWidgets and SQLite. It provides on-screen measurement, ruler markers, configurable appearance and multilingual interface support. It is developed as an independent software project.

## Features
- On-screen ruler and measurement units, with marker and ruler configuration controls.
- Dynamic Localization Engine (DLE) for supported interface translations.
- Settings Persistence Engine (SPE) for persistent preferences.
- Extended file picker controls and native operating system color selection.

Physical measurement accuracy depends on display characteristics; verify against a known reference where accuracy matters.

## Getting started
Consult the [Platform Support Matrix](Documentation/Project/platform-support-matrix.md), [Installation Guide](Documentation/User/installation-guide.md) and [User Guide](Documentation/User/user-guide.md). Use the official release channel and select a package appropriate for your architecture. See [Release Notes](CHANGELOG.md) for changes and compatibility notes. No current release download or minimum OS version is asserted here without release evidence.

## Development
The project uses C++, wxWidgets and SQLite. The last known build configurations include Visual Studio 18 on Windows and Code::Blocks/GCC configurations for Windows and Linux; Linux is unverified. Use `develop` for active development and `main` for the release state. Follow the [Development Guide](Documentation/Development/development-guide.md) and [Third-Party Dependency and Build Guide](Documentation/Development/third-party-build-guide.md) for the actual dependency pins and build steps.

## Documentation and contribution
The [Documentation Index](Documentation/README.md) provides the complete source documentation inventory. Read [CONTRIBUTING.md](CONTRIBUTING.md), [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) and [SECURITY.md](SECURITY.md) before contributing or reporting security issues. The [LICENSE](LICENSE) file defines the applicable license terms; this overview does not replace them.

## Project status
The last recorded application version is 0.2.1; consult the actual release metadata for current availability. Documentation and configured targets are not proof of release readiness. The project uses risk-based verification and progressive automation; see the QA documentation for acceptance requirements.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
