# Settings Database Specification and Key Registry

| Property | Value |
|---|---|
| Document ID | WR-TEC-007 |
| Document version | 0.2 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification defines the physical SQLite settings database used by the WinRuler Settings Persistence Engine (SPE), the complete set of setting keys consumed and produced by the current application, their logical types, default sources, serialization and deserialization contracts, and compatibility boundaries.

SPE architecture and responsibilities are described in [WR-ARC-004](../Architecture/spe-architecture.md). The detailed manager API and transaction implementation are described in [WR-TEC-006 — SPE Technical Specification](spe-technical-specification.md). Operational backup, recovery and compatibility procedures are described in [WR-OPS-002 — Settings Data Lifecycle and Recovery](../Operations/settings-data-recovery.md). The DLE's separate, read-only language package format is defined in [WR-TEC-004](language-database-specification.md).

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`; Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static inspection of source, including literal read/write key extraction and comparison, initializers, serialization routines and GUI constraints. All 29 first-party source/header blobs and three language package blobs were checked against the remote tree. The settings database is not a tracked database blob in this tree; its schema is derived from the creating SQL. Illustrative SQL behaviors and the registry comparison query were checked in an isolated in-memory SQLite 3.55.0 instance (not the WinRuler runtime).
- No user-local repository or actual user settings database was inspected or modified. No WinRuler build, execution or runtime test was performed.
- The owner-reported documentation commits after the pinned revision do not constitute verified remote publication; the source baseline remains the current remote develop revision.

## 2. Database identity and lifecycle

| Property | Implementation |
|---|---|
| Filename | `WinRuler.db` |
| Format | SQLite database |
| Location | `wxGetCwd() + "/WinRuler.db"` supplied by `CApplication` |
| Path resolution | `CSettingsManager` attempts `wxFileName::MakeAbsolute()` and stores `GetFullPath()`; an empty/unresolvable path is logged, with the path cleared on resolution failure. |
| Access flags | `SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE` |
| Busy timeout | 3000 ms, configured on each open |
| Schema initialization | `CREATE TABLE IF NOT EXISTS` on each successful open |
| Connections | Opened per operation and released via RAII |
| Application-managed schema version | None implemented |
| Application-managed encryption | None implemented |

The location is working-directory-dependent, not necessarily the executable directory or a per-user configuration directory. The constructor resolves a path but does not open or create the database. The first open during startup normally occurs when `CApplication::InitializeApplicationLanguage()` reads `locale_identifier`.

`ApplicationExecutedForTheFirstTime()` tests the existence of the database file before manager initialization. This is a file-existence heuristic, not a check for complete or valid settings. A new database is initially empty: schema creation does not insert default rows. Even a load operation can create the database or table. The first-run centering decision is based on the earlier file-existence result.

The application creates portable key-value data, not a template database shipped with predefined rows. A failed operation does not necessarily mean the file was not created.

## 3. Physical schema

The following SQL is exactly the creating statement in `Source/CSettingsManager.cpp`, formatted for readability:

```sql
CREATE TABLE IF NOT EXISTS Settings (
    Key TEXT PRIMARY KEY,
    Value TEXT NOT NULL
);
```

| Column | Declared type | Constraints | Meaning |
|---|---|---|---|
| `Key` | TEXT | PRIMARY KEY | Exact setting identifier. |
| `Value` | TEXT | NOT NULL | Serialized application value. Empty text is permitted. |

The default table is an ordinary SQLite rowid table with a primary-key index. There is no explicit collation, default clause, foreign key, check constraint, STRICT clause or WITHOUT ROWID clause. Text affinity is not strict logical-type validation. No application-defined schema-version table, trigger or additional index is created by SPE. The manager does not inspect a pre-existing schema for exact equivalence before using it.

Important distinction: `Key TEXT PRIMARY KEY` does not explicitly declare NOT NULL. In the ordinary SQLite table created here, SQL can accept a NULL primary-key value. This was reproduced using the exact DDL in an in-memory SQLite instance. SPE rejects NULL text columns when reading and does not permit empty keys when saving. An externally modified table may therefore contain rows that are SQL-valid but unacceptable to the application. Do not equate SQLite constraint acceptance with application-level validity.

Keys are compared exactly; there is no case folding, whitespace trimming or spelling normalization. With this DDL, the default SQLite comparison is case-sensitive for text keys. The C++ dispatch in `CMainFrame` and the single-key lookup use literal identifiers.

## 4. Logical model and ownership

```mermaid
flowchart TD
    A["CApplication"] -->|"loadSetting(locale_identifier)"| M["CSettingsManager"]
    O["COptionsDialog"] -->|"saveSetting(locale_identifier)"| M
    F["CMainFrame"] -->|"loadSettings / saveSettings (22 recognized keys)"| M
    O -->|"updates runtime fields / calibration"| F
    M --> D[("WinRuler.db / Settings")]
