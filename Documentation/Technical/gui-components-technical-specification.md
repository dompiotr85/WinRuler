# GUI Components Technical Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-009 |
| Document version | 0.1 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, MNT, CON |
| Status | Published |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-20 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification describes the implemented GUI component contracts, command routing, configuration synchronization, runtime localization, information dialogs and native dialog localization boundaries. It covers DGR-043, DGR-055, DGR-056, DGR-057, DGR-059 and DGR-060. It does not redefine the rendering algorithms, database schemas or application lifecycle.

Related documents: [GUI architecture](../Architecture/gui-architecture.md), [application core](application-core-technical-specification.md), [ruler specification](ruler-technical-specification.md), [Extended File Picker](extended-file-picker-technical-specification.md), [DLE](dle-technical-specification.md), [SPE](spe-technical-specification.md), [translation registry](translation-key-registry.md), [settings registry](settings-database-specification.md) and [application resources](application-resources.md).

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Pinned remote develop commit: `1e5e9be3187b01730d30dd4526901f37bb00ed3c`.
- Git tree: `dcd0eefe666544fc514a61fd9d3644cd2e1267a9`.
- Application version: 0.2.1 (previously established baseline).
- Assessment date: 2026-12-20.
- Method: static inspection of the GUI implementation at the pinned revision. The owner reported subsequent local documentation commits; they are not part of this source assessment. No compilation, runtime tests or local repository inspection were performed for this document.

## 2. Component model

| Component | Framework base | Responsibility |
|---|---|---|
| CMainFrame | wxFrame | Application window, configuration state, command handlers and modal dialog coordination. |
| CDrawPanel | wxPanel | Ruler rendering, mouse interaction and context menu construction. |
| COptionsDialog | wxDialog | Configuration editing, calibration and live language switching. |
| CNewRulerLengthDialog | wxDialog | Numeric ruler length entry. |
| CAboutDialog | wxDialog | Application information and license dialog access. |
| CLicenseDialog | wxDialog | Read-only localized license content. |
| CFilePickerCtrl / CFilePickerButton | wxFilePickerCtrl / wxGenericFileButton | Localized file picker integration. |

The main frame creates a double-buffered drawing panel and places it in an expanding horizontal sizer. The drawing panel accesses the parent frame's current ruler state. The dialogs are created on demand rather than maintained as permanent independent configuration stores. The shared language and settings managers remain application-level services.

```mermaid
flowchart TD
    F[CMainFrame] --> P[CDrawPanel]
    F --> O[COptionsDialog]
    F --> N[CNewRulerLengthDialog]
    F --> A[CAboutDialog]
    A --> L[CLicenseDialog]
    O --> E[CFilePickerCtrl]
    O --> D[Shared DLE]
    O --> S[Shared SPE]
    F --> S
    P --> D
```

## 3. Main frame and command routing

### 3.1. Context menu

`CDrawPanel::OnMouseEvent()` constructs a fresh `wxMenu` on right-button down. A position submenu contains radio items for left, right, top and bottom. A separate radio group represents pixels, centimeters, inches and picas. The always-on-top item is checkable. Each checked state is initialized from the current frame state, not from a cached menu selection. The remaining commands open the length dialog, Options, About or close the application. The Close label appends the code-defined `Alt+F4` accelerator to its translated text.

The menu is displayed with `PopupMenu()` at the event position and deleted afterward. Other mouse events are skipped for further processing. The inspected frame control creation does not create a persistent toolbar or menu bar; the context menu is the implemented command surface described here.

| Command IDs | Frame handler | Effect |
|---|---|---|
| ID_OPTIONS | OnOptionsClicked | Construct and show Options. |
| ID_NEW_RULER_LENGTH | OnNewRulerLengthClicked | Construct and show length dialog. |
| ID_PIXELS_AS_UNIT, ID_CENTIMETERS_AS_UNIT, ID_INCHES_AS_UNIT, ID_PICAS_AS_UNIT | Corresponding On...AsUnitClicked | Select measurement unit. |
| ID_RULER_POSITION_SCALE_ON_LEFT/TOP/RIGHT/BOTTOM | Corresponding OnScaleOn...Clicked | Select orientation. |
| ID_ALWAYS_ON_TOP | OnAlwaysOnTopClicked | Toggle always-on-top state. |
| wxID_ABOUT | OnAboutClicked | Show application information. |
| wxID_CLOSE | OnCloseClicked | Initiate application closing. |

