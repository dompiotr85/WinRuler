# Settings Data Lifecycle and Recovery

| Property | Value |
|---|---|
| Document ID | WR-OPS-002 |
| Document version | 0.1 |
| Category | OPS |
| Target audiences | END, DEV, MNT |
| Status | Approved |
| Priority | P2 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Settings data lifecycle
The Settings Persistence Engine (SPE), implemented principally by CSettingsManager, persists application preferences in SQLite `WinRuler.db`. The last known implementation uses the process working directory. This is not necessarily the executable directory. Language packages are separate databases and must not be treated as user settings. WR-TEC-006 and WR-TEC-007 govern actual schema and keys.

## Creation and normal use
Use a writable working directory appropriate to the release. On first launch, verify creation and default settings behavior against the applicable version. Close normally to allow persistence. Do not manually edit the database while WinRuler is running. A database copied from a different version may contain incompatible keys; no automatic migration guarantee is established.

## Backup
Close WinRuler and ensure no other process is writing the database. Identify the actual database path, copy the file to a separate safe location and label the backup with date and application version. If SQLite sidecar files exist, do not discard them or copy a live database inconsistently; use an appropriate SQLite backup mechanism or obtain a cleanly closed database. Verify the backup can be read; retain the original until recovery is successful.

## Recovery and reset
1. Close the application and back up the existing database and relevant sidecars safely.
2. Check working directory, permissions, free space and whether the correct file is being used.
3. For suspected corruption, inspect a copy using SQLite integrity_check; do not repair the only original.
4. To reset, move the closed database out of the active directory rather than deleting the only copy. Launch and verify whether the version recreates defaults.
5. To restore, close the application, preserve the current database, restore a known compatible backup and verify settings after restart.

The known British-to-American terminology refactor changed settings keys (including color and measurement terminology). Older databases may require reset; retain a backup and do not assume compatibility. Do not manually rename keys without a version-specific migration specification.

## Maintainer verification
Use isolated fixtures for missing, corrupt, incompatible and read-only databases. Record expected behavior, actual outcome and evidence under WR-QAS-001. Do not claim automatic recovery or migration without implementation evidence. Treat settings data as user data and avoid publishing it in logs or release archives.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
