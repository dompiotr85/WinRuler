# Language Package Development Guide

| Property | Value |
|---|---|
| Document ID | WR-DEV-003 |
| Document version | 0.1 |
| Category | DEV — Developer Documentation |
| Target audiences | DEV, CON, QAE |
| Status | Published |
| Priority | P1 — High |
| Distribution targets | source-code |
| Last updated | 2026-12-20 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This guide describes how to create, translate, update and integrate WinRuler language packages for the Dynamic Localization Engine (DLE). It is intended for developers and translation contributors. The [Language Database Specification](../Technical/language-database-specification.md) owns the database schema and loader contracts; the [Translation Key Registry](../Technical/translation-key-registry.md) owns key identities and format signatures. Formal consistency verification belongs to WR-QAS-003. The six approved development policies below govern contributor work. This document was approved by the project owner on 2026-12-20; its procedures are not evidence of executed application tests.

## 2. Prepare the development environment

Follow the [Development Guide](development-guide.md) to obtain the `develop` branch and prepare a runnable application. Use a compatible SQLite editor, shell or script capable of reading and writing UTF-8 text. Work on a separate copy of the package outside the discovered `Languages/` directory, retain the original in Git, and close WinRuler before replacing a package. Do not edit the SPE settings database (`WinRuler.db`) as a language package.

### 2.1. Language Package Development Tools

WinRuler adopts Recommended Tools with Tool Independence. The following tools are recommended, not mandatory dependencies:

