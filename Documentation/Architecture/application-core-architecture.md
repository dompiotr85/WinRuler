# Application Core Architecture

| Property | Value |
|---|---|
| Document ID | WR-ARC-002 |
| Document version | 0.4 |
| Category | ARC — Architecture Documentation |
| Target audiences | ARC, DEV, MNT, QAE |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and scope

This document describes the Application Core of WinRuler, including its responsibilities, component ownership, application lifecycle, event coordination and runtime state. It elaborates the system-wide view established in [WR-ARC-001 — Software Architecture Overview](software-architecture-overview.md).

The Application Core is a logical responsibility boundary, not a separately compiled module. Its principal components are the application entry point, application object and main frame. The drawing panel, localization and settings managers, shared utilities and dialogs participate through their respective interfaces and existing dependencies.

The document does not reproduce class API references, database contracts, conversion algorithms, complete event-handler specifications or release instructions. Those subjects belong to the relevant technical and operational documents.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`, Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Consistency review: compared the previous source revision with the current source revision and assessed the terminology refactoring ([efb8bcf](https://github.com/dompiotr85/WinRuler/commit/efb8bcf5cf1b47e5669c9632e64c5ae359eee2b8)). The previously approved document revision was 0.1; this revision updates the affected description and source references.
- Method: static review of source files at the pinned revision. No local repository inspection, build or runtime testing was performed for this document.

## 2. Architectural responsibilities

| Component | Responsibility |
|---|---|
| `main.cpp` | Registers the WinRuler application class with wxWidgets through `wxIMPLEMENT_APP`. |
| `CApplication` | Application initialization, initial locale selection, display information initialization, creation of shared managers, construction and presentation of the main frame, application-level event filtering and termination. |
| `CMainFrame` | Central ruler window and application state coordinator; initializes, loads and applies preferences; creates the drawing panel and dialogs; routes commands; handles window geometry and persistence triggers. |
| `CDrawPanel` | Renders the ruler and handles mouse interaction; uses and mutates selected parent-frame state; requests persistence at the end of window dragging. |
| DLE — `CLanguageManager`, `CLanguageWrapper` | Supplies the language context used by the core and its localized GUI consumers. |
| SPE — `CSettingsManager` | Provides the storage boundary for loading and saving application preferences. |
| `WRUtilities`, `WRPlatform` | Shared measurement-related types, conversion helpers, calibration state and platform adaptation. |
| Dialogs | Collect user choices and perform explicitly implemented updates; coordinate with the main frame and shared managers. |

The core coordinates these responsibilities through direct C++ calls and the wxWidgets event system. The implementation does not introduce a separate application controller, dependency injection container, global event bus or independent state-store abstraction.

## 3. Core component relationships

```mermaid
flowchart TD
    Entry["main.cpp"] -->|"Registers"| App["CApplication : wxApp"]
    App -->|"Creates"| Frame["CMainFrame : wxFrame"]
    App -->|"Owns"| Lang["CLanguageManager (DLE)"]
    App -->|"Owns"| Settings["CSettingsManager (SPE)"]
    App -->|"Initializes"| PPI["Shared display PPI state"]
    Frame -->|"Uses shared references"| Lang
    Frame -->|"Uses shared reference"| Settings
    Frame -->|"Creates child"| Panel["CDrawPanel : wxPanel"]
    Frame -->|"Creates modal dialogs"| Dialogs["Options, ruler length, About"]
    Panel -->|"Parent state, movement, save request"| Frame
    Dialogs -->|"Selected state changes"| Frame
    Dialogs -->|"Options: locale activation"| Lang
    Dialogs -->|"Options: locale persistence"| Settings
    Panel -->|"Measurement conversions"| PPI