```

The manager exchanges `TSettingsMap = std::map<wxString, wxString>` or a single `wxString` key/value. It is not a typed schema registry and does not own application defaults, enum meaning or control constraints. It accepts nonempty keys, including unknown keys. Application code determines which values are consumed.

The main-frame serializer writes 22 literal keys; its deserializer recognizes exactly the same 22. `locale_identifier` is read by `CApplication` and saved separately by `COptionsDialog`. The current registry therefore contains 23 keys, not a constraint on the number of rows in any particular database. A database may omit known keys or contain unknown or historical keys.

## 5. Settings key registry

Defaults below describe initialized application state or startup fallback when a key is absent. They are NOT SQL DEFAULT clauses. All rows use TEXT storage; the logical type describes the program's intended representation. Color defaults are the corresponding HTML RGB representations of the source RGB initializers.

### 5.1 Language

| Key | Logical type | Default / fallback | Meaning and consumer |
|---|---|---|---|
| `locale_identifier` | Locale identifier | `en_US` | Requested DLE language; read by CApplication and saved by COptionsDialog after successful runtime activation. |

The supported filename/locale syntax is `ll_CC` with lowercase ASCII language and uppercase ASCII country letters. The currently shipped locales are en_US, en_GB and pl_PL. A syntactically valid value still requires an available and loadable package. Failure to activate the requested locale leads to the default attempt; failure to activate the default prevents application initialization. Startup fallback does not rewrite the setting. See [WR-TEC-003](dle-technical-specification.md).

### 5.2 Ruler orientation, units and size

| Key | Logical type | Default | Runtime member and meaning |
|---|---|---|---|
| `ruler_position` | ERulerPosition ordinal | `1` | `m_eRulerPosition`; scale orientation. |
| `ruler_units` | ERulerUnits ordinal | `0` | `m_eRulerUnits`; measurement units. |
| `ruler_length` | Integer, px | `800` | `m_iRulerLength`; ruler length. |
| `ruler_minimum_length_limit` | Integer, px | `100` | `m_iRulerMinimumLengthLimit`; minimum ruler length used by resize and length-dialog logic. |

### 5.3 Ruler appearance

| Key | Logical type | Default | Runtime member and meaning |
|---|---|---|---|
| `ruler_background_type` | ERulerBackgroundType ordinal | `1` | `m_eRulerBackgroundType`; background mode. |
| `ruler_scale_color` | RGB color | `#000000` | `m_cRulerScaleColor`; scale color. |
| `ruler_background_color` | RGB color | `#FFA477` | `m_cRulerBackgroundColor`; solid background color (255, 164, 119). |
| `ruler_background_start_color` | RGB color | `#FFC477` | `m_cRulerBackgroundStartColor`; gradient start (255, 196, 119). |
| `ruler_background_end_color` | RGB color | `#FF8E3D` | `m_cRulerBackgroundEndColor`; gradient end (255, 142, 61). |
| `ruler_background_image_path` | Path string | Empty string | `m_sRulerBackgroundImagePath`; selected background image. |
| `ruler_first_marker_color` | RGB color | `#0000FF` | `m_cFirstMarkerColor`; first marker. |
| `ruler_second_marker_color` | RGB color | `#FF0000` | `m_cSecondMarkerColor`; second marker. |

All appearance keys are serialized regardless of the active background mode. The two marker positions are initialized in memory (0 and -1) but are not persisted by the current serializer.

### 5.4 Window behavior

| Key | Logical type | Default | Runtime member and meaning |
|---|---|---|---|
| `ruler_always_on_top` | Boolean text | `true` | `m_bAlwaysOnTop`; requested stay-on-top behavior. |
| `ruler_transparency` | Boolean text | `false` | `m_bRulerTransparency`; transparency enabled. |
| `ruler_transparency_value` | Byte, decimal text | `255` | `m_iRulerTransparencyValue`; opacity value (0–255). |
| `window_position` | Coordinate pair | No fixed serialized default | `GetPosition()` / `SetPosition()`; frame position using x:y. |

