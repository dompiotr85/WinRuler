# Release Notes and Changelog

| Property | Value |
|---|---|
| Document ID | WR-PRJ-003 |
| Document version | 0.2 |
| Category | PRJ |
| Target audiences | ALL |
| Status | Approved |
| Priority | P2 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Unreleased — changes on develop relative to main

Source comparison on 2026-12-21: main `ec84bfe4e8a593cb4565c0d6a36696ab36508c9c`; develop `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; both declare application version 0.2.1. Main is the release branch; this does not mean a public binary release exists.

### Changed
- Standardized project-owned source terminology to American English, notably color and centimeter identifiers.
- Changed six persisted color-setting keys to American English (see Compatibility below).
- Completed and revised the structured project documentation.

### Fixed
- Corrected premature truncation of the centimeters-to-pixels conversion factor.
- Corrected orientation-specific PPI axis selection for marker labels.

### Compatibility
Back up the active WinRuler.db before updating. The six historical color-setting keys ending in _colour are not automatically migrated; current color keys take precedence, and previous custom colors may revert to defaults. Use the installation/user guide for a safe reset if required. Native color dialogs remain OS localized. No Linux release support or new published binary is established.

## Recorded release-branch baseline — 0.2.1

The main merge on 2026-12-10 (`ec84bfe4e8a593cb4565c0d6a36696ab36508c9c`) records the following already-integrated work. This is a source milestone, **not** a dated public release or a claim that artifacts were produced.

- Introduced Dynamic Localization Engine (DLE) and Settings Persistence Engine (SPE), including en_US, en_GB and pl_PL language packages and persisted language preference.
- Added localized extended file picker and GUI localization synchronization.
- Migrated wxWidgets/SQLite to Git submodules, transitioned to Visual Studio 18, improved Code::Blocks build handling and removed obsolete Xcode workspace.
- Improved version management and development documentation. The current develop gitlinks declare wxWidgets 3.3.5 and SQLite 3.55.0; the merge message's historical SQLite version claim does not override the pinned source.

The GitHub Releases collection returned no entries at review time. Earlier public release dates, tags and binary content were not established; no invented release history is included. For future releases, move only actually integrated entries into a version/date section after checking the release commit and artifacts.

## Maintenance

Keep Unreleased entries separate from verified published releases. Record version, verified publication date, tag/commit, user-visible additions, changes, fixes, removals, compatibility notes and known issues. Maintain traceability to the source state and actual distribution. See [Installation Guide](Documentation/User/installation-guide.md) and [Platform Support Matrix](Documentation/Project/platform-support-matrix.md).

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Separated features already on main (2026-12-10 merge) from post-main fixes/terminology; no fabricated release dates. |
