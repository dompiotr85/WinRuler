# DLE and SPE Integration Architecture

| Property | Value |
|---|---|
| Document ID | WR-ARC-005 |
| Document version | 0.2 |
| Category | ARC — Architecture Documentation |
| Target audiences | ARC, DEV, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This document describes the cooperation between the WinRuler Dynamic Localization Engine (DLE) and Settings Persistence Engine (SPE). It focuses on the application-level responsibility boundary, locale preference restoration, runtime language selection, GUI localization coordination, persistence and consistency when operations fail.

It complements [WR-ARC-002 — Application Core Architecture](application-core-architecture.md), [WR-ARC-003 — DLE Architecture](dle-architecture.md) and [WR-ARC-004 — SPE Architecture](spe-architecture.md). Their subsystem responsibilities, internal algorithms and resource lifetimes are not redefined here. The exact language package, translation key and settings database contracts are specified in their technical documents.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `8c84a762d91326d30e94154f4c2101009f81ba75`, Git tree `2237b992d61b3acff5420252229cbabe5d0b74c3`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static inspection of source at the pinned revision. No local repository inspection, database mutation, build or runtime testing was performed for this document.

## 2. Integration model and responsibility boundaries

DLE and SPE are independent subsystems. Their primary components, `CLanguageManager` and `CSettingsManager`, have no direct dependency on one another in the inspected implementation.

Application Core orchestrates startup language restoration. The Options dialog orchestrates runtime language selection. These integrating components transfer a locale identifier between the two managers and coordinate GUI refreshes. The integration does not introduce a separate service, coordinator class, shared database connection or event bus.

```mermaid
flowchart TD
    App["CApplication"] -->|"Owns; startup orchestration"| DLE["DLE: CLanguageManager"]
    App -->|"Owns; read preference"| SPE["SPE: CSettingsManager"]
    App -->|"Pass both shared references"| Frame["CMainFrame"]
    Frame -->|"Pass both shared references"| Options["COptionsDialog"]
    Options -->|"Activate locale and read active identifier"| DLE
    Options -->|"Persist active locale identifier"| SPE
    Options -->|"Refresh localization"| Frame
    Frame -->|"Request repaint"| Panel["CDrawPanel"]
    Consumers["Localized GUI consumers"] --> Wrapper["CLanguageWrapper"]
    Wrapper -->|"Non-owning reference"| DLE
    DLE -->|"Read-only"| Packages[("Language packages")]
    SPE -->|"Read / write"| Settings[("WinRuler.db")]
```

Arrows represent selected ownership, use or coordination relationships. Consumers and the wrapper do not persist a locale or independently own the shared language manager. Language packages and the settings database are distinct data stores accessed through their respective managers.

| Component | Integration responsibility |
|---|---|
| `CApplication` | Owns both managers, queries SPE for the saved locale, requests DLE activation and determines whether startup can continue. |
| `CLanguageManager` | Discovers packages, validates and activates a locale, exposes the current and default locale identifiers, and resolves localized strings. |
| `CSettingsManager` | Reads and writes the locale preference as an ordinary text setting, reports the outcome and encapsulates SQLite access. |
| `CMainFrame` | Shares the managers with dependent objects, coordinates main-window localization refresh, and persists ordinary ruler settings independently of language selection. |
| `COptionsDialog` | Represents the choice by locale identifier, activates selected languages, refreshes the relevant GUI and requests preference persistence. |
| `CLanguageWrapper` and localized GUI consumers | Retrieve translations from the active shared DLE context; assign them to application-controlled text at the appropriate time. |

### Ownership and dependency constraints

Both managers are constructed by `CApplication` before the main frame and are released by the application during termination. Shared references are propagated through the main frame to the Options dialog and language consumers. These references do not transfer ownership.

Neither manager determines the lifetime of the other. The SPE constructor resolves a storage path but does not eagerly open a connection. DLE performs language discovery at construction. Initial language activation may then access both storage boundaries before the localized GUI is constructed.

## 3. Shared data contract and distinct state

The integration exchanges the locale identifier, not translation records or entire language databases. The current implementation stores the locale preference under `locale_identifier` in the settings database. DLE determines the validity and availability of that identifier; SPE treats it as an ordinary setting value.

| State or datum | Holder | Meaning |
|---|---|---|
| Default locale identifier | DLE | Fixed default locale (`en_US`), used for initial fallback and default translations. |
| Saved locale identifier | SPE database | Last successfully persisted preference when present; not proof that the corresponding package is available. |
| Requested locale identifier | Startup or Options coordinator | Candidate locale to activate; may be derived from the saved preference or user selection. |
| Current locale identifier | DLE | Locale whose translations have been successfully activated for runtime use; initially empty. |
| Active and default translation maps | DLE | In-memory localization data; not saved into SPE. |
| Language choice | Options dialog | Locale selection synchronized with the current DLE state, not a direct representation of stored preference. |
| Localized text | GUI consumers | Text resolved from DLE and assigned during creation, repaint or explicit refresh. |