The frame starts with wxWidgets default position/size; first-run logic may center it. A saved position is passed to `SetPosition()` when loaded. The setting is not a monitor identifier. Runtime transparency also depends on toolkit support. The stored opacity is retained when transparency is disabled; the application attempts to apply 255 in the disabled case.

### 5.5 Calibration

| Key | Logical type | Default source | Runtime member and meaning |
|---|---|---|---|
| `vertical_ppi` | Integer, pixels per inch | `wxDisplay(0).GetPPI().GetY()` | `g_vPixelPerInch[0].y`; vertical calibration. |
| `horizontal_ppi` | Integer, pixels per inch | `wxDisplay(0).GetPPI().GetX()` | `g_vPixelPerInch[0].x`; horizontal calibration. |

Startup populates the vector using wxDisplay for each detected display before loading settings. Only index 0 is persisted by these two keys. There is no fixed numeric PPI default, per-monitor key namespace, monitor identity or automatic validation of saved PPI against current display characteristics. The implementation accesses index 0; it assumes the display vector is populated.

### 5.6 Snapping

| Key | Logical type | Default | Runtime member and meaning |
|---|---|---|---|
| `snap_to_edges` | Boolean text | `true` | `m_bSnapToEdgesOfScreen`; snap to screen edges. |
| `snap_to_edges_distance` | Integer, px | `4` | `m_iSnapToEdgesOfScreenDistance`; proximity threshold. |
| `snap_to_other_windows` | Boolean text | `true` | `m_bSnapToOtherWindows`; snap to other windows. |
| `snap_to_other_windows_distance` | Integer, px | `4` | `m_iSnapToOtherWindowsDistance`; proximity threshold. |

The additional-features controls and relevant snapping behavior are platform-specific (WR_WINDOWS). The main-frame serializer and deserializer include all four keys independently of the platform-specific controls.

### 5.7 Registry reconciliation

| Group | Number of keys |
|---|---:|
| Language | 1 |
| Orientation, units and size | 4 |
| Appearance | 8 |
| Window behavior | 4 |
| Calibration | 2 |
| Snapping | 4 |
| Total | 23 |

No literal read-only or write-only main-frame setting key was found. All 22 main-frame keys appear in both `LoadApplicationSettings()` and `SaveApplicationSettings()`. The distinct language key appears in the application startup reader and the options-dialog writer. This inventory does not include translation identifiers or unpersisted UI fields.

## 6. Enumeration representations

The three enums are defined in `Source/WRUtilities.h` without explicit integer assignments. Their declarations establish the current zero-based ordinal mapping. The application stores decimal ordinals, not symbolic names or localized strings.

| Stored value | ERulerPosition | ERulerUnits | ERulerBackgroundType |
|---|---|---|---|
| `0` | rpLeft | ruCentimeters | btSolid |
| `1` | rpTop | ruInches | btGradient |
| `2` | rpRight | ruPicas | btImage |
| `3` | rpBottom | ruPixels | — |

Changing enum ordering or adding values before existing entries can silently change interpretation of persisted ordinals. Future code changes should preserve numeric compatibility or explicitly migrate affected values. No enum migration or range check is present in the current deserializer.

## 7. Serialization and deserialization

| Logical format | Write operation | Read operation | Canonical example |
|---|---|---|---|
| Locale | Current identifier from DLE | Single string load, then DLE activation | `en_US` |
| Enum | `wxString::Format("%d", enum)` | `static_cast<Enum>(wxAtoi(Value))` | `1` |
| Integer / PPI / px | `wxString::Format("%d", value)` | `static_cast<int>(wxAtoi(Value))` | `800` |
| Opacity | Decimal formatting of wxByte | `static_cast<int>(wxAtoi(Value))` assigned to wxByte | `255` |
| Boolean | Conditional `"true"` or `"false"` | Exact comparison to `wxString("true")` | `true` |
| Color | `GetAsString(wxC2S_HTML_SYNTAX)` | `static_cast<wxColor>(Value)` | `#FFA477` |
| Path | wxString directly | wxString directly | `C:\Images\Ruler.png` |
| Coordinates | `wxString::Format("%d:%d", x, y)` | `ParsePosition(Value)` | `-20:100` |

The path example shows literal Windows backslashes in a Markdown code span, not a C++ string literal or SQL escape sequence. File paths and other values are bound as text parameters, not concatenated into SQL statements.

### 7.1 Text binding and decoding

