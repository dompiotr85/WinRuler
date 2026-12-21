# Extended File Picker Technical Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-010 |
| Document version | 0.1 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, MNT, CON |
| Status | Published |
| Priority | P2 |
| Distribution targets | source-code |
| Last updated | 2026-12-20 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification describes the implemented Extended File Picker, its component contracts, localization, resource ownership and integration with the ruler background image settings. It covers DGR-052, DGR-053 and DGR-054. It does not specify a replacement native file dialog, a new file validation subsystem or a new persistence mechanism.

Related specifications: [GUI architecture](../Architecture/gui-architecture.md), [DLE technical specification](dle-technical-specification.md), [translation key registry](translation-key-registry.md), [application resources](application-resources.md), [settings database specification](settings-database-specification.md) and [ruler technical specification](ruler-technical-specification.md).

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Pinned remote develop commit: `1e5e9be3187b01730d30dd4526901f37bb00ed3c`.
- Git tree: `dcd0eefe666544fc514a61fd9d3644cd2e1267a9`.
- Application version: 0.2.1 (previously established baseline).
- Assessment date: 2026-12-20.
- Method: static inspection of the picker classes and language wrapper at the pinned revision, and relevant Options dialog integration. No local repository inspection, compilation or runtime tests were performed for this specification. The owner reported the subsequent local WR-TEC-008 documentation commit; it is not part of this verified remote baseline.

## 2. Component model

| Component | Responsibility |
|---|---|
| `CFilePickerCtrl` | Composite picker; creates the localized internal button and coordinates localization and layout. |
| `CFilePickerButton` | Localized button label and native dialog message. |
| `CLanguageWrapper` | Non-owning access to the shared language manager. |
| `CLanguageManager` | Translation lookup through the DLE. |
| `COptionsDialog` | Creates, localizes, enables and reads the background image picker. |
| `wxFilePickerCtrl`, `wxGenericFileButton` | Inherited picker behavior and native dialog integration. |

Both custom classes are in namespace `WinRuler`. Both use public inheritance from their respective wxWidgets class and protected inheritance from `CLanguageWrapper`. Neither implements a separate file selection dialog.

```mermaid
classDiagram
    wxFilePickerCtrl <|-- CFilePickerCtrl
    wxGenericFileButton <|-- CFilePickerButton
    CLanguageWrapper <|-- CFilePickerCtrl
    CLanguageWrapper <|-- CFilePickerButton
    CFilePickerCtrl --> CFilePickerButton : non-owning pointer
    CLanguageWrapper --> CLanguageManager : non-owning const reference
    COptionsDialog --> CFilePickerCtrl : background image picker
```

## 3. CFilePickerButton contract

### 3.1 Construction and state

The constructor receives `const CLanguageManager&`, `const wxString& LabelTranslateCode` and `const wxString& MessageTranslateCode`. It default-constructs `wxGenericFileButton`, initializes the wrapper and copies both translation codes into immutable `const wxString` members (`m_LabelTranslateCode`, `m_MessageTranslateCode`). Construction does not create the window.

### 3.2 Create

`bool Create(wxWindow* Parent, wxWindowID Id, const wxString& Path, const wxString& Wildcard, const wxPoint& Pos, const wxSize& Size, long Style, const wxValidator& Validator, const wxString& Name)` delegates to `wxGenericFileButton::Create`. The label and dialog message are translated at this point; all other supplied arguments are forwarded. The base creation result is returned unchanged.

| Argument | Default |
|---|---|
| Id | `wxID_ANY` |
| Path | `wxEmptyString` |
| Wildcard | `wxASCII_STR(wxFileSelectorDefaultWildcardStr)` |
| Pos / Size | `wxDefaultPosition` / `wxDefaultSize` |
| Style | `wxFILEBTN_DEFAULT_STYLE` |
| Validator | `wxDefaultValidator` |
| Name | `wxASCII_STR(wxFilePickerWidgetNameStr)` |

### 3.3 UpdateLocalization

`void UpdateLocalization()` translates the label again, calls `SetLabel()` and invalidates the cached best size using `InvalidateBestSize()`. It does not recreate the button, replace the path or explicitly open a dialog.

### 3.4 CreateDialog

`wxDialog* CreateDialog() override` updates the inherited `m_message` with `translate(m_MessageTranslateCode)` immediately before delegating to `wxGenericFileButton::CreateDialog()`. The returned dialog pointer is forwarded. Dialog creation and subsequent lifecycle remain within the inherited picker implementation; the custom override does not delete the dialog or implement a modal event loop.

## 4. CFilePickerCtrl contract

### 4.1 Construction and state