| Tool | Role |
|---|---|
| [DB Browser for SQLite](https://sqlitebrowser.org/) | Recommended primary GUI tool |
| [SQLiteStudio](https://sqlitestudio.pl/) | Recommended alternative GUI tool |
| [SQLite Command-Line Shell](https://www.sqlite.org/cli.html) | Recommended command-line tool |
| [Python sqlite3](https://docs.python.org/3/library/sqlite3.html) | Optional automation tool |

Other compatible tools are permitted. No specific tool version or custom WinRuler editor is required. The chosen tool and workflow must collectively satisfy these compatibility requirements:

- SQLite database format compatibility and compatibility with the SQLite version used by WinRuler (see the [Third-Party Dependency and Build Guide](third-party-build-guide.md)).
- Language database schema preservation and UTF-8 text preservation.
- Translation key integrity, metadata integrity and format specifier preservation.
- Transaction support and standalone database file generation.

These requirements need not all be automatically enforced by the editor; contributor inspection and formal verification complement tool capabilities.

## 3. Choose a locale and reference package

WinRuler adopts Default Language Package as Reference. `Languages/en_US.db` is the official Reference Language Package, English (United States), as well as the runtime default and fallback package. It provides the complete reference key set and source-language values for the corresponding source revision. The C++ source determines actual lookup requirements and formatting arguments; WR-TEC-004 defines the database contract; WR-TEC-005 documents key identities and contracts. Each locale owns its localized values. Resolve discrepancies between these sources rather than blindly copying the reference. Formal verification belongs to WR-QAS-003. The default package must remain available and loadable even when another locale is selected. Choose a filename of the form `ll_CC.db`, with two lowercase ASCII language letters, an underscore and two uppercase ASCII country letters. The extension is lowercase `db`. The locale stored in `language_info` must match the filename stem exactly. DLE checks syntax, not membership in an external locale registry; choose a meaningful locale and coordinate additions with the project owner. Script variants and longer locale tags are not supported by this naming convention.

The existing baseline contains `en_US.db`, `en_GB.db` and `pl_PL.db`, each with 82 translation rows and package version 1. These counts come from the earlier read-only inspection recorded in WR-TEC-004; all three Git blob IDs match the current remote baseline. The count is not a permanent package requirement.

## 4. Create a new language package

WinRuler adopts Reference Language Package Cloning. Create new packages from a valid, current copy of the official reference package for the intended source revision, preserving the schema and complete key set. Assign the new locale metadata and reset the package version to 1 independently of the reference version. Cloning applies to creation, not maintenance of existing packages. A cloned package is not automatically linguistically complete. Apply the acceptance requirements in Section 8 before integration.

1. Copy the current `Languages/en_US.db` to a staging directory using the intended new filename. Do not overwrite an existing locale. Copying a valid reference preserves the defined schema and key inventory.
2. Open the staged copy in a SQLite editor. Confirm that the metadata table contains exactly one row before editing.
3. Set the locale identifier, language name, native language name, author (optional) and positive integer package version. Use the actual contributor attribution; do not retain the reference package author by accident.
4. Translate values in `translations` while preserving `translate_code` exactly. Review each row, including values that legitimately remain unchanged.
5. Save, close and inspect the database before placing it in `Languages/`.

Illustrative SQL for a staged `de_DE.db` copy (not a proposed new repository locale):

```sql
BEGIN;
UPDATE language_info
SET locale_identifier = 'de_DE',
    language_name = 'German (Germany)',
    native_language_name = 'Deutsch (Deutschland)',
    author = NULL,
    version = 1
WHERE locale_identifier = 'en_US';
SELECT changes();
SELECT * FROM language_info;
-- Commit only after confirming one updated row and correct metadata.
COMMIT;
```

If the checks fail, execute `ROLLBACK` instead of `COMMIT`. Run the statements interactively so the checks precede the commit. The example uses NULL for optional attribution; replace it with the appropriate author if known. The copied English strings are only a starting point, not a finished German translation.

## 5. Translate and review content

Translate meaning in context rather than mechanically replacing words. Inspect the corresponding UI or source call when the meaning is ambiguous. Keep measurement units, application names, version values and legal content accurate. Use natural language conventions for the target locale; the American English source-code convention does not prohibit British English or other localized spelling in language packages. Preserve intentional line breaks and punctuation where required by the caller. Avoid embedded NUL characters, unintended empty strings and leading or trailing whitespace that changes presentation. An empty translation is accepted by the current loader and does not trigger fallback.

### 5.1. Format strings

Consult WR-TEC-005 and the source call for each formatted key. Preserve the number, order and compatible types of arguments, including precision and literal percent escapes where used. Do not translate format tokens or introduce unsupported positional syntax. For example, `dialog.about.version` uses `Version %s` in en_US and `Wersja %s` in pl_PL. The `%s` remains a string argument. Review formatted output in the application, not only in the database editor.

### 5.2. Mnemonics and accelerators

Preserve intentional wxWidgets mnemonic markers (`&`) and use `&&` where a literal ampersand is needed in a mnemonic-aware label. Choose a meaningful target-language mnemonic and check for collisions within the relevant menu or dialog. Keyboard accelerators appended by application code are not translation text; do not add a second accelerator to the stored label. Native operating-system dialog chrome is outside the DLE translation scope; application-provided file-picker labels and titles are within it.

### 5.3. Editing a translation

Use a targeted update on the staged package, for example:

```sql
BEGIN;
UPDATE translations
SET translation = 'Version %s'
WHERE translate_code = 'dialog.about.version';
SELECT changes();
SELECT translate_code, translation FROM translations
WHERE translate_code = 'dialog.about.version';
COMMIT;
```

This English example illustrates the update pattern, not a change required in the current package. Verify exactly one matching row before committing; roll back if unexpected. For SQL literals, escape apostrophes by doubling them, or use parameterized statements in a script. Do not perform global replacements of keys or format tokens.

## 6. Update an existing package

Start with the current package from the intended development revision, not an outdated exported copy. Compare its keys with the current default package and the registry. Preserve existing translations where still correct, translate new or changed values, and review obsolete keys with the developer responsible for the call sites. Do not replace the entire database with the English reference when updating a translated locale. Use transactions for coherent edits and inspect changes before saving. Keep metadata identity unchanged unless an intentional locale migration has been agreed.

### 6.1. Language Package Versioning Policy

WinRuler adopts Independent Sequential Package Versioning. Each package maintains its own positive integer `language_info.version`, within the positive signed 32-bit range. New packages start at 1. Increment by one for each accepted logical change to translation keys, values or package metadata, including spelling corrections and formatting changes. Multiple related edits in one logical change require one increment, not one per SQL statement.

Read-only inspection, review without content changes, database maintenance without logical changes, tool changes, documentation changes, application version changes and changes to other packages do not require an increment. Versions are independent of application, reference package, other package and schema versions (including SQLite `user_version`). A version identifies a logical content revision, not completeness or compatibility; Git identifies exact file revisions.

Include the version update in the same Git commit as the corresponding content changes, preferably in the same SQLite transaction. For example, within the transaction containing an accepted change to pl_PL:

```sql
SELECT locale_identifier, version FROM language_info;
UPDATE language_info SET version = version + 1
WHERE locale_identifier = 'pl_PL' AND version BETWEEN 1 AND 2147483646;
SELECT changes();
SELECT locale_identifier, version FROM language_info;
```

Confirm exactly one updated row and the expected increment before committing; roll back on failure. Do not overflow the supported range. When divergent package revisions are integrated into a new logical revision, use `max(V_A, V_B) + 1`, greater than both incoming versions, within the supported range. Transferring an unchanged package between branches does not increment its version. This policy introduces no automatic version management, runtime negotiation or schema versioning mechanism.

## 7. Coordinate translation key changes

WinRuler adopts Reference-Based Coordinated Synchronization. All maintained packages must have identical key sets to the reference when a coordinated change is accepted into `develop`; `main` must match its release source revision. Temporary working copies and branches may diverge during preparation. Structural consistency is distinct from linguistic completeness (Section 8).

| Change type | Coordinated action |
|---|---|
| Key Addition | Inspect the registry for reuse; define the identifier and meaning, update source, reference, all maintained packages and registry. |
| Key Removal | Confirm no required direct or indirect callers remain; remove the obsolete key consistently and update the registry. |
| Key Rename | Update source, all packages and registry; preserve valid values when meaning and contract are unchanged. |
| Reference Value Update | Review affected locale values when meaning or terminology changes; spelling or punctuation corrections need not change unaffected packages. |
| Translation Value Update | Modify only affected locales; update the registry only if its documented meaning, context or contract changes. |
| Translation Contract Update | Coordinate source arguments, all affected values and registry; verify compatible formatting. |

Use targeted modifications, preserving valid translations and locale metadata. Do not overwrite an existing package with the reference database. Do not remove a key merely because a literal search finds no caller; consider indirect references and resolve registry discrepancies. New keys awaiting translation use valid reference values under Section 8. Update only logically modified package versions according to Section 6. Related source, package and registry changes constitute one logical change and one commit under WR-GOV-002 and the contribution workflow.

Developers coordinate source changes; language contributors maintain values; the maintainer resolves discrepancies; verification and documentation responsibilities cover consistency and registry maintenance. These are responsibilities, not mandatory separate roles. Compare actual identifiers in both directions, not counts or versions. Automation is optional and must preserve valid translations and metadata; no runtime synchronization or additional DLE component is introduced.

Missing active-locale keys fall back to en_US and then to the original key. This is resilience, not an accepted synchronization procedure. An existing empty value does not trigger fallback. Successful loading does not establish structural, technical or linguistic completeness.

## 8. Translation Completeness Policy

WinRuler adopts Controlled Branch-Based Translation Completeness. Distinguish structural completeness (schema, metadata and key set), linguistic completeness (reviewed appropriate values), technical correctness (formatting and other contracts) and functional correctness (application behavior).

| Requirement | Local or temporary working state | develop | main / release integration |
|---|---|---|---|
| Schema, metadata, key set and technical contracts | Intermediate states permitted | Required | Required |
| Reference linguistic completeness | Work in progress | 100% | 100% |
| Other maintained packages | Work in progress | Controlled incompleteness permitted | 100% for release packages |
| Empty values or technical placeholders | Intermediate states only | Prohibited | Prohibited |
| Translation debt | May arise | Identified, tracked and consciously accepted | Resolved before integration |
| Functional release verification | Not a release gate | Before release integration | Required |

The reference package must remain fully complete in accepted development and release revisions, using appropriate American English and matching the source and registry. Linguistic incompleteness never excuses missing keys or incompatible technical contracts. Intermediate states are not evidence that a package is safe to exercise in the application.

### 8.1. Translation value handling

| Classification | develop | main |
|---|---|---|
| Translated | Accepted | Accepted |
| Valid Unchanged | Accepted | Accepted |
| Pending Translation | Conditional | Rejected |
| Pending Review | Conditional | Rejected |
| Invalid Translation | Rejected | Rejected |
| Missing Translation | Rejected | Rejected |

Conditional acceptance requires technically valid, nonempty values, identified and tracked outstanding work, and conscious acceptance. New pending values must retain valid reference text. Preserve existing translations if still technically and semantically appropriate; otherwise use the current valid reference value temporarily and track the debt. Do not use empty values, missing records or technical markers such as `TODO: Translate` as substitutes. Identical values such as `OK`, `WinRuler` or shared British and American English terminology may be complete after review. Equality alone does not establish incompleteness. These classifications are review concepts, not database columns.

### 8.2. Translation debt management

Identify affected locales and keys, track pending translations and reviews through the existing project management workflow, complete the work, verify it, commit content changes with the applicable version increment, and resolve the debt after acceptance. Kanboard may be used but is not mandatory. No additional metadata file or schema change is required. Resolve all outstanding debt affecting release packages before integration into `main`.

### 8.3. Completeness measurement and release acceptance

Optional progress measures may distinguish structural key coverage (reference keys present divided by required reference keys) from linguistic completeness (verified translated plus verified valid unchanged values divided by required reference keys). Count each key once. Full key coverage alone does not exclude additional keys. Metrics do not replace acceptance criteria.

Before release integration, verify database integrity, schema, metadata and locale/filename identity; zero missing or additional keys, empty values, invalid translations or incompatible formatting contracts; zero pending translations, reviews or unresolved debt; 100% linguistic completeness; compliant package versioning; and successful functional application verification. Linguistic and semantic review is required; automated comparison alone cannot establish correctness. Formal procedures belong to WR-QAS-003, not this guide. No automatic runtime completeness detection or schema extension is introduced.

## 9. Initial package inspection

Open the staged package read-only after saving. Use the inspection queries in WR-TEC-004 to check integrity, table structure, singleton metadata, locale identity, positive integer version and nonempty translation map. Compare key sets, not just row counts. For example, from a SQLite shell opened on the staged package, attach a reference copy using its actual path:

```sql
ATTACH DATABASE 'file:en_US.db?mode=ro' AS reference;
SELECT translate_code FROM reference.translations
EXCEPT SELECT translate_code FROM main.translations;
SELECT translate_code FROM main.translations
EXCEPT SELECT translate_code FROM reference.translations;
DETACH DATABASE reference;
```

Use a shell with URI filename support and a working directory containing the reference copy, or supply an appropriate absolute URI. Both result sets should be empty for synchronized packages. Open the main database read-only as well. Check format signatures, mnemonics and text meaning separately; SQL key parity cannot establish these. While the reference is attached, an equality join can identify candidates for review, not errors:

```sql
SELECT target.translate_code, target.translation
FROM main.translations AS target
JOIN reference.translations AS source
ON target.translate_code = source.translate_code
WHERE target.translation = source.translation;
```

Run this before `DETACH DATABASE reference` in the preceding example. Inspect empty or space-only values using:

```sql
SELECT translate_code, translation FROM translations
WHERE translation IS NULL OR length(trim(translation)) = 0;
```

This query does not detect every Unicode whitespace-only value; review text separately. Close all connections and ensure committed changes reside in the standalone `.db` file, not only a pending transaction or WAL sidecar. Do not submit transient journal, WAL or SHM files. Formal test cases and evidence requirements are reserved for WR-QAS-003.

## 10. Integrate and exercise the package

With WinRuler closed, place the reviewed database in the repository `Languages/` directory. Keep `en_US.db` present. Start the application from the working directory described in the Development Guide. DLE scans the language directory during manager construction; the Options dialog uses discovered native language names. Select the intended language, inspect the refreshed dialog and ruler context menu, open relevant dialogs and exercise formatted strings, measurement labels and the file-picker title. Restart and confirm the selected locale is restored by SPE. The selected locale is a user preference, not package metadata.

Restart after editing or adding a package: discovery occurs at construction, default translations are cached, and requesting the already active locale returns without reloading. Switching away and back is not a reliable way to refresh the default package. Do not claim hot reload support. Record the observed results and any limitations.

## 11. Troubleshooting

| Symptom | Initial investigation |
|---|---|
| Locale absent from Options | Check directory, lowercase extension, filename syntax, singleton metadata, matching identifier, display names and version. Restart. |
| Locale listed but cannot activate | Check default package availability, translations table, nonempty map and SQLite read errors. Discovery does not validate all translation rows. |
| English text in another locale | Check missing keys and default fallback; distinguish tracked pending reference values from intentionally identical reviewed strings. |
| Raw dotted key displayed | Check active and default packages and the source lookup identifier. |
| Blank label | Inspect empty translation values; fallback is not triggered by an existing empty value. |
| Incorrect formatted text | Compare the stored format signature with the source call. |
| Old translation after editing | Close and restart to clear cached state. |
| Native dialog remains in OS language | Distinguish OS-owned controls from DLE-managed labels and titles. |
| Locale not restored after restart | Check SPE persistence and the runtime working directory separately from package metadata. |

## 12. Contribution and initial review checklist

Follow [Contribution and Branch Workflow](../../CONTRIBUTING.md) and [Coding Style Guide](coding-style.md) for any associated source changes. Submit the intended database changes and affected key registry or source changes together as one logical commit where related. Since SQLite databases are binary Git files, include a concise human-readable description of added, removed or changed keys and locales in the review material. Report checks actually performed and unresolved limitations; do not represent a proposed check as a passing result.

- [ ] Correct locale filename and metadata identity.
- [ ] Standalone database saved and integrity inspected.
- [ ] Key sets compared against the reference and registry.
- [ ] Translation meaning, placeholders, mnemonics and line breaks reviewed.
- [ ] Default package remains available.
- [ ] Application discovery, activation and restart checked, or limitations reported.
- [ ] Associated source and registry changes reviewed.
- [ ] Package version updated for accepted logical content changes.
- [ ] Applicable branch completeness criteria satisfied; pending translations and reviews tracked on develop.
- [ ] Release packages have no unresolved translation debt and have passed required verification before main integration.
- [ ] No unrelated settings database or transient SQLite files included.

## 13. Source references and maintenance

Source baseline: remote `develop` commit `1e5e9be3187b01730d30dd4526901f37bb00ed3c`, tree `dcd0eefe666544fc514a61fd9d3644cd2e1267a9`, application version 0.2.1, assessed 2026-12-20.

- [CLanguageManager.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CLanguageManager.cpp): discovery, metadata validation, caching and lookup.
- [Language packages](https://github.com/dompiotr85/WinRuler/tree/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Languages): current blob identities match the earlier database inspection in WR-TEC-004 (en_US `e14a0752d0c1d231a4c0f807aed74aa3e0bcda88`, en_GB `c3a457d0bbe3cefc77f9194c37a4e9b168162757`, pl_PL `629016be826e932947dadc1b30cfac83f86f13e6`).
- [DLE Architecture](../Architecture/dle-architecture.md), [DLE and SPE Integration](../Architecture/dle-spe-integration.md), [DLE Technical Specification](../Technical/dle-technical-specification.md): engine behavior and integration boundaries.

Method: remote develop baseline reconfirmed, static loader and technical/governance references inspected, with prior database inspection reused by matching Git blob identities. The six approved policies are development requirements, not additional implemented loader behavior. No new binary database inspection, package modification, build or application execution was performed. SQL examples are illustrative contributor procedures. Primary gap assignment: DGR-025. Lifecycle and coverage are tracked in the [Document Register](../Metadata/document-register.yml) and [Gap Register](../Metadata/gap-register.yml).