`bindText()` converts wxString to UTF-8 and uses `sqlite3_bind_text64()` with the byte length, SQLITE_TRANSIENT and SQLITE_UTF8. Empty values are explicitly bound as empty text rather than NULL. Conversion or binding failures are reported.

`readText()` rejects SQLITE_NULL, obtains the UTF-8 pointer and byte length using SQLite, converts with `wxString::FromUTF8(pointer, length)`, and rejects a nonzero-length input yielding an empty converted string. It does not enforce that the original SQLite storage class is TEXT. An empty value is valid, including the default image path.

### 7.2 Numeric and Boolean parsing limitations

The current bulk loader uses `wxAtoi()`, not a checked integer conversion with complete-input validation. It directly assigns integer fields and casts enum values without checking allowed ranges. It does not validate parsed colors with `IsOk()`. Malformed or out-of-domain values can therefore affect runtime state rather than reliably restoring defaults. Opacity is assigned to a byte from the parsed integer without explicit clamping; callers must not depend on out-of-range values being rejected.

Only exact lowercase `true` evaluates to true; any other string is interpreted as false, including `True`, `1` or empty text. This is not a general Boolean parser.

`ParsePosition()` uses `std::sscanf(..., "%d:%d", &x, &y)`. Two successful conversions yield the parsed point; otherwise it logs an error and returns (0, 0). It does not require full-string consumption or check screen bounds; negative coordinates are representable.

## 8. Constraints and validation boundaries

| Setting family | Intended domain / GUI constraint | Actual database-load enforcement |
|---|---|---|
| Locale | DLE locale syntax, availability and loadability | DLE activation validates; startup fallback as described above. |
| Enums | Ordinals in section 6 | No explicit range check before cast. |
| Ruler length | At least current minimum; length-dialog spin control maximum 2000 | Direct integer assignment. Loaded length is not explicitly validated. |
| Minimum length | Positive usable pixel length (default 100) | No explicit range check. |
| Colors | Valid wxColor, canonical RGB output | Parsed without explicit validity check. |
| Background image | Empty or usable path; image mode loads PNG via the image preparation routine | Path stored verbatim; image-loading failure is logged if image mode attempts loading. |
| Transparency | Boolean flag; slider range 0–255 | Exact Boolean comparison; byte assignment without explicit range validation. |
| Window position | Two integer coordinates | Parse fallback (0, 0) on conversion failure; no bounds check in parser. |
| Calibration | Positive usable PPI values for measurement conversion | No positive/range validation; calibration buttons increment/decrement by 1. |
| Snap distances | Windows spin controls 2–10 px | Direct integer assignment without range check. |
| Boolean flags | Canonical lowercase true/false | All values except exact true become false. |

Intended domains are not additional SQL constraints. The ruler length change routine rejects a new length below the current minimum or equal to current length. Startup loads the member directly before passing that same value into the routine, so this check is not a guarantee of loaded-value validation. Likewise, the stay-on-top routine returns early when passed the already assigned member value; persistence of the flag does not by itself prove the frame style reflects it on startup. These are source-observed limitations, not runtime test conclusions.

## 9. Database operations and missing-value behavior

The manager uses the following statements:

```sql
SELECT Key, Value FROM Settings;
SELECT Value FROM Settings WHERE Key = ?;
INSERT OR REPLACE INTO Settings (Key, Value) VALUES (?, ?);
```

Bulk reads build a temporary ordered map, reject NULL or empty keys, failed text reads and duplicate decoded keys, and swap the complete map into the caller only after SQLITE_DONE. An empty table is a successful empty map. A failed bulk read leaves the output unchanged, and the frame returns without processing it. CMainFrame initializes its values before loading, applying only recognized keys that are present. Missing keys retain initialized runtime values; unknown keys are ignored by the application dispatch.

Single-key reads return Success, NotFound or Error, and leave the output unchanged on NotFound or Error. A single-key query also checks that a successful first row is followed by SQLITE_DONE.

Bulk saves validate nonempty keys, open/create the DB, and use BEGIN IMMEDIATE TRANSACTION with a prepared parameterized INSERT OR REPLACE statement. The statement is reset and bindings cleared after each row. It is finalized before COMMIT. An active uncommitted transaction is rolled back by the transaction destructor when necessary. The transaction covers the supplied setting rows, not preceding table initialization or separate operations. Saving an empty map still opens/initializes the database before returning true. The single-key save delegates to the same bulk operation.

A save updates only supplied keys; keys absent from the map remain unchanged. The main-frame save is a snapshot of its 22 keys, not a replacement of the entire settings table. The independently persisted locale, unknown keys and old spelling variants are not deleted by the snapshot. There is no registry allowlist in SPE and no supported deletion API.

