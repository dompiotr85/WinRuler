# SPE Architecture

| Property | Value |
|---|---|
| Document ID | WR-ARC-004 |
| Document version | 0.3 |
| Category | ARC — Architecture Documentation |
| Target audiences | ARC, DEV, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This document describes the architecture of the WinRuler Settings Persistence Engine (SPE): its responsibilities, component relationships, ownership, persistent data boundary, operation lifecycle, transaction model and integration with application state.

SPE is the name of the settings persistence subsystem. `CSettingsManager` is the principal implementation component; it is not the owner of all live application state. This document elaborates [WR-ARC-001 — Software Architecture Overview](software-architecture-overview.md) and [WR-ARC-002 — Application Core Architecture](application-core-architecture.md).

The normative settings schema, key registry, serialization details, public API contracts, SQL-level implementation and operational recovery procedures belong to their corresponding technical and operations documents. The detailed integration of SPE and DLE belongs to WR-ARC-005.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`, Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Consistency review: compared the previous source revision with the current source revision and assessed the terminology refactoring ([efb8bcf](https://github.com/dompiotr85/WinRuler/commit/efb8bcf5cf1b47e5669c9632e64c5ae359eee2b8)). The previously approved document revision was 0.1; this revision updates the affected description and source references.
- Method: static inspection of source at the pinned revision. No local repository inspection, live settings database access, build or runtime testing was performed for this document.

## 2. Architectural role and responsibilities

SPE provides an application-local persistence boundary for durable preferences. It separates application-specific state management from SQLite access, allowing callers to load and save named values through a shared manager.

The subsystem is responsible for:

- managing the configured settings database path;
- opening or creating the local settings database and ensuring the settings table exists;
- exposing individual and grouped settings operations;
- transporting setting keys and values between application strings and SQLite;
- coordinating operation-scoped database and statement resources;
- using a transaction for a non-empty settings write and reporting operation outcomes.

The subsystem is not responsible for interpreting ruler configuration, applying settings to widgets, managing display calibration algorithms, activating a language, providing per-setting default values, continuously synchronizing in-memory state, or deciding when user preferences should be persisted. Those responsibilities remain with the relevant application and GUI components.

SPE does not depend on DLE. DLE manages the active language and translation packages, whereas SPE stores the locale preference when an integrating caller requests it. No storage access to language package databases is performed by SPE.

## 3. Component model and ownership

```mermaid
flowchart TD
    App["CApplication"] -->|"Creates and owns"| Manager["CSettingsManager (SPE)"]
    App -->|"Load saved locale"| Manager
    App -->|"Pass shared reference"| Frame["CMainFrame"]
    Frame -->|"Load and save grouped settings"| Manager
    Frame -->|"Pass shared reference"| Options["COptionsDialog"]
    Options -->|"Save active locale"| Manager
    Panel["CDrawPanel"] -->|"Request grouped save"| Frame
    Length["CNewRulerLengthDialog"] -->|"Change live ruler length"| Frame
    Manager --> Access["Operation-scoped database and statement handling"]
    Manager --> Transaction["Transaction helper for writes"]
    Access --> SQLite["SQLite"]
    Transaction --> SQLite
    SQLite --> DB[("WinRuler.db / Settings")]
