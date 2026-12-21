# Coding Style Guide

| Property | Value |
|---|---|
| Document ID | WR-DEV-004 |
| Document version | 0.2 |
| Category | DEV — Developer Documentation |
| Target audiences | DEV, CON, MNT |
| Status | Approved |
| Priority | Not assigned |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and Scope

These conventions govern project-owned C++ code in WinRuler. They support consistent, maintainable contributions without requiring unrelated changes to legacy implementations. Preferences for new or intentionally reformatted code do not imply that every existing file already complies.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Primary source: `Documentation/Development/coding-style.md` on remote `develop`, Git blob `d36e38ce3f9acd8fbd5a333ef102649fabf18fb0`.
- Historical source: `Documentation/Coding Style.txt` on remote `main`, Git blob `f55010f1ad24e9a20f3b2798bd92e429e748e8ca`.
- Owner decisions: American English, removal of the fixed 80-character line limit, and Context-Based Naming Convention (2026-12-20).
- Assessment: document comparison and editorial migration; no new source-wide compliance audit or build. The source blobs identify the inspected documents, not a newly verified branch-head commit.

## 2. Language and Source Files

- Implement application logic in C++ and the GUI with wxWidgets.
- Use `.h` for declarations and `.cpp` for definitions; normally keep one principal class in a matching file pair.
- Use American English for project-owned identifiers, comments, documentation and commit messages. Preserve external API names and locale-specific translated content.
- Encode source files in UTF-8.

### Existing encoding deviations

The UTF-8 rule is normative for new and intentionally modified source. At the review baseline, 17 of 29 first-party C++ source/header files contain non-UTF-8 bytes (notably the copyright character). Existing files are not normalized by this documentation change. Convert them deliberately in a separate source change, verify the decoded content and build with the intended compiler settings. Resource scripts may have a separate tool-required encoding; the VS18 resource script is UTF-16LE with a BOM. Do not apply a blanket transcoding operation to binary resources or language databases.

## 3. Copyright and License Header

Place the project copyright and MIT license notice before guards or includes in each project-owned C++ source and header file. Update the year range when appropriate.

```cpp
/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/
```

The full license is in [LICENSE](../../LICENSE).

## 4. Header File Organization

Order the file as follows: license notice, include guard, required standard or third-party headers, project headers, WinRuler namespace, documented declarations, namespace closing comment, and guard closing comment.

New guards use an uppercase filename-derived identifier with the `WINRULER_` prefix. Legacy guards such as `_CABOUTDIALOG_H_` use reserved C++ identifiers and are not the preferred form.

```cpp
#ifndef WINRULER_EXAMPLE_H
#define WINRULER_EXAMPLE_H

namespace WinRuler
{
    class CExample;
} // end namespace WinRuler

#endif // WINRULER_EXAMPLE_H
```

Include only necessary dependencies. Forward-declare types where their complete definitions are unnecessary.

## 5. Implementation File Organization

After the license notice, include the matching header first, followed by additional dependencies. Place necessary file-local definitions before the namespace, then any static event table, constructors and destructors, initialization and control creation, layout, and other method definitions and event handlers. Close the namespace with its identifying comment. Prefer scoped constants over unnecessary macros.

## 6. Namespaces

Keep project-owned application classes and functions in `WinRuler`. Use Allman braces and the closing comment illustrated in Section 4. Avoid global using-directives in headers.

## 7. Identifier Naming

Use descriptive names and apply the Context-Based Naming Convention approved by the project owner.

| Element | Convention | Example |
|---|---|---|
| Class | C + PascalCase | `CAboutDialog` |
| GUI method | PascalCase | `CreateControls` |
| Event handler | On + PascalCase | `OnClose` |
| Application subsystem method | lowerCamelCase | `loadLanguage` |
| Subsystem accessor | lowerCamelCase | `getLanguageManager` |
| Method parameter | PascalCase | `Parent` |
| Private member | m_ + descriptive name | `m_pCloseButton` |
| Pointer member | m_p + PascalCase | `m_pLicenseDialog` |
| Local pointer | p + PascalCase | `pMainSizer` |
| Compile-time constant | Descriptive uppercase or project-consistent name | `ID_LICENSE_BUTTON` |
| Namespace | PascalCase | `WinRuler` |
| File pair | Match principal class | `CAboutDialog.h`, `CAboutDialog.cpp` |

### 7.1. Context-Based Naming Convention

GUI methods and event handlers retain PascalCase. Methods belonging to application subsystems such as the Dynamic Localization Engine (DLE) and Settings Persistence Engine (SPE) use lowerCamelCase. For example, GUI methods include `CreateControls`, `SetupSizers` and `UpdateLocalization`; subsystem methods include `loadLanguage`, `saveSetting` and `getCurrentLocaleIdentifier`. These names illustrate conventions, not complete signatures.

Overrides retain the spelling required by the base-class contract. Existing deviations do not require a repository-wide rename. The approved decision concerns GUI and subsystem methods; it does not establish a new naming rule for unrelated free functions or types. Prefer meaningful pointer names to numbered placeholders.

## 8. Indentation, Braces, and Whitespace