The main frame saves its settings after accepted options changes, several ruler/window actions and at destruction. Language preference is saved immediately following successful DLE activation and GUI synchronization through the options dialog. These are separate transactions. A failed locale save does not revert the active language, and a failed main-frame save does not revert changed UI fields.

## 10. Compatibility after terminology refactoring

The previous source version used the following six British-English settings identifiers. The current schema declaration remains unchanged; the compatibility change is in the application-level key names.

| Historical key | Current key |
|---|---|
| `ruler_scale_colour` | `ruler_scale_color` |
| `ruler_background_colour` | `ruler_background_color` |
| `ruler_background_start_colour` | `ruler_background_start_color` |
| `ruler_background_end_colour` | `ruler_background_end_color` |
| `ruler_first_marker_colour` | `ruler_first_marker_color` |
| `ruler_second_marker_colour` | `ruler_second_marker_color` |

The old and new sets were compared against the pre-refactoring source evidence. All other recognized main-frame keys and the language key are unchanged. The enum rename ruCentimetres to ruCentimeters does not change ordinal 0, and the persisted ruler_units key remains unchanged. Toolkit names such as wxColourPickerCtrl and GetColour() are external API names and do not determine persisted key spelling.

The current reader recognizes the new names only. If a valid database contains only the historical names, the corresponding current color fields retain initialized defaults. A subsequent successful main-frame snapshot creates the new rows without removing the old ones. If both old and current names are present, only the current names are applied. This behavior follows exact key matching and the non-destructive upsert policy; it is not an implemented migration strategy.

An isolated in-memory check using the exact DDL confirmed that legacy and current color keys can coexist as distinct rows. No automatic rename, alias lookup, version-based migration or legacy row cleanup is implemented in the inspected source. Preserving custom colors across the refactoring requires an explicitly controlled compatibility procedure or subsequent code change; no live data has been changed by this assessment. Do not delete the settings database solely to normalize names without first considering preservation of all other preferences.

The operational procedure for backups, conversion and recovery is outside the present specification (WR-OPS-002). It must define precedence when both names exist and avoid silently overwriting a valid newer value.

## 11. Read-only inspection queries

These queries are intended for a copy of an actual settings database opened read-only using a suitable SQLite client. They do not create or alter rows. They are examples for future inspection, not evidence that a specific user's settings file contains these records.

```sql
SELECT name, sql
FROM sqlite_schema
WHERE type = 'table' AND name = 'Settings';

PRAGMA table_info(Settings);
PRAGMA index_list(Settings);

SELECT Key, Value, typeof(Key) AS key_type, typeof(Value) AS value_type
FROM Settings
ORDER BY Key;

SELECT COUNT(*) AS row_count FROM Settings;

SELECT Key, Value
FROM Settings
WHERE Key IS NULL OR Key = '' OR Value IS NULL;
```

The following query compares a database against the current registry and reports missing, current and unrecognized keys. Missing rows may be valid (e.g. before first save); unknown rows are not necessarily corruption.

```sql
WITH expected(Key) AS (
    VALUES
        ('locale_identifier'),
        ('ruler_position'), ('ruler_units'),
        ('ruler_length'), ('ruler_minimum_length_limit'),
        ('ruler_background_type'), ('ruler_scale_color'),
        ('ruler_background_color'), ('ruler_background_start_color'),
        ('ruler_background_end_color'), ('ruler_background_image_path'),
        ('ruler_first_marker_color'), ('ruler_second_marker_color'),
        ('ruler_always_on_top'), ('ruler_transparency'),
        ('ruler_transparency_value'), ('window_position'),
        ('vertical_ppi'), ('horizontal_ppi'),
        ('snap_to_edges'), ('snap_to_edges_distance'),
        ('snap_to_other_windows'), ('snap_to_other_windows_distance')
)
SELECT e.Key, CASE WHEN s.Key IS NULL THEN 'missing' ELSE 'current' END AS status
FROM expected e LEFT JOIN Settings s ON s.Key = e.Key
UNION ALL
SELECT s.Key, 'unrecognized'
FROM Settings s
WHERE NOT EXISTS (SELECT 1 FROM expected e WHERE e.Key = s.Key)
ORDER BY 1;
```

Legacy color records can be identified without modifying them:

