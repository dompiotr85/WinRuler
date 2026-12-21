# DLE Technical Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-003 |
| Document version | 0.2 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, MNT, CON |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification describes the implemented WinRuler Dynamic Localization Engine (DLE) contracts: language discovery, locale validation, SQLite loading, translation caching, lookup, runtime activation, failure handling and the interfaces used by application components.

The architectural responsibilities are defined in [WR-ARC-003](../Architecture/dle-architecture.md). The language database schema and package inventory belong to [WR-TEC-004](language-database-specification.md); the complete translation identifier catalog belongs to [WR-TEC-005](translation-key-registry.md). This specification describes how the engine consumes these data, not how contributors author packages.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`; Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static inspection of source and previously retrieved source/package bytes; all 29 first-party C++ source/header blobs and three language database blobs were checked against this remote tree. No local repository inspection, build, application execution or runtime test was performed.
- Revision boundary: the original technical assessment is historical. The relevant DLE source and language databases remain unchanged at the documentation review baseline af62fc5fa7ae849b00b6fb189ee92642a833deaf. The later documentation commits are now present on remote develop.

## 2. Implementation components and state

DLE is implemented in namespace `WinRuler`, with wxWidgets strings and directory facilities, C++ standard containers and the SQLite C API.

| Component | Technical responsibility |
|---|---|
| `CLanguageManager` | Owns discovered metadata, active/default translation caches and locale state; implements discovery, loading and lookup. |
| `CLanguageWrapper` | Delegates lookups to a shared manager through a non-owning const reference. |
| `CApplication` | Creates and destroys the manager; coordinates startup activation with SPE before localized controls are created. |
| `COptionsDialog` | Requests runtime activation, refreshes localized controls and persists the active locale through SPE. |
| Localized consumers | Request translations by identifier; update their displayed text or repaint as appropriate. |

### 2.1 Internal types and members

`CLanguageManager::SLanguageInfo` contains:

| Member | C++ type | Meaning |
|---|---|---|
| `DatabasePath` | `wxString` | Resolved file path to the discovered package. |
| `LanguageName` | `wxString` | English language name from metadata. |
| `NativeLanguageName` | `wxString` | Native display name from metadata. |
| `Author` | `wxString` | Optional author text; empty if not supplied. |
| `Version` | `int` | Positive package version; member initializer is 1. |

`TLanguageMap` is `std::map<wxString, SLanguageInfo>`, keyed by locale identifier. `TTranslationMap` is `std::map<wxString, wxString>`, keyed by translation identifier.

| Member | Initial state | Role |
|---|---|---|
| `m_LanguageDirectory` | Constructor argument, normalized if possible | Discovery location. |
| `m_CurrentLocaleIdentifier` | Empty | Identifies the successfully activated language. |
| `m_DefaultLocaleIdentifier` | Constant `en_US` | Required default language. |
| `m_AvailableLanguages` | Empty before constructor scan | Discovered packages with valid metadata. |
| `m_Translations` | Empty | Active translation map. |
| `m_DefaultTranslations` | Empty | Cached default translation map. |

The manager's constructor discovers packages but does not activate a language or load the translation caches. `isLanguageLoaded()` tests the nonempty current locale identifier, rather than reopening a file or inspecting the cache. Discovery, cached fallback availability and active-language state are distinct.

## 3. Directory resolution and package discovery

`CApplication::OnInit()` constructs the manager with `wxGetCwd() + "/../../../../Languages"`. This is the present working-directory-dependent development path, not a guarantee of a finalized installation layout.

`CLanguageManager` constructs a `wxFileName::DirName` from the directory and calls `MakeAbsolute()`. On success it replaces its stored string with `GetPath()`; on failure it retains the supplied path. It then invokes the private `scanLanguageDirectory()` method.

Discovery performs the following operations synchronously:

1. Clear the available-language map.
2. Check directory existence and open it using `wxDir`; warn and return if either fails.
3. Enumerate files using `GetFirst(&FileName, "*.db", wxDIR_FILES)` and `GetNext()`. There is no recursive traversal.
4. Construct the package path from the directory and filename.
5. Require the exact extension `db` and a valid filename stem.
6. Call `readLanguageInfo()` with the full path and expected locale.
7. Register only successful metadata reads through `m_AvailableLanguages.emplace(LocaleIdentifier, LanguageInfo)`.

The map is a snapshot from construction. There is no public rescan method, watcher or package installation API. An entry returned by `getAvailableLanguages()` indicates successful metadata discovery, not that the current file still exists or that its translations will load. Newly added files normally require manager recreation (in ordinary application use, restart) to be discovered.

### 3.1 Locale identifier contract

The private `isLocaleIdentifierValid()` accepts exactly five characters, with ASCII lowercase letters at offsets 0–1, an underscore at offset 2, and uppercase ASCII letters at offsets 3–4. This is equivalent to `^[a-z]{2}_[A-Z]{2}$`. The current packages are `en_US`, `en_GB` and `pl_PL`.

No normalization or external locale-registry check is performed. For example, `en-US`, `EN_us`, `eng_US` and `en_US.UTF-8` fail. Display names do not participate in locale resolution. The SQLite locale must match the filename stem exactly.

## 4. SQLite metadata validation

`readLanguageInfo(const wxString& DatabasePath, const wxString& LocaleIdentifier, SLanguageInfo& LanguageInfo) const` opens the package using `sqlite3_open_v2(DatabasePath.utf8_str(), ..., SQLITE_OPEN_READONLY, nullptr)` and prepares:

```sql
SELECT locale_identifier, language_name, native_language_name, author, version
FROM language_info;
```

A successful read requires:

- the first step to return `SQLITE_ROW`;
- non-null locale, English name and native name pointers from `sqlite3_column_text()`;
- an SQLite INTEGER storage class for version and a positive value after `sqlite3_column_int()`;
- UTF-8 conversion of the strings with `wxString::FromUTF8()`, exact locale equality and nonempty English and native names;
- a second step returning `SQLITE_DONE`, ensuring exactly one row.

Author is optional (a null pointer leaves the author empty). The method does not check the declared types of all text columns, validate external locale codes, inspect the translations table or perform a full SQLite integrity check. Nonempty names are not trimmed. The supplied output object is assigned only after successful validation. Statements are finalized and connections closed before returning.

Invalid metadata or inability to read it causes the file to be omitted from discovery; the scan continues with other files.

## 5. SQLite translation loading

`readLanguageDatabase(const wxString& DatabasePath, const wxString& LocaleIdentifier, TTranslationMap& Translations) const` uses a transient read-only SQLite connection and a temporary map.

### 5.1 Revalidation at activation time

The loader prepares `SELECT locale_identifier FROM language_info;` and verifies a single row containing a non-null identifier matching the expected locale. It finalizes this metadata statement before preparing the translation query.

This stage does not repeat the full discovery metadata validation: language names, author and version are not read again. It verifies the current package identity before consuming translations.

### 5.2 Translation records

```sql
SELECT translate_code, translation FROM translations;
```

The implementation:

1. Requires two columns in the prepared result.
2. Iterates with `sqlite3_step()` until `SQLITE_DONE`.
3. Requires `SQLITE_ROW` for each intermediate step and two available columns per row.
4. Retrieves both columns using `sqlite3_column_text()`; rejects null pointers.
5. Converts both strings from UTF-8 to `wxString`.
6. Rejects an empty translation identifier.
7. Inserts the identifier/value pair into a temporary map; rejects a duplicate identifier if `emplace()` fails.
8. Requires successful completion of the query and a nonempty resulting map.

The prepared statement is finalized and the database connection closed before the validated map is swapped into the output parameter. On a reported failure the caller's output map is not replaced with a partially read map.

A missing required registry key does not invalidate a nonempty translation map. An empty translation value is accepted and remains a real value for lookup purposes. The loader does not validate the registry namespace pattern, placeholder equivalence, mnemonic uniqueness, package-wide completeness or strict text storage classes. It contains no explicit separate malformed-UTF-8 or embedded-NUL validation step. These facts distinguish the runtime acceptance criteria from the package authoring and QA requirements in WR-TEC-004 and WR-TEC-005.

### 5.3 SQLite resource lifetime

Both metadata and translation readers create local `sqlite3*` and `sqlite3_stmt*` handles initialized to null. The normal and handled error paths close the connection and finalize prepared statements as applicable; a failed open also invokes `sqlite3_close()`. The code does not retain a database handle, write to the package or execute a migration. Finalize/close return values are not separately checked. Resource cleanup is explicit rather than implemented through an RAII handle wrapper.

## 6. Language activation and state preservation

### 6.1 Default-language cache

`loadDefaultLanguage()` returns immediately when `m_DefaultTranslations` is nonempty. Otherwise it locates `en_US` in the discovery map, loads its translation database into a temporary map and swaps the validated result into the default cache. An unavailable or invalid default file causes failure.

The default is mandatory even when activating a different language. Successfully cached default translations are reused for the lifetime of the manager; they are not reread on each switch.

### 6.2 Active-language transition

```mermaid
flowchart TD
    A["loadLanguage(locale)"] --> B{"Valid syntax?"}
    B -->|No| F["Return false"]
    B -->|Yes| C{"Already active?"}
    C -->|Yes| S["Return true"]
    C -->|No| D{"Discovered locale?"}
    D -->|No| F
    D -->|Yes| E{"Default cache available / loaded?"}
    E -->|No| F
    E -->|Yes| G{"Requested locale = en_US?"}
    G -->|Yes| H["Copy cached default translations"]
    G -->|No| I{"Read requested database into temporary map"}
    I -->|Failure| F
    I -->|Success| J["Swap map into active cache"]
    H --> J
    J --> K["Assign current locale identifier"]
    K --> S
