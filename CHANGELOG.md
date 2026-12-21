# Release Notes and Changelog

| Property | Value |
|---|---|
| Document ID | WR-PRJ-003 |
| Document version | 0.1 |
| Category | PRJ |
| Target audiences | ALL |
| Status | Approved |
| Priority | P2 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Unreleased
The following changes are recorded from the known development history. Their inclusion in a particular distributed release has not been independently established. Confirm the final source revision and release tag before moving entries into a dated release section.

### Added
- Dynamic Localization Engine (DLE) with maintained American English, British English and Polish language packages.
- Settings Persistence Engine (SPE) with persistent application language selection.
- Extended file picker controls integrated with the options interface.
- Structured project architecture, technical, development, QA, operations and user documentation.

### Changed
- Standardized source terminology toward American English, including color and centimeter terminology.
- Updated build workspaces to Visual Studio 18 and removed the obsolete Visual Studio 17 and macOS/Xcode workspaces from the known development scope.
- Moved SQLite dependency management to a Git submodule.
- Retained the native operating system color dialog rather than a custom localized color dialog.

### Fixed
- Corrected premature rounding in centimeter-to-pixel conversion.
- Corrected inconsistent display-density axis selection affecting marker labels.
- Adjusted Code::Blocks DLL cleanup to the post-build stage.

### Compatibility notes
The settings key terminology change may make older WinRuler.db files incompatible. Back up settings before updating; follow the settings recovery guide if reset is necessary. Native color dialogs may use the operating system language. Linux build configurations remain unverified.

## Historical release information
Application version 0.2.1 was recorded in the last available documentation baseline. Its release date, tag, artifact inventory and complete historical change list have not been independently recovered. This is not a claim that 0.2.1 was publicly released or that every Unreleased change belongs to it. Preserve any existing verified historical entries when integrating this file.

## Changelog maintenance
For each accepted release, add version, verified publication date, source tag or revision, user-visible additions, changes, fixes, removals, compatibility notes and known issues. Keep Unreleased entries separate until their inclusion is confirmed. Do not invent historical dates or release contents.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
