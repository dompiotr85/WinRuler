# GUI Architecture

| Property | Value |
|---|---|
| Document ID | WR-ARC-006 |
| Document version | 0.2 |
| Category | ARC — Architecture Documentation |
| Target audiences | ARC, DEV, MNT, QAE |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This document describes the architecture of the WinRuler graphical user interface (GUI): window and component hierarchy, state ownership, event routing, ruler rendering, dialogs, localization, and the Extended File Picker. It describes the implemented architecture rather than a proposed redesign.

Application initialization, engine internals and locale preference integration are covered by WR-ARC-002 through WR-ARC-005. Control-level contracts, rendering calculations, settings serialization and test procedures belong to their corresponding technical and quality assurance documents.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `8c84a762d91326d30e94154f4c2101009f81ba75`, Git tree `2237b992d61b3acff5420252229cbabe5d0b74c3`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static inspection of the pinned source files and declarations. No local repository inspection, build, interactive GUI test or platform compatibility verification was performed for this document.

## 2. Architectural organization

WinRuler uses wxWidgets as its desktop GUI framework. The main window is a borderless ruler frame containing a custom-painted panel. Commands are available from the panel's context menu. Auxiliary tasks are handled by modal dialogs, using standard wxWidgets controls and sizers where appropriate.

The current design is an event-driven, tightly coordinated window hierarchy. The main frame holds the ruler's mutable configuration and prepared image resources. The drawing panel reads that state, renders the ruler and forwards or performs interactions. Dialogs access the parent frame directly where required. This is not a separate MVC/MVVM implementation: there is no independent ruler-view model, event bus or generic GUI controller introduced by the inspected code.

| Component | Framework base | Architectural responsibility |
|---|---|---|
| `CApplication` | `wxApp` | Application Core entry, manager initialization, main frame creation and display. |
| `CMainFrame` | `wxFrame` | Top-level ruler window, shared configuration, commands, geometry, settings load/save, child dialog orchestration. |
| `CDrawPanel` | `wxPanel` | Ruler surface painting, scale and markers, context menu construction, pointer interaction and moving the frame. |
| `COptionsDialog` | `wxDialog` | Notebook-based configuration, calibration previews, runtime language coordination and settings application. |
| `CNewRulerLengthDialog` | `wxDialog` | Input of a new ruler length; delegates change to the frame. |
| `CAboutDialog` | `wxDialog` | Application identity, version, copyright and license access. |
| `CLicenseDialog` | `wxDialog` | Read-only presentation of localized license text. |
| `CFilePickerCtrl` | `wxFilePickerCtrl` | Composite file picker with localized internal picker creation and refresh. |
| `CFilePickerButton` | `wxGenericFileButton` | Localized browse button and dialog-opening message at creation time. |
| `CLanguageWrapper` | No wxWidgets window base | Lightweight shared DLE access for the GUI classes above (excluding CApplication). |

All listed GUI window and picker subclasses also inherit `CLanguageWrapper` through protected inheritance. CApplication instead initializes and passes the shared managers.

## 3. Component hierarchy and lifecycle

```mermaid
flowchart TD
    App["CApplication"] -->|Creates and shows| MF["CMainFrame (wxFrame)"]
    MF -->|Child; horizontal sizer| DP["CDrawPanel (wxPanel)"]
    MF -->|Modal on demand| OD["COptionsDialog"]
    MF -->|Modal on demand| ND["CNewRulerLengthDialog"]
    MF -->|Modal on demand| AD["CAboutDialog"]
    AD -->|Nested modal| LD["CLicenseDialog"]
    OD --> NB["wxNotebook"]
    NB --> G["General page"]
    NB --> R["Ruler page"]
    NB --> C["Calibration page"]
    NB --> A["Additional Features page (WR_WINDOWS)"]
    R --> BG["Background group"]
    BG --> FP["CFilePickerCtrl"]
    FP --> FB["CFilePickerButton"]
    C --> PV["Vertical and horizontal preview panels"]
```

The diagram is a logical window and creation hierarchy, not a claim that CApplication is a wxWindow parent.