The constructor accepts the same manager reference and two translation codes. It default-constructs `wxFilePickerCtrl`, initializes the wrapper and stores immutable copies of the codes. `m_pFilePickerButton` is initialized to `nullptr` and is explicitly documented as non-owning.

### 4.2 Create

The public `Create` method returns `wxFilePickerCtrl::Create(Parent, Id, Path, translate(m_MessageTranslateCode), Wildcard, Pos, Size, Style, Validator, Name)`. Parent and Id are required. The defaults match the button contract except that the style is `wxFLP_DEFAULT_STYLE` and the name is `wxASCII_STR(wxFilePickerCtrlNameStr)`.

### 4.3 CreatePicker override

The protected factory override returns `wxFileDirPickerWidgetBase*`. Its `Message` argument is intentionally unused (`WXUNUSED`); the custom button receives the original translation codes, not a frozen translated string. The implementation:

1. Constructs a `CFilePickerButton` with `std::make_unique`, the shared language manager and both codes.
2. Calls the button's `Create` with the supplied parent, `wxID_ANY`, initial path, wildcard, default position and size, and `GetPickerStyle(GetWindowStyle())`.
3. Returns `nullptr` if creation fails. The temporary unique pointer is not released on this path.
4. On success, releases the temporary pointer into `m_pFilePickerButton`, transferring ownership to the wxWidgets window hierarchy.
5. Returns the internal picker interface.

The override does not independently reinterpret picker style flags. It uses the inherited style conversion. The button validator and name use their own defaults at this call site.

### 4.4 UpdateLocalization

The method returns immediately if the internal button pointer is null. Otherwise it calls the button's `UpdateLocalization()`, invalidates the composite control's best size and invokes `Layout()`. The method does not assign a new selected path or recreate either window.

## 5. Dynamic Localization Engine integration

The wrapper stores a non-owning const reference to `CLanguageManager`; `translate()` forwards to the manager and `getLanguageManager()` returns that reference. The manager must outlive both picker wrappers. Translation fallback is owned by the DLE; the wrapper contract specifies returning the code when a translation is unavailable.

| Translation code | Use in Options dialog |
|---|---|
| `common.button.browse` | Internal picker button label |
| `dialog.options.ruler.background.image_picker` | Native file dialog message/title |
| `dialog.options.ruler.background.image` | Separate background image field label, owned by Options dialog |
| `error.ruler.background_image.load` | Error logged when preparing the selected background image fails |

The composite creation and button creation both resolve the dialog message. The button label is refreshed explicitly during Options dialog localization. The dialog message is resolved again on every `CreateDialog()` invocation, so subsequent dialogs use the active language rather than the language at initial control creation. No custom subscription or language-change event handler is implemented in either picker class. The caller must invoke `UpdateLocalization()` for visible label refresh.

```mermaid
sequenceDiagram
    participant O as COptionsDialog
    participant C as CFilePickerCtrl
    participant B as CFilePickerButton
    participant L as CLanguageManager
    O->>C: UpdateLocalization()
    C->>B: UpdateLocalization()
    B->>L: translate(label code)
    B->>B: SetLabel / InvalidateBestSize
    C->>C: InvalidateBestSize / Layout
    Note over B,L: On a subsequent file dialog creation
    B->>L: translate(message code)
    B->>B: Set m_message / base CreateDialog
```

The native dialog's operating-system-provided controls and strings are not independently translated by this extension. No guarantee is made about changing the language of an already open dialog or about platform-specific rendering of its title.

## 6. File selection and event behavior

The extension forwards initial path, wildcard and style to the wxWidgets implementation. It does not implement a custom file selection event, custom text-entry synchronization, custom path normalization or file-content validation. Inherited picker behavior is responsible for selection and the selected filename interface. Exact native dialog behavior and event delivery are dependent on wxWidgets and the platform; they are not independently runtime-verified here.

The Options dialog creates the picker with the current `m_sRulerBackgroundImagePath` and does not provide an explicit wildcard or style. Consequently the declared defaults apply; the picker itself does not impose a PNG-only wildcard. The background loader, not the picker, is responsible for the image preparation contract.

## 7. Options dialog integration

The background image field is created within `m_pBackgroundStaticBox`. The Options dialog allocates `CFilePickerCtrl` with the shared manager and the two translation codes above. It invokes `Create(m_pBackgroundStaticBox, wxID_ANY, pMainFrame->m_sRulerBackgroundImagePath)`. On creation failure it calls `wxDELETE(m_pBackgroundImagePicker)`. The field and picker are added to the background box sizer.