```

Arrows indicate selected direct uses, construction or data access. The database/statement and transaction nodes represent internal implementation mechanisms, not separate public services. The drawing panel and ruler length dialog integrate through the main frame; they do not own a settings manager or execute SQLite statements.

| Component | Architectural responsibility |
|---|---|
| `CApplication` | Owns the shared settings manager, selects its database location, retrieves the saved locale before creating the localized GUI, and releases the manager at application exit. |
| `CSettingsManager` | Encapsulates the database path and the public setting operations; owns no permanent open database connection. |
| Internal SQLite resource helpers | Open and prepare SQLite resources, convert text, execute statements and manage handles through local RAII objects. |
| Internal `CTransaction` helper | Coordinates beginning and committing a grouped write; attempts rollback on scope exit if its transaction is still active and SQLite has not already returned to autocommit. |
| `CMainFrame` | Interprets loaded keys and converts them into live ruler configuration; constructs grouped settings maps from current state and requests persistence at specific lifecycle and interaction points. |
| `COptionsDialog` | Applies application configuration through the main frame; requests an individual locale preference write after successful language activation and localization refresh. |
| `CDrawPanel` / `CNewRulerLengthDialog` | Participate indirectly in persistence through the frame's state and save coordination. |
| SQLite / `WinRuler.db` | Embedded local persistence mechanism and durable settings storage. |

### Ownership and lifetime

During application initialization `CApplication` constructs one shared settings manager. The main frame and Options dialog hold non-owning references to that manager. Consumers must not delete it and must not outlive their access to it.

The settings manager retains a resolved database path, not a connection, transaction or mutable application-wide settings cache. Connections and prepared statements are created inside operations and released on their scope exit. This separates the long-lived manager object from short-lived SQLite resources.

The translation manager is a separate application-owned component. SPE can be used without calling translation APIs; application callers provide localized user-facing error messages where implemented.

## 4. Persistence boundary and data model

The application constructs the settings path from its working directory and the filename `WinRuler.db`. The manager attempts to resolve the supplied filename to an absolute path. It reports an empty or unresolvable path instead of selecting an alternative storage location.

The database is an application-local key/value store. The implemented settings table stores a unique text key and a non-null text value. Application components serialize typed preferences to text before saving and decode them after loading. The setting names, supported value domains, formats and defaults are maintained in WR-TEC-007.

No general schema migration engine, typed settings registry inside the manager, encryption layer, remote synchronization, per-user configuration directory selection or independent backup/recovery service is shown in this implementation. The current working-directory location is an architectural constraint rather than an approved release package contract.

### Settings data contract compatibility

The American English terminology refactoring changes six color-related settings identifiers owned by the main frame. It does not change the SQLite table structure, the settings manager's operations, the stored value representation, or the separately persisted locale identifier. This is a breaking change to the logical settings data contract, not a physical database schema migration.

The current main frame recognizes the new identifiers only. No alias resolution or automatic migration of the six legacy identifiers is implemented. When loading an older settings database, those legacy entries do not populate the corresponding live color settings; their initialized default values remain unless the new identifiers are present. Other recognized settings can still be applied. Grouped saves insert or replace the current keys and do not remove omitted legacy entries, so retaining an older database can result in both old and new identifiers coexisting.

The refactoring commit declares existing settings databases incompatible with the revised key naming and specifies a supported reset approach: close WinRuler, back up the existing database, remove the original from the active settings path and restart with a newly generated database. This reset discards the active saved preferences, including preferences whose identifiers did not change. It is an owner-directed compatibility procedure, not an automatic reset or migration performed by SPE.

The complete current key registry and legacy-to-current mappings belong to WR-TEC-007; the detailed backup, reset and recovery procedure belongs to WR-OPS-002. Compatibility implications should also be reflected in the release notes. The above behavior is established by static source inspection, not by executing a migration or testing an existing live settings database.

### Durable and transient state

| State group | Architectural boundary |
|---|---|
| Ruler geometry and orientation | Main frame maps selected live configuration to persistent settings. |
| Measurement units, appearance, transparency, marker colors and background path | Main frame serializes supported values for grouped persistence. |
| Display calibration | Shared PPI state is initialized from display information; persisted calibration in the inspected implementation targets vector entry zero. |
| Window position and snapping preferences | Main frame collects selected live window and interaction-related settings. |
| Selected locale preference | Individual SPE setting; initially read by Application Core and updated by the Options language-selection path. |
| Marker positions, drag state, prepared background graphics and active translation maps | Runtime state; not stored by the inspected grouped settings or locale save operations. |

The manager's text key/value abstraction is independent of the meaning of individual settings. It validates storage-level conditions, not every application-specific constraint. The caller owns typed interpretation and application of loaded data.

## 5. Settings operations and lifecycle

### Operation families

| Operation | Architectural contract |
|---|---|
| `loadSettings` | Load the stored settings into a caller-provided map; replace the output only on successful completion. |
| `saveSettings` | Write the supplied map as one non-empty transactional group; update or insert included keys and preserve keys not supplied. |
| `loadSetting` | Retrieve an individual value with distinct success, not-found and error outcomes; leave the caller output unchanged on not-found or error. |
| `saveSetting` | Send a single key/value pair through the common grouped write mechanism. |

The manager does not hold a full in-memory replica of the database; a `TSettingsMap` is an operation data structure passed between the caller and manager. Grouped loading retrieves all stored entries; the frame applies its known keys while unrelated entries do not become frame state. The map supplied by the frame for saving is a selected snapshot of application configuration rather than a complete replacement database.

### Database access lifecycle

```mermaid
flowchart TD
    Call["Settings operation requested"] --> Valid{"Operation input accepted?"}
    Valid -->|"No"| Failure["Report operation failure"]
    Valid -->|"Yes"| Open["Open or create database"]
    Open --> Ready{"Database opened and initialized?"}
    Ready -->|"No"| Failure
    Ready -->|"Yes"| Type{"Read or write?"}
    Type -->|"Read"| Read["Execute read and prepare temporary output"]
    Type -->|"Write, non-empty"| Write["Execute transactional write"]
    Type -->|"Write, empty map"| Empty["Return success without a write transaction"]
    Read --> Result["Return load outcome"]
    Write --> Result
    Empty --> End["Release operation resources"]
    Result --> End
    Failure --> End