Application Core creates CMainFrame after manager initialization. The frame creates CDrawPanel as a child, enables double buffering on that panel and attaches it to an expanding horizontal sizer. The frame initializes defaults, loads persisted state and attempts to apply visual settings; CApplication sets the final initial client size based on orientation and length, centers the window on first execution, assigns the icon and shows it.

Modal dialogs are created on demand by the frame, shown using `ShowModal()`, and explicitly deleted after the modal call returns. About similarly creates and releases the nested License dialog. Dialog close handlers terminate the modal interaction without independently destroying the instance. The frame close handler shows a localized confirmation when the event can be vetoed; if accepted or non-vetoable, it calls `Destroy()`. Frame destruction saves application settings and releases tracked dialog and panel pointers.

wxWidgets establishes the actual parent-child relationships. The implementation uses both framework ownership and explicit release paths; it is not uniformly composed of smart pointers. In particular, the Extended File Picker temporarily uses `std::unique_ptr` during button creation and transfers ownership to the wxWidgets hierarchy after success.

## 4. Event handling and command routing

The GUI uses wxWidgets static event tables and selected dynamic bindings. There is no separate application-level event dispatcher.

| Event source | Receiving component | Effect |
|---|---|---|
| Right mouse button on ruler | CDrawPanel | Constructs and displays a localized context menu from current frame state. |
| Context menu command | CMainFrame | Handles the command ID, updates orientation, unit or topmost status, opens a modal dialog or requests exit. |
| Paint event | CDrawPanel | Renders the ruler from current state. |
| Panel left-down, motion and left-up | CDrawPanel | Updates measurement markers; captures the mouse for interior dragging, moves the frame and saves settings when drag ends. |
| Frame border mouse events | CMainFrame | Hit-tests borders, captures mouse for resizing, updates length/geometry, refreshes the panel and saves settings at resize completion. |
| Window movement | CMainFrame | Applies enabled snapping behavior and continues event processing. |
| Notebook control events | COptionsDialog | Handles selection, enabling/disabling controls, calibration, localization and other feature changes. |
| Calibration preview paint | COptionsDialog | Renders the separate horizontal/vertical calibration panels. |
| Close and button events | Individual dialogs / CMainFrame | Modal completion or frame close confirmation. |

Panel interactions that do not consume an event use `Event.Skip()` where implemented. Context menu command identifiers are distinct from their localized labels; menu radio/check states reflect the frame fields when constructed. The temporary menu is destroyed after display. The Close command includes a code-defined Alt+F4 accelerator label.

```mermaid
sequenceDiagram
    actor User
    participant Panel as CDrawPanel
    participant Frame as CMainFrame
    participant SPE as CSettingsManager
    User->>Panel: Right-click ruler
    Panel->>Frame: Read current orientation, unit and topmost state
    Panel-->>User: Show localized context menu
    User->>Frame: Select unit (menu command ID)
    Frame->>Frame: ChangeRulerUnitOfMeasurement()
    Frame->>Frame: Refresh()
    Frame->>SPE: SaveApplicationSettings() / saveSettings()
    Note over Panel,Frame: Subsequent paint reads current frame state
```

## 5. Ruler rendering architecture

### 5.1. State and rendering boundary

CMainFrame holds ruler length, orientation, selected measurement unit, colors, background type and image path, prepared background bitmaps, marker positions and colors, topmost and transparency state, snapping settings and window geometry. CDrawPanel accesses these fields through its parent frame. Calibration also involves shared PPI state (`g_vPixelPerInch`); the frame loads and saves the first entry's horizontal and vertical values.

CDrawPanel owns transient interaction state, including dragging status and drag start position. Marker positions belong to the frame even though panel interaction updates them. They are not included in the grouped settings map; marker colors are persisted. This distinction prevents treating all GUI state as durable settings.

### 5.2. Rendering flow

```mermaid
flowchart TD
    P["wxEVT_PAINT / PaintNow()"] --> DC["wxPaintDC / wxClientDC"]
    DC --> R["CDrawPanel::Render"]
    F["CMainFrame ruler state and prepared bitmaps"] --> R
    R --> S["DrawRulerSurface"]
    S --> T["DrawRulerScale"]
    T --> M["DrawRulerMarkers"]
    L["DLE unit symbols"] --> M
    M --> V["Rendered ruler"]
```