The default, saved, requested and active locale identifiers must not be assumed equal. In particular a saved preference can be invalid, absent or unreadable, and a successful runtime activation can be followed by failed persistence.

The settings manager does not validate locale syntax, package discovery or translation consistency. The language manager does not inspect the settings table, decide whether a preference should be written or trigger persistence directly.

The settings file is resolved from the application's working directory, whereas the language directory is resolved from the configured development-layout-relative path. This integration relies on both runtime locations; the actual release layout belongs to release documentation.

## 4. Startup language restoration

Application initialization constructs the settings and language managers and calls `CApplication::InitializeApplicationLanguage()` before constructing localized controls. The function obtains the DLE default identifier and requests the saved preference using SPE. A successful read supplies the requested locale; any other load outcome leaves the default as the requested locale.

```mermaid
flowchart TD
    Start["CApplication initializes both managers"] --> Read["Read saved locale through SPE"]
    Read --> Outcome{"Load result?"}
    Outcome -->|"Success"| Saved["Requested locale = saved value"]
    Outcome -->|"NotFound or Error"| Default["Requested locale = default"]
    Saved --> Activate["Request DLE activation"]
    Default --> Activate
    Activate --> Result{"Activation successful?"}
    Result -->|"Yes"| Continue["Language initialization succeeds"]
    Result -->|"No"| IsDefault{"Requested locale is default?"}
    IsDefault -->|"Yes"| Abort["Language initialization fails"]
    IsDefault -->|"No"| Fallback["Request default locale activation"]
    Fallback --> FResult{"Default activation successful?"}
    FResult -->|"Yes"| Continue
    FResult -->|"No"| Abort
    Continue --> GUI["Continue startup; load icon and create localized GUI if successful"]
    Abort --> Cleanup["Release allocated managers; OnInit returns false"]
```

| Initial condition | Integration behavior |
|---|---|
| Saved locale exists and activates successfully | Use it as the initial active locale. |
| Saved locale does not exist | Request the default locale directly. |
| Preference retrieval fails | Request the default locale directly; storage failure is distinct from a missing preference. |
| Saved non-default locale cannot activate | Attempt default activation. |
| Requested default or fallback default cannot activate | Language initialization fails; application startup does not continue to frame creation. |

DLE requires default translations to be available for activation, including when a non-default language is requested. Failure to load the default may therefore cause both an initial non-default request and the subsequent default attempt to fail.

### Startup restoration does not repair the saved preference

The startup coordinator does not write `locale_identifier` after successfully resolving the initial language. Consequently:

- On first execution with no saved locale, successful default activation does not create a locale preference row.
- A saved but unusable locale may remain stored when startup falls back to the default.
- A storage read error does not induce a preference rewrite.
- The active locale is chosen from the available runtime options, rather than blindly adopting the persisted text.

The preference record is read through an operation that may create the settings database and table; the absence of a locale row is still distinct from a database read error. The implementation uses no automatic preference-repair or write-on-startup policy.

## 5. Runtime language change

The Options dialog obtains discovered language metadata from DLE. Its choice control displays native language names and retains the actual locale identifier as item data. The selection is synchronized with the current active locale.

The handler validates the selected index and retrieves its associated identifier. An invalid selection or missing item data results in synchronization back to the active locale. If the selected locale is already active, the handler returns without activating, refreshing or saving it.

For a different locale, the handler requests activation from DLE. DLE changes its active translations and locale only after successful preparation. After success, Options updates its localized controls and layout, requests localization refresh from its main-frame parent, then attempts to persist the current active locale via SPE.

```mermaid
sequenceDiagram
    actor User
    participant Options as COptionsDialog
    participant DLE as CLanguageManager
    participant Frame as CMainFrame
    participant Panel as CDrawPanel
    participant SPE as CSettingsManager
    User->>Options: Select locale
    Options->>Options: Validate selection and read locale identifier
    alt Invalid selection or missing item data
        Options->>Options: Synchronize choice to active locale
    else Already active
        Options->>Options: Return without persistence
    else Different locale selected
        Options->>DLE: Load and activate requested locale
        alt Activation failed
            DLE-->>Options: Failure&#59; active state preserved
            Options->>Options: Restore choice and show localized activation error
        else Activation succeeded
            DLE-->>Options: Success
            Options->>Options: Update localized controls and layout
            Options->>Frame: Request localization update if parent exists
            Frame->>Panel: Request localization refresh if panel exists
            Options->>SPE: Save current active locale
            alt Preference save failed
                SPE-->>Options: Failure
                Options->>Options: Show localized persistence error&#59; retain active locale
            else Preference save succeeded
                SPE-->>Options: Success
            end
        end
    end
```