```

The order of checks matters: the syntax check precedes the same-language short circuit; an undiscovered locale is rejected before attempting to load the default. Activating the default copies the default-cache entries into the active map; nondefault activation reads the selected file. Repeated activation of the currently loaded locale succeeds without rereading the file.

| Outcome | Active translations | Active locale | Default cache |
|---|---|---|---|
| Invalid syntax or unavailable locale | Unchanged | Unchanged | Unchanged |
| Already active | Unchanged | Unchanged | Unchanged |
| Default load failure | Unchanged | Unchanged | Not replaced |
| Requested nondefault file fails after default load | Unchanged | Unchanged | May have been populated |
| Successful activation | Entire map replaced | Requested locale | Available |

The state-preservation guarantee applies to handled failure paths returning `false`: the active map and active identifier are not modified until validation succeeds. It is not a database transaction, a synchronization primitive or an exception-safety guarantee covering allocation failures. A failed initial nondefault load may cache the default while leaving `isLanguageLoaded()` false.

## 7. Translation resolution

`translate(const wxString& TranslateCode) const` performs a map lookup in this order:

1. Active cache: if the identifier is present, return its value.
2. Default cache: if present, return its value.
3. Otherwise return the original identifier.

```mermaid
flowchart TD
    A["translate(code)"] --> B{"Active map contains code?"}
    B -->|Yes| C["Return active value"]
    B -->|No| D{"Default map contains code?"}
    D -->|Yes| E["Return default value"]
    D -->|No| F["Return code unchanged"]