```

The manager's constructor resolves the path; it does not eagerly open the database. A read or write operation opens the database with read/write and create access, installs a busy timeout and ensures the settings table exists before running the operation. Consequently a load operation, including the first locale read, can create a database and its table. It is not a read-only filesystem operation.

The SQLite database and statement handles are owned by operation-local smart pointers with appropriate cleanup functions. The private transaction helper holds a non-owning database pointer and is scoped inside the write operation. The statement is finalized before an explicit commit; early failure unwinds the statement and transaction before the database resource is released.

### Grouped read and output preservation

The grouped load reads and validates the stored entries into a temporary map. It replaces the output map only after successful query completion. It does not expose a partially loaded map on a reported failure.

An individual read similarly prepares a temporary string and assigns it to the caller's output only after successful retrieval and query completion. A missing key is a distinct outcome from an error and from a successfully read empty value. A successfully read empty database produces a successful empty grouped map.

These properties apply to the persistence output. They do not constitute a transaction across the caller's subsequent conversion and application of configuration values.

## 6. Transaction and write consistency model

A non-empty grouped save validates the supplied setting keys, initializes database access, starts an explicit transaction, writes the supplied settings through a reused prepared statement, finalizes that statement and attempts commitment.

```mermaid
flowchart TD
    Begin["Save a non-empty settings map"] --> Open["Validate keys and initialize database access"]
    Open --> Ready{"Initialization successful?"}
    Ready -->|"No"| Fail["Return failure"]
    Ready -->|"Yes"| TX["Begin write transaction"]
    TX --> Active{"Transaction active?"}
    Active -->|"No"| Fail
    Active -->|"Yes"| Prepare["Prepare and reuse parameterized statement"]
    Prepare --> Writes{"All supplied writes successful?"}
    Writes -->|"No"| Rollback["Scope cleanup attempts rollback if still active"]
    Writes -->|"Yes"| Finalize["Finalize statement"]
    Finalize --> Commit{"Commit successful?"}
    Commit -->|"No"| Rollback
    Commit -->|"Yes"| Success["Return success"]
    Rollback --> Fail
