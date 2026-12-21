# DLE Architecture

| Property | Value |
|---|---|
| Document ID | WR-ARC-003 |
| Document version | 0.3 |
| Category | ARC — Architecture Documentation |
| Target audiences | ARC, DEV, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This document describes the architecture of the WinRuler Dynamic Localization Engine (DLE): subsystem responsibilities, component relationships, ownership, language package boundaries, translation state, activation and lookup behavior, and integration with application-controlled GUI localization.

DLE is the name of the localization subsystem; `CLanguageManager` is its principal implementation component, not a synonym for the entire subsystem. The description extends [WR-ARC-001 — Software Architecture Overview](software-architecture-overview.md) and [WR-ARC-002 — Application Core Architecture](application-core-architecture.md).

Detailed SQLite schemas, translation keys, API contracts, validation rules and development procedures are delegated to WR-TEC-003, WR-TEC-004, WR-TEC-005 and WR-DEV-003. The DLE/SPE integration contract is elaborated in WR-ARC-005 and GUI component architecture in WR-ARC-006.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`, Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Consistency review: compared the previous source revision with the current source revision and assessed the terminology refactoring ([efb8bcf](https://github.com/dompiotr85/WinRuler/commit/efb8bcf5cf1b47e5669c9632e64c5ae359eee2b8)). The previously approved document revision was 0.1; this revision updates the affected description and source references.
- Method: static inspection of source at the pinned revision and previously established repository resource inventory. No local repository inspection, package database revalidation, build or runtime testing was performed for this document.

## 2. Architectural role and boundaries

DLE supplies application-controlled localized text from external SQLite language packages. It separates translation data from GUI code and enables a shared active language to be changed at runtime without restarting the application.

The subsystem is responsible for:

- discovering language files and retaining validated language metadata;
- loading translation data into memory, including the default language;
- activating a selected language only after successful loading;
- resolving translation codes from the active language, with fallback;
- exposing translation access to dependent components through a shared localization context.

The subsystem does not own the GUI, update widgets directly, persist application preferences, translate arbitrary operating-system text or manage the application lifecycle. It is not a replacement for the operating system's native localization facilities.

Language databases are local, read-only inputs from the DLE perspective. The user preference identifying the selected locale belongs to SPE storage. An active language and a saved locale preference are distinct pieces of state.

## 3. Component model

```mermaid
flowchart TD
    App["CApplication"] -->|"Owns; initial activation"| Manager["CLanguageManager"]
    Frame["CMainFrame"] -->|"Shares manager with consumers"| Options["COptionsDialog"]
    Options -->|"Discoverable languages; request activation"| Manager
    Consumers["Localized GUI components"] -->|"Inherit localization access"| Wrapper["CLanguageWrapper"]
    Wrapper -->|"Non-owning const reference"| Manager
    Manager -->|"Read-only metadata and translations"| SQLite["SQLite"]
    SQLite --> Packages[("Local language packages")]
    Manager --> Catalog["Available language metadata"]
    Manager --> Active["Active translation map"]
    Manager --> Default["Default translation map"]
    Manager --> Locale["Current locale identifier"]
    App -->|"Read saved locale"| SPE["CSettingsManager (SPE)"]
    Options -->|"Save active locale"| SPE