The panel obtains its client rectangle and the frame fields on each Render call. It paints the surface, then the measurement scale, then the markers. Surface rendering supports solid color, gradients and image background. The frame prepares image segments and rotated vertical variants, while the panel consumes those bitmaps. Missing image files lead to localized logging; successful drawing with every malformed image is not guaranteed by this architecture.

Orientation determines whether the scale appears at the left, right, top or bottom and whether the ruler is horizontal or vertical. The frame changes geometry, while the panel interprets orientation and measurement units during painting. Unit symbols used in marker labels come from DLE. Paint operations are separated into three methods, not separate renderer objects. Exact pixel offsets, scale formulas, image segment dimensions and PPI conversion algorithms belong in WR-TEC-008.

Interior mouse dragging and border resizing have different responsibilities. Interior dragging belongs to CDrawPanel and moves the parent frame; border resizing belongs to CMainFrame, updates length subject to its minimum limit and requests panel repaint. Pointer movement refreshes marker position; left-down may place the second marker. Window movement may invoke snapping. No independent rendering thread is introduced by this implementation.

Calibration previews are ordinary wxPanels inside Options and have their own paint and immediate-render routines in COptionsDialog. They are not additional CDrawPanel instances.

## 6. Dialog architecture and state application

### 6.1. Options dialog

COptionsDialog is constructed with the frame as parent and the shared language and settings managers. It creates a notebook with General, Ruler and Calibration pages. Additional Features is compiled into the notebook under `WR_WINDOWS`. The Ruler page groups background, scale and marker colors, and transparency controls. The Calibration page contains a unit selector, horizontal and vertical preview panels, adjustment buttons and PPI labels. Additional Features exposes snapping enable flags and distances.

Control values are initialized from application state or the active DLE locale. Control events update enabled states as needed. Sizers arrange the notebook and bottom OK panel. Supported code paths for different platform builds do not constitute verified platform support.

### 6.2. State change boundaries

| Setting or interaction | Effective change | Persistence |
|---|---|---|
| Background type/colors/image path, scale and marker colors, transparency | Copied from controls to the frame by `applySettings()` after modal OK; image preparation and transparency calls occur there. | Grouped save by CMainFrame after applying. |
| Snapping distances (Windows page) | Copied from spin controls on modal OK. | Grouped frame save. |
| Snapping enable checkboxes (Windows page) | Event handlers directly change the frame flags while updating control enablement. | Included in later grouped frame saves; not independently saved by these checkbox handlers. |
| Calibration adjustment | Button handlers immediately change shared PPI values and refresh labels and the affected preview. | Included in later grouped frame saves. |
| Language selection | Immediate DLE activation, explicit GUI synchronization and separate SPE save. | Individual locale preference write on successful activation. |
| New ruler length | Dialog OK handler calls frame length change and ends modal. | Frame saves after OK. |

Consequently, closing Options without OK skips `applySettings()` and the grouped save at that modal boundary, but is not a universal rollback of live changes. Language, shared calibration values and snapping enable flags have already-mutated state paths. Later frame saves can persist those values. This is the current implementation, not a recommended transaction policy.

```mermaid
flowchart TD
    O["Open Options"] --> E["Edit controls"]
    E --> D["Deferred control values"]
    E --> I["Live language / calibration / snapping enable changes"]
    I --> U["Update active state; locale save is independent"]
    D --> X{"Modal result OK?"}
    X -->|Yes| A["applySettings(frame)"]
    A --> S["Frame grouped save and refresh"]
    X -->|No| N["Skip applySettings and modal grouped save"]
    U --> N2["No general rollback on cancellation"]
```

Initialization failure of the localized background picker raises an exception caught by CMainFrame when opening Options; the failure is logged and the modal interaction is not started. A settings save error does not rewind changes already applied to live GUI state.

### 6.3. Other dialogs

