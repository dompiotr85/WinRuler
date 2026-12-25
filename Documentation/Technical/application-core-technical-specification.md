# Application Core Technical Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-001 |
| Document version | 0.2 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and scope

This specification defines the implemented WinRuler application entry point, initialization sequence, shared component contracts, first-execution detection, runtime coordination, application-level error handling and shutdown sequence. It documents the current behavior, including implementation constraints that must not be mistaken for guarantees.

The architectural responsibility boundary is defined in [WR-ARC-002 — Application Core Architecture](../Architecture/application-core-architecture.md). The Application Core is a logical part of the application, not a separately compiled library or additional manager class.

Resource formats and path resolution belong to [WR-TEC-002](application-resources.md), DLE internals to [WR-TEC-003](dle-technical-specification.md), SPE internals to [WR-TEC-006](spe-technical-specification.md), and the persisted key registry to [WR-TEC-007](settings-database-specification.md). This document specifies how the core coordinates those contracts. Detailed drawing, measurement and interaction algorithms belong to WR-TEC-008; detailed GUI and extended picker interfaces belong to WR-TEC-009 and WR-TEC-010.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`; Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static review of source and comparison of the previously retrieved bytes of all 29 first-party source/header blobs and three language package blobs with the current remote Git tree. The remote branch and tree identifiers were confirmed for this assessment.
- No user-local repository or actual user data was inspected or modified. No WinRuler build, execution, runtime test or failure injection was performed. Owner-confirmed local documentation commits are not assumed to be remotely published.

## 2. Entry point and component contracts

### 2.1. Application entry point

`Source/main.cpp` includes the application header and registers the application class with wxWidgets:

```cpp
wxIMPLEMENT_APP(WinRuler::CApplication);
```

The framework provides the process entry-point integration, constructs the application object and controls the application lifecycle and event loop. There is no separate first-party main-loop implementation in this translation unit. `CApplication` derives publicly from `wxApp`.

### 2.2. Core components

| Component | Technical responsibility |
|---|---|
| `CApplication` | Initialize framework facilities and global display data; allocate shared managers; select initial language; load icon; construct and show main frame; preprocess selected events; release application-level resources. |
| `CMainFrame` | Own runtime ruler state and coordinate drawing-panel and dialog operations, ordinary settings restoration and persistence, frame geometry and close requests. |
| `CDrawPanel` | Consume ruler state for rendering and input; notify frame of completed movement and associated persistence. |
| `CLanguageManager` (DLE) | Discover and activate language packages and supply translations. |
| `CSettingsManager` (SPE) | Read and write the settings database. |
| `CLanguageWrapper` | Provide translation access to dependent components through their shared language manager. |
| `WRUtilities.h/.cpp` | Define ruler state types, global PPI data and helper functions for conversion, comparison, position parsing and Windows enumeration. |
| `WRPlatform.h`, `WRVersion.h` | Define compile-time platform symbols and application version constants. |

### 2.3. Application class interface

| Declaration | Implemented contract |
|---|---|
| `bool OnInit() override` | Run startup steps; return true after showing the main frame; return false on explicitly handled fatal language or icon initialization failures. |
| `int OnExit() override` | Release application-owned resources on normal framework exit and return the result of `wxApp::OnExit()`. |
| `int FilterEvent(wxEvent& Event)` | For three specified mouse event types set propagation level to one; always return `Event_Skip`. |
| `bool ApplicationExecutedForTheFirstTime()` | Test whether the settings database file exists in the current working directory. |
| `bool InitializeApplicationLanguage()` (private) | Select and activate the requested locale or its default fallback; return false if initialization of the default fails. |

The five application pointer members are public and initialized to nullptr: `m_pMainFrame`, `m_pIcon`, `m_pLogger`, `m_pLanguageMgr`, and `m_pSettingsMgr`. They are not a public plugin interface or a generic service locator.

### 2.4. Lifetime and dependency contract

| Resource | Creation | Release / ownership boundary |
|---|---|---|
| Debug log window | `OnInit()`, under `_DEBUG` | Active target detached and pointer deleted in `OnExit()`, under the same conditional block. |
| SPE manager | `OnInit()`, before DLE | Application-owned; explicitly deleted on handled startup failure and normal exit. |
| DLE manager | `OnInit()`, after SPE | Application-owned; explicitly deleted on handled startup failure and normal exit. |
| Icon | After initial language activation | Application-owned; deleted on icon-load failure or normal exit. |
| Main frame | After icon load succeeds | Created by application; normal destruction requested using `Destroy()`. No active manual deletion in `CApplication::OnExit()`. |
| Drawing panel and dialogs | Frame/control creation and commands | Frame stores pointers and releases still-present objects in its destructor; modal dialog instances are normally deleted after use. |
| Display PPI vector | Static initial value, populated in `OnInit()` | Shared namespace-level state; cleared on normal application exit. |

The constructor of `CMainFrame` receives non-owning references to DLE and SPE and initializes `CLanguageWrapper` with the language manager. The two managers must remain alive while dependent controls use them, including the frame destructor's final settings save. Normal shutdown delegates frame destruction to wxWidgets before manager teardown. The application stores a raw frame pointer; the shown shutdown code does not explicitly null it after frame destruction, and its commented-out deletion code is inactive.

## 3. Application startup sequence

### 3.1. Ordered operations

The following operations appear in `CApplication::OnInit()` in this order.

| Step | Operation | Result or dependency |
|---:|---|---|
| 1 | `SetAppearance(wxApp::Appearance::System)` | Request system appearance; no application-level appearance fallback is implemented here. |
| 2 | Under `_DEBUG`, allocate `wxLogWindow(nullptr, "Log", true, false)` and set it active. | Debug logging target available before other initialization operations. |
| 3 | `::wxInitAllImageHandlers()` | Initialize supported framework image handlers before image resources are consumed. |
| 4 | Clear and populate `g_vPixelPerInch` using `wxDisplay::GetCount()` and each display's `GetPPI()`. | Initial display PPI snapshot. |
| 5 | Call `ApplicationExecutedForTheFirstTime()`. | Capture a local boolean before any manager operations can create WinRuler.db. |
| 6 | Allocate `CSettingsManager(wxGetCwd() + "/WinRuler.db")`. | Store settings database path; constructor does not open a persistent connection. |
| 7 | Allocate `CLanguageManager(wxGetCwd() + "/../../../../Languages")`. | Resolve configured path and discover language files. |
| 8 | Call `InitializeApplicationLanguage()`. | Required language activation; abort if fallback cannot initialize. |
| 9 | Allocate `wxIcon`; load `../../../../Resources/WinRuler.ico` as ICO. | Required external image; abort on explicit load failure. |
| 10 | Construct `CMainFrame("WinRuler", *m_pLanguageMgr, *m_pSettingsMgr)`. | Create controls and restore frame state, as described below. |
| 11 | Set client size based on stored ruler orientation and length. | Vertical: 60 × length; horizontal: length × 60. |
| 12 | If first-execution flag is true, call `Centre()`. | First-execution-specific placement. |
| 13 | Assign icon to main frame and call `Show()`. | Display the main frame. |
| 14 | Return true. | Report successful application initialization to the framework. |

The path contracts and graphical dependencies are specified in WR-TEC-002. There is no explicit call to `SetTopWindow()` in this initialization routine; no explicit application-specific command-line parsing, single-instance lock, splash screen, updater or background service is implemented in this entry-point sequence.

### 3.2. Startup control flow

```mermaid
flowchart TD
    A["wxWidgets creates CApplication"] --> B["Appearance, debug log, image handlers, display PPI"]
    B --> C["Capture first-execution flag"]
    C --> D["Create SPE, then DLE"]
    D --> E{"Initial language activated?"}
    E -->|No| F["Delete DLE and SPE; return false"]
    E -->|Yes| G{"External ICO loaded?"}
    G -->|No| H["Log error; delete icon, DLE and SPE; return false"]
    G -->|Yes| I["Construct frame; restore available settings"]
    I --> J["Set client size"]
    J --> K{"First execution?"}
    K -->|Yes| L["Centre frame"]
    K -->|No| M["Set icon and show"]
    L --> M
    M --> N["Return true; framework event processing"]
