# SPE Technical Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-006 |
| Document version | 0.2 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, MNT, CON |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification defines the implemented WinRuler Settings Persistence Engine (SPE) contracts, with particular emphasis on the CSettingsManager interface, SQLite connection and statement lifetimes, UTF-8 data transfer, single and bulk operations, transaction management, error handling and interaction with the application and Dynamic Localization Engine (DLE).

The component responsibilities and boundaries are described in [WR-ARC-004](../Architecture/spe-architecture.md). The settings database schema, complete 23-key registry, application-level types, default sources, serialization and compatibility constraints are maintained in [WR-TEC-007](settings-database-specification.md). This document specifies the persistence engine rather than duplicating that registry or defining new application settings. Backup, migration and recovery procedures belong to [WR-OPS-002 — Settings Data Lifecycle and Recovery](../Operations/settings-data-recovery.md).

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`; Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static inspection of source and comparison of the retrieved bytes of all 29 first-party source/header blobs and three language package blobs with the pinned remote tree. Local documentation commits subsequently reported by the owner are not assumed to be remotely published.
- No user-local repository or actual user settings database was inspected or modified. No WinRuler build, execution, runtime test or failure injection was performed.

## 2. Implementation components and state

The main SPE implementation is `WinRuler::CSettingsManager` in `Source/CSettingsManager.h` and `Source/CSettingsManager.cpp`. It is independent of the GUI and DLE types, using wxWidgets strings, filenames, logging, the C++ standard library and SQLite's C API.

| Component | Technical responsibility |
|---|---|
| `CSettingsManager` | Resolves and retains the database path; exposes single/bulk persistence operations. |
| Anonymous-namespace helpers | Manage SQL execution, connection setup, statement preparation, UTF-8 binding/reading and a scoped transaction. |
| `CApplication` | Creates the shared manager, reads startup language preference and releases the manager at shutdown or handled initialization failure. |
| `CMainFrame` | Converts application state to/from text and saves or loads the frame's settings snapshot. |
| `COptionsDialog` | Saves the active locale after successful DLE activation and GUI synchronization; updates other runtime settings through application controls. |

`CSettingsManager::TSettingsMap` is `std::map<wxString, wxString>`. The public result type `ESettingLoadResult` is a scoped enum with the members `Success`, `NotFound` and `Error` in that order. The enum is a C++ operation result, not a persisted field.

The manager's only data member is `wxString m_DatabasePath`. The manager does not hold a permanent SQLite handle, statement, transaction, cached settings map, default settings catalog or dirty state. Each persistence operation opens its own connection. Methods marked const can still create or alter the database on disk; const describes the manager object rather than file read-only access.

## 3. Public API reference

All interfaces belong to namespace `WinRuler`. Declarations below reflect the source.

| Declaration | Result and contract |
|---|---|
| `explicit CSettingsManager(const wxString& DatabasePath)` | Stores the supplied path and attempts absolute resolution; no connection is opened at construction. |
| `~CSettingsManager() = default` | Releases manager-owned state; performs no implicit save or database close operation itself. |
| `bool loadSettings(TSettingsMap& Settings) const` | Replaces the output map with all valid decoded rows on success; returns false without replacing it on a handled failure. |
| `bool saveSettings(const TSettingsMap& Settings) const` | Writes supplied entries in one transaction for a nonempty map. Returns true on successful commit or on an empty map after successful open/initialization. |
| `ESettingLoadResult loadSetting(const wxString& Key, wxString& Value) const` | Returns Success and assigns the decoded value; NotFound if no matching row; Error on handled failure. The output value remains unchanged on NotFound or Error. |
| `bool saveSetting(const wxString& Key, const wxString& Value) const` | Creates a one-entry map and delegates to saveSettings. |
| `const wxString& getDatabasePath() const` | Returns a borrowed const reference to the stored path; empty if no path could be established. Does not verify file accessibility. |

The manager's destructor has no database persistence side effect. Callers must explicitly save any required state while the manager remains valid. The path reference remains tied to the manager lifetime and can be copied if an independent value is required.

### 3.1 Single-setting result semantics

| Condition | Result | Output value |
|---|---|---|
| Existing row successfully decoded and query completed | Success | Replaced, including when stored value is empty. |
| No matching row (initial step returns SQLITE_DONE) | NotFound | Unchanged. |
| Empty key, connection/schema failure, prepare/bind/step/read failure or unsuccessful query completion | Error | Unchanged. |

NotFound is not a storage error and does not imply the database was never created. The manager does not synthesize default values. A successful read of an empty string is distinct from NotFound.

Illustrative caller pattern (not a new application API):

```cpp
wxString Value;
const auto Result = SettingsManager.loadSetting("locale_identifier", Value);