```sql
SELECT Key, Value
FROM Settings
WHERE Key IN (
    'ruler_scale_colour', 'ruler_background_colour',
    'ruler_background_start_colour', 'ruler_background_end_colour',
    'ruler_first_marker_colour', 'ruler_second_marker_colour'
)
ORDER BY Key;
```

## 12. Verification scenarios

These are proposed verification scenarios derived from the source contracts. They have not been executed against the WinRuler application. Use isolated database fixtures, retain backups, and keep actual user settings outside the test environment.

| ID | Scenario | Expected behavior / assessment criterion |
|---|---|---|
| SDB-T01 | Start with no settings file and load a key | Open creates database and table; missing key reported; defaults come from application initialization. |
| SDB-T02 | Save the complete main-frame snapshot and explicitly select a different language | 22 frame keys plus locale exist after successful saves, with canonical representations; restart test verifies persistence. |
| SDB-T03 | Empty table and partially populated table | Empty bulk load succeeds; absent recognized keys preserve initialized defaults. |
| SDB-T04 | Store a non-ASCII path and an empty path | Values round-trip as UTF-8 text including empty text, not NULL. |
| SDB-T05 | Save a frame map when another setting already exists | Independent locale and unknown rows remain present. |
| SDB-T06 | Save each declared enum ordinal and reopen | Stored decimal text maps to the stated symbol and intended runtime member. |
| SDB-T07 | Test canonical Boolean values and noncanonical strings | Only exact true is interpreted as true; other values become false. |
| SDB-T08 | Test valid/invalid coordinate strings | Two successful conversions yield a point; failed conversions return (0, 0) and log. |
| SDB-T09 | Use an external fixture with NULL key or empty key | Bulk read rejects invalid row; caller output unchanged on failure. |
| SDB-T10 | Force a write failure within a multi-row save | No partially committed supplied batch on the handled transaction-failure path; examine diagnostics and persisted values independently. |
| SDB-T11 | Use a database containing legacy color keys only | Old names are ignored, current values start from defaults; successful save creates new names and retains old rows. |
| SDB-T12 | Use both old and current color keys with different values | Only current names are applied; legacy values not used as fallback. |
| SDB-T13 | Save distinct horizontal/vertical PPI and reopen with a different display configuration | Observe persisted index-0 overrides; check calibration separately from detected display PPI. |
| SDB-T14 | Test nonnumeric, out-of-range enum/numeric/opacity values and invalid colors in copies | Characterize current parsing limitations; do not assume rejection, clamping or automatic default restoration. |
| SDB-T15 | Force failure of language persistence after successful activation | Runtime locale remains changed; database preference is not asserted updated. |
| SDB-T16 | Test loaded stay-on-top flag, length and transparency separately from persisted text | Verify actual widget behavior independently; record any mismatch with the loaded member. |

## 13. Documentation traceability

| Gap ID | Requirement addressed |
|---|---|
| DGR-029 | Settings Database Specification (sections 2–4, 9–12). |
| DGR-030 | Settings Key Registry (sections 5–6, 10–11). |
| DGR-034 | Settings Serialization and Deserialization (sections 6–9). |

The gap register remains authoritative for coverage. Owner review and the documentation lifecycle determine acceptance; this draft does not claim completion of runtime verification.

## 14. Source references

All current source references point to the fixed baseline:

- [CSettingsManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CSettingsManager.cpp) — creating SQL, connections, binding, loading and transactions.
- [CSettingsManager.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CSettingsManager.h) — key-value map and interface.
- [CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CMainFrame.cpp) — Init, LoadApplicationSettings, SaveApplicationSettings, window behavior.
- [CMainFrame.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CMainFrame.h) — member types and initializers.
- [CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CApplication.cpp) — file identity, display initialization and locale preference.
- [COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/COptionsDialog.cpp) — control domains, calibration and locale save.
- [CNewRulerLengthDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CNewRulerLengthDialog.cpp) — ruler length control.
- [WRUtilities.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/WRUtilities.h) — enum declarations.
- [WRUtilities.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/WRUtilities.cpp) — ParsePosition.
- [Terminology refactoring commit](https://github.com/dompiotr85/WinRuler/commit/efb8bcf5cf1b47e5669c9632e64c5ae359eee2b8) — historical spelling change.

## 15. Revision history

| Revision | Date | Description |
|---|---|---|
| 0.1 | 2026-12-20 | Initial specification and registry of 23 current settings keys after the terminology refactoring. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Reconciled references to SPE specification and recovery guide; confirmed the 22 frame keys plus locale. |