The main-frame update delegates to the drawing panel's refresh request. A repaint is handled by the framework rather than representing a synchronous guarantee that every displayed string has been repainted by the time SPE is called.

The handler uses the manager's actual current locale for persistence, not the choice index or localized language name.

## 6. Application state consistency

The current flow is ordered as activation, GUI localization coordination and then preference persistence. It is not a single transaction that spans both managers and the GUI.

```mermaid
flowchart LR
    Request["Requested locale"] --> Activate["DLE activation"]
    Activate -->|"Failure"| Old["Preserve active state; no write"]
    Activate -->|"Success"| Active["New active locale"]
    Active --> Refresh["Request GUI localization refresh"]
    Refresh --> Save["SPE save of active locale"]
    Save -->|"Success"| Match["Active locale and stored preference correspond"]
    Save -->|"Failure"| Diverge["Active locale retained; persistence not confirmed"]
```

| Outcome | Active locale | Preference persistence | GUI coordination |
|---|---|---|---|
| Invalid selection | Unchanged | Not attempted | Restore choice. |
| Already active locale selected | Unchanged | Not attempted | No language-change refresh requested by handler. |
| DLE activation fails | Previous active locale preserved | Not attempted | Restore choice; report activation error in active localization. |
| DLE activation and SPE save succeed | New locale | New locale successfully stored | Options and main-window localization update requested. |
| DLE activation succeeds, SPE save fails | New locale retained | New preference not confirmed | Already-requested refresh is not rolled back; report persistence error with active translation context. |

A persistence failure is reported by the manager and caller. The code does not perform compensating activation or reverse GUI refresh. It also does not maintain a separate dirty-locale flag, retry queue or automatic repair process. If SQLite returns a failure, the architecture does not certify the actual durable value under every exceptional storage condition.

### Same-locale selection and subsequent saves

If an activation succeeds but its preference save fails, selecting that same active locale again is ignored by the Options handler. It does not retry the failed preference write. Successfully switching to a different locale can issue another single-setting write.

Grouped frame saves omit the locale preference, so neither ordinary Options acceptance nor the normal final grouped save is a generic fallback for a failed locale write. A subsequent process launch reads whichever preference the database actually contains, or uses the default if reading or activating it fails.

These are observed consequences of the current code, not a redesign proposal or a requirement to accept any particular future retry policy.

## 7. Relationship to ordinary application settings

Ordinary ruler settings and the locale preference are stored in the same settings database but use distinct caller paths.

```mermaid
flowchart LR
    Frame["CMainFrame ordinary configuration"] --> Map["Grouped map of supported ruler settings"]
    Map --> SPE["CSettingsManager"]
    Options["COptionsDialog language change"] --> Locale["Single setting: locale_identifier"]
    Locale --> SPE
    SPE --> DB[("WinRuler.db / Settings")]
    DB -->|"Read saved locale"| App["CApplication startup"]
    DB -->|"Read grouped settings via SPE"| Frame
```

Arrows from the database are logical read flows through the manager, not direct SQL access by application components.

The grouped frame save collects supported keys and delegates to the manager. Because the manager updates or inserts only supplied keys, ordinary frame saves preserve an existing locale preference rather than deleting it. The single-setting save delegates to the same persistence mechanism with only one key/value entry.

A successful language change is not deferred until the Options dialog returns an accepted modal result. Its activation and preference write occur in the choice-change handler. Cancelling or closing the dialog afterwards does not roll back a successful activation or its successful locale write.

Conversely, an ordinary successful Options acceptance applies its supported configuration and requests a grouped frame save. This does not imply that the current locale is written again. Shared storage does not create a single application-state transaction spanning these two actions.

## 8. Localization refresh boundary

The integration maintains one shared active language context. It relies on application-controlled consumers to resolve current translations and assign them to their controls.

- `COptionsDialog::UpdateLocalization()` updates its localized text, language choice and layout.
- `CMainFrame::UpdateLocalization()` delegates to the drawing panel when present.
- `CDrawPanel::UpdateLocalization()` requests repaint. Its context menu is built on demand using current translations.
- Other localized modal dialogs constructed later receive the currently active shared manager.
- The Extended File Picker receives explicit localization updates for its application-controlled button and resolves the dialog message using the current language.
- Native control internals are not automatically translated by DLE.