switch (Result)
{
case CSettingsManager::ESettingLoadResult::Success:
    // Interpret Value at the application layer.
    break;
case CSettingsManager::ESettingLoadResult::NotFound:
    // Use an application-defined default.
    break;
case CSettingsManager::ESettingLoadResult::Error:
    // Handle the persistence error separately from absence.
    break;
}
```

This example assumes an existing manager and the WinRuler namespace or appropriate qualification.

## 4. Database connection lifecycle

### 4.1 Path initialization

CApplication supplies `wxGetCwd() + "/WinRuler.db"`. The manager constructor rejects an empty path with wxLogError; otherwise it constructs wxFileName, invokes MakeAbsolute(), clears the stored path on failure and records GetFullPath() on success. A debug build logs the resolved location. Successful normalization does not test database validity, create parent directories or establish a writable connection. There is no alternative settings directory selected on failure.

### 4.2 Connection acquisition and initialization

`openDatabase()` is an anonymous-namespace helper called by every bulk and single load/save path (directly or through delegation).

```mermaid
flowchart TD
    A["openDatabase(path)"] --> B{"Path nonempty and UTF-8 conversion succeeds?"}
    B -->|No| F["Log and return null handle"]
    B -->|Yes| C["sqlite3_open_v2: READWRITE | CREATE"]
    C --> D{"SQLITE_OK?"}
    D -->|No| F
    D -->|Yes| E{"Set busy timeout: 3000 ms"}
    E -->|Failure| F
    E -->|Success| G{"Execute CREATE TABLE IF NOT EXISTS"}
    G -->|Failure| F
    G -->|Success| H["Return owning database handle"]
```

The helper initializes a null owning handle, checks the path and its UTF-8 buffer, opens the file with SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE and transfers the raw handle to its owner before examining the open result. Any open error resets the handle. It then sets a 3000 ms SQLite busy timeout and executes the table-creation SQL. Failure of either step resets the handle and returns null. A successful caller retains the connection until its local owner leaves scope.

The exact DDL is maintained in WR-TEC-007. Initialization is not an explicit schema compatibility check or data-default insertion. A load can create the file/table; a save of an empty map can also create the file/table. No separate read-only connection mode is exposed. There are no explicit journal-mode, synchronous-mode, foreign-key, encryption or application-managed schema-version settings in this implementation. The busy timeout is a per-connection lock-wait configuration, not a guaranteed maximum duration for the whole application operation.

### 4.3 Connection and statement ownership

The helper types are:

```cpp
using TDatabaseHandle =
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;

using TStatementHandle =
    std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;