```

A successful grouped write commits all supplied setting changes together; values for keys absent from the submitted map are not deleted or overwritten by that operation. Individual saves use the same path with a one-entry map. An empty map initializes database access and returns success without beginning a write transaction.

The transaction helper attempts rollback if necessary on failure or early scope exit; the code logs rollback execution errors rather than certifying recovery from every failure mode. Table initialization is outside the grouped write transaction. Therefore the database or table may already have been created even when an operation subsequently fails.

The transaction boundary protects the supplied SQLite settings changes, not live main-frame state, GUI changes, resource creation, or DLE activation. There is no cross-component transaction: callers may have applied runtime changes before requesting persistence.

The operation is synchronous. The code defines a busy timeout to handle contention, but does not implement a separate background writer, automatic retry queue or multi-instance coordination policy. Concurrency, durability and exceptional-failure behavior require verification before making stronger guarantees.

## 7. Persistence coordination in the application

### Startup restoration

```mermaid
sequenceDiagram
    participant App as CApplication
    participant SPE as CSettingsManager
    participant DB as WinRuler.db
    participant Frame as CMainFrame
    App->>App: Check database existence
    App->>SPE: Construct manager with configured path
    App->>SPE: Request saved locale
    SPE->>DB: Open/create&#59; initialize&#59; read locale
    SPE-->>App: Success, NotFound or Error
    App->>App: Resolve initial DLE language
    App->>Frame: Construct frame with shared managers
    Frame->>Frame: Establish initial defaults
    Frame->>SPE: Load all stored settings
    SPE->>DB: Open and read stored entries
    SPE-->>Frame: Success with map or failure
    Frame->>Frame: Apply recognized settings if load succeeded
```

The first-execution determination occurs before database access, using database-file existence. The saved locale is requested before localized widgets are constructed. The main frame then establishes its default state and attempts a grouped load, applying recognized settings on success.

A missing saved locale and a failed locale read both allow the Application Core to request the default language. SPE itself does not decide which locale to activate. A grouped load failure is logged by the main frame and its constructor proceeds with the available initial state. Stored-value interpretation is the caller's responsibility, not a general validation service inside SPE.

### Persistence triggers

| Trigger | Save responsibility |
|---|---|
| Measurement unit or scale position menu command | Main frame collects and saves grouped application configuration. |
| Always-on-top command | Main frame requests grouped save after state update. |
| Accepted ruler length dialog | Main frame requests grouped save after modal acceptance. |
| Accepted Options dialog | Main frame applies dialog configuration, saves grouped settings and requests refresh. |
| Completed ruler-window drag | Drawing panel requests grouped save through the main frame. |
| Completed border resize | Main frame requests grouped save. |
| Successful runtime language activation and refresh | Options dialog requests individual locale preference save independently of ordinary Options acceptance. |
| Main frame destruction on normal close | Main frame attempts a final grouped save before releasing dependent components. |

```mermaid
flowchart LR
    Event["Configuration change or save trigger"] --> Frame["CMainFrame live state"]
    Frame --> Map["Construct selected settings map"]
    Map --> SPE["CSettingsManager"]
    SPE -->|"Transactional persistence"| DB[("WinRuler.db")]
    Options["Options locale activation"] -->|"Save individual locale"| SPE
    DB -->|"Load values via SPE"| Frame