```

The lookup is exact and case-sensitive, without normalization, SQL access, interpolation, plural selection, automatic formatting or lookup warnings. Callers perform any string formatting needed by the consumer. An existing empty value suppresses fallback. If both maps are empty, the key is returned. If only the default map was populated after an unsuccessful first activation, default lookups can already succeed.

The maps store all successfully loaded translations in memory. Lookups use ordered-map searches (logarithmic in the number of entries), not an on-demand database query. The active cache is replaced on a successful switch; there is no separate retained cache for each nondefault language.

## 8. DLE interface reference

All interfaces below belong to `WinRuler`. Parameter names and const qualifiers reflect the implementation.

### 8.1 CLanguageManager — public API

| Declaration | Contract |
|---|---|
| `explicit CLanguageManager(const wxString& LanguageDirectory)` | Resolves the path if possible and discovers available packages. Does not report discovery success through a return value. |
| `~CLanguageManager()` | Default destructor; releases owned values and containers. |
| `bool loadLanguage(const wxString& LocaleIdentifier)` | Returns true after successful activation or when already active; false on handled failure. |
| `wxString translate(const wxString& TranslateCode) const` | Returns resolved text by value, or the identifier. |
| `const wxString& getLanguageDirectory() const` | Returns the stored directory reference. |
| `const wxString& getCurrentLocaleIdentifier() const` | Returns the active locale reference (empty until activation). |
| `const wxString& getDefaultLocaleIdentifier() const` | Returns the fixed default locale reference. |
| `const TLanguageMap* getAvailableLanguages() const` | Returns a const pointer to the discovery map. |
| `const TTranslationMap* getTranslations() const` | Returns a const pointer to the active map. |
| `const TTranslationMap* getDefaultTranslations() const` | Returns a const pointer to the fallback map. |
| `bool isLanguageAvailable(const wxString& LocaleIdentifier) const` | Tests exact membership in the discovery map without reopening a database. |
| `bool isLanguageLoaded() const` | Tests whether the current locale identifier is nonempty. |

Accessors expose manager-owned storage, not snapshots. The manager must outlive borrowed references and pointers. Retained element references or iterators must not be used across replacement of translation maps. Consumers requiring an independent stable value should copy it. Do not interpret non-null map pointers as evidence of successful loading.

### 8.2 CLanguageManager — internal operations

| Operation | Return or effect |
|---|---|
| `void scanLanguageDirectory()` | Rebuilds the discovered package map from valid metadata. |
| `bool isLocaleIdentifierValid(const wxString&) const` | Pure syntax check. |
| `bool loadDefaultLanguage()` | Ensures a populated default cache or reports failure. |
| `bool readLanguageInfo(const wxString&, const wxString&, SLanguageInfo&) const` | Validates metadata; assigns output only on success. |
| `bool readLanguageDatabase(const wxString&, const wxString&, TTranslationMap&) const` | Validates identity and translation records; swaps output on success. |

These methods are private and are not an extension API.

### 8.3 CLanguageWrapper — protected API

| Declaration | Contract |
|---|---|
| `explicit CLanguageWrapper(const CLanguageManager& LanguageMgr)` | Binds a non-owning const reference to a shared manager. |
| `~CLanguageWrapper() = default` | Does not delete the manager. |
| `wxString translate(const wxString& TranslateCode) const` | Directly delegates to the manager. |
| `const CLanguageManager& getLanguageManager() const` | Returns the shared manager reference, including for forwarding to child consumers. |

The wrapper stores only `const CLanguageManager& m_LanguageMgr`. It owns no language package or cache and does not subscribe to language-change notifications. The reference cannot be reseated and must remain valid while the wrapper is used. Because the reference is const, the wrapper is a read interface, not an activation controller. `COptionsDialog` additionally retains a mutable manager reference for activation.

Example of a lookup in a derived component:

```cpp
const wxString Label = translate("common.button.ok");
```

Calling a wrapper after activation observes the manager's current mappings. Text previously copied into a widget is not automatically changed.

## 9. Integration contracts

### 9.1 Application initialization

`CApplication` creates the settings manager before the language manager and calls `InitializeApplicationLanguage()` before constructing the main frame. It reads `locale_identifier` through SPE. A successful read supplies the requested locale; `NotFound` or `Error` leaves the request at `en_US`. If the requested nondefault locale cannot activate, the application attempts `en_US`. Failure to activate the default is fatal to initialization: the application deletes the allocated managers and returns false from `OnInit()`.

This startup fallback does not write a replacement setting. The default cache requirement belongs to DLE; the choice of startup retry and persistence behavior belongs to the caller. The manager is released in `OnExit()` and in the handled initialization failure paths. See [WR-ARC-005](../Architecture/dle-spe-integration.md) for the broader interaction contract.

### 9.2 Runtime switching

`COptionsDialog::PopulateLanguageChoice()` iterates the discovered map, uses `NativeLanguageName` for display and stores the locale in `wxStringClientData`. The choice is enabled if it has items. `SynchronizeLanguageChoice()` selects the currently active locale by identifier, or clears selection if absent.

`OnLanguageChoiceChanged()` validates the index and client data, ignores the active locale, then calls `loadLanguage()`. On failure it restores the active choice and displays a localized error. On success it updates the options dialog, calls `CMainFrame::UpdateLocalization()` if the parent pointer is non-null, and saves the active identifier through SPE. Main-frame localization delegates to `CDrawPanel::UpdateLocalization()`, which requests a repaint; drawing-panel context menus are built from translations when requested.

If saving fails, the localized error dialog reports the persistence failure and the new runtime locale remains active. Activation, UI synchronization and settings persistence are separate operations; they are not an all-or-nothing transaction. Native color-dialog internals provided by `wxColourPickerCtrl` remain under the toolkit/OS localization boundary, not DLE. See [WR-ARC-006](../Architecture/gui-architecture.md) for GUI structure.

## 10. Diagnostics and error handling

| Condition | Engine or caller result | Diagnostic behavior |
|---|---|---|
| Missing/unopenable language directory | Discovery returns with empty map | DLE warning. |
| Invalid filename or locale syntax during scan | File ignored | No dedicated filename warning. |
| Package open or metadata validation fails during scan | File omitted | DLE warning. |
| Invalid requested locale or absent discovery entry | Activation returns false | No dedicated manager log for these checks. |
| Default package absent when required | Activation returns false | DLE error identifying the missing default file. |
| Package open, identity, translation query or row validation fails during load | Activation returns false; active state preserved | DLE error; stepping error includes SQLite error text. |
| Translation missing from active and default map | Identifier returned | No dedicated missing-key log. |
| Startup cannot activate default | Initialization returns false | DLE error; no main frame created. |
| Runtime activation fails | Choice restored; existing language retained | Localized error dialog; additional debug log in debug builds. |
| Locale save fails after a successful switch | New language remains active | Localized settings error dialog. |

Messages from the manager use `wxLogWarning`, `wxLogError` and, under `_DEBUG`, informative logs including paths, discovered packages and reads. Application-layer debug messages are also conditional. Log presentation depends on the configured wxWidgets logging sink. The boolean API does not expose a structured error code, and log messages are not themselves a localized translation registry.

## 11. Operational limits

The implementation is synchronous and is intended for use through the application's normal initialization and GUI event flow. No locking, worker-thread protocol or documented concurrent access guarantee is implemented for discovery, activation or lookup. A completed map swap does not make concurrent calls safe. There is no general observer mechanism or automatic widget refresh, live package reload, package update service, version negotiation or compatibility migration.

Package files are read-only to DLE; a change to an already cached file does not automatically invalidate cached translations. A previously discovered nondefault package can be reread on switching back to it. The default cache and discovery metadata are not refreshed during normal switching. The native control language, settings database format and complete registry are independent concerns.

## 12. Verification scenarios

The following are proposed QA scenarios derived from the source contracts, not recorded executions. Use isolated test fixtures or copies; do not modify the repository's original language databases. Restore the normal environment after a case. Database construction and queries belong to WR-TEC-004; coverage of the shipped key set belongs to WR-TEC-005.

| ID | Scenario | Expected result |
|---|---|---|
| DLE-T01 | Construct with the shipped language directory | Discover the three locales; no active locale yet. |
| DLE-T02 | Construct with a missing directory | Empty discovery map and warning; no activation. |
| DLE-T03 | Add invalid stem or mismatched metadata locale in fixture before construction | Candidate is not registered. |
| DLE-T04 | Test null/empty required names, noninteger/nonpositive version, zero or multiple metadata rows | Invalid packages excluded; optional null author accepted with otherwise valid metadata. |
| DLE-T05 | Discover valid metadata with missing translations table, then request that locale | Discovery succeeds; activation fails. |
| DLE-T06 | Corrupt selected fixture translation rows (null value, empty identifier, duplicate key or empty table, using a permissive fixture schema where necessary) | Load returns false and previously active map/locale remain unchanged. |
| DLE-T07 | Start without a loadable default package; request another discovered locale | Activation fails; application startup cannot complete. |
| DLE-T08 | Activate a locale with a missing key that exists in default; look up a key missing in both | Default value returned for first; original key returned for second. |
| DLE-T09 | Load an existing empty translation value | Empty value returned rather than fallback. |
| DLE-T10 | Activate a valid locale, request it again, then request a different valid locale | Same-locale request succeeds without reloading; different locale becomes active. |
| DLE-T11 | Start with missing/unavailable saved locale and valid default | Default activates; no startup preference rewrite by the initialization method. |
| DLE-T12 | Switch language from options with valid settings storage | Options refresh, main-frame drawing panel repaints, active locale persisted. |
| DLE-T13 | Simulate persistence failure separately from translation load failure | On persistence failure new active language remains; on load failure prior active choice is restored. |
| DLE-T14 | Replace/add a fixture after discovery and after default cache population | No automatic discovery or default cache refresh; ordinary restart recreates manager state. |
| DLE-T15 | Access translations via wrapper before and after a successful switch | Subsequent lookups reflect shared current translations; stored widget text needs explicit refresh. |

Review package validation results, active locale, cache contents, rendered strings and relevant diagnostics independently. A passing static review does not demonstrate passing runtime tests.

## 13. Documentation traceability

| Gap register ID | Requirement addressed |
|---|---|
| DGR-016 | Overall technical specification (sections 1–12). |
| DGR-017 | Language package discovery (section 3). |
| DGR-018 | Locale identifier specification (section 3.1). |
| DGR-019 | Package validation (sections 4–5). |
| DGR-021 | Translation resolution (section 7). |
| DGR-022 | Language loading and state preservation (section 6). |
| DGR-023 | Localization access wrapper (section 8.3). |
| DGR-024 | DLE API reference (section 8). |
| DGR-026 | DLE error handling (sections 9–10). |

Coverage is subject to owner approval and the documentation lifecycle. The gap register remains authoritative for coverage status.

## 14. Source references

All references below point to the source baseline, rather than a moving branch.

- [CLanguageManager.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageManager.h)
- [CLanguageManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageManager.cpp)
- [CLanguageWrapper.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageWrapper.h)
- [CLanguageWrapper.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageWrapper.cpp)
- [CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CApplication.cpp)
- [COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/COptionsDialog.cpp)
- [CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CMainFrame.cpp)
- [CDrawPanel.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CDrawPanel.cpp)
- [Language packages](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Languages)

## 15. Revision history

| Revision | Date | Description |
|---|---|---|
| 0.1 | 2026-12-20 | Initial technical specification based on the verified remote develop source baseline after the Documentation Consistency Review. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Reconciled outdated remote publication statement with the verified branch and unchanged DLE inputs. |
