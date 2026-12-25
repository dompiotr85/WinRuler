# Release Packaging and Distribution Guide

| Property | Value |
|---|---|
| Document ID | WR-OPS-001 |
| Document version | 0.3 |
| Category | OPS |
| Target audiences | END, DEV, MNT, QAE |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and baseline

Prepare reproducible, version-compatible artifacts from the accepted release state on main (WR-GOV-001, WR-QAS-001). Static source baseline: develop `af62fc5fa7ae849b00b6fb189ee92642a833deaf`, version 0.2.1. No binary package was built or published during this review. The GitHub Releases listing contained no releases.

Current packaging guidance focuses on Windows. Linux and macOS are portability targets; future packages require platform-specific dependency, resource-layout and runtime verification before distribution.

## 2. Version synchronization

| Source | Observed value at review baseline | Release check |
|---|---|---|
| Version.txt | 0.2.1 | Repository version |
| Source/WRVersion.h | WR_VERSION_MAJOR 0, MINOR 2, REVISION 1; WR_VERSION "0.2.1" | Application and About display |
| Workplaces/VS18/WinRuler.rc | Numeric 0, 2, 1, 0; strings 0.2.1.0 | Windows file/product version |
| Workplaces/CodeBlocks/WinRuler.rc | Icon and wxWidgets resource include; no explicit VERSIONINFO block | Do not assume MSVC metadata exists in this target |
| Language databases | Package version 1 | Independent of application version; do not increment solely to match app release |

Change all applicable version sources together. Inspect the built executable's metadata and About display rather than equating declarations with artifact evidence. The three-part application version and four-part Windows resource version are compatible representations. Preserve the governing license and copyright notices. Update CHANGELOG.md for the actual release scope and compatibility changes. Confirm dependency gitlinks, build matrix, clean source state and applicable QA evidence. Evaluate QG-03 before release integration and QG-04 against the final main state. Record exact commit and tag if used.

## 3. Runtime requirements and staging

The current application uses its process current working directory (CWD). CApplication loads the language directory via `../../../../Languages`, the external startup icon via `../../../../Resources/WinRuler.ico`, and the About dialog loads `../../../../Resources/About.png`. SPE stores `WinRuler.db` within CWD. An executable with embedded icon alone is insufficient; an executable flattened next to Languages/Resources fails the path contract. Preserve four parent directory levels before those directories, or first implement and verify an intentional resource-resolution change.

Example compatible staging layout for an MSVC x64 Release target (candidate layout; validate in a clean environment):

```text
WinRuler/
├── README.md
├── CHANGELOG.md
├── LICENSE
├── SECURITY.md
├── Documentation/
│   ├── Project/platform-support-matrix.md
│   └── User/
│       ├── installation-guide.md
│       └── user-guide.md
├── Languages/
│   ├── en_US.db
│   ├── en_GB.db
│   └── pl_PL.db
├── Resources/
│   ├── WinRuler.ico
│   ├── About.png
│   └── Skin.png
└── Binaries/Windows/x64/Release/
    ├── WinRuler.exe
    └── required runtime DLLs
```

Use the matching target directory from WR-QAS-002 for other distributed configurations. Set the launch working directory to that executable output directory. Verify it by launching the packaged executable independently of the developer checkout. The default language and external icon are mandatory for normal startup; About.png supports normal About presentation; Skin.png is an optional template; ICNS is not an observed Windows runtime prerequisite. Keep all maintained language packages together. Never ship a developer's settings database. A writable CWD is required for normal settings persistence.

### Windows runtime dependency inventory

The project copies five wxWidgets module DLLs: base, base XML, core, HTML and richtext. For the illustrated VS x64 Release build, the configured filenames are:

- wxbase335u_vc_x64_WinRuler.dll
- wxbase335u_xml_vc_x64_WinRuler.dll
- wxmsw335u_core_vc_x64_WinRuler.dll
- wxmsw335u_html_vc_x64_WinRuler.dll
- wxmsw335u_richtext_vc_x64_WinRuler.dll

Use the actual suffix for the selected toolchain/architecture (WR-DEV-002). Debug includes the d marker; VS Win32 uses _vc_WinRuler.dll; MinGW x64 uses _gcc_WinRuler.dll. SQLite is compiled into the application from the pinned amalgamation, not a specified separate runtime DLL. Inspect dynamic imports and runtime compatibility for compiler/OS prerequisites; the source alone does not establish a complete redistributable list or minimum Windows version. Do not copy random DLLs from another installation.

## 4. Documentation and notices

Select exactly the seven release-facing documents declared by WR-GOV-002/DDM and WR-MET-001 (shown in the tree). Keep their repository-relative paths and verify links. Source-only documents stay in the source repository and must not be required by a local link in the binary package. Where a user needs information from the recovery guide, the installation and user guides provide standalone steps. Verify version-specific online source links if included. Include all independently required dependency/license notices; the seven-document selection is not a complete legal/runtime manifest. Exclude developer-specific paths, user settings, unrelated files and debug artifacts unless intentionally distributed.

## 5. Verification and publishing

1. Build each release-required target cleanly, stage fresh files, record version, architecture, gitlinks, build logs and artifact paths.
2. Extract into a clean writable directory on a representative target OS. Run with CWD set as required, without developer-only dependencies. Check startup, About/version, ruler, options, markers, default and selectable languages, settings creation/persistence, normal exit and applicable regression checks.
3. Confirm required DLLs/resources, language package acceptance, license notices, included documentation links, archive contents and SHA-256. Test update with an isolated backup of prior settings. Record known incompatibilities and limitations.
4. Evaluate QG-04 and record explicit release authorization. No automatic release on build success.
5. Publish the exact accepted package through GitHub Releases or an explicitly approved channel. Provide version, target architectures/OS, installation steps, changes, known issues and checksums. Download and recheck published bytes. Record publication date and source revision; do not silently replace asset bytes or move a published tag.
6. If a package is defective, document impact, mark or withdraw affected assets as appropriate and prepare corrected artifacts through the same gates. Restore settings only from compatible backups.

No installer, signing workflow, automatic updater or CI pipeline is asserted. See WR-QAS-002, WR-QAS-003, WR-OPS-002, WR-PRJ-002 and WR-OPS-003.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Added concrete four-level deployment tree, required external assets/DLLs, version map, Code::Blocks limitation, release whitelist and packaging verification. |
| 0.3 | 2026-12-25 | Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed. |