- CNewRulerLengthDialog uses a spin control; its OK handler requests CMainFrame::ChangeRulerLength and completes the modal result.
- CAboutDialog presents the application logo, version and copyright and opens CLicenseDialog as a nested modal.
- CLicenseDialog obtains license content through DLE and presents it in a read-only rich-text control. It does not read the root license file directly as its GUI content source.
- Exit confirmation is a localized wxMessageDialog, created when a frame close event is vetoable.

The auxiliary dialogs are localized when constructed; no independent live refresh protocol for concurrently open auxiliary modal dialogs is claimed.

## 7. GUI localization architecture

The GUI classes use protected CLanguageWrapper inheritance to obtain translations from the shared CLanguageManager. The wrapper is a consumer adapter, not an engine or separate translation cache.

| Consumer | Localization behavior |
|---|---|
| CMainFrame | Localized message dialogs/log messages; UpdateLocalization delegates to CDrawPanel. |
| CDrawPanel | Builds each context menu using the active language; repaints ruler markers with localized unit symbols. |
| COptionsDialog | Updates notebook page names, groups, labels, choices, button labels and relevant control text in place; synchronizes language selection and layout. |
| CAboutDialog, CLicenseDialog, CNewRulerLengthDialog | Translate their content and controls during construction. |
| CFilePickerCtrl / CFilePickerButton | Refresh browse label and obtain the translated native dialog message on opening. |

On successful runtime selection, COptionsDialog updates itself then calls CMainFrame::UpdateLocalization, which requests panel repaint. The options dialog freezes window updates during its localization pass, preserves background and calibration choice selections, synchronizes the locale selector using its identifier, recursively invalidates cached best sizes, recalculates sizer hints and layouts and retains its previous size unless content requires expansion. When a custom options title is provided, localization does not overwrite that title.

DLE controls application-provided strings; native wxWidgets/OS dialog internals remain subject to framework and operating-system localization. In particular, the native color picker is retained, and the application does not implement a replacement localized color dialog. Language package selection and persistence are specified in WR-ARC-003 and WR-ARC-005. Translation keys and database structures are specified separately.

## 8. Extended File Picker architecture

WinRuler extends the standard composite file picker, rather than reimplementing native file browsing. COptionsDialog constructs CFilePickerCtrl with a shared language manager and two translation identifiers (browse label and dialog message). The control overrides its internal picker factory to create CFilePickerButton.

```mermaid
classDiagram
    wxFilePickerCtrl <|-- CFilePickerCtrl
    wxGenericFileButton <|-- CFilePickerButton
    CLanguageWrapper <|-- CFilePickerCtrl
    CLanguageWrapper <|-- CFilePickerButton
    COptionsDialog --> CFilePickerCtrl : creates background picker
    CFilePickerCtrl --> CFilePickerButton : CreatePicker
    CFilePickerButton --> wxGenericFileButton : delegates native dialog
```

The picker factory creates the button with temporary unique ownership, delegates creation using the base framework style, returns null on failure and transfers ownership only after successful creation. CFilePickerCtrl retains the resulting internal button reference.

During a language switch, the composite control delegates UpdateLocalization to the button, which updates its label and invalidates best size. The composite invalidates and lays out its own size. The button overrides CreateDialog to resolve the current translated message immediately before delegating dialog construction to wxGenericFileButton. This avoids reusing a stale message captured during initial control creation. The native dialog itself still belongs to wxWidgets/OS; localization of its internal system-generated controls is not promised.

File selection state and the base picker behavior are preserved by updating text instead of recreating the whole picker. The resulting image path is consumed by Options on modal OK. The detailed class interface, error handling and validation belong in WR-TEC-010.

## 9. Integration, constraints and verification implications