```

Arrows describe selected ownership, use, construction or coordination relationships as labelled. The modal dialogs node is a grouping, not a separate class. DLE and SPE remain independent subsystems: the core coordinates their use rather than linking one manager directly to the other.

The main frame is both a core coordinator and GUI component. Its state is accessed directly by the drawing panel and certain dialogs. This is intentional as a description of the current code, not a claim of strict layering or encapsulation.

## 4. Component ownership and lifetime

| Object or resource | Lifetime and responsibility |
|---|---|
| `CApplication` | wxWidgets-managed application object. Established through the application macro; provides initialization and exit hooks. |
| `CSettingsManager` | Allocated by `CApplication` before the language manager; retained during normal application execution and explicitly released by the application. |
| `CLanguageManager` | Allocated by `CApplication`; shared with consumers by reference; explicitly released during application shutdown. |
| `CMainFrame` | Constructed by `CApplication` as a top-level frame. Its close handler requests `Destroy()`; direct deletion in `CApplication::OnExit` is commented out. |
| `CDrawPanel` | Constructed with the main frame as parent, stored by the frame, added to its layout and explicitly deleted by the frame destructor when non-null. |
| Options, ruler length and About dialogs | Created by the frame on demand; used modally and explicitly deleted after the modal call. The frame destructor also checks retained dialog pointers for cleanup. |
| License dialog | Created by the About dialog; see the GUI architecture for its nested relationship. |
| Application icon | Allocated and loaded by `CApplication`, assigned to the frame, explicitly released during exit or icon-loading failure. |
| Debug log window | Created only in `_DEBUG` builds; set as active log target and released by `CApplication::OnExit`. |
| Shared PPI vector | Global state defined in `WRUtilities.cpp`; populated at initialization and cleared by the application on exit. |

The core passes non-owning manager references to the main frame and dependent components. The localization wrapper also holds a non-owning reference to the language manager. Consumers must not delete these shared objects.

The normal shutdown path relies on frame destruction and the framework lifecycle to complete GUI cleanup before the application releases the shared managers. The code does not implement a separate explicit lifetime manager for the frame. The ordering is derived from the implemented lifecycle; behavior under exceptional framework shutdown paths has not been runtime-tested here.

## 5. Application lifecycle

### 5.1 Initialization

The application lifecycle begins with wxWidgets invoking `CApplication::OnInit`. The core prepares framework facilities and shared state before exposing the GUI.

1. Select the system appearance and, for debug builds, initialize the debug logging target.
2. Initialize supported image handlers and populate the shared PPI vector from display information.
3. Determine whether the settings database file exists before settings access begins.
4. Allocate the SPE manager and the DLE manager with their configured paths.
5. Attempt to activate the saved locale, or the default locale when appropriate.
6. Load the application icon.
7. Construct the main frame and its drawing panel; load and apply ruler settings.
8. Set client dimensions for the restored ruler orientation and length; center the frame when the initial database-presence check indicated first execution.
9. Assign the icon and show the main frame; successful initialization returns control to the framework.

```mermaid
flowchart TD
    Start["wxWidgets entry point"] --> Init["Initialize framework facilities and displays"]
    Init --> First["Check settings database existence"]
    First --> Managers["Create shared SPE and DLE"]
    Managers --> Locale["Resolve and activate initial language"]
    Locale -->|"Success"| Icon["Load application icon"]
    Locale -->|"Default activation fails"| Abort["Release allocated managers; initialization fails"]
    Icon -->|"Success"| Frame["Create frame, panel and layout"]
    Icon -->|"Failure"| AbortIcon["Release icon and managers; initialization fails"]
    Frame --> Restore["Load and apply ruler settings"]
    Restore --> Geometry["Set dimensions and first-execution position"]
    Geometry --> Show["Assign icon and show frame"]
    Show --> Loop["Normal event processing"]