```

Arrows show selected uses, ownership or data access. The catalog, maps and locale identifier represent internal state of the manager, not independently instantiated services. The drawing omits incidental framework dependencies. No direct dependency between `CLanguageManager` and `CSettingsManager` is introduced by this design.

| Component | Responsibility |
|---|---|
| `CLanguageManager` | Owns the language directory, discovered metadata, default locale, current locale and translation maps. Implements discovery, activation and lookup. |
| `CLanguageWrapper` | Provides protected access to a shared manager and forwards translation requests. Holds a non-owning const reference; does not store a separate cache or own the manager. |
| `CApplication` | Creates the shared manager and selects the initial locale before localized GUI creation. |
| `CMainFrame` | Passes the shared language context to its child panel and dialogs and coordinates main-window localization refresh. |
| `COptionsDialog` | Presents discovered languages, requests activation, refreshes the applicable GUI and requests persistence of the active locale. |
| Localized GUI consumers | Associate application-controlled text with translation codes and resolve them at creation, repaint or explicit refresh as implemented. |
| SQLite and language packages | Provide data access and local persistent translation input; no long-lived SQLite connection is retained by the language manager. |

### Ownership and dependency direction

There is one shared language manager created by the application during normal initialization. Its lifetime must encompass the use of non-owning references held by the frame, dialogs, custom controls and localization wrappers. The application releases the manager at termination.

The wrapper exposes a read-only manager reference and translation operation to derived components. Mutable manager references are given to components that participate in activation, notably the Options dialog. This separates ordinary text retrieval from language selection without imposing a separate interface class or dependency injection framework.

The manager directly uses SQLite and wxWidgets string, file, directory and logging facilities. It does not depend on widget classes for text retrieval. GUI components depend on the language manager through the wrapper and, when needed, directly through shared references.

## 4. Language package and state model

### Language packages

The repository contains language database files in `Languages/`, including `en_US.db`, `en_GB.db` and `pl_PL.db`. These filenames reflect the established package naming convention. The currently configured default locale is `en_US`.

The manager reads the package directory supplied during application initialization. The application uses a path relative to the development directory layout; the manager attempts to resolve that directory to an absolute path. This is a runtime layout dependency, not a validated release installation contract.

Each package provides language identification and descriptive metadata in addition to the translation records. The package is not a settings database. DLE opens it read-only and closes statements and connections after metadata or translation reads. Package creation and editing are outside the runtime subsystem.

### Internal state

| State | Architectural purpose |
|---|---|
| Language directory | Source location for package discovery. |
| Available language map | Catalog of discovered, metadata-validated languages indexed by locale identifier; carries their file paths and descriptive information. |
| Default locale identifier | Fixed baseline locale used for default translation fallback. |
| Default translation map | In-memory cache loaded when activation first requires it, then reused. |
| Current locale identifier | Identifies the successfully activated language; initially empty. |
| Active translation map | In-memory translation data for the current locale. |

The default and active maps are separate containers, including when the default locale itself is active. The manager copies cached default translations into the active map for that case. No per-widget translation cache is maintained by `CLanguageWrapper`.

The current implementation performs normal lookups against the in-memory maps, without querying SQLite for each request. It does not maintain a cache of every previously selected non-default language. Switching back to a previously selected non-default locale requires another read of that package unless that locale is already active.

## 5. Package discovery and activation

### Discovery

Discovery occurs when the manager is constructed. It enumerates database files in the configured directory, filters candidates by the supported filename convention, reads language metadata and registers only candidates that pass metadata validation.

```mermaid
flowchart TD
    Start["Construct language manager"] --> Dir["Resolve and scan configured directory"]
    Dir --> More{"Candidate available?"}
    Candidate["Candidate database file"] --> Naming{"Supported filename?"}
    Naming -->|"No"| Next["Skip candidate"]
    Naming -->|"Yes"| Info["Read language metadata"]
    Info --> Valid{"Metadata valid?"}
    Valid -->|"No"| Next
    Valid -->|"Yes"| Register["Register locale and metadata"]
    Next --> More
    Register --> More
    More -->|"Yes"| Candidate
    More -->|"No"| Catalog["Available language map"]
```

Discovery does not fully load or validate the translation set of every candidate. A registered language is available for selection based on successful metadata validation, but this is not proof that its translation records can be loaded successfully. The Options dialog builds its list from this catalog and displays native language names while retaining the corresponding locale identifiers.

The public interface provides no rescan or live package-watching operation. The catalog is established at manager construction; runtime package installation or change detection is not an implemented DLE service.

### Activation

A language activation request validates the locale format and checks the existing catalog. An already active locale returns success without reloading. For a new locale the manager ensures that default translations are cached, then prepares a temporary translation map. The default locale uses cached translations; other locales require reading the corresponding language database.

```mermaid
flowchart TD
    Request["Request locale activation"] --> Check{"Valid locale?"}
    Check -->|"No"| Fail["Return failure"]
    Check -->|"Yes"| Already{"Already active?"}
    Already -->|"Yes"| Success["Return success without reload"]
    Already -->|"No"| Found{"Locale registered?"}
    Found -->|"No"| Fail
    Found -->|"Yes"| Default{"Default translations available or loaded?"}
    Default -->|"No"| Fail
    Default -->|"Yes"| Selected{"Requested locale is default?"}
    Selected -->|"Yes"| Copy["Copy cached default translations"]
    Selected -->|"No"| Read["Read requested package into temporary map"]
    Read --> Valid{"Read and validation successful?"}
    Valid -->|"No"| Fail
    Valid -->|"Yes"| Commit["Replace active map; update current locale"]
    Copy --> Commit
    Commit --> Success2["Return success"]