The frame event table handles menu commands and mouse events; additional bindings handle exit-button, close-window and move events. The drawing panel event table handles paint, general mouse events, left down/up, motion and leave-window events. Rendering and measurement details remain in WR-TEC-008.

### 3.2. State synchronization

The frame is the primary runtime holder of ruler orientation, units, appearance, marker state and window configuration. `CDrawPanel::Render()` reads these values for surface, scale and marker drawing in that order. `OnPaintEvent()` uses a paint DC; `PaintNow()` uses a client DC. `CMainFrame::UpdateLocalization()` delegates to the drawing panel when present; its localization update requests a repaint. Menu strings are translated when the next menu is built. No menu reconstruction is required while it is closed.

## 4. Options dialog

### 4.1. Construction and layout

The constructor receives the parent and shared language and settings managers. It initializes members, assigns a localized title only if no custom title was supplied, creates controls, sets up sizers, updates localization and centers the dialog. The notebook contains General, Ruler and Calibration pages; Additional Features is compiled for `WR_WINDOWS`. A bottom panel contains the OK button. The frame catches `std::runtime_error` during Options construction, clears its dialog pointer, logs the failure and returns without showing the dialog.

| Page | Controls and responsibilities |
|---|---|
| General | Language choice, label and explanatory text. |
| Ruler | Background type choice, solid and gradient color pickers, image picker, scale and marker color pickers, transparency checkbox and slider. |
| Calibration | Unit choice (centimeters or inches), horizontal and vertical preview panels, independent increase/decrease buttons and PPI labels. |
| Additional Features (Windows) | Screen-edge and other-window snapping checkboxes and distance spin controls. |

### 4.2. Control dependencies

| Background mode | Solid color | Gradient colors | Image path |
|---|---|---|---|
| btSolid | Enabled | Disabled | Disabled |
| btGradient | Disabled | Enabled | Disabled |
| btImage | Disabled | Disabled | Enabled |

The background choice handler updates enabled states without applying the background to the frame. The transparency checkbox enables or disables its value label and slider. The Windows snapping checkboxes enable or disable their corresponding distance controls and immediately update the frame's snapping flags. Disabled controls retain values; `applySettings()` reads the appearance fields regardless of the currently selected background mode.

The calibration preview panels are created with sizes 60 × 200 and 200 × 60. Each PPI button changes only the corresponding axis of `g_vPixelPerInch[0]` by one, updates the PPI labels and refreshes the corresponding preview. The calibration unit choice refreshes both previews. The PPI changes are immediate; the handlers do not enforce a positive lower bound. See WR-TEC-008 for measurement implications.

### 4.3. Configuration application

`CMainFrame::OnOptionsClicked()` invokes `ShowModal()`. Only a `wxID_OK` result triggers `applySettings()`, grouped settings saving and frame refresh. The dialog instance is then deleted. The close handler returns `wxID_CANCEL` through `EndModal()`.

`applySettings()` copies the selected background mode, solid and gradient colors, full image path, scale and marker colors, transparency flag and byte value to the frame. Image mode attempts to prepare the background image; failure is logged and does not abort the remaining assignments. Enabled transparency calls `SetTransparent()` on the frame when the dialog's `CanSetTransparent()` succeeds; disabled transparency sets opacity to 255. Windows snapping distances are copied on acceptance.

| State | Mutation point | Persistence boundary |
|---|---|---|
| Background and appearance | Modal acceptance | Grouped frame save after OK |
| Transparency | Modal acceptance | Grouped frame save after OK |
| Snapping distances | Modal acceptance (Windows) | Grouped frame save after OK |
| Snapping enable flags | Checkbox event (Windows) | Subsequent grouped save |
| Calibration PPI | Increase/decrease event | Subsequent grouped save |
| Active locale | Successful language selection | Immediate individual SPE save |

Cancellation is not a general transaction rollback. It bypasses `applySettings()` but does not restore already changed PPI, snapping flags or active language. Subsequent grouped saves may persist immediate changes. The specification records this behavior rather than prescribing a new cancellation policy.

## 5. Runtime language switching

### 5.1. Language selection model

`PopulateLanguageChoice()` clears the choice, obtains available languages, displays each native language name and attaches its locale identifier using `wxStringClientData`. It synchronizes selection with the active locale and disables the choice when no items exist. `SynchronizeLanguageChoice()` matches the stored locale identifier, not the displayed text, and clears selection when no match is available.

### 5.2. Activation and error handling