```

The diagram represents explicit application control flow, not a complete wxWidgets lifecycle or exception handler.

### 3.3. Initial locale selection

The core obtains the default locale identifier from DLE (currently en_US) and asks SPE to load `locale_identifier` into a local string.

| SPE result | Selected request before DLE activation |
|---|---|
| `Success` | Use the returned string, including an empty or malformed saved value; DLE validates it. |
| `NotFound` | Keep default locale. |
| `Error` | Keep default locale. |

Call `loadLanguage(RequestedLocaleIdentifier)`. If true, initialization of the language succeeds. If false and the requested locale is not the default, attempt `loadLanguage(DefaultLocaleIdentifier)`. If the requested locale was already default or the second attempt fails, log the default-language initialization error and return false.

DLE requires its default language data even when activating a non-default language. Thus an otherwise readable selected package does not remove the default package dependency. The core itself does not scan language files a second time or rebuild the translation map.

The startup procedure does not save the selected or fallback locale back into SPE. It is not a migration or repair operation for invalid saved locale values. The Options dialog's successful runtime language selection has separate persistence semantics.

## 4. First-execution behavior

### 4.1. Detection and timing

`ApplicationExecutedForTheFirstTime()` constructs `wxGetCwd() + "/WinRuler.db"` and calls `wxFileExists(dbPath)`. It returns false for an existing file and true otherwise. The result is captured once per invocation of OnInit before constructing SPE and before loading the locale key.

The existence check does not inspect the SQLite file header, table schema, settings completeness, user identity or application version. No installation marker is written.

| Initial condition | First-execution flag |
|---|---|
| Settings file absent at check | true |
| Settings file exists, valid and populated | false |
| Settings file exists but empty, invalid or incompatible | false, if the file existence check reports true |
| Existing settings file removed before subsequent launch | true, if the next check finds no file |
| Different working directory without the file | true, subject to resource resolution and successful initialization |

### 4.2. Effect of first execution

If initialization reaches frame geometry setup with a true flag, the application calls `Centre()` after setting client dimensions. If false, no explicit centering occurs in this routine. A valid saved window position, when present, is applied during frame settings loading.

The flag does not prevent SPE read operations and does not create an alternate set of initialization defaults. Normal frame initialization occurs in either case. The settings database may be created by SPE while reading the locale key, even before the frame is shown; the flag intentionally remains based on the earlier check. A failed startup can therefore leave a file that affects the next first-execution decision.

A first-execution result does not guarantee that the window is displayed or that a durable settings snapshot was saved. No explicit off-screen position recovery is performed for an existing database; window-manager effects are outside this source-level statement.

## 5. Main frame initialization and settings restoration

### 5.1. Construction sequence

The frame derives publicly from wxFrame and protectedly from CLanguageWrapper. Its initial window style is `wxBORDER_NONE | wxCLIP_CHILDREN | wxSTAY_ON_TOP` with no parent and framework default position/size.

The constructor performs the following operations:

1. Initialize member state in `Init()`; in-class initializers also supply several values, including snapping flags and distances.
2. Create the drawing panel using the shared language manager and enable double buffering.
3. Attach a horizontal box sizer, expand the panel and enable automatic layout.
4. Call `LoadApplicationSettings()` to retrieve and assign available settings.
5. Call `ChangeRulerLength`, `ChangeRulerPosition`, `ChangeRulerUnitOfMeasurement` and `StayOnTop` using the respective current member values.
6. If the background mode is image, prepare the background bitmaps. Log failure without explicitly aborting frame construction.
7. For enabled transparency, apply the stored value only if `CanSetTransparent()` is true; otherwise, when disabled, request opacity 255.
8. Bind exit command, close event and move event.
9. Initialize border drag mode and border offset.
10. Return to the application, which sets initial client dimensions, optionally centers, assigns the icon and shows the frame.

The principal defaults include top orientation, centimeters, gradient background, length 800, minimum length 100, always-on-top true, transparency false and value 255, first marker 0 and second marker -1. The full authoritative default and persisted field mapping belongs to WR-TEC-007. The background type in-class initializer is btSolid, but Init explicitly replaces it with btGradient before settings restoration.

### 5.2. Restoration contract and limitations

`LoadApplicationSettings()` calls the grouped SPE read. On a handled failure it logs the translated `error.settings.load` message and returns from the void function; the constructor continues. On success it iterates the returned map, directly assigns recognized frame fields, modifies horizontal and vertical PPI at index zero and applies `window_position` through `ParsePosition()` and `SetPosition()`. Unknown keys, including the separately managed locale, are not assigned to a frame field.

The setters used after loading generally return immediately when their argument equals the current member. Since the stored state was directly assigned before these calls, these calls must not be represented as guaranteed revalidation or application of each setting. In particular:

- `ChangeRulerLength` returns if the proposed value equals the current length or is below the current minimum. This does not independently validate a length already assigned by the loader.
- `ChangeRulerPosition` and `ChangeRulerUnitOfMeasurement` return on equality.
- `StayOnTop` returns on equality. Consequently a loaded false flag does not itself remove the initial always-on-top window style through this constructor call.
- Initial orientation-dependent client geometry is separately assigned by CApplication. No default branch is present in its orientation switch.

These are static observations; actual window styling, invalid-input behavior and framework effects require runtime verification. Restoration is not described as an atomic application-state transaction. Validation details and supported persisted values are specified in WR-TEC-007.

## 6. Runtime coordination

### 6.1. Core operations

| Operation | Contract |
|---|---|
| `ChangeRulerPosition(ERulerPosition)` | For changed value, assign orientation, resize frame to 60 × length or length × 60 for recognized position and refresh. |
| `ChangeRulerLength(int)` | Reject unchanged or below-minimum requests; otherwise assign length, select orientation-dependent dimensions, resize and refresh. |
| `ChangeRulerUnitOfMeasurement(ERulerUnits)` | Assign changed unit and refresh. |
| `StayOnTop(bool)` | Assign changed flag, set border/child clipping styles with or without wxSTAY_ON_TOP and refresh. |
| `UpdateLocalization()` | If drawing panel exists, forward localization update to it; no ordinary settings save in this method. |
| `LoadAndPrepareRulerBackgroundImage()` | Prepare image resources as specified in WR-TEC-002. |
| `SaveApplicationSettings()` | Collect frame snapshot and call SPE bulk save; log translated error and return on handled failure. |
| `LoadApplicationSettings()` | Read grouped settings, report failure, or apply recognized entries. |

The setter methods do not save settings by themselves. Persistence is coordinated by caller event handlers or final frame destruction.

### 6.2. Event routing

The frame's static event table handles mouse events and menu commands for Options, new length, measurement unit, always-on-top state, orientation, About and Close. Dynamic bindings in the constructor handle the exit command, window close and move events.

`CApplication::FilterEvent(wxEvent& Event)` inspects event type. It calls `Event.ResumePropagation(1)` for `wxEVT_MOTION`, `wxEVT_LEFT_DOWN` and `wxEVT_LEFT_UP`; for these and all other event types it returns `Event_Skip`. It does not consume, synthesize or globally redirect those events.

The frame's mouse handler coordinates border resizing, while the drawing panel handles dragging and ruler-specific input. On move, the frame invokes enabled screen-edge snapping followed by enabled other-window snapping and calls Event.Skip(). The detailed drawing, resizing and snapping algorithms are assigned to WR-TEC-008 and WR-TEC-009.

### 6.3. Runtime persistence points

The grouped frame snapshot contains 22 keys and excludes locale_identifier, which is handled separately by the Options language-selection path.

| Trigger | Save behavior |
|---|---|
| Options dialog returns wxID_OK | Apply ordinary dialog values, save grouped settings, refresh frame. |
| New ruler length dialog returns wxID_OK | Save grouped settings. |
| Unit, orientation or always-on-top menu command | Invoke relevant change operation then save grouped settings. |
| Completion of border resize | Release mouse capture, restore cursor, save grouped settings. |
| Completion of panel drag | Release mouse capture and call frame's grouped save. |
| Main frame destructor | Attempt grouped save before dependent objects are released. |
| Successful runtime language activation | Update Options and main-frame localization, then immediately save active locale identifier using SPE single-key operation. |

The program does not save a grouped settings snapshot on every paint or every move event. There is no background save timer or dirty-state mechanism identified in the inspected core. A successful UI state change and successful persistence are separate outcomes.

Options initialization is wrapped in a catch for std::runtime_error; failure logs a diagnostic and abandons the request. When normal modal acceptance occurs, values are applied to the frame. Some handlers directly change shared state before acceptance: PPI calibration modifies the global vector, and Windows snapping check boxes write the frame's flags immediately. DLE language activation and its persistence are also immediate. The Options dialog is therefore not a general transactional edit buffer; the ordinary cancel path does not implement a general rollback of these effects. Detailed picker and dialog behavior belongs to WR-TEC-009 and WR-TEC-010.

## 7. Shared display and platform state

### 7.1. Display PPI

`WinRuler::g_vPixelPerInch` is an externally declared std::vector of wxSize objects, defined with a single initial element wxSize(0, 0). During startup the vector is cleared and populated with one horizontal/vertical PPI pair per detected display.

The getters and calibration operations use display indexes; the reference returned by `GetPixelPerInch(unsigned int)` refers directly to vector storage. `SetPixelPerInch(unsigned int, wxSize&)` replaces the indexed value only when both axes differ from the supplied value. It uses unchecked indexing, as does the getter.

The application's main frame restores and saves calibration at index zero. Options calibration handlers directly increment or decrement the corresponding axis at index zero; many drawing conversions also explicitly use index zero. Collecting PPI data for every detected display does not by itself establish automatic per-monitor calibration or refresh on display changes.

Neither the core initialization loop nor the indexed utility getters provide explicit zero-display, invalid-index or zero-PPI recovery. Conversion algorithms divide by PPI in relevant functions; numeric behavior and rendering implications belong to WR-TEC-008. The current source establishes no general positive-PPI validator for manual calibration.

### 7.2. Shared types and helper contracts

| Type or helper | Core use |
|---|---|
| `ERulerPosition` | rpLeft, rpTop, rpRight, rpBottom; orientation and geometry. |
| `ERulerUnits` | ruCentimeters, ruInches, ruPicas, ruPixels; measurement selection. |
| `ERulerBackgroundType` | btSolid, btGradient, btImage; drawing surface mode. |
| `AreSame(double, double, double)` | Absolute difference comparison using strict less-than epsilon; default epsilon is std::numeric_limits<double>::epsilon(). |
| `ParsePosition(const wxString&)` | Parse two integers using %d:%d; if fewer than two conversions succeed, log error and return wxPoint(0, 0). This is not a strict whole-string or valid-display-position validator. |
| `GetAllWindows()` | Under WR_WINDOWS, enumerate visible windows and retain successful window rectangle/handle results for snapping. |

The enum declaration order provides numeric values used by persistence; WR-TEC-007 owns those mappings. Measurement conversion equations are not duplicated here.

### 7.3. Compile-time platform and version information

Platform detection supports the architectural portability direction toward Linux and macOS; Windows remains the primary development platform. The following describes existing implementation conditions, not a completed port.

WRPlatform.h defines WR_WINDOWS for the listed Windows/Cygwin macros, WR_LINUX for __unix__, WR_MACOS for Apple/Mach macros, in that order, otherwise emits an unsupported-platform compile error. Those preprocessor branches are implementation conditions, not evidence that each platform is currently supported or tested.

Windows-specific utility enumeration is conditionally compiled. The other-window snapping routine contains a Windows implementation and an empty __unix__ branch. Platform build support is governed separately by WR-PRJ-002.

WRVersion.h defines WR_VERSION_MAJOR = 0, WR_VERSION_MINOR = 2, WR_VERSION_REVISION = 1 and WR_VERSION = "0.2.1". These are compile-time application values; resource script metadata is separately specified in WR-TEC-002.

## 8. Application error handling

The core uses a combination of explicit return values, wxWidgets logging and localized dialog messages. It does not implement a centralized exception manager or recovery service.

| Condition | Handling | Application-level consequence |
|---|---|---|
| Locale read NotFound or Error | Select default; debug diagnostic under _DEBUG | Continue to language activation. |
| Non-default locale activation returns false | Attempt default; debug fallback diagnostics | Continue only if fallback succeeds. |
| Default activation fails | wxLogError with DLE diagnostic; delete managers; OnInit returns false | Main frame not created. |
| Icon LoadFile returns false | Localized error.application.icon.load; delete icon and managers; OnInit returns false | Main frame not created. |
| Grouped settings read returns false | Localized error.settings.load; void method returns | Frame construction continues with available state. |
| Background preparation returns false | Localized error.ruler.background_image.load | Frame construction or Options application continues; no automatic mode rollback. |
| Transparency unsupported | Enabled-transparency call skipped if CanSetTransparent returns false | No explicit application error in that branch. |
| ParsePosition fails | Unlocalized wxLogError; origin point returned | Caller applies returned position. |
| Options constructor throws std::runtime_error | Set dialog pointer to nullptr; log message; return | Main application continues without opening Options. |
| Runtime language activation fails | Restore current language choice; localized activation error dialog | Existing active language retained according to DLE contract. |
| Runtime language persistence fails | Localized save error dialog | Activated language not rolled back; durable preference may differ. |
| Grouped settings save returns false | Localized error.settings.save; void function returns | No propagated status that can veto close or roll back ordinary UI changes. |

The debug log window and many informational, debugging and success messages are conditionally compiled using _DEBUG. Error messages outside those blocks remain available to the configured wxWidgets logging mechanism in non-debug builds; this does not establish a permanent log file or a specific displayed presentation. Native framework controls may add their own diagnostics.

The handled startup failure branches explicitly release managers and icon as applicable. They do not duplicate normal debug-log teardown or PPI vector clearing. OnExit's execution following a failed initialization is not established by this static assessment; no guarantee of full failure-path cleanup is inferred. No broad exception handler wraps OnInit or the entire event-processing lifecycle. Memory allocation, framework assertions and other exceptional conditions are outside the explicit boolean-error paths described above.

## 9. Normal application shutdown

### 9.1. Close request

The Close menu handler forwards to CMainFrame::OnExit(wxCommandEvent&), which requests Close(). The exit command is also dynamically bound to that handler. This handler is distinct from CApplication::OnExit(), which is the framework application shutdown hook.

CMainFrame::OnClose(wxCloseEvent&) checks CanVeto(). For a vetoable event it creates a localized yes/no confirmation dialog with keys dialog.exit_confirmation.title, dialog.exit_confirmation.message, common.button.yes and common.button.no. Any modal result other than wxID_YES calls Event.Veto() and returns. If the event cannot be vetoed, the prompt is skipped. Accepted and non-vetoable paths call Destroy().

### 9.2. Frame destruction

The frame destructor performs the following in order:

1. Attempt SaveApplicationSettings() while the settings manager and language manager references are still intended to be valid.
2. Unbind the exit button command.
3. Delete a remaining Options dialog, About dialog and New Ruler Length dialog, in that order, if non-null.
4. Delete the drawing panel if non-null.
5. Complete destruction through the normal C++/wxWidgets lifetime.

A handled save failure does not stop destruction. Vetoing a close request avoids this destruction path at that time but does not undo settings already persisted at previous interaction points.

### 9.3. Application exit

On normal application exit, CApplication::OnExit() detaches the active debug log target and deletes the logger if present (only _DEBUG), deletes the icon if present, clears the global PPI vector, deletes DLE, deletes SPE and returns wxApp::OnExit(). There is no independent manual frame deletion or extra settings save in this method.

```mermaid
flowchart TD
    A["Close request"] --> B{"Can veto?"}
    B -->|Yes| C{"User selects Yes?"}
    C -->|No| D["Veto and continue running"]
    B -->|No| E["Destroy frame"]
    C -->|Yes| E
    E --> F["Frame destructor: attempt grouped settings save"]
    F --> G["Unbind exit command; release remaining dialogs and panel"]
    G --> H["Normal framework exit"]
    H --> I["Detach/delete debug log; delete icon; clear PPI"]
    I --> J["Delete DLE then SPE"]
    J --> K["Return wxApp::OnExit() result"]
