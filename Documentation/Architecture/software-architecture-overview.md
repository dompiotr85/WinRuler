# Software Architecture Overview

| Property | Value |
|---|---|
| Document ID | WR-ARC-001 |
| Document version | 0.4 |
| Category | ARC — Architecture Documentation |
| Target audiences | ARC, DEV, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and scope

This document describes the implemented software architecture of WinRuler: the system boundary, principal components, responsibilities, dependencies and their coordination. It establishes a common architectural vocabulary for the remaining architecture and technical specifications.

The description is based on static inspection of the source repository, not a proposed redesign. It does not specify individual algorithms, database schemas, translation or settings keys, class APIs, build procedures or release packaging. Those details belong to the corresponding technical, developer and operations documents.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Branch inspected: remote `develop`.
- Application version: 0.2.1 (`Version.txt`).
- [Source commit](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc): `1b1e8237050988230fdafde4358a3833a2c927fc`.
- Git tree: `08e729711d41898e7087aa314f2f95382aea5056`.
- Assessment date: 2026-12-20.
- Consistency review: compared the previous source revision with the current source revision and assessed the terminology refactoring ([efb8bcf](https://github.com/dompiotr85/WinRuler/commit/efb8bcf5cf1b47e5669c9632e64c5ae359eee2b8)). The previously approved document revision was 0.1; this revision updates the affected description and source references.

Local changes not represented by this commit are outside the verified source baseline. No new build, runtime, performance or platform verification was performed for this overview.

## 2. System context

WinRuler is a native graphical desktop application for measuring distances on the screen. It provides an adjustable ruler with a selectable orientation, measurement unit, scale, markers, calibration and appearance. Users interact directly with the application through the ruler and its dialogs.

WinRuler executes locally as a C++ application using the wxWidgets application framework. Its principal runtime dependencies are the operating system's desktop and display facilities, SQLite-backed local data, and graphical resources. No application server, remote database, network service or inter-process service architecture is present in the inspected application sources.

```mermaid
flowchart LR
    User["Desktop user"] -->|"Mouse and dialog interaction"| App["WinRuler desktop application"]
    App -->|"Windowing, display and input via wxWidgets"| OS["Desktop operating system"]
    App -->|"Windows-specific window enumeration"| OS
    App -->|"Read"| Lang[("Language packages")]
    App -->|"Read / write"| Settings[("Local settings database")]
    App -->|"Load"| Resources["Local graphical resources"]
    App -->|"Render ruler and report feedback"| User
```

The operating system and local files are outside the application process. wxWidgets and SQLite are third-party libraries used within that process. The diagram shows architectural interactions, not network interfaces.

## 3. Architectural organization

The current architecture is a single-process, event-driven desktop application with components organized by responsibility. The following grouping is a descriptive architectural view of the existing classes, not an assertion that the source tree is physically organized into independent modules or strictly isolated layers.

- **Application Core:** application initialization, shared component construction, main window coordination and termination.
- **Graphical User Interface (GUI):** ruler rendering, interaction, dialogs, configuration and presentation.
- **Dynamic Localization Engine (DLE):** language package discovery, activation and translation access.
- **Settings Persistence Engine (SPE):** durable loading and saving of preferences and ruler configuration.
- **Shared utilities and platform integration:** measurement conversion, display calibration state, platform detection and operating-system-specific helpers.

Both the DLE and SPE operate on local SQLite databases, but their responsibilities and data stores are distinct. Their integration is coordinated by the application and GUI; neither manager depends on the other.

## 4. Component responsibilities

| Area | Implemented component | Architectural responsibility |
|---|---|---|
| Application Core | `main.cpp`, `CApplication` | Connects the application to wxWidgets; initializes display information, managers and localized GUI; handles application shutdown. |
| Application Core / GUI coordination | `CMainFrame` | Central ruler window, in-memory ruler configuration, command handling, window movement and sizing, child component coordination and settings integration. |
| GUI | `CDrawPanel` | Draws the ruler surface, measurement scale and markers; handles interaction and constructs the context menu. Uses state from its parent frame. |
| GUI | `COptionsDialog` | Presents application preferences, calibration and appearance controls; coordinates live language changes and applies other accepted configuration changes to the main frame. |
| GUI | `CNewRulerLengthDialog` | Accepts a requested ruler length and communicates with the parent frame. |
| GUI | `CAboutDialog`, `CLicenseDialog` | Present application and license information. The About dialog opens the license dialog. |
| GUI | `CFilePickerCtrl`, `CFilePickerButton` | Extend wxWidgets file picker behavior to support application-controlled localization of the browse label and dialog message/title. |
| DLE | `CLanguageManager` | Discovers and validates language packages, loads language data, maintains active and default translations and supplies translation lookup. |
| DLE | `CLanguageWrapper` | Provides non-owning access to the shared language manager for localized GUI components; does not store translations independently. |
| SPE | `CSettingsManager` | Provides individual and grouped settings operations; owns the database path and encapsulates SQLite persistence. |
| Utilities / platform | `WRUtilities.h/.cpp`, `WRPlatform.h` | Provide shared measurement types, conversions, calibration state and platform adaptation, including Windows-specific window enumeration. |
| Version information | `WRVersion.h`, `Version.txt` | Supply application version information; version synchronization is a release-management responsibility. |

The distinction between Application Core and GUI is logical: `CMainFrame` participates in both. The existing GUI is not a separate presentation process or an independently replaceable presentation layer.

## 5. Component dependency model

```mermaid
flowchart TD
    Entry["main.cpp"] --> App["CApplication"]
    App --> Frame["CMainFrame"]
    App --> Lang["DLE: CLanguageManager"]
    App --> Settings["SPE: CSettingsManager"]
    Frame --> Panel["CDrawPanel"]
    Frame --> Options["COptionsDialog"]
    Frame --> Length["CNewRulerLengthDialog"]
    Frame --> About["CAboutDialog"]
    About --> License["CLicenseDialog"]
    Options --> Picker["CFilePickerCtrl / CFilePickerButton"]
    Frame --> Lang
    Frame --> Settings
    Options --> Lang
    Options --> Settings
    Panel -->|"Parent state and interaction"| Frame
    Options -->|"Configuration and refresh"| Frame
    Length -->|"Length change"| Frame
    GUI["Localized GUI components"] --> Wrapper["CLanguageWrapper"]
    Wrapper --> Lang
    App --> Util["WRUtilities / WRPlatform"]
    Frame --> Util
    Panel --> Util
    Options --> Util
    App --> WX["wxWidgets"]
    GUI --> WX
    Lang --> WX
    Settings --> WX
    Lang --> SQL["SQLite"]
    Settings --> SQL
    Lang -->|"Read only"| Packages[("Language databases")]
    Settings -->|"Read / write"| DB[("WinRuler.db")]
```

Arrows indicate selected direct uses, construction, or data access, as labelled; they do not uniformly denote ownership or inheritance. The aggregate localized GUI node represents the individual controls and dialogs, rather than an additional runtime component. The diagram omits incidental includes and framework internals.

### Dependency direction and coupling

- The application constructs one language manager and one settings manager, then supplies shared references to the main frame. The main frame passes those references to dependent GUI components.
- Localized controls inherit or use the localization wrapper, whose reference does not transfer ownership of the language manager.
- The main frame and options dialog use the settings manager through its public interface. GUI components do not issue their own SQLite queries for preferences.
- The language and settings managers use SQLite independently and both use wxWidgets types or utilities; they do not represent framework-free service layers.
- The main frame creates and coordinates its drawing panel and dialogs. The panel and certain dialogs access their parent frame directly, forming coupling in both directions. The architecture must not be interpreted as a strict unidirectional layered model or an MVC implementation.
- Shared display calibration state and conversion functions are used by several components. This is a shared-state dependency, not an independent measurement service.
- The standard application and window lifecycle is managed through wxWidgets. The managers are allocated and released by `CApplication`; they must remain available while their consumers use them.

## 6. High-level runtime coordination

### Application initialization

The wxWidgets entry point starts `CApplication`. It initializes application appearance, image handlers and display information; constructs the settings and language managers; resolves the initial language from the persisted locale preference or the default language; and loads the application icon. It then constructs the main frame, which loads and applies stored ruler settings before presentation.

Initialization does not proceed to the main GUI if the default language cannot be activated or the application icon cannot be loaded.

### Normal operation

The wxWidgets event loop dispatches input, painting and window events. The main frame coordinates ruler configuration and commands, while the drawing panel renders the ruler using the frame's current state and shared measurement utilities. The drawing panel builds its context menu when requested.

Changes made in the Options dialog are applied to the main frame when accepted and ordinary settings are saved through the SPE. Application localization has a distinct live-update path.

### Language change

The options dialog requests activation of a selected locale through the DLE. After successful activation, it refreshes its own localized controls and the main window (which requests a drawing-panel refresh). It then requests persistence of the active locale through the SPE. Other dialogs are created with the active shared language context when opened.

An activation failure preserves the previous active language and restores the language selection. If saving the locale fails after activation, the application reports the persistence failure; the successful runtime activation is not rolled back. Language activation and ordinary options acceptance are therefore separate operations.

### Shutdown

When the main window closes, its destructor saves application settings and releases its dependent GUI objects. Application termination releases the shared managers and other application-owned resources. The detailed lifecycle, error boundaries and ordering belong to WR-ARC-002 and the corresponding technical specification.

## 7. Data and resource boundaries

| Data or resource | Responsible component | Architectural role |
|---|---|---|
| Language databases in `Languages/` | DLE | Read-only language metadata and translations; active and default translation sets are cached in memory. The inspected repository contains `en_US.db`, `en_GB.db` and `pl_PL.db`. |
| `WinRuler.db` | SPE | Read/write local persistent application configuration; the database is opened or created by settings operations. |
| Live ruler state | Main frame and drawing panel | In-memory configuration and interaction state. The main frame maps persistent settings to and from application state. |
| Display calibration | Application Core, utilities and GUI | Shared per-display PPI values initialized from wxWidgets display information and adjusted by configuration. Current calibration and conversion call sites must be considered when evaluating multi-display behavior. |
| Application and user-selected graphics | Application Core and main frame | Application icon and optional ruler background image loading; drawing uses prepared graphical data. |

The two SQLite-backed stores are not interchangeable. The DLE reads language packages without writing user settings into them. The SPE persists configuration without managing translations.

At the inspected revision, the settings database is resolved from the working directory. Language packages and the application icon are resolved using paths relative to the development directory layout. This is an existing runtime layout dependency, not a verified installation or release package contract.

## 8. External dependencies and platform boundary

| Dependency | Role | Source evidence |
|---|---|---|
| C++ | Implementation language and standard library facilities | `Source/` |
| wxWidgets | Native application lifecycle, event dispatch, windows, controls, drawing, files, strings, logging and display facilities | `Source/`, `.gitmodules`, build projects |
| SQLite | Embedded local database access for DLE and SPE | Manager implementations, `.gitmodules`, build projects |
| Operating system | Desktop, display, input and filesystem facilities; native controls and Windows-specific window enumeration | `WRPlatform.h`, `WRUtilities.cpp`, `CMainFrame.cpp` |

wxWidgets and SQLite are maintained as Git submodules under `ThirdParty/`. The Git revision of each submodule, not the upstream branch name alone, identifies the reviewed dependency baseline. Dependency preparation and build/link configuration belong to WR-DEV-002.

WinRuler is currently developed primarily for Windows. Its C++, wxWidgets and SQLite architecture is oriented toward cross-platform portability, with Linux and macOS as portability targets. Adaptation is expected to require relatively limited platform-specific modifications; the actual effort and compatibility must be established through implementation and verification.

The source contains platform detection for Windows, Unix-like systems and macOS, with Visual Studio 18 and Code::Blocks projects present. Code::Blocks defines Windows and Linux targets. Windows-specific window enumeration is conditionally compiled. Configured targets and conditional compilation are not evidence of full platform support. Supported configurations must be established by WR-PRJ-002 and WR-QAS-002.

DLE localization applies to application-controlled text. Native operating-system dialogs, including the native color selection dialog used by wxWidgets, remain subject to framework and operating-system behavior. The Extended File Picker localizes its application-controlled label and dialog message; it does not replace all native dialog text with DLE translations.

## 9. Architectural characteristics and constraints

| Characteristic | Current architecture |
|---|---|
| Deployment model | Local graphical application with local runtime data and resources; no server component in the inspected source. |
| Component separation | DLE and SPE have separate managers, interfaces and data responsibilities. |
| Event coordination | wxWidgets event dispatch and explicit GUI refresh calls; no independent application-wide event bus is shown in the inspected code. |
| Runtime state | Main frame configuration, shared calibration values and active translation caches coexist in the application process. |
| Dependency ownership | Shared managers are application-owned; GUI components use references to these managers. |
| Platform adaptation | Common wxWidgets facilities with conditional platform-specific helpers; actual support remains a verification matter. |
| Deployment constraint | Working-directory-dependent data and resource resolution must be addressed in release preparation. |

These characteristics describe the current implementation rather than requirements for a future redesign. No guarantees of thread safety, exhaustive localization, measurement accuracy, data recovery or cross-platform compatibility are made by this overview.

## 10. Related documentation

The following documents elaborate the architecture without duplicating this overview. Use their IDs to locate the target records in the [Document Register](../Metadata/document-register.yml).

| Document | Scope |
|---|---|
| WR-ARC-002 — Application Core Architecture | Core responsibilities, lifecycle, shared services, initialization and shutdown boundaries. |
| WR-ARC-003 — DLE Architecture | Localization component boundaries, data flow and design responsibilities. |
| WR-ARC-004 — SPE Architecture | Persistence boundaries, responsibilities and data flow. |
| WR-ARC-005 — DLE and SPE Integration Architecture | Locale selection, startup restoration and integration failure boundaries. |
| WR-ARC-006 — GUI Architecture | Window and control hierarchy, ruler presentation, interactions and localization coordination. |
| WR-TEC-001 through WR-TEC-010 | Technical specifications, resource and database contracts, implementation mechanisms and registries. |
| WR-DEV-002 — Third-Party Dependency and Build Guide | Dependency preparation and build requirements. |
| WR-PRJ-002 — Platform Support Matrix; WR-QAS-002 — Build Verification Matrix | Declared platform scope, build verification criteria and available evidence. |
| WR-OPS-001 — Release Packaging and Distribution Guide | Release runtime layout requirements and packaging verification procedure. |

## 11. Source evidence and maintenance

The source baseline is the authoritative reference for this approved document. Principal evidence is provided by:

- [Application sources](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Source): `main.cpp`, component headers and implementations listed in Section 4.
- [Language packages](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Languages) and [resources](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Resources).
- [Dependency configuration](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/.gitmodules) and the pinned Git submodule entries.
- [Build projects](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Workplaces): Visual Studio 18 and Code::Blocks.
- [Application version](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Version.txt).

This document addresses DGR-001 (Software Architecture Overview) and DGR-004 (Component Dependency Model). Documentary coverage is maintained separately in WR-MET-002 and is updated when repository coverage is verified.

Review this overview when architectural responsibilities, component relationships, platform dependencies or runtime data boundaries change. Maintain implementation-level changes in the relevant detailed specifications, and keep the overview aligned with the actual source.

## Documentation review record

Revision 0.3 (2026-12-21): Documentation consistency review against the pinned develop revision; Corrected references that implied planned documents or verified platform/package outcomes. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.

## Cross-platform documentation review

Revision 0.4 (2026-12-25): Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed.