`OnLanguageChoiceChanged()` validates the selection index and client data, restores selection on invalid input and ignores an already active loaded locale. It attempts `loadLanguage()` on the shared manager. On failure it synchronizes selection and displays a localized error message with an explicitly translated OK label. On success it updates the Options dialog and parent frame, then saves `locale_identifier` through SPE. A persistence failure displays a localized error but does not undo successful language activation.

```mermaid
sequenceDiagram
    participant U as User
    participant O as Options dialog
    participant D as DLE
    participant F as Main frame
    participant S as SPE
    U->>O: Select locale
    O->>D: loadLanguage(locale)
    alt Activation fails
        O->>O: Restore active selection and show error
    else Activation succeeds
        O->>O: UpdateLocalization()
        O->>F: UpdateLocalization()
        F->>F: Request drawing panel repaint
        O->>S: saveSetting(locale_identifier)
        opt Save fails
            O->>O: Show persistence error; retain active locale
        end
    end
```

### 5.3. Localization and layout synchronization

`UpdateLocalization()` uses `wxWindowUpdateLocker` to reduce flicker, updates the title when localized, notebook labels, all page-specific labels, choice strings and OK label, synchronizes language selection and updates layout. The Ruler page delegates file picker localization to `CFilePickerCtrl`. Calibration labels use translated format strings with current numeric PPI values. Existing choice items are updated rather than recreated for background and calibration unit choices.

`UpdateLocalizationLayout()` recursively visits child windows first, invalidates cached best sizes, applies sizer size hints and lays out each window with a sizer. It retains the previous dialog dimensions unless the new minimum size requires growth, then lays out and refreshes the dialog. This is a layout update, not a reconstruction of the configuration controls.

## 6. Length and information dialogs

| Dialog | Controls | Acceptance and lifetime |
|---|---|---|
| CNewRulerLengthDialog | Localized prompt, wxSpinCtrl, localized OK button | OK calls frame ChangeRulerLength and ends with wxID_OK; frame saves settings. Close returns wxID_CANCEL. |
| CAboutDialog | About.png header, localized version and copyright, License and Close buttons | License opens nested modal dialog; Close button uses wxID_OK, window close ends with wxID_CANCEL. |
| CLicenseDialog | Read-only multiline wxRichTextCtrl and localized Close button | Text comes from dialog.license.content; window close returns wxID_CANCEL. |

The length dialog initializes the numeric field from current frame length, with minimum from the frame and maximum 2000. The dialog initially sets a 400 × 200 client size and uses `SetSizerAndFit()`. The maximum is a dialog constraint, not a global ruler length limit.

About uses the shared language manager and the version macro `WR_VERSION`. The header image is an external PNG resource; its loading contract is specified in WR-TEC-002. The license dialog initially sets a 450 × 300 client size, creates a 450 × 200 rich text control with `wxRE_MULTILINE | wxRE_READONLY` and fits the vertical sizer. It does not read the repository LICENSE file at display time. These dialogs translate their content during construction; the inspected implementation does not provide a separate live localization update method for them. Reopening constructs content from the then-active language.

## 7. Native dialog localization scope

| Surface | Application-controlled localization | Framework/OS boundary |
|---|---|---|
| Context menu | Labels and mnemonics from DLE | Native menu rendering and keyboard behavior |
| Options and information dialogs | Titles, labels, choices, text | Standard control rendering |
| Extended File Picker | Browse label and file dialog message at creation | Native file dialog internals and default wildcard presentation |
| wxColourPickerCtrl | Surrounding labels | Native color selection dialog, not DLE-managed |
| Exit confirmation | Message, title, explicit Yes/No labels | Native message dialog rendering |
| Language activation/persistence errors | Message, title, explicit OK label | Native message dialog rendering |

The Extended File Picker is not a replacement file dialog. Its internal button refreshes the message before delegating dialog creation to wxWidgets. Native color selection remains deliberately outside DLE scope. The implementation does not guarantee translation of operating-system-owned strings or controls. See WR-TEC-010 for the picker contract.

## 8. Resource ownership and failure handling

The frame creates its drawing panel as a child and assigns it to a sizer. Modal dialogs are allocated on demand and explicitly deleted after their modal interaction; the frame destructor also checks retained dialog pointers. About creates and deletes its nested License dialog. The dialog destructors explicitly delete selected child controls; other child windows and sizers rely on wxWidgets ownership. These are descriptions of the observed implementation, not proof of leak-free execution.