The code does not introduce a global language-change event or atomic refresh protocol. It coordinates known refresh paths through explicit calls. The GUI architecture document elaborates component hierarchy and localization responsibilities.

Translation fallback per missing key is a DLE concern distinct from startup preference fallback. A missing translation can return default text or the original translation code without changing the active locale or writing an SPE preference.

## 9. Integration failure boundaries and verification considerations

| Boundary | Responsible component | Observed behavior |
|---|---|---|
| Preference read failure | SPE and startup coordinator | SPE reports error; coordinator requests default. |
| Invalid/unavailable saved locale | DLE and startup coordinator | DLE rejects activation; coordinator attempts default unless already requested. |
| Default activation failure | DLE and Application Core | Language initialization fails; application releases allocated managers and returns startup failure. |
| Invalid runtime selection | Options dialog | Synchronize choice; no activation or save. |
| Runtime package activation failure | DLE and Options dialog | Active language preserved; no preference write; localized error. |
| Runtime preference write failure | SPE and Options dialog | Error reported; active language and GUI updates are not reverted. |
| Grouped frame save failure | SPE and main frame | Log localized save error; does not provide a retry for an independent locale write. |

The following scenarios are material for later verification and are not represented here as newly executed tests:

- startup with a missing, valid, unavailable or invalid saved preference;
- startup with a failed settings read and an available default language;
- startup with an unavailable default language;
- successful runtime switching and restoration after restart;
- unsuccessful runtime activation retaining the active locale and saved preference;
- preference write failure leaving the active locale unchanged from the successful activation, with persistence not confirmed;
- same-locale re-selection and grouped settings save behavior after a failed locale write;
- cancellation of Options after successful language activation and persistence;
- ordinary configuration writes preserving the stored locale preference.

This document reflects the current synchronous caller coordination. It does not claim that all failure scenarios, all widget updates, all concurrency cases or all platform configurations are verified, and does not impose unimplemented retry, rollback or repair behavior.

## 10. Related documentation and source traceability

| Document | Responsibility |
|---|---|
| WR-ARC-001 — Software Architecture Overview | System context and major component boundaries. |
| WR-ARC-002 — Application Core Architecture | Ownership, initialization, termination and state coordination. |
| WR-ARC-003 — DLE Architecture | Discovery, activation, active/default translation state and lookup. |
| WR-ARC-004 — SPE Architecture | Storage boundary, operation lifecycle and transaction consistency. |
| WR-ARC-006 — GUI Architecture | GUI hierarchy and localization responsibilities. |
| WR-TEC-001 — Application Core Technical Specification | Startup and shutdown mechanisms. |
| WR-TEC-003 — DLE Technical Specification | Detailed activation, fallback and error behavior. |
| WR-TEC-004 — Language Database Specification | Language package data contract. |
| WR-TEC-006 — SPE Technical Specification | Settings operation semantics and transaction handling. |
| WR-TEC-007 — Settings Database Specification and Key Registry | Persistent locale key and settings data contract. |
| WR-TEC-009 — GUI Components Technical Specification | Detailed language-selection and GUI synchronization mechanisms. |

Related documents are identified by stable IDs; their current paths and lifecycle states are recorded in the [Document Register](../Metadata/document-register.yml).

Principal source evidence at the pinned revision:

- [CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CApplication.cpp): startup ownership and initial language restoration.
- [COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/COptionsDialog.cpp): selection identity, runtime activation, GUI refresh and preference write.
- [CLanguageManager.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CLanguageManager.cpp): activation, default language and translation state.
- [CSettingsManager.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CSettingsManager.cpp): individual read/write and grouped persistence.
- [GUI sources](https://github.com/dompiotr85/WinRuler/tree/8c84a762d91326d30e94154f4c2101009f81ba75/Source): `CMainFrame.cpp`, `CDrawPanel.cpp`, `CFilePickerCtrl.cpp`, `CFilePickerButton.cpp`; shared interface declarations in `CApplication.h`, `CLanguageWrapper.h`, `CSettingsManager.h`.

This document addresses DGR-037 (DLE and SPE Integration Architecture). The exact locale preference persistence specification, assigned to DGR-038, remains in its mapped technical document. Documentary coverage is maintained separately from this draft's lifecycle. Review this document when the locale data contract, activation and save order, startup fallback or failure compensation boundaries change.

## Documentation review record

Revision 0.2 (2026-12-21): Documentation consistency review against the pinned develop revision; Removed stale pending-document wording; preserved implementation history. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.