```

The frame groups the supported ruler and window settings in its save map. The locale preference is not part of that grouped frame map. It is saved individually and is preserved by subsequent grouped frame saves because the manager does not delete omitted keys.

The Options dialog is not a general transactional edit session: it directly modifies some runtime values, including calibration and, under Windows, snapping-enable flags. The language-selection path changes active localization immediately and requests independent persistence. Ordinary modal cancellation therefore does not imply rollback of all already applied changes.

## 8. Failure boundaries

| Failure or outcome | Architectural handling |
|---|---|
| Invalid path or database initialization failure | Manager reports failure and logs storage-level diagnostics. |
| Missing individual key | Manager returns a distinct not-found result, leaving the output unchanged. |
| Unsuccessful grouped read | Manager does not replace the caller's output map; frame logs localized error. |
| Unsuccessful individual read | Manager leaves caller output unchanged; startup locale caller can select its default. |
| Unsuccessful write | Manager reports failure; transaction cleanup attempts rollback where needed. |
| Ordinary application configuration save failure | Main frame logs a localized error; runtime changes are not generally reverted. |
| Locale save failure after activation | Options dialog reports persistence failure; the successfully activated locale and refreshed controls stay active. |
| Failure during final grouped save | Frame logs the save error and normal cleanup is not gated on successful persistence. |

Storage-level diagnostics are separated from caller-level choices and localized messages. No automatic backup or repair, restart recovery, or unwinding of application state is promised by the implementation.

## 9. Architectural characteristics and constraints

| Characteristic | Current implementation |
|---|---|
| Storage architecture | Embedded SQLite, single local key/value database. |
| Central component | One application-owned `CSettingsManager`, shared through non-owning references. |
| State separation | Persistent values in SQLite; runtime configuration remains in application components. |
| Access lifecycle | Operation-local connection and prepared statements; no permanently open database handle. |
| Write consistency | One transaction for a non-empty supplied map, with automatic rollback attempt on unsuccessful active scope exit. |
| Read consistency | Replace outputs only after successful completion; no exposed partial result. |
| Persistence model | Explicit synchronous saves initiated by callers, not automatic live-state synchronization. |
| Integration | Independent of DLE; application code coordinates locale restore and save. |
| Deployment constraint | Working-directory-derived database path; release layout and recovery procedures require separate documentation and verification. |

This document describes the inspected implementation; it does not claim that every stored value is semantically valid, every operation succeeds, or data persists across forced termination, corruption, contention or untested failures. It makes no unverified platform or thread-safety claim.

## 10. Related documentation and source traceability

| Document | Responsibility |
|---|---|
| WR-ARC-001 — Software Architecture Overview | System context and major component boundaries. |
| WR-ARC-002 — Application Core Architecture | Ownership, initialization, termination and runtime state. |
| WR-ARC-003 — DLE Architecture | Localization boundary and active language state. |
| WR-ARC-005 — DLE and SPE Integration Architecture | Locale restoration, activation and persistence interactions. |
| WR-ARC-006 — GUI Architecture | Configuration, interaction and GUI coordination. |
| WR-TEC-006 — SPE Technical Specification | API, operation logic, resource lifecycle, transactions, error handling and serialization mechanisms. |
| WR-TEC-007 — Settings Database Specification and Key Registry | Settings schema, exact keys, value representations and application data contract. |
| WR-TEC-001 — Application Core Technical Specification | Core startup, shutdown and settings application. |
| WR-TEC-009 — GUI Components Technical Specification | Configuration consumer behavior. |
| WR-OPS-002 — Settings Data Lifecycle and Recovery | Operational lifecycle, backup and recovery. |

Related documents are identified by stable IDs; their current paths and lifecycle states are recorded in the [Document Register](../Metadata/document-register.yml).

Principal source evidence at the pinned revision:

- [CSettingsManager.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CSettingsManager.h) and [CSettingsManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CSettingsManager.cpp).
- [Application and GUI sources](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Source): `CApplication.cpp`, `CMainFrame.cpp/.h`, `COptionsDialog.cpp`, `CDrawPanel.cpp`, `CNewRulerLengthDialog.cpp`, `WRUtilities.cpp`.

This document addresses DGR-027 (SPE Architecture). Coverage is maintained in WR-MET-002 independently of this document's lifecycle. Review this document when the settings manager's responsibilities, storage or transaction boundaries, resource ownership, operation contracts or application persistence coordination changes.

## Documentation review record

Revision 0.3 (2026-12-21): Documentation consistency review against the pinned develop revision; Removed stale pending-document wording; preserved implementation history. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.