```

Initial settings loading is not a universal startup prerequisite: inability to load the grouped settings is logged by the main frame, and the frame constructor continues using its available initialized state. A background-image preparation failure is also logged without an explicit application-startup abort. In contrast, failure to initialize the default language or load the application icon prevents successful initialization.

The first-execution check is based on the existence of the working-directory settings database, not an installation marker, a valid schema test or a count of launches. The technical handling of resource paths, startup and default values belongs to WR-TEC-001, WR-TEC-002 and WR-TEC-007.

### 5.2 Initial locale coordination

The core queries the SPE for the saved locale identifier. A successful read supplies the requested locale; a missing value or read error leaves the DLE default as the requested locale. If a non-default locale cannot be activated, the core attempts to activate the default. Failure of default activation causes initialization to fail.

The initial language is activated before creation of localized GUI components. This relationship is a core lifecycle constraint; the language discovery and fallback mechanism, and locale persistence contract, are specified in WR-ARC-003 through WR-ARC-005 and their related technical documents.

### 5.3 Normal operation

Once shown, the main frame hosts the drawing panel. wxWidgets dispatches paint, mouse, menu, move, command and close events. The frame is responsible for command interpretation and coordinating state changes; the drawing panel implements the actual drawing and measurement interaction. Modal dialogs participate in the event-driven lifecycle while remaining associated with their parent.

Ordinary settings operations are performed at explicit persistence points rather than by a background synchronization service. The Options dialog may also request an immediate update of the active language, with distinct persistence semantics from its ordinary acceptance path.

### 5.4 Normal termination

A close menu command or exit command initiates frame closure. When the close event can be vetoed, the frame prompts for localized confirmation; a negative response vetoes the close. A non-vetoable close proceeds without that prompt.

On accepted closure the frame requests destruction. The frame destructor attempts to save grouped settings before deleting its remaining dependent objects. Normal application exit then releases the debug logging target (where enabled), icon and shared state, releases the DLE and SPE managers and calls the inherited wxWidgets exit hook.

```mermaid
flowchart TD
    Close["Close request"] --> Veto{"Can the close be vetoed?"}
    Veto -->|"Yes"| Confirm{"User confirms?"}
    Confirm -->|"No"| Continue["Veto; continue application"]
    Confirm -->|"Yes"| Destroy["Request frame destruction"]
    Veto -->|"No"| Destroy
    Destroy --> Save["Frame destructor: attempt grouped settings save"]
    Save --> GUI["Release remaining frame-dependent objects"]
    GUI --> Exit["CApplication::OnExit"]
    Exit --> Release["Release app-owned resources and shared managers"]
    Release --> Base["wxApp::OnExit"]
```

A settings-save failure is logged by the save operation. The destructor does not condition continuation of cleanup on successful persistence. This is the normal close path, not a guarantee of persistence on forced process termination or all framework and operating-system shutdown conditions.

## 6. Application event processing

### Event coordination model

The application combines static wxWidgets event tables, dynamically bound handlers, parent-child event propagation and direct function calls. No application-wide publish/subscribe bus is part of the inspected implementation.

| Event or trigger | Primary handling responsibility | Coordination |
|---|---|---|
| Application mouse filtering | `CApplication::FilterEvent` | Adjusts propagation for motion and left-button down/up events to one step and returns `Event_Skip`; it does not mark them processed. |
| Ruler paint | `CDrawPanel` | Uses current frame values and measurement utilities to draw the ruler. |
| Context menu request | `CDrawPanel` | Builds the menu from the active language and current frame state. |
| Ruler menu command | `CMainFrame` | Handles unit, scale position, topmost state, ruler length, Options, About and Close commands. |
| Marker and interior dragging | `CDrawPanel` | Updates marker state, moves the parent frame during drag and requests a grouped save on drag completion. |
| Border resize | `CMainFrame` | Handles border hit testing, capture, resizing and grouped save on resize completion. |
| Window movement | `CMainFrame` | Coordinates configured snapping and skips the event for further framework processing. |
| Options acceptance | `CMainFrame` | Calls dialog configuration application, saves grouped settings and requests refresh. |
| Locale selection | `COptionsDialog` | Activates DLE language, refreshes the dialog and main frame, and saves the active locale individually through SPE. |
| Close event | `CMainFrame` | Handles the confirmation/veto decision and requests destruction. |

The drawing panel's event table includes paint, general mouse and specific left-button, motion and leave-window handlers. The frame has its own mouse and menu event table and binds exit, close and move handlers during construction. These facts identify the event boundaries; the document does not assert an invariant ordering for every overlapping framework event-table entry.

### Example: ruler command coordination

```mermaid
sequenceDiagram
    actor User
    participant Panel as CDrawPanel
    participant Frame as CMainFrame
    participant SPE as CSettingsManager
    User->>Panel: Request context menu
    Panel->>Panel: Build localized menu
    User->>Frame: Select unit (menu command)
    Frame->>Frame: Update ruler unit&#59; request refresh
    Frame->>SPE: Save grouped application settings
    SPE-->>Frame: Operation result
    Note over Frame,Panel: wxWidgets dispatches repaint separately
    Panel->>Frame: Read current ruler state during render