- Application Core creates the manager instances before the GUI and supplies shared references. GUI consumers do not establish independent settings or language databases.
- The GUI delegates storage operations to SPE; CMainFrame owns conversion between live frame configuration and the settings map. The Options locale write is independent of the grouped settings save.
- GUI commands, rendering and localization are synchronous caller-driven operations. No generalized signal-based state store or renderer thread is present in the inspected source.
- Frame construction loads state directly into frame fields before calling change methods, whose equality guards can suppress reapplication. CApplication separately sets initial client size. Startup window style restoration should be tested rather than assumed correct from the intended calls alone.
- The GUI relies on concrete parent casts and direct access to frame fields. Changes to component hierarchy, lifetime or state representation must consider these dependencies.
- Platform-conditioned Options pages and window behavior, native transparency capability, native dialogs, layout adaptation and PPI behavior require empirical verification; source branches alone are not evidence of supported release configurations.
- Error reporting includes localized user-facing messages and development diagnostics; not every diagnostic is localized. A failed save or image preparation does not imply automatic rollback.
- Modal cancellation semantics differ by setting as described in Section 6. The current behavior should be recorded in regression tests before altering it.

Recommended regression scope under WR-QAS-001, WR-QAS-002 and WR-QAS-003: initial orientations and geometry restoration; ruler rendering with each supported unit/background; marker and drag/resize interactions; context menu command IDs and selected states; ordinary Options OK versus close; calibration and Windows snapping live changes; language switch with existing controls; native file picker label/title on repeated opens; native color picker boundary; modal lifecycle; localized exit confirmation; and unavailable resources or failed persistence. These are verification requirements, not newly executed tests.

## 10. Related documentation and source traceability

| Document | Responsibility |
|---|---|
| WR-ARC-001 — Software Architecture Overview | System context and major component boundaries. |
| WR-ARC-002 — Application Core Architecture | Application lifecycle and engine ownership. |
| WR-ARC-003 — DLE Architecture | Translation loading and lookup. |
| WR-ARC-004 — SPE Architecture | Settings persistence architecture. |
| WR-ARC-005 — DLE and SPE Integration Architecture | Locale restoration, activation and save consistency. |
| WR-TEC-001 — Application Core Technical Specification | Startup and shutdown mechanisms. |
| WR-TEC-008 — Ruler Technical Specification | Rendering calculations, scale and interaction details. |
| WR-TEC-009 — GUI Components Technical Specification | Detailed GUI controls, handlers and synchronization. |
| WR-TEC-010 — Extended File Picker Technical Specification | Picker implementation and interface contracts. |
| WR-TEC-007 — Settings Database Specification and Key Registry | Persistent settings contract. |

Principal source evidence at the pinned revision:
- [CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CApplication.cpp) and [CApplication.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CApplication.h).
- [CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CMainFrame.cpp) and [CMainFrame.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CMainFrame.h).
- [CDrawPanel.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CDrawPanel.cpp) and [CDrawPanel.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CDrawPanel.h).
- [COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/COptionsDialog.cpp) and [COptionsDialog.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/COptionsDialog.h).
- [CNewRulerLengthDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CNewRulerLengthDialog.cpp) and [CNewRulerLengthDialog.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CNewRulerLengthDialog.h).
- [CAboutDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CAboutDialog.cpp) and [CAboutDialog.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CAboutDialog.h).
- [CLicenseDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CLicenseDialog.cpp) and [CLicenseDialog.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CLicenseDialog.h).
- [CLanguageWrapper.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CLanguageWrapper.cpp) and [CLanguageWrapper.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CLanguageWrapper.h).
- [CFilePickerCtrl.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CFilePickerCtrl.cpp) and [CFilePickerCtrl.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CFilePickerCtrl.h).
- [CFilePickerButton.cpp](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CFilePickerButton.cpp) and [CFilePickerButton.h](https://github.com/dompiotr85/WinRuler/blob/8c84a762d91326d30e94154f4c2101009f81ba75/Source/CFilePickerButton.h).

Primary gap assignments: DGR-039 (GUI Architecture Overview), DGR-040 (GUI Component Hierarchy), DGR-041 (GUI Event Handling Model), DGR-042 (GUI Localization Architecture), DGR-044 (Ruler Rendering Architecture) and DGR-051 (Extended File Picker Architecture). Coverage and lifecycle are tracked independently in the [Gap Register](../Metadata/gap-register.yml) and [Document Register](../Metadata/document-register.yml).

## Documentation review record

Revision 0.2 (2026-12-21): Documentation consistency review against the pinned develop revision; Linked regression scope to the now-existing QA models. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.