```

`prepareStatement()` calls sqlite3_prepare_v2 with SQL length -1 and no tail output; it constructs a statement owner from the result and finalizes/reset the handle after a prepare error. A caller checks handle presence before using it. SQL statements and connections are owned locally and are not returned through the public interface.

## 5. SQLite resource management (RAII)

The implementation combines two owning unique_ptr aliases with a scoped noncopyable CTransaction guard. The transaction holds a non-owning database pointer; the connection owner must outlive it. Statement and database release use sqlite3_finalize and sqlite3_close as deleters. Their return codes are not explicitly inspected by the unique_ptr deleters, including explicit Statement.reset() before commit. This is automatic cleanup, not a separate guarantee that every release failure will be reported.

| Resource | Acquired by | Release |
|---|---|---|
| SQLite connection | openDatabase / sqlite3_open_v2 | TDatabaseHandle destructor or reset calls sqlite3_close. |
| Prepared statement | prepareStatement / sqlite3_prepare_v2 | TStatementHandle destructor or reset calls sqlite3_finalize. |
| Transaction | CTransaction constructor / BEGIN IMMEDIATE TRANSACTION | commit() on success; destructor attempts ROLLBACK when still active and SQLite is not in autocommit. |
| UTF-8 buffers | wxString conversions or SQLite column operations | Local wxWidgets buffer lifetime; bound text is copied by SQLite; read strings copied before stepping/finalizing. |
| Decoded output map/string | Local wxString or TSettingsMap | Assigned/swapped only after successful operation; temporary released automatically. |

In saveSettings the database owner is declared first, CTransaction second and statement owner third. Normal scope exit destroys these in reverse order. Thus on a handled early return after statement acquisition the statement is finalized before rollback is attempted and the database is closed last. Before successful commit the code explicitly resets the statement. In load operations the statement likewise goes out of scope before the database owner.

The DLE uses separate transient read-only SQLite connections and explicit finalize/close calls instead of these SPE owning aliases. Those resource paths are documented in [WR-TEC-003](dle-technical-specification.md); the two engines do not share an SQLite handle or transaction.

## 6. Internal SQL and text helpers

All internal helpers and CTransaction are in an anonymous namespace in CSettingsManager.cpp; they are not public API or extensibility points.

| Helper | Responsibility |
|---|---|
| `bool executeSQL(sqlite3*, const char*)` | Calls sqlite3_exec without callbacks; returns false and logs SQLite error text for non-SQLITE_OK. |
| `TDatabaseHandle openDatabase(const wxString&)` | Acquires/configures/initializes a database connection. |
| `TStatementHandle prepareStatement(sqlite3*, const char*)` | Prepares SQL and returns an owning statement handle or null on error. |
| `bool bindText(sqlite3_stmt*, int, const wxString&)` | Converts wxString to UTF-8 and binds text by byte length. |
| `bool readText(sqlite3_stmt*, int, wxString&)` | Rejects NULL, retrieves the SQLite text and length and converts it to wxString. |
| `CTransaction` | Begins an immediate transaction, exposes isActive()/commit(), and conditionally rolls back on destruction. |

### 6.1 UTF-8 write path

bindText obtains a buffer from wxString::utf8_str(), rejects a failed conversion for nonempty input, substitutes a non-null empty string for empty input, and binds using sqlite3_bind_text64 with the buffer's byte length, SQLITE_TRANSIENT and SQLITE_UTF8. SQLITE_TRANSIENT instructs SQLite to copy the data during binding. A failed bind is logged and returns false. Parameter indices are 1 for the key and 2 for the value in saves and 1 for the key in the single-setting query.

Prepared statements separate data from the SQL syntax. The manager does not concatenate input keys/values into SQL statements. This does not imply encryption, authorization, protection against arbitrary external database modification or validation of value semantics.

### 6.2 UTF-8 read path

readText checks the column storage class for SQLITE_NULL, then obtains sqlite3_column_text followed by sqlite3_column_bytes. A null result pointer is rejected. It constructs wxString::FromUTF8(pointer, length); a nonzero byte length producing an empty converted string is rejected. The output is assigned only after these checks. This is the implemented conversion/error check, not a comprehensive explicit UTF-8 validator. Text is copied during read; no SQLite-owned column pointer escapes the function.

The helper does not require the original SQLite storage class to be TEXT, reject whitespace-only keys, interpret Boolean/integer/enum/color values or enforce the registry's known key set. The data format requirements and consumer-level validation limitations are in WR-TEC-007.

## 7. Bulk settings load

`loadSettings(TSettingsMap& Settings) const` executes:

```sql
SELECT Key, Value FROM Settings;
```

1. Open and initialize a connection; return false if no handle.
2. Prepare the query; return false if preparation fails.
3. Create a temporary TSettingsMap.
4. Iterate rows while sqlite3_step returns SQLITE_ROW.
5. Decode key and value with readText; reject a failed decode.
6. Reject an empty decoded key.
7. Insert into the temporary map through emplace; reject a duplicate decoded key.
8. Require the final step result to be SQLITE_DONE.
9. Swap the completed map into the supplied output and return true.

```mermaid
flowchart TD
    A["Open and prepare SELECT"] --> B{"Succeeded?"}
    B -->|No| F["Return false; output unchanged"]
    B -->|Yes| C["Step statement"]
    C --> D{"Result"}
    D -->|SQLITE_ROW| E{"Valid decoded key/value and unique key?"}
    E -->|No| F
    E -->|Yes| G["Insert in temporary map"]
    G --> C
    D -->|SQLITE_DONE| H["Swap temporary map into output"]
    D -->|Other| F
    H --> I["Return true"]