```

The sequence is an architectural example of a particular implemented command path, not a general rule that every input event triggers persistence.

## 7. Application state management

### State boundaries

| State group | Owner or holder | Lifetime and persistence |
|---|---|---|
| Application-wide resources and manager references | `CApplication` | Application lifetime; allocated resources released at termination. |
| Ruler configuration and appearance | `CMainFrame` | In-memory values initialized from defaults and selectively hydrated through the SPE; supported preferences are serialized at explicit save points. |
| Window position and geometry | `CMainFrame` / framework window | Live GUI state; window position, ruler length and orientation are among stored settings. |
| Marker positions, drag state and border interaction | Main frame and drawing panel | Runtime interaction state; marker positions are not included in the grouped settings save, although marker colors are. |
| Prepared background bitmaps | `CMainFrame` | In-memory graphical resources derived from the selected background image; settings persist path and appearance configuration rather than the bitmaps. |
| Display calibration | Global `g_vPixelPerInch` vector | Initialized from enumerated displays; loaded and saved calibration currently targets entry zero, which is also directly modified by the calibration dialog. |
| Active locale and translation caches | DLE | Runtime language state; selected locale preference is stored through SPE, not the translation cache itself. |
| Configuration controls | Options and ruler length dialogs | Modal object lifetime; some controls stage edits, while specific handlers update shared state directly. |
| Durable preferences | SPE / `WinRuler.db` | Local persistent state, accessed through the settings manager's operations. |

The settings manager is a persistence interface, not the authoritative holder of every live application value. The main frame creates a settings map when loading or saving; it remains responsible for translating between persisted values and runtime configuration. Unknown keys are not used by the main frame's setting dispatch.

### Configuration update boundaries

- Initial frame construction establishes defaults before attempting to load stored settings. Startup then applies selected loaded values, image preparation and transparency handling; the application sets final client dimensions separately.
- Unit, orientation and always-on-top menu commands update state and request grouped settings saves.
- A successful ruler length dialog changes the length through the main frame and requests grouped persistence after the modal result is accepted.
- Options acceptance applies staged appearance and related values, saves grouped settings and requests a frame refresh.
- Locale changes follow an immediate path independent of accepting the Options dialog. Successful activation refreshes localized controls and requests a single-setting save. If that save fails, the new active language is not rolled back.
- Calibration buttons directly mutate the shared PPI vector; under Windows, snapping-enable checkbox handlers directly mutate the main frame flags. The Options close/cancel path does not show a rollback of those mutations. Calling the ordinary Options acceptance path conditional does not mean every control is transactional.
- Window dragging and border resizing request persistence at their respective completion points; frame destruction requests a final grouped save.

```mermaid
flowchart LR
    Defaults["Core defaults and display PPI"] --> State["Live application state"]
    DB[("WinRuler.db")] -->|"Load preferences via SPE"| State
    Events["GUI command / interaction"] -->|"Update state"| State
    State -->|"Read at paint"| Panel["CDrawPanel"]
    State -->|"Collect persisted fields at save points"| SPE["CSettingsManager"]
    SPE -->|"Write locally"| DB
    Lang["DLE active locale"] -->|"Explicit locale save via SPE"| SPE