```

The current locale and active map are updated only after the requested data has been successfully prepared. A failed activation therefore preserves previously active translations and locale. A failed first activation can leave the default cache populated if loading it succeeded before the selected package failed; this does not establish an active locale.

This is a logical commit of the language state within the manager, not a transactional guarantee across GUI refreshes and preference writes or a thread-safety guarantee.

Default data is a prerequisite for activating any language, including non-default languages. A missing or unreadable default package consequently cannot be bypassed merely by selecting a different valid package.

## 6. Translation resolution and fallback

DLE resolves a translation code through a deterministic lookup order.

```mermaid
flowchart TD
    Key["Translation code"] --> Active{"Present in active map?"}
    Active -->|"Yes"| ActiveText["Return active translation"]
    Active -->|"No"| Default{"Present in default map?"}
    Default -->|"Yes"| DefaultText["Return default translation"]
    Default -->|"No"| Code["Return original translation code"]
```

This fallback operates per translation code and does not change the active locale. An existing entry in a selected map is returned; the current implementation does not skip an entry merely because its translation value is empty. The language loader does not require every non-default package to contain the entire default key set. Complete key-set consistency is a quality assurance concern separate from basic runtime activation.

Distinguish two kinds of fallback:

| Mechanism | Trigger | Responsibility | Outcome |
|---|---|---|---|
| Initial locale fallback | Saved locale is not available or cannot be activated; saved preference missing or unreadable | Application Core coordinating DLE | Request the default locale; initialization fails if default activation fails. |
| Translation lookup fallback | Requested translation code is absent from the active map | DLE manager | Return the default translation when present, otherwise the original code; active locale is unchanged. |

At runtime a failed request to change language does not automatically activate the default locale. The Options dialog restores the selection of the still-active language and reports the activation failure. The default is used for individual missing translations, not as an automatic replacement for every failed runtime language selection.

## 7. GUI localization coordination

DLE consumers obtain text through the shared manager but remain responsible for assigning localized strings to widgets and layout. Activation changes translation state; it does not broadcast a language-changed event or autonomously update existing windows.

| Consumer | Localization behavior in the inspected implementation |
|---|---|
| `CMainFrame` | Forwards localization updates to the drawing panel; resolves application-controlled messages on demand. |
| `CDrawPanel` | Requests repaint after a language change; builds the context menu on demand using current translations and renders localized ruler text. |
| `COptionsDialog` | Refreshes its localized title when applicable, notebook pages, control text, calibration labels and layout; synchronizes language selection and updates the custom picker. |
| `CAboutDialog` | Resolves title, version label, copyright and button text when created. |
| `CLicenseDialog` | Resolves title, displayed license text and close button when created. |
| `CNewRulerLengthDialog` | Resolves localized title, prompt and button when created. |
| `CFilePickerCtrl` and `CFilePickerButton` | Retain translation codes, update the browse button and resolve the native file dialog message at creation. |
| Application-controlled message dialogs | Resolve message, title and explicitly set localized button labels where implemented. |

Other modal dialogs are constructed with the currently active language rather than being maintained by a global refresh registry. The DLE does not guarantee that any arbitrary existing control is automatically updated.

The extended file picker localizes application-controlled aspects of the picker. Native file dialog internals and the native wxWidgets color picker dialog are not wholly controlled by DLE; their operating-system or framework-provided text follows the corresponding native behavior.

The custom picker is a GUI consumer and extension, not a new localization engine. Additional GUI structure and refresh details belong to WR-ARC-006 and WR-TEC-009/010.

## 8. Runtime language change and application integration

```mermaid
sequenceDiagram
    actor User
    participant Options as COptionsDialog
    participant DLE as CLanguageManager
    participant Frame as CMainFrame
    participant Panel as CDrawPanel
    participant SPE as CSettingsManager
    User->>Options: Select another language
    Options->>DLE: Request activation
    alt Activation failure
        DLE-->>Options: Failure&#59; active state preserved
        Options->>Options: Restore choice and report error
    else Activation success
        DLE-->>Options: Success
        Options->>Options: Update localized controls and layout
        Options->>Frame: Update localization
        Frame->>Panel: Request refresh
        Options->>SPE: Save active locale preference
        alt Save failure
            SPE-->>Options: Failure
            Options->>Options: Report persistence error
        else Save success
            SPE-->>Options: Success
        end
    end