During localization the separate field label is translated and the picker receives `UpdateLocalization()`. The background mode determines whether both the label and picker are enabled: solid and gradient disable them; image enables them. The corresponding mode-change branches repeat this enable/disable behavior.

When Options settings are applied, the selected full path is read through `m_pBackgroundImagePicker->GetFileName().GetFullPath()` and assigned to `m_sRulerBackgroundImagePath`. If the selected mode is `btImage`, the main frame attempts `LoadAndPrepareRulerBackgroundImage()`. Failure logs the localized background image load error. The picker does not perform that load, roll back the assigned path or persist settings independently. The SPE owns persistence of `ruler_background_image_path`; the application resources specification owns the PNG preparation contract.

## 8. Resource ownership and failure handling

| Resource | Ownership / lifetime |
|---|---|
| Shared language manager | External application ownership; referenced, never deleted by picker wrappers. |
| Translation codes | Immutable value members in each picker class. |
| Composite picker | Created by Options dialog with the background static box as parent; Options cleanup explicitly uses `wxDELETE`. |
| Internal button before successful creation | Temporary `std::unique_ptr<CFilePickerButton>`. |
| Internal button after successful creation | wxWidgets window hierarchy; stored raw pointer is non-owning. |
| Native dialog | Creation delegated to inherited implementation; no custom ownership transfer or deletion in the override. |

The temporary unique pointer provides cleanup on the internal creation failure path. The composite factory returns null in that case; public `Create` returns the inherited creation result. No separate picker error dialog or retry mechanism is implemented. `UpdateLocalization()` tolerates an absent internal button. The Options dialog's explicit cleanup and parent-child ownership must remain compatible; the custom control must not separately delete the released internal button. No repeated-create or externally destroyed child recovery contract is implemented.

## 9. Implementation constraints

- The extension localizes the application-supplied label and dialog message, not every native dialog string.
- Visible label refresh depends on explicit caller coordination; message refresh occurs at dialog creation.
- The inherited default wildcard is not an image format validation policy.
- No custom file picker event propagation or direct SPE integration is implemented.
- The shared language manager and internal child must remain valid while referenced.
- Platform-specific native behavior, layout under long translations, and failure paths require runtime verification. This document does not claim that such tests have been executed.

## 10. Candidate verification scenarios

All scenarios below are proposed, not executed as part of this assessment.

| ID | Scenario | Expected observation |
|---|---|---|
| FPK-01 | Create picker with existing background path | Initial selected path reflects supplied value. |
| FPK-02 | Create with empty path | No application-defined replacement path is injected. |
| FPK-03 | Open picker in each supported language | Application-supplied button label and dialog message use active translations. |
| FPK-04 | Change language with Options open | Button label refreshes without recreating the picker. |
| FPK-05 | Open dialog after language change | Message is resolved using the new active language. |
| FPK-06 | Change language with a selected path | Localization refresh does not reset the path. |
| FPK-07 | Select file and accept Options | Full selected path is assigned to main frame state. |
| FPK-08 | Cancel native dialog | Inherited cancellation behavior does not commit a new selection. |
| FPK-09 | Switch solid, gradient and image modes | Field and picker enabled only in image mode. |
| FPK-10 | Select unsupported or invalid image | Picker selection is distinct from image preparation; observe loader error handling. |
| FPK-11 | Simulate internal button creation failure | Factory returns null and temporary ownership is cleaned up. |
| FPK-12 | Refresh localization with null internal button | Method returns without dereferencing null. |
| FPK-13 | Repeatedly open and close Options | No leaked or doubly destroyed picker children under diagnostic tooling. |
| FPK-14 | Use long translated button label | Best-size invalidation and layout accommodate label; inspect clipping. |
| FPK-15 | Restart after saving background settings | Verify persisted path restoration through SPE separately from picker behavior. |

## 11. Source references and maintenance

All references below point to the pinned source revision.

- [CFilePickerButton.h](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CFilePickerButton.h) and [CFilePickerButton.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CFilePickerButton.cpp): button API, label refresh and dialog creation.
- [CFilePickerCtrl.h](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CFilePickerCtrl.h) and [CFilePickerCtrl.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CFilePickerCtrl.cpp): composite API, factory and ownership.
- [CLanguageWrapper.h](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CLanguageWrapper.h) and [CLanguageWrapper.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CLanguageWrapper.cpp): shared manager reference and translation delegation.
- [COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/COptionsDialog.cpp): integration, localization, enable state and path extraction.

Review this specification when picker APIs, creation or ownership, translation codes, localization refresh, wxWidgets integration, or background path handling change. Update related specifications only where their own contracts change. Do not mark the candidate scenarios as passed without recorded verification evidence.