```

An empty table produces a successful empty map and replaces any prior output, whereas a handled failure in any row or query failure leaves the caller's prior output intact. SQL result order is not used as a setting priority; the resulting map has its ordinary C++ ordered-map behavior. All stored rows are considered, including unknown and historical keys. Filtering recognized keys belongs to CMainFrame.

This read is a single SQLite SELECT; it is not wrapped in a separate explicitly issued transaction by SPE. No promise is made about consistency across distinct calls or simultaneous application state changes.

## 8. Single-setting load

`loadSetting(const wxString& Key, wxString& Value) const` first rejects an empty key (before opening a connection), then opens the database and prepares:

```sql
SELECT Value FROM Settings WHERE Key = ?;
```

It binds the key and steps once. SQLITE_DONE produces NotFound. A result other than SQLITE_ROW or SQLITE_DONE produces Error. For SQLITE_ROW the value is decoded into a temporary string. A second step must return SQLITE_DONE before the caller's Value is replaced. An extra row or stepping error produces Error, not Success. This protects the output from an incomplete result even if the existing physical schema is not the expected one.

The method is a direct lookup rather than a bulk load followed by filtering. It neither validates semantic contents nor chooses defaults. A malformed unrelated row that would reject a bulk read is not evaluated by a successful single-value query unless it affects the query itself.

## 9. Bulk and single settings save

### 9.1 Bulk save sequence

`saveSettings(const TSettingsMap& Settings) const` validates all input keys before opening the database. Any empty key causes false. Empty values are supported; unknown nonempty keys are supported.

After a successful open and schema initialization, an empty map returns true without starting a transaction. Otherwise the implementation:

1. Constructs CTransaction and checks isActive().
2. Prepares a single reusable statement:
   ```sql
   INSERT OR REPLACE INTO Settings (Key, Value) VALUES (?, ?);
   ```
3. For each supplied map entry binds key/value as UTF-8, requires SQLITE_DONE from sqlite3_step, resets the statement and clears parameter bindings. A failure at any of these points returns false.
4. Finalizes the statement explicitly via Statement.reset().
5. Calls Transaction.commit(); returns false on commit failure, true on success.

The input map is not modified. INSERT OR REPLACE expresses replacement semantics on a key conflict, not a SQL UPDATE statement; keys not supplied are not deleted. The batch is not an exact table replacement, and does not remove legacy or unknown rows. No statement is kept between public API calls.

### 9.2 Single save

saveSetting constructs a local one-entry TSettingsMap with emplace and calls saveSettings. It shares the same validation, connection, parameter binding, immediate transaction and cleanup behavior, not a distinct persistence mechanism. A single locale save and a later frame snapshot save are therefore separate transactions.

## 10. Transaction management

### 10.1 Transaction guard contract

CTransaction initializes a non-owning sqlite3 pointer and sets m_bActive to the result of executeSQL("BEGIN IMMEDIATE TRANSACTION;"). Its copy constructor and copy assignment are deleted. The guard exposes `bool isActive() const` and `bool commit()`.

An immediate transaction requests a write transaction at the start rather than waiting until the first insert. If acquisition fails, isActive returns false and the caller returns false before preparing the write statement. The configured SQLite busy timeout governs applicable lock contention. The manager does not retry the whole operation in application code.

commit() returns false if the guard is inactive. Otherwise it executes COMMIT; on failure it returns false without clearing m_bActive. On success it clears m_bActive and returns true. The destructor only attempts ROLLBACK if m_bActive is true and sqlite3_get_autocommit returns false. This avoids issuing a redundant rollback if SQLite has already ended the transaction. ROLLBACK errors are logged by executeSQL but cannot be returned by the destructor.

```mermaid
flowchart TD
    A["BEGIN IMMEDIATE"] --> B{"Begin succeeded?"}
    B -->|No| F["Return false"]
    B -->|Yes| C["Prepare and execute all supplied rows"]
    C --> D{"All steps/reset/clear succeeded?"}
    D -->|No| R["Return false; finalize statement; guard cleanup"]
    D -->|Yes| E["Finalize statement and COMMIT"]
    E --> G{"Commit succeeded?"}
    G -->|Yes| H["Deactivate guard; return true"]
    G -->|No| R
    R --> I{"Guard active and database not in autocommit?"}
    I -->|Yes| J["Attempt ROLLBACK"]
    I -->|No| K["No additional rollback"]
    J --> L["Close database owner on exit"]
    K --> L
    H --> L