```

The sequence describes normal framework-controlled shutdown. Forced process termination, operating-system failure or an unhandled exception is not guaranteed to execute the destructor or the application exit hook. The grouped snapshot written at an earlier explicit save point may still exist, subject to SPE's transaction outcome.

## 10. Candidate verification scenarios

These cases describe source-derived expectations and areas requiring runtime verification. None is claimed to have been executed for this specification. Use disposable test data and an isolated resource layout for failure scenarios.

| ID | Scenario | Expected or observed contract to verify |
|---|---|---|
| CORE-01 | Launch with no settings database and valid resources | First-execution detection true; default locale requested; frame centered if startup completes. |
| CORE-02 | Launch with valid existing settings and selected locale | Flag false; attempt saved locale and frame state restoration. |
| CORE-03 | Existing empty or incompatible settings database | File existence alone gives false; SPE outcomes determine fallback/diagnostics. |
| CORE-04 | Invalid saved locale, available default | Fall back to en_US; no startup locale repair write. |
| CORE-05 | Missing/unreadable default language data | Explicit initial language failure; no main frame construction. |
| CORE-06 | Valid DLE but missing external ICO | Explicit icon failure; initialization returns false. |
| CORE-07 | Grouped settings read failure with valid language and icon | Frame setup continues; error logged. |
| CORE-08 | Saved false always-on-top, length/orientation variations | Verify actual style and geometry against direct-assignment/equality-guard behavior. |
| CORE-09 | PPI calibration and multi-display movement | Verify index-zero state, dimensions and conversion behavior; do not assume per-monitor recalibration. |
| CORE-10 | Runtime language success and simulated persistence failure | Active locale retained after save error; verify stored preference separately. |
| CORE-11 | Accept/cancel Options after calibration or snapping change | Characterize immediate state mutations versus ordinary acceptance and persistence. |
| CORE-12 | Vetoable close, choose No | Close vetoed; main frame continues running. |
| CORE-13 | Vetoable close, choose Yes; non-vetoable close | Save attempt and normal frame destruction; no prompt for non-vetoable close. |
| CORE-14 | Settings save failure during close | Log failure; destruction proceeds without explicit save retry or close veto. |
| CORE-15 | Normal debug and non-debug shutdown | Verify applicable resource lifetimes and framework return behavior. |

## 11. Source references and maintenance

Primary implementation references at the pinned revision:

- [Source/main.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/main.cpp) — framework entry point.
- [Source/CApplication.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CApplication.h) and [Source/CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CApplication.cpp) — application interface, initialization, first execution, event filter and exit.
- [Source/CMainFrame.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CMainFrame.h) and [Source/CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CMainFrame.cpp) — frame state, events, persistence and close handling.
- [Source/COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/COptionsDialog.cpp) and [Source/CDrawPanel.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CDrawPanel.cpp) — runtime coordination.
- [Source/CLanguageManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLanguageManager.cpp) and [Source/CSettingsManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CSettingsManager.cpp) — subsystem interaction contracts.
- [Source/WRUtilities.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/WRUtilities.h), [Source/WRUtilities.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/WRUtilities.cpp), [Source/WRPlatform.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/WRPlatform.h) and [Source/WRVersion.h](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/WRVersion.h) — shared state and compile-time definitions.

Primary gap requirements: DGR-006 (Application Startup Sequence), DGR-007 (Application Shutdown Sequence), DGR-011 (Application Error Handling) and DGR-014 (First Execution Behaviour). The document register owns the primary assignments; the gap register records coverage after acceptance.

Review this specification whenever application lifecycle order, shared ownership, startup or shutdown error handling, first-execution detection, frame restoration, persistent state coordination, event filtering or global display-state contracts change. Do not treat source-derived candidate tests as completed tests or change the described implementation behavior without corresponding source evidence.

## Cross-platform documentation review

Revision 0.2 (2026-12-25): Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed.