```

The state box is a conceptual grouping of values held by existing objects, not a new central store class. There is no general transaction spanning the GUI, DLE and SPE, and the Options dialog is not a universal rollback boundary.

## 8. Error and platform boundaries

The Application Core coordinates failure outcomes from dependent components instead of providing a single global recovery service.

| Boundary | Observed handling |
|---|---|
| Saved locale absent or unreadable | Attempt default language. |
| Requested non-default locale activation failure | Attempt default language. |
| Default language or icon loading failure | Explicit startup failure path with cleanup of the allocated managers; icon released when allocated and loading fails. |
| Grouped settings load failure | Log a localized error and continue the frame construction path. |
| Grouped settings save failure | Log a localized error; no generic rollback of live state is implemented in the caller. |
| Options construction runtime error | Catch the runtime error, log it and return from the options handler. |
| Background image preparation failure | Log the failure; caller does not abort application initialization or ordinary options handling. |

The Application Core contributes to the cross-platform-oriented architecture; Windows is the primary development platform and Linux and macOS are portability targets. Platform-specific behavior must be adapted and verified before claiming support.

Application Core relies on wxWidgets for desktop/windowing, event dispatch, image handlers and display facilities. Window enumeration for snapping to other windows is conditionally implemented for Windows. The core incorporates platform-dependent behavior via the existing platform and utility headers, without claiming verified support for every configured target.

Current dependencies on the working directory, shared PPI state, public main-frame fields and explicit event-handler persistence are architectural constraints of the inspected revision. They must be considered when modifying startup, state, window ownership or deployment. This document neither mandates a redesign nor certifies lifecycle behavior for untested exceptional paths.

## 9. Related documentation and source traceability

| Document | Responsibility |
|---|---|
| WR-ARC-001 — Software Architecture Overview | System-level context and principal component dependency model. |
| WR-ARC-003 — DLE Architecture | Localization component model and responsibilities. |
| WR-ARC-004 — SPE Architecture | Persistence component model and responsibilities. |
| WR-ARC-005 — DLE and SPE Integration Architecture | Locale restoration, activation and persistence interactions. |
| WR-ARC-006 — GUI Architecture | GUI hierarchy, rendering and detailed event coordination boundaries. |
| WR-TEC-001 — Application Core Technical Specification | Startup, shutdown, error handling, first execution and PPI mechanisms. |
| WR-TEC-002 — Application Resources Specification | Resource inventory and resolution. |
| WR-TEC-006 and WR-TEC-007 | Settings persistence behavior and database/key contracts. |
| WR-TEC-008 and WR-TEC-009 | Ruler and GUI implementation details. |

Related documents are identified by stable IDs; their current paths and lifecycle states are recorded in the [Document Register](../Metadata/document-register.yml).

Principal source evidence at the pinned revision:

- [Application sources](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Source): `main.cpp`, `CApplication.h/.cpp`, `CMainFrame.h/.cpp`, `CDrawPanel.h/.cpp`, `COptionsDialog.h/.cpp`, `CNewRulerLengthDialog.cpp`, `WRUtilities.h/.cpp`, `WRPlatform.h`, `CSettingsManager.cpp` and `CLanguageManager.cpp`.

### Primary gap traceability

| Gap ID | Documentation requirement | Sections |
|---|---|---|
| DGR-002 | Application Core Architecture | 2–3 |
| DGR-003 | Application Lifecycle | 5 |
| DGR-005 | Component Ownership and Lifetime | 4 |
| DGR-008 | Application Event Processing | 6 |
| DGR-009 | Application State Management | 7 |

Review this document when the entry point, initialization or shutdown sequence, ownership relationships, event processing, settings coordination or shared-state boundaries change. The gap register records verified documentary coverage separately from this document's lifecycle.

## Documentation review record

Revision 0.3 (2026-12-21): Documentation consistency review against the pinned develop revision; Removed stale pending-document wording; preserved implementation history. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.

## Cross-platform documentation review

Revision 0.4 (2026-12-25): Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed.