```

### 10.2 Guarantees and limits

| Situation | Engine behavior |
|---|---|
| Invalid input key | Fails before connection acquisition. |
| Connection or schema initialization failure | No write transaction started. |
| Open succeeds; input map empty | True without row writes or explicit transaction. |
| BEGIN fails | False; no active guard, no row execution. |
| Statement preparation/binding/stepping/reset/clear fails after begin | False; statement owner finalized, guard conditionally attempts rollback. |
| COMMIT succeeds | True; all supplied row changes committed as one SQLite transaction. |
| COMMIT fails | False; active guard conditionally attempts rollback if transaction is still open. |
| ROLLBACK fails | SQL error logged; no separate rollback status returned. |

The intended atomicity boundary is the nonempty batch's row modifications under SQLite transaction semantics. Earlier CREATE TABLE IF NOT EXISTS and any file creation are outside the write transaction. A false result does not imply that the database file was never created or that all external effects were rolled back. It also does not provide a separate durable-state proof after exceptional filesystem or rollback errors. The source does not configure a custom durability policy or implement multi-operation application transactions.

No transaction spans a GUI state change, DLE activation, a later settings snapshot and the individual locale save. Callers must distinguish persistence success from successful runtime application of settings.

## 11. Application and language preference integration

### 11.1 Ownership and main-frame state

CApplication creates the manager before language initialization and passes references to CMainFrame. The main frame passes the shared manager to COptionsDialog. Application initialization failures clean up allocated managers; OnExit deletes the manager. The explicit frame delete in OnExit is commented out, so the code relies on the wxWidgets/application frame lifecycle rather than deleting the frame there. As the main-frame destructor invokes SaveApplicationSettings, the manager must remain valid while that save is executed. This is a lifetime requirement; static inspection does not prove every shutdown ordering at runtime.

CMainFrame initializes its runtime fields before invoking LoadApplicationSettings. It calls loadSettings; on failure it logs the localized error.settings.load and returns without applying partial values. On success it processes recognized keys, ignores unrecognized ones and leaves absent fields at their initial state. The frame serializes 22 known settings into a map and invokes saveSettings; failure produces a localized error.settings.save. In particular, successful options confirmation, several ruler/window actions, drag completion and main-frame destruction trigger saves. No implicit manager-level save occurs when a value changes in memory.

These save calls do not restore changed runtime values if persistence fails. A successful database load also does not establish that each field is semantically valid or that toolkit controls have applied it (see WR-TEC-007).

### 11.2 Locale preference load at startup

CApplication::InitializeApplicationLanguage reads locale_identifier before creating the main frame. It begins with the manager's default locale, en_US, as requested locale.

| SPE result | Startup behavior |
|---|---|
| Success | Use the saved locale string as the requested value. |
| NotFound | Keep en_US as the request. |
| Error | Keep en_US as the request; manager diagnostics may have been emitted. |

It calls CLanguageManager::loadLanguage. If the requested nondefault locale cannot activate, it attempts the default; if default activation fails, initialization returns false. A failed requested-default activation also returns false immediately. The startup path does not save the fallback locale back to SPE. Thus a stored invalid locale can remain on disk even when the runtime locale is en_US. A storage failure alone is not necessarily fatal if the default can activate.

### 11.3 Runtime locale preference save

COptionsDialog::OnLanguageChoiceChanged validates the selection/client data and ignores a request for the already loaded locale. It attempts DLE activation, restores the choice and reports a localized error on activation failure, and does not write a preference in this failure path.

After successful activation, it refreshes options localization and calls the parent main frame's localization update when available. It then calls:

```cpp
m_SettingsMgr.saveSetting(
    "locale_identifier",
    m_LanguageMgr.getCurrentLocaleIdentifier());