```

The sequence illustrates the implemented path for changing to a different locale. Selecting the already active locale is ignored by the Options handler.

The Options dialog updates localization immediately upon successful activation. Its subsequent request to persist the locale through SPE is separate from ordinary Options acceptance. A failed preference save is reported without rolling back the active language or refreshed GUI. Conversely, an activation failure does not proceed to the refresh and save steps.

At startup `CApplication` reads the saved locale through SPE and requests DLE activation before constructing the localized frame. DLE knows neither how that preference was stored nor when the application chooses to persist it. The complete integration policy and failure boundaries are owned by WR-ARC-005.

## 9. Architectural characteristics and limitations

| Characteristic | Current implementation |
|---|---|
| Localization data model | External SQLite packages with internal metadata and translation records. |
| Data ownership | One application-owned manager, with shared read-only localization wrappers and separate active/default caches. |
| Data access | Local read-only database access when discovering or loading packages; in-memory translation lookup during ordinary UI use. |
| Runtime switching | Synchronous activation through the current GUI handler, followed by explicit localization refresh coordination. |
| Failure isolation | Active language state retained on unsuccessful activation; default fallback for absent translation codes. |
| Persistence | External to DLE; SPE stores the selected locale upon request by its caller. |
| Package discovery | Constructor-time scanning, no public hot-rescan or watcher. |
| Localization coverage | Application-controlled text and implemented consumer refresh paths; native control internals are not universally localized by DLE. |

This architecture describes the inspected implementation. It does not assert verified concurrency safety, universal translation coverage, live modification of an active package, or successful operation on every configured platform. Those claims require corresponding technical and verification evidence.

## 10. Related documentation and source traceability

| Document | Responsibility |
|---|---|
| WR-ARC-001 — Software Architecture Overview | System context and major component boundaries. |
| WR-ARC-002 — Application Core Architecture | Ownership, initialization and event coordination. |
| WR-ARC-005 — DLE and SPE Integration Architecture | Locale restoration and persistence boundaries. |
| WR-ARC-006 — GUI Architecture | GUI hierarchy and localization coordination. |
| WR-TEC-003 — DLE Technical Specification | Interfaces, discovery, activation, validation, translation resolution and error behavior. |
| WR-TEC-004 — Language Database Specification | SQLite language package contract. |
| WR-TEC-005 — Translation Key Registry | Translation key inventory and usage. |
| WR-TEC-009 — GUI Components Technical Specification | GUI consumer implementation details. |
| WR-TEC-010 — Extended File Picker Technical Specification | Picker localization and ownership mechanisms. |
| WR-DEV-003 — Language Package Development Guide | Package development and maintenance procedures. |
| WR-QAS-003 — Language Package Consistency Verification | Language package integrity and key-set consistency evidence. |

Related documents are identified by stable IDs; their current paths and lifecycle states are recorded in the [Document Register](../Metadata/document-register.yml).

Principal source evidence at the pinned revision:

- [CLanguageManager](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageManager.cpp) and [CLanguageManager.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageManager.h).
- [CLanguageWrapper](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageWrapper.cpp) and [CLanguageWrapper.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageWrapper.h).
- [Application and GUI sources](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Source): `CApplication.cpp`, `CMainFrame.cpp`, `CDrawPanel.cpp`, `COptionsDialog.cpp`, `CAboutDialog.cpp`, `CLicenseDialog.cpp`, `CNewRulerLengthDialog.cpp`, `CFilePickerCtrl.cpp`, `CFilePickerButton.cpp`.
- [Language packages](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Languages).

This document addresses DGR-015 (DLE Architecture). The gap register records verified documentary coverage separately from the document lifecycle. Review this document when language package boundaries, manager responsibilities, ownership, activation or fallback architecture, or consumer refresh coordination changes.

## Documentation review record

Revision 0.3 (2026-12-21): Documentation consistency review against the pinned develop revision; Removed stale pending-document wording; preserved implementation history. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.
