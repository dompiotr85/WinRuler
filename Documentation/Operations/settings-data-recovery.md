# Settings Data Lifecycle and Recovery

| Property | Value |
|---|---|
| Document ID | WR-OPS-002 |
| Document version | 0.2 |
| Category | OPS |
| Target audiences | END, DEV, MNT |
| Status | Approved |
| Priority | P2 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Scope and implementation

SPE (CSettingsManager) persists text key/value preferences in SQLite `WinRuler.db`, in the process working directory established at startup, not necessarily beside the executable or in AppData. Source baseline: develop `af62fc5fa7ae849b00b6fb189ee92642a833deaf` (0.2.1). DLE language packages are separate, read-only data. WR-TEC-006 and WR-TEC-007 describe the database and 23-key registry (22 main frame keys plus locale_identifier).

A missing file is detected before manager initialization; the first locale read may create the file/table. Schema creation does not insert defaults. Missing recognized values retain initialized state. A group save updates supplied keys without deleting unknown keys; locale is saved separately on successful language selection. No automatic migration, schema version, general value validation, automatic backup or guaranteed recovery is implemented.

## 2. Safe backup

Close WinRuler and any other process accessing the database. Identify the actual CWD (shortcut Start in or launch directory), then copy the closed database to a separate backup location, keeping version/date information. Preserve journal or WAL sidecars if present; for a database that cannot be safely closed, use a supported SQLite backup operation rather than copying the live main file alone. Verify the backup on a disposable copy using `PRAGMA integrity_check;` (expected ok). Retain the original until restore is proven. Do not put user settings into a source commit, release archive or shared log.

## 3. Failure triage

| Symptom | Action |
|---|---|
| Different settings after changing launch method | Identify actual CWD; separate CWDs can have separate WinRuler.db files. |
| Cannot load/save preferences | Check actual path, directory write permissions, free space and other database users. SQLite busy timeout is 3000 ms. |
| Database is readable but values are wrong | Compare a copy against the exact WR-TEC-007 keys/types/ranges; SQLite integrity alone does not validate logical settings. |
| Language activates but cannot save | Current locale remains active; later startup may choose a different locale. Check persistence error and permissions. |
| Corrupt or incompatible data | Preserve the complete original. Restore a known compatible backup or reset in isolation. |

## 4. Reset and restore

1. Close the program; make a safe backup of the complete database state.
2. Move the active closed database out of its working directory (do not delete the only copy). Keep the backup away from application-managed files.
3. Launch with the intended CWD. The missing file triggers first-run detection; a normal settings operation creates the database and schema. Verify defaults and explicitly select the desired language and preferences. Close normally, then verify restart.
4. To restore, close the program, preserve the current database, restore a known compatible closed backup to the exact CWD, and restart. Keep both versions until settings are verified.
5. If corruption or unusual journal state persists, stop and inspect a copy rather than attempting repair on the only original.

## 5. Terminology compatibility

The pre-refactoring settings schema used the same table but six differently spelled keys:

| Historical | Current |
|---|---|
| ruler_scale_colour | ruler_scale_color |
| ruler_background_colour | ruler_background_color |
| ruler_background_start_colour | ruler_background_start_color |
| ruler_background_end_colour | ruler_background_end_color |
| ruler_first_marker_colour | ruler_first_marker_color |
| ruler_second_marker_colour | ruler_second_marker_color |

The persisted ruler_units ordinal for centimeters remains 0; locale_identifier is unchanged. The current reader ignores the six historical names. If both old and current names exist, the current names take precedence; a successful snapshot may create new names and leave the old ones. Reset is the simplest recovery when preserving custom preferences is unnecessary. For controlled preservation, start with a verified disposable copy: for each mapping, copy a validated historical value only if the corresponding current key does not exist. Preserve existing current values, leave unrelated keys unchanged and review all six mappings. Perform any conversion as a single transaction in an SQLite editor on the copy, verify key/value correctness and integrity, then test the copy with the target version before considering replacement. No migration tool or automatic cleanup is implemented; do not edit the live file or overwrite newer values. Back up before any replacement.

## 6. Maintainer verification

Use isolated missing, corrupt, incompatible, invalid-value and read-only fixtures. Verify the actual path, first-run condition, default behavior, save and reload, error paths and independent locale operation under WR-QAS-001. Store evidence without user-specific paths or private data. No recovery scenario has been runtime-tested in this documentation review.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Specified actual first-run and save semantics, six-key compatibility and precedence, closed-copy backup/reset/restore. |