The language wrapper holds a non-owning reference to the shared language manager. Options also holds references to the shared language and settings managers. Those managers must outlive the GUI objects using them. The file picker transfers temporary unique ownership of its internal button to the wxWidgets hierarchy after successful creation (WR-TEC-010).

| Failure | Observed handling |
|---|---|
| Options construction runtime_error | Frame logs and does not show the dialog. |
| Invalid language selection or client data | Restore selection; missing client data is logged. |
| Language activation failure | Restore selection and display localized error. |
| Locale persistence failure | Display localized error; keep active language. |
| Background image preparation failure | Log error; continue applying remaining options. |
| Grouped settings save failure | Frame logs error; no GUI rollback. |

## 9. Implementation constraints

- GUI configuration is not a fully transactional edit model; immediate mutations are distinct from modal acceptance.
- Calibration uses display index zero and lacks a positive PPI guard in its adjustment handlers.
- Native color dialog strings are outside DLE control; file dialog localization is partial by design.
- The image picker uses the inherited default wildcard in Options; image decoding and validation are separate responsibilities.
- Layout growth is implemented, but clipping, platform-specific rendering and event propagation require runtime verification.
- The current specification does not claim that a persistent toolbar or menu bar exists.
- No new settings keys, translation keys or architecture decisions are introduced.

## 10. Candidate verification scenarios

These are proposed tests, not executed results. Use an isolated test configuration when exercising persistence failures or immediate state changes.

| ID | Scenario | Expected observation |
|---|---|---|
| GUI-01 | Open context menu in each orientation | Corresponding position radio item is checked. |
| GUI-02 | Change measurement unit and reopen menu | Current unit radio item is checked. |
| GUI-03 | Toggle always-on-top | Menu check reflects current frame state. |
| GUI-04 | Open Options on Windows | Four notebook pages are present. |
| GUI-05 | Select each background mode | Only matching background controls are enabled. |
| GUI-06 | Toggle transparency | Value controls follow checkbox state. |
| GUI-07 | Change appearance and accept | Frame receives values, saves and refreshes. |
| GUI-08 | Change appearance and close without OK | Deferred appearance values are not applied. |
| GUI-09 | Change calibration by one step | Only selected axis changes; labels and preview update. |
| GUI-10 | Toggle snapping and cancel | Immediate flag mutation is retained; deferred distance is not applied. |
| GUI-11 | Switch locale while Options is open | Labels, choice strings, picker label and layout update; selected locale matches active locale. |
| GUI-12 | Open context menu after locale change | Menu labels use active locale. |
| GUI-13 | Simulate language activation failure | Selection returns to active locale and error appears. |
| GUI-14 | Simulate locale save failure | Error appears; newly active language remains. |
| GUI-15 | Open file picker after locale change | Application-controlled message uses current locale. |
| GUI-16 | Open native color picker | OS/framework localization remains independent of DLE. |
| GUI-17 | Accept valid new ruler length | Frame length changes and grouped save is requested. |
| GUI-18 | Cancel length dialog | No length change through the OK handler. |
| GUI-19 | Open About and License after locale change | Localized text and version information are displayed; license is read-only. |
| GUI-20 | Repeatedly open and close dialogs | Verify no stale pointers, crashes or unexpected resource growth. |
| GUI-21 | Use a language with longer labels | Verify layout expansion and usable controls. |
| GUI-22 | Close main frame and decline confirmation | Vetoable close is canceled. |

## 11. Source references and maintenance

All paths below refer to the pinned source baseline, not a moving branch. Review this specification when command IDs, dialog controls, localization update order, modal acceptance behavior, resource ownership or settings integration changes.

| Source | Relevant implementation |
|---|---|
| [CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CMainFrame.cpp) | Event table, control creation, modal handlers, localization, grouped settings and close handling. |
| [CDrawPanel.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CDrawPanel.cpp) | Context menu, paint and mouse event routing. |
| [COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/COptionsDialog.cpp) | Notebook controls, localization, layout, configuration and event handlers. |
| [CNewRulerLengthDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CNewRulerLengthDialog.cpp) | Numeric control and modal result. |
| [CAboutDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CAboutDialog.cpp) | Application information and nested license dialog. |
| [CLicenseDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CLicenseDialog.cpp) | Localized read-only license text. |

Coverage of all six primary gap requirements was approved by the project owner on 2026-12-20. Runtime verification remains a separate QA activity.