- Indent new or intentionally reformatted code by four spaces per level. Do not mix tabs and spaces within a file.
- Use Allman braces for namespaces, classes, methods and control flow, with closing braces on separate lines.
- Separate binary operators and comma-delimited items with appropriate spaces; use blank lines between methods and logical sections.
- There is no fixed 80-character line limit. Wrap declarations and parameter lists when readability benefits, not merely to satisfy that former limit.
- Terminate statements and class declarations correctly; keep event-table indentation consistent.
- Normalize legacy tab indentation when intentionally reformatting rather than mixing indentation styles.

## 9. Class Declarations and Access Sections

Document each class before its declaration. Group public constructors and methods before private handlers and members, use explicit access labels, and separate logical groups with blank lines. Include the event-table declaration macro where a static event table is used. Keep inheritance formatting consistent; multiline base lists are acceptable.

## 10. Comments and Doxygen Documentation

Write comments in American English. Describe intent and non-obvious behavior rather than restating operations. Use Doxygen block comments for classes, constructors, methods and significant public declarations; retain backslash commands such as `\param`. Use `//` for implementation notes and `//!` for concise member descriptions. Keep comments synchronized with changes in behavior and parameters.

## 11. Constructors and Initialization

Initialize base classes using initializer lists and initialize all members before use. Prefer member initializer lists or in-class initialization for simple new state. Use `nullptr` instead of `NULL`. Where the established GUI pattern is useful, separate state initialization (`Init`), widget creation (`CreateControls`) and layout (`SetupSizers`). Do not leave member pointers uninitialized.

## 12. wxWidgets Event Handling

Keep handlers in the GUI class responsible for the event. Use the `On` prefix and compatible wxWidgets event types. Static event tables remain acceptable; place their begin/end macros near the beginning of the implementation inside the namespace. Use `WXUNUSED` or an unnamed parameter for intentionally unused arguments when compatible with the declaration. Call `Event.Skip()` only when normal further event processing is intended.

## 13. wxWidgets Ownership and Memory Management

Respect parent-child window ownership. Avoid indiscriminate manual deletion of child controls and double deletion. Use `wxDELETE` only where ownership and lifecycle justify it. Prefer automatic storage for temporary modal dialogs where supported and RAII or standard smart pointers for resources not owned by wxWidgets. Retain pointers to temporary dialogs only when their lifetime requires it.

## 14. GUI Construction and Layout

When using the established GUI pattern, create widgets in `CreateControls` and configure and attach sizers in `SetupSizers`. Prefer sizer-based layouts to fixed positions, use `wxSizerFlags` and layout constants consistently, and avoid unexplained fixed sizes and spacers where flexible layout is practical. Keep application-controlled user-visible strings ready for localization. See [GUI components](../Technical/gui-components-technical-specification.md) and [DLE](../Technical/dle-technical-specification.md) for implemented behavior and localization boundaries.

## 15. Constants, Macros, and Types

Use wxWidgets types when required by its APIs, including `wxString`, `wxPoint`, `wxSize`, `wxWindowID` and event types. Prefer scoped or `constexpr` constants for new application values. Reserve macros for guards, platform configuration and required framework mechanisms. Use `nullptr` for null pointers and name meaningful dimensions and identifiers rather than introducing magic numbers.

## 16. Error Handling and Resource Safety

Check operations that may fail, including image loading, file access, database access and acquisition of external resources. Report failures consistently through the project's logging and user-facing error conventions. Do not silently discard failures affecting functionality. Release temporary resources on all exit paths.

## 17. Consistency and Code Review

Before submitting changes, check:

- [ ] Identifiers follow the applicable naming convention.
- [ ] License notices and include guards are correct.
- [ ] Header dependencies are necessary.
- [ ] Indentation, braces and spacing are consistent.
- [ ] Public methods and non-obvious behavior are documented in English.
- [ ] Members are initialized and ownership is clear.
- [ ] GUI ownership and layout follow wxWidgets conventions.
- [ ] Unnecessary magic numbers, macros and redundant comments are absent.
- [ ] Code builds in relevant supported configurations.

Keep legacy modifications focused. Avoid combining unrelated formatting changes with functional fixes unless style cleanup is explicitly within scope. This checklist describes review expectations, not completed verification results.

## 18. Logging and Diagnostic Messages

Guard developer-only diagnostics with `#ifdef _DEBUG` and `#endif`, including applicable `wxLogDebug`, `wxLogInfo`, `wxLogMessage` and `wxLogVerbose` calls. Release builds must not expose routine internal execution, initialization, configuration or database diagnostics. Evaluate warnings individually for user relevance. Keep errors and essential user-facing notifications available in both configurations, localizing them through DLE when applicable. Logging must not contain side effects or operations required for correct execution; functional behavior must remain consistent regardless of diagnostic logging.

```cpp
#ifdef _DEBUG
    wxLogDebug("Component initialized successfully.");
#endif
```

Related governance: [Documentation Standards and Governance](../Governance/documentation-standard.md).

## Documentation review record

Revision 0.2 (2026-12-21): Documentation consistency review against the pinned develop revision; Distinguished approved UTF-8 rule from 17 actual non-UTF-8 source/header files and UTF-16 Windows RC. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.