```

The example shows the call with normalized formatting; the implementation checks its Boolean return.

```mermaid
sequenceDiagram
    participant UI as COptionsDialog
    participant DLE as CLanguageManager
    participant F as CMainFrame
    participant SPE as CSettingsManager
    participant DB as Settings
    UI->>DLE: loadLanguage(selected locale)
    alt Activation failure
        DLE-->>UI: false
        UI->>UI: Restore active choice, report error
    else Activation succeeds
        DLE-->>UI: true
        UI->>UI: UpdateLocalization
        UI->>F: UpdateLocalization (if parent available)
        UI->>SPE: saveSetting(locale_identifier, active locale)
        SPE->>DB: Single-entry write transaction
        alt Save succeeds
            SPE-->>UI: true
        else Save fails
            SPE-->>UI: false
            UI->>UI: Show localized persistence error
        end
    end
```

If persistence fails, the new runtime locale remains active; no DLE rollback is performed and the stored preference is not asserted updated. The same-active-locale short circuit means choosing that same locale again is not a guaranteed retry of a failed persistence operation. A later main-frame save excludes locale_identifier and therefore does not automatically repair the unsaved locale. Restart may use the previous stored locale or fallback. Locale selection is processed during the choice event, not deferred to the modal dialog's OK button; closing or cancelling the dialog does not undo that already executed language change/save.

The activation and fallback details are specified in WR-TEC-003; the data identity is specified in WR-TEC-007; subsystem responsibilities are specified in [WR-ARC-005](../Architecture/dle-spe-integration.md).

## 12. Error handling and diagnostics

SPE reports handled failures through Boolean/result-enum returns and wxLogError messages prefixed with [Settings]. Some include SQLite error text, database path or a setting key. In normal paths it does not display a custom localized dialog itself; presentation depends on the configured wxWidgets log sink. The application adds localized diagnostics at higher layers.

| Stage | Example condition | Result or diagnostic |
|---|---|---|
| Construction / path | Empty or unresolvable path | Log error; stored path empty; future operations fail on open. |
| Open | Failed encoding/open/busy-timeout/table initialization | Null handle; public operation fails. |
| Prepare | SQL incompatible with database | Log preparation error; null statement. |
| Bind | UTF-8 conversion / parameter binding failure | False; caller returns appropriate failure. |
| Decode | NULL / missing text pointer / failed UTF-8 conversion check | False; load rejects affected output. |
| Bulk load | Empty/duplicate decoded key, stepping failure | False; prior map preserved. |
| Single load | Initial SQLITE_DONE | NotFound; no dedicated error log for absence. |
| Single load | Second step is not SQLITE_DONE | Error; prior output retained; completion error logged. |
| Save input | Empty key | False before database access; error log. |
| Write transaction | BEGIN/step/reset/clear/COMMIT failure | False; conditional rollback after begin as described above. |
| Rollback | SQL rollback error | Logged through executeSQL; no separate public rollback status. |
| Frame load/save | Manager failure | Localized error.settings.load or error.settings.save through wxLogError. |
| Locale read | NotFound/Error | Startup requests default locale; extra DLE debug logs under _DEBUG. |
| Locale save | Manager failure after activation | Localized error dialog; active locale retained. |

SPE's resolved database path is logged in debug builds. The source does not implement structured per-operation error details, separate last-error API, automatic key-level recovery, error-specific retries or telemetry. It does not consistently propagate finalize/close result codes. Application code can distinguish absent versus failed single-setting reads, but cannot distinguish causes of a Boolean false without other evidence. Normal failure results do not cover every possible C++ exception, e.g. memory allocation failures; RAII cleanup is distinct from an exception-to-result conversion policy.

## 13. Operational boundaries

- SPE has no known-key allowlist, semantic type system, defaults engine, change tracking, settings cache or observer mechanism. The application is the authority for setting meaning.
- No automatic deletion, migration, schema version check, backup, restore, integrity-check API or repair is exposed.
- A per-operation connection and the SQLite busy timeout are not an application-level synchronization protocol. No explicit locking, shared-snapshot protocol, worker-thread design or cross-process conflict-resolution mechanism is implemented. Do not infer a thread-safety guarantee from const methods or RAII.
- Independent writers can overwrite the same supplied key. There is no revision check, compare-and-swap or merge of competing UI state.
- Read operations require a read/write/create-capable connection and may attempt schema creation. They are not read-only inspection tools.
- Code does not guarantee persistence across a sudden process termination before commit or after a failed save. It does not force a custom filesystem flush policy.
- Unknown and legacy keys are preserved by ordinary saves. The British-to-American color key rename is not automatically migrated (WR-TEC-007).
- The current implementation is synchronous in the application flow. No asynchronous persistence or autosave scheduler is provided; explicit event-driven save calls are used.

## 14. Verification scenarios

The following are proposed QA scenarios derived from source contracts, not recorded executions. Use isolated temporary databases and fixtures; never mutate production data or the actual user settings file. Schema and value-domain scenarios are maintained in WR-TEC-007.

| ID | Scenario | Expected behavior / assessment criterion |
|---|---|---|
| SPE-T01 | Construct with valid relative path | Resolved absolute path; no connection/file creation solely by construction. |
| SPE-T02 | Construct with empty/unresolvable path | Log error; subsequent open fails. |
| SPE-T03 | First valid load with absent database | Database/table created; missing single key returns NotFound with output unchanged. |
| SPE-T04 | Bulk read an empty table with prefilled output | True; output becomes empty. |
| SPE-T05 | Bulk read with valid rows followed by invalid decoded row | False; preexisting output map unchanged. |
| SPE-T06 | Single read valid empty text, missing key and invalid NULL value fixture | Success with empty text, NotFound and Error respectively; latter two preserve output. |
| SPE-T07 | Save map including empty key | False before opening; no supplied rows saved. |
| SPE-T08 | Save empty map with valid path | True following initialization; no explicit write batch. |
| SPE-T09 | Save two keys with non-ASCII and empty values, reopen and read | Both text values round-trip through SQLite. |
| SPE-T10 | Save matching existing key while unrelated key exists | Matching key replaced, unrelated key retained. |
| SPE-T11 | Use incompatible existing table definition | Prepare or execution failure reported where schema is unusable, without assuming schema auto-repair. |
| SPE-T12 | Contend for write lock using isolated second connection | Observe SQLite lock wait behavior and handled BEGIN failure if lock persists; do not assume entire operation is limited to 3 seconds. |
| SPE-T13 | Induce failure partway through a multi-row write batch | False, no partial committed batch on the handled rollback path; examine persistent rows and logs. |
| SPE-T14 | Induce COMMIT failure in a controlled fixture | False; conditional rollback if still active; inspect durable state and diagnostics rather than assuming rollback success. |
| SPE-T15 | Force repeated successful/failed operations | Statements and connections leave scope; evaluate handle lifetime and ability to reopen without leaked resources. |
| SPE-T16 | Missing, erroneous or unavailable stored locale | Default attempted; startup does not repair the preference; failed default activation stops initialization. |
| SPE-T17 | Successful runtime locale switch then restart | Preference persisted on successful save and used on next startup. |
| SPE-T18 | Successful activation but failed locale save | New runtime locale remains; same-active choice is not an automatic retry, and frame snapshot does not contain locale_identifier. |
| SPE-T19 | Failed frame save after changing runtime controls | Localized report; verify runtime changes and persisted rows separately. |

Coverage of these scenarios is not proof of executed tests. Verify the supported build and QA evidence separately before release.

## 15. Documentation traceability

| Gap ID | Requirement addressed |
|---|---|
| DGR-028 | SPE Technical Specification (sections 1–14). |
| DGR-031 | Database Connection Lifecycle (section 4). |
| DGR-032 | Transaction Management (sections 9–10). |
| DGR-033 | SQLite Resource Management (sections 4–6; DLE resource lifecycle in WR-TEC-003). |
| DGR-035 | SPE API Reference (sections 3 and 6–9). |
| DGR-036 | SPE Error Handling (sections 10–13). |
| DGR-038 | Language Preference Persistence (section 11). |

The gap register remains authoritative for coverage. Owner review and the documentation lifecycle determine acceptance.

## 16. Source references

All references point to the fixed baseline:

- [CSettingsManager.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CSettingsManager.h) — public declarations and result type.
- [CSettingsManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CSettingsManager.cpp) — complete implementation, SQL, helpers, transaction guard and resource ownership.
- [CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CApplication.cpp) — startup, path and locale preference.
- [CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CMainFrame.cpp) — settings integration and save events.
- [COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/COptionsDialog.cpp) — runtime locale persistence.
- [CLanguageManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageManager.cpp) — DLE activation and read-only resources.

## 17. Revision history

| Revision | Date | Description |
|---|---|---|
| 0.1 | 2026-12-20 | Initial technical specification of SPE based on the verified remote develop source baseline. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Replaced pending recovery-policy reference with the actual guide. |
