# Translation Key Registry

| Property | Value |
|---|---|
| Document ID | WR-TEC-005 |
| Document version | 0.2 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, CON, QAE |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This registry enumerates the translation identifiers stored in the WinRuler language packages, records their functional meaning and source consumers, and compares the database key sets with the actual Dynamic Localization Engine (DLE) lookup sites. It is an inventory of identifiers, not a second repository of localized text. The SQLite packages remain the source of the translations.

The registry covers the packaged locales and the first-party C++ source at the pinned revision. Native dialog internals, toolkit-provided text, untranslated hard-coded text, application settings identifiers and hypothetical future keys are not registry entries.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`, Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Consistency review: compared the current source with the preceding source baseline and verified that all three language database blobs and the set of direct and indirect translation identifiers are unchanged after [efb8bcf](https://github.com/dompiotr85/WinRuler/commit/efb8bcf5cf1b47e5669c9632e64c5ae359eee2b8). The registry updates affected source locations; the package and key inventory is unchanged.
- Method: static inspection of all 29 first-party `Source/*.cpp` and `Source/*.h` files in the tree, direct literal lookup extraction, inspection of indirect parameter forwarding, and read-only SQLite queries against all three package blobs. Source and database bytes were verified against the tree blob hashes. No application execution, build, user-local repository inspection or database modification was performed.

## 2. Identifier and lookup contract

A translation key (called `TranslateCode` in the C++ API and `translate_code` in SQLite) is a language-independent text identifier. Its value is stored separately in each package's `translations.translation` column. Identifiers are case-sensitive; the same identifier must express the same purpose in all locales.

The current set uses lowercase ASCII dotted namespaces, with underscores joining words within a segment (for example `dialog.options.general.language.load_error.message`). All 82 keys match the observed pattern:

```regex
^[a-z][a-z0-9_]*(\.[a-z][a-z0-9_]*)+$
```

This is a description of the existing convention and a recommended consistency rule for additions, not a regex enforced by DLE. The American-English spelling in identifiers such as `centimeters` and `color` is shared across locales; localized display text may use another spelling. Do not derive identifiers from display strings or locale names.

A lookup uses `CLanguageManager::translate`, directly or through `CLanguageWrapper::translate`. It searches the active translations, then the default translations (`en_US`), then returns the original identifier. A missing key therefore does not reject the entire package; it may appear as an untranslated identifier if absent in both maps. An existing empty value does not trigger fallback. See [WR-TEC-004](language-database-specification.md) for database contracts and [WR-ARC-003](../Architecture/dle-architecture.md) for architecture.

## 3. Registry summary

| Namespace | Purpose | Packaged keys | Direct | Indirect | No observed reference |
|---|---|---:|---:|---:|---:|
| `common` | Reusable controls, choices and unit labels/symbols | 17 | 15 | 1 | 1 |
| `dialog` | Dialog-specific captions, labels, prompts and content | 46 | 45 | 1 | 0 |
| `error` | Application/ruler/settings error messages | 5 | 5 | 0 | 0 |
| `menu` | Ruler context menu actions | 14 | 14 | 0 | 0 |
| **Total** | | **82** | **79** | **2** | **1** |

Status in this registry refers to observed source usage, not the Document Lifecycle Model:

- **Direct:** a literal passed to a `translate("…")` call.
- **Indirect:** a literal passed through an intermediate constructor and subsequently used in a translation lookup.
- **Unreferenced:** a packaged identifier with no matching source reference at this baseline. This is not a deletion decision.

All listed keys occur once per package. Source locations below are `Source/`-relative and use line numbers from the pinned revision, not stable line numbers across later commits. The consumer column identifies the implementation owner(s) of the text at this baseline, not a separate responsibility assignment.

## 4. Complete translation key inventory

### 4.1. Common translations

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `common.background.gradient` | Gradient background choice | `COptionsDialog.cpp:262` | Direct |
| `common.background.image` | Image background choice | `COptionsDialog.cpp:263` | Direct |
| `common.background.solid` | Solid background choice | `COptionsDialog.cpp:261` | Direct |
| `common.button.browse` | Open background-image selection dialog | `COptionsDialog.cpp:676` → `CFilePickerCtrl` → `CFilePickerButton` | Indirect |
| `common.button.cancel` | Generic cancel action (no observed consumer) | None observed | Unreferenced |
| `common.button.close` | Close an informational dialog | `CAboutDialog.cpp:89`; `CLicenseDialog.cpp:65` | Direct |
| `common.button.decrease` | Decrease horizontal or vertical calibration value | `COptionsDialog.cpp:328` | Direct |
| `common.button.increase` | Increase horizontal or vertical calibration value | `COptionsDialog.cpp:327` | Direct |
| `common.button.no` | Negative response to exit confirmation | `CMainFrame.cpp:493` | Direct |
| `common.button.ok` | Accept or acknowledge a dialog | `CNewRulerLengthDialog.cpp:75`; `COptionsDialog.cpp:189, 1177, 1213` | Direct |
| `common.button.yes` | Affirmative response to exit confirmation | `CMainFrame.cpp:493` | Direct |
| `common.unit.centimeters` | Centimeter calibration unit name | `COptionsDialog.cpp:320` | Direct |
| `common.unit.centimeters.symbol` | Centimeter abbreviation rendered by the ruler | `CDrawPanel.cpp:186` | Direct |
| `common.unit.inches` | Inch calibration unit name | `COptionsDialog.cpp:321` | Direct |
| `common.unit.inches.symbol` | Inch abbreviation rendered by the ruler | `CDrawPanel.cpp:187` | Direct |
| `common.unit.picas.symbol` | Pica abbreviation rendered by the ruler | `CDrawPanel.cpp:188` | Direct |
| `common.unit.pixels.symbol` | Pixel abbreviation rendered by the ruler | `CDrawPanel.cpp:189` | Direct |

### 4.2. About dialog

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `dialog.about.button.license` | Open the license dialog | `CAboutDialog.cpp:86` | Direct |
| `dialog.about.copyright` | Copyright notice on the About dialog | `CAboutDialog.cpp:80` | Direct |
| `dialog.about.title` | About dialog window caption | `CAboutDialog.cpp:31` | Direct |
| `dialog.about.version` | Application version label | `CAboutDialog.cpp:79` | Direct |

### 4.3. Exit confirmation

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `dialog.exit_confirmation.message` | Prompt before application exit | `CMainFrame.cpp:490` | Direct |
| `dialog.exit_confirmation.title` | Exit confirmation window caption | `CMainFrame.cpp:490` | Direct |

### 4.4. License dialog

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `dialog.license.content` | Localized full license text displayed in the text control | `CLicenseDialog.cpp:61` | Direct |
| `dialog.license.title` | License dialog window caption | `CLicenseDialog.cpp:26` | Direct |

### 4.5. New ruler length dialog

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `dialog.new_ruler_length.prompt` | Prompt for a new ruler length in pixels | `CNewRulerLengthDialog.cpp:66` | Direct |
| `dialog.new_ruler_length.title` | Ruler length dialog window caption | `CNewRulerLengthDialog.cpp:28` | Direct |

### 4.6. Options dialog

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `dialog.options.additional_features.snap_to_edges.distance` | Screen-edge snapping distance label | `COptionsDialog.cpp:361` | Direct |
| `dialog.options.additional_features.snap_to_edges.enable` | Enable screen-edge snapping checkbox | `COptionsDialog.cpp:358` | Direct |
| `dialog.options.additional_features.snap_to_edges.title` | Screen-edge snapping group caption | `COptionsDialog.cpp:355` | Direct |
| `dialog.options.additional_features.snap_to_other_windows.distance` | Other-window snapping distance label | `COptionsDialog.cpp:370` | Direct |
| `dialog.options.additional_features.snap_to_other_windows.enable` | Enable other-window snapping checkbox | `COptionsDialog.cpp:367` | Direct |
| `dialog.options.additional_features.snap_to_other_windows.title` | Other-window snapping group caption | `COptionsDialog.cpp:364` | Direct |
| `dialog.options.calibration.horizontal_ppi` | Horizontal density readout | `COptionsDialog.cpp:348` | Direct |
| `dialog.options.calibration.info` | Explanatory calibration text | `COptionsDialog.cpp:308` | Direct |
| `dialog.options.calibration.title` | Calibration group caption | `COptionsDialog.cpp:305` | Direct |
| `dialog.options.calibration.unit` | Calibration measurement unit selector label | `COptionsDialog.cpp:314` | Direct |
| `dialog.options.calibration.vertical_ppi` | Vertical density readout | `COptionsDialog.cpp:345` | Direct |
| `dialog.options.general.language.info` | Explanation of immediate language activation | `COptionsDialog.cpp:245` | Direct |
| `dialog.options.general.language.label` | Application language selector label | `COptionsDialog.cpp:242` | Direct |
| `dialog.options.general.language.load_error.message` | Explain failed activation and preservation of the former language | `COptionsDialog.cpp:1172` | Direct |
| `dialog.options.general.language.load_error.title` | Failed language activation message caption | `COptionsDialog.cpp:1173` | Direct |
| `dialog.options.general.language.save_error.message` | Explain activation success with preference persistence failure | `COptionsDialog.cpp:1208` | Direct |
| `dialog.options.general.language.save_error.title` | Language preference persistence error caption | `COptionsDialog.cpp:1209` | Direct |
| `dialog.options.general.language.title` | Language selection group caption | `COptionsDialog.cpp:239` | Direct |
| `dialog.options.ruler.background.color` | Solid background color label | `COptionsDialog.cpp:269` | Direct |
| `dialog.options.ruler.background.gradient_colors` | Start and end gradient color label | `COptionsDialog.cpp:272` | Direct |
| `dialog.options.ruler.background.image` | Background image field label | `COptionsDialog.cpp:275` | Direct |
| `dialog.options.ruler.background.image_picker` | Background-image file selection dialog caption/message | `COptionsDialog.cpp:676` → `CFilePickerCtrl` → `CFilePickerButton` | Indirect |
| `dialog.options.ruler.background.title` | Background settings group caption | `COptionsDialog.cpp:254` | Direct |
| `dialog.options.ruler.background.type` | Background mode selector label | `COptionsDialog.cpp:257` | Direct |
| `dialog.options.ruler.scale_and_markers.first_marker_color` | First marker color label | `COptionsDialog.cpp:287` | Direct |
| `dialog.options.ruler.scale_and_markers.scale_color` | Scale color label | `COptionsDialog.cpp:284` | Direct |
| `dialog.options.ruler.scale_and_markers.second_marker_color` | Second marker color label | `COptionsDialog.cpp:290` | Direct |
| `dialog.options.ruler.scale_and_markers.title` | Scale and marker settings group caption | `COptionsDialog.cpp:281` | Direct |
| `dialog.options.ruler.special_options.title` | Special ruler settings group caption | `COptionsDialog.cpp:293` | Direct |
| `dialog.options.ruler.special_options.transparency` | Enable ruler transparency checkbox | `COptionsDialog.cpp:296` | Direct |
| `dialog.options.ruler.special_options.transparency_value` | Transparency value label | `COptionsDialog.cpp:299` | Direct |
| `dialog.options.tab.additional_features` | Windows-specific additional features notebook page | `COptionsDialog.cpp:179, 426` | Direct |
| `dialog.options.tab.calibration` | Calibration notebook page | `COptionsDialog.cpp:176, 423` | Direct |
| `dialog.options.tab.general` | General settings notebook page | `COptionsDialog.cpp:174, 421` | Direct |
| `dialog.options.tab.ruler` | Ruler settings notebook page | `COptionsDialog.cpp:175, 422` | Direct |
| `dialog.options.title` | Options dialog window caption | `COptionsDialog.cpp:52, 170` | Direct |

### 4.7. Error messages

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `error.application.icon.load` | Application icon loading failure | `CApplication.cpp:59` | Direct |
| `error.ruler.background_image.load` | Ruler background image loading failure | `CMainFrame.cpp:78`; `COptionsDialog.cpp:1049` | Direct |
| `error.ruler.background_image.not_found` | Configured background image file missing | `CMainFrame.cpp:233` | Direct |
| `error.settings.load` | Settings database read failure | `CMainFrame.cpp:630` | Direct |
| `error.settings.save` | Settings database write failure | `CMainFrame.cpp:782` | Direct |

### 4.8. Ruler context menu

| Translation key | Purpose | Consumer / source location | Usage |
|---|---|---|---|
| `menu.context.about` | Open About dialog | `CDrawPanel.cpp:108` | Direct |
| `menu.context.always_on_top` | Toggle always-on-top state | `CDrawPanel.cpp:95` | Direct |
| `menu.context.close` | Exit application | `CDrawPanel.cpp:110` | Direct |
| `menu.context.new_ruler_length` | Open new ruler length dialog | `CDrawPanel.cpp:100` | Direct |
| `menu.context.options` | Open application options | `CDrawPanel.cpp:104` | Direct |
| `menu.context.ruler_position` | Submenu for ruler scale position | `CDrawPanel.cpp:76` | Direct |
| `menu.context.ruler_position.bottom` | Position scale at bottom | `CDrawPanel.cpp:73` | Direct |
| `menu.context.ruler_position.left` | Position scale at left | `CDrawPanel.cpp:64` | Direct |
| `menu.context.ruler_position.right` | Position scale at right | `CDrawPanel.cpp:67` | Direct |
| `menu.context.ruler_position.top` | Position scale at top | `CDrawPanel.cpp:70` | Direct |
| `menu.context.unit.centimeters` | Use centimeters | `CDrawPanel.cpp:85` | Direct |
| `menu.context.unit.inches` | Use inches | `CDrawPanel.cpp:88` | Direct |
| `menu.context.unit.picas` | Use picas | `CDrawPanel.cpp:91` | Direct |
| `menu.context.unit.pixels` | Use pixels | `CDrawPanel.cpp:82` | Direct |

## 5. Special translation contracts

### 5.1. Formatted values

The following three keys are the complete set of values containing percent-format markers in the inspected databases. Each has the same placeholder signature in all three locales.

| Key | Required placeholder | Argument at the current call site |
|---|---|---|
| `dialog.about.version` | One `%s` | `wxString(WR_VERSION)` in CAboutDialog |
| `dialog.options.calibration.horizontal_ppi` | One `%d` | `g_vPixelPerInch[0].GetX()` in COptionsDialog |
| `dialog.options.calibration.vertical_ppi` | One `%d` | `g_vPixelPerInch[0].GetY()` in COptionsDialog |

These values are passed as formats to `wxString::Format`. Preserve the argument count and compatible conversion types. Use the appropriate escaping for a literal percent in a format string. Other messages passed to `wxLogError("%s", translate(...))` are data arguments, not format strings. DLE does not validate format signatures when loading packages.

### 5.2. Mnemonics and accelerators

Each package currently contains 23 keys whose values contain an unescaped ampersand mnemonic marker. The set of marked keys is identical across the three packages. Mnemonic letters may differ by language; they should be appropriate to the translated text and checked for conflicts within the actual menu or control group. An ampersand count alone does not establish that a mnemonic works in the UI.

The Close context menu entry is constructed from `menu.context.close` plus the code-owned `"\tAlt+F4"` suffix in CDrawPanel. The shortcut is not stored in the translation database. Do not duplicate the accelerator suffix in a package value. Preserve intentional mnemonic semantics; use escaped ampersands where a literal ampersand is needed in a mnemonic-aware control.

### 5.3. Indirect keys: Extended File Picker

At COptionsDialog.cpp:676, the constructor of `CFilePickerCtrl` receives `common.button.browse` and `dialog.options.ruler.background.image_picker`. The control retains the identifier values, translates the message during creation and forwards both identifiers to `CFilePickerButton` when constructing its internal picker.

The button translates its label and message during creation, refreshes the label in `UpdateLocalization` (CFilePickerButton.cpp:40), and resolves the dialog message again in `CreateDialog` (line 49). These two keys are therefore active even though they are not direct string arguments to `translate` at the options dialog call site. The native file dialog's remaining toolkit/system strings and the native `wxColourPickerCtrl` dialog are outside the DLE key inventory.

### 5.4. Conditional usage and long text

The additional-features notebook page and six snapping-related identifiers in COptionsDialog are under `WR_WINDOWS` conditional compilation. They remain part of the current package contract; static source presence does not establish runtime availability on every platform.

`dialog.license.content` contains the localized license text (including line breaks) rather than a short label. Preserve its content and formatting; the project's governing license remains the license document. Do not duplicate the full text in this registry. Calibration and language information strings are also longer explanatory values rather than identifiers for separate messages.

Unit names and ruler symbols are distinct keys. Do not replace a symbol key with a translated full unit name or infer additional unit-name keys from the existence of a symbol.

## 6. Package and source reconciliation

| Locale | Translation rows | Distinct keys | Missing used keys | Package-only keys | Empty values |
|---|---:|---:|---:|---:|---:|
| en_US | 82 | 82 | 0 | 1 | 0 |
| en_GB | 82 | 82 | 0 | 1 | 0 |
| pl_PL | 82 | 82 | 0 | 1 | 0 |
| **Total records** | **246** | **82 shared identifiers** | **0** | **1 shared identifier** | **0** |

The three key sets are identical; no active source key is missing from any of them. A total of 89 literal lookup sites resolve 79 distinct direct identifiers; the two constructor-supplied identifiers bring the distinct observed source usage to 81. These figures are distinct from the number of runtime lookup executions.

### 6.1. Unreferenced identifier

`common.button.cancel` is present in all three databases but no literal occurrence or corresponding indirect use was found in the inspected source. References to `wxID_CANCEL` represent toolkit dialog result identifiers, not DLE lookups. Keep the existing translation entry unless the project owner decides otherwise after reviewing its intended use. No implementation change is proposed by this document.

### 6.2. Scope and limitations

Static analysis establishes literal source references, observed forwarding paths, database key parity, non-empty values and the three observed formatting signatures. The read-only integrity check returned `ok` for all three database files. It does not demonstrate translation correctness, successful UI layout, collision-free mnemonics, runtime activation or platform behavior. A generic indirect translation API can accept other callers in future revisions; the analysis must be repeated after source changes.

### 6.3. Current reconciliation

At develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`, all 82 registry entries are present in each language package; all 81 identifiers observed in the first-party source are still present. The retained `common.button.cancel` is the only package-only identifier. All line references in section 4 that name a source file and explicit line number were checked against this revision and remain valid. Counts of three compatible format signatures, no empty values, and identical key sets were confirmed by read-only SQLite inspection. These observations do not establish linguistic completeness or runtime correctness.

## 7. Reproducible verification

For each package, open the SQLite database read-only and use:

```sql
SELECT translate_code FROM translations ORDER BY translate_code;

SELECT COUNT(*) AS rows,
       COUNT(DISTINCT translate_code) AS unique_keys
FROM translations;

SELECT translate_code
FROM translations
WHERE translate_code = '' OR translation = '';
```

At the pinned revision the expected results are 82 keys in identical order across packages, 82 rows and distinct keys per package, and no empty key/value rows. To compare packages, compare their complete sorted key sequences, not simply their counts. To reconcile source, inspect direct calls to `translate` and any forwarded identifier variables or constructor arguments; a literal-only scan would incorrectly omit the two picker keys. Compare the union of observed source identifiers to each package separately and review any database-only entry.

Review each format signature against the call site and each mnemonic against its actual UI context. The detailed package-development workflow and repeatable QA test procedure belong to WR-DEV-003 and WR-QAS-003 respectively.

## 8. Registry maintenance

When adding or changing localized functionality, update the source reference and its translation entries consistently. Add the identifier, purpose and consumer to this registry; preserve stable identifiers for existing semantics. Use a new identifier if the meaning changes incompatibly, and assess both former references and shipped language packages before removing a key. Maintain placeholder and mnemonic contracts across locales, and keep key sets aligned with the default package. Do not infer a key from a settings name or from another locale's display text.

Record the source revision used for each substantive registry review, reconcile source and packages, and distinguish implemented behavior from any proposed new keys. The count of 82 is a baseline observation, not an invariant imposed on future releases.

## 9. Related documentation

| Document | Relationship |
|---|---|
| [WR-ARC-003 — DLE Architecture](../Architecture/dle-architecture.md) | DLE structure and responsibilities |
| [WR-ARC-006 — GUI Architecture](../Architecture/gui-architecture.md) | GUI ownership and localization boundaries |
| [WR-TEC-004 — Language Database Specification](language-database-specification.md) | SQLite schema and validation |
| WR-TEC-003 — DLE Technical Specification | Translation resolution and loader details |
| WR-TEC-010 — Extended File Picker Technical Specification | Picker implementation details |
| WR-DEV-003 — Language Package Development Guide | Package authoring workflow |
| WR-QAS-003 — Language Package Consistency Verification | Verification strategy and evidence |

## Documentation review record

Revision 0.2 (2026-12-21): Documentation consistency review against the pinned develop revision; Removed four obsolete planned references and verified 82 registry rows, source locations and single retained unused key. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.
