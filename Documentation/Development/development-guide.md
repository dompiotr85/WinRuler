# Development Guide

| Property | Value |
|---|---|
| Document ID | WR-DEV-001 |
| Document version | 0.3 |
| Category | DEV — Developer Documentation |
| Target audiences | DEV, CON, MNT, QAE |
| Status | Approved |
| Priority | P1 — High |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and scope

This guide provides an onboarding path for developers working on WinRuler 0.2.1. It covers environment setup, workspace selection, application builds, development execution and diagnostics. Dependency preparation is owned by the [Third-Party Dependency and Build Guide](third-party-build-guide.md), coding conventions by the [Coding Style Guide](coding-style.md), and repository policy by [Contribution and Branch Workflow](../../CONTRIBUTING.md). The configuration reference below describes declared targets, not verified platform support or successful builds.

WinRuler is currently developed primarily for Windows. Its C++, wxWidgets and SQLite architecture is oriented toward cross-platform portability, with Linux and macOS as portability targets. Adaptation is expected to require relatively limited platform-specific modifications; the actual effort and compatibility must be established through implementation and verification.

## 2. Development environment

| Environment | Required or configured tools |
|---|---|
| Common | Git, access to the repository and its submodules, C/C++ toolchain, prepared wxWidgets and SQLite sources |
| Windows / Visual Studio | Visual Studio 18 with C++ desktop tools, MSVC v145, Windows SDK 10.0, matching native tools prompt |
| Windows / Code::Blocks | Code::Blocks, compatible x64 MinGW GCC toolchain, make and resource compiler |
| Linux / Code::Blocks | Code::Blocks, x64 GCC toolchain, make, GTK3 wxWidgets development environment and matching wx-config |

Exact compiler patch versions and a minimum IDE version for Code::Blocks are not established by the project files. Follow the dependency guide for prerequisites, including SQLite generation tools. Linux is a declared development target; its complete setup and execution remain unverified. No active macOS workspace is present in this baseline.

## 3. Obtain the source

For a new development checkout, use a shell with Git installed:

```sh
git clone --branch develop https://github.com/dompiotr85/WinRuler.git
cd WinRuler
git submodule update --init --recursive
git status --short --branch
git submodule status --recursive
```

The submodule URLs use SSH; configure authorized GitHub SSH access or a local HTTPS override as described in the dependency guide. Use the pinned gitlinks, not an automatic update to upstream master. For an existing checkout, preserve local changes and follow the contribution workflow before synchronizing. Record the commit with `git rev-parse HEAD` when reporting a build. The release branch is `main`; routine development takes place on `develop`.

## 4. Repository orientation

| Path | Responsibility |
|---|---|
| `Source/` | Application C++ implementation and headers |
| `Languages/` | External SQLite language packages (en_US, en_GB, pl_PL) |
| `Resources/` | Application icons, About image and optional skin template |
| `ThirdParty/` | wxWidgets and SQLite Git submodules |
| `Workplaces/VS18/` | Visual Studio solution, project and Windows resources |
| `Workplaces/CodeBlocks/` | Code::Blocks workspace, project and Windows resources |
| `Binaries/` | Configured build output location, not a required tracked source directory |
| `Documentation/` | Project documentation and metadata |
| `Version.txt` | Repository application version |

Start code navigation with `Source/main.cpp`, `CApplication`, `CMainFrame` and `CDrawPanel`. The Dynamic Localization Engine (DLE) uses `CLanguageManager` and `CLanguageWrapper`; the Settings Persistence Engine (SPE) uses `CSettingsManager`. See the [architecture overview](../Architecture/software-architecture-overview.md) and [application core specification](../Technical/application-core-technical-specification.md) for responsibilities and lifecycle details.

## 5. Prepare dependencies

Use the dependency guide to initialize and prepare the pinned wxWidgets 3.3.5 source and SQLite source declaring 3.55.0. Generate the SQLite amalgamation (`ThirdParty/sqlite/sqlite3.c` and `sqlite3.h`) and build the wxWidgets shared libraries matching the selected compiler, architecture and configuration. The source version does not prove the version of an existing executable. Do not mix MSVC and GCC artifacts or Debug and Release libraries.

Before building, confirm the required generated files, include paths, library paths and matching runtime libraries. The dependency guide owns the exact commands and limitations.

## 6. Build configuration reference

All eight rows are declared in the inspected project files. None was built as part of this document revision.

| Workspace | Platform | Architecture | Configuration / target | Output directory (repository-relative) |
|---|---|---|---|---|
| VS18 | Windows | x86 (Win32 project) | Debug | `Binaries/Windows/x86/Debug` |
| VS18 | Windows | x86 (Win32 project) | Release | `Binaries/Windows/x86/Release` |
| VS18 | Windows | x64 | Debug | `Binaries/Windows/x64/Debug` |
| VS18 | Windows | x64 | Release | `Binaries/Windows/x64/Release` |
| Code::Blocks | Windows | x64 | Windows-Debug | `Binaries/Windows/x64/GCC-Debug` |
| Code::Blocks | Windows | x64 | Windows-Release | `Binaries/Windows/x64/GCC-Release` |
| Code::Blocks | Linux | x64 | Linux-Debug | `Binaries/Linux/x64/GCC-Debug` |
| Code::Blocks | Linux | x64 | Linux-Release | `Binaries/Linux/x64/GCC-Release` |

Visual Studio specifies `stdcpplatest` and `stdclatest`, v145 and SDK 10.0. Code::Blocks specifies C++17 and C17 options and `-m64`; verify actual language-specific compiler invocations. Debug configurations define `_DEBUG`. The project files are authoritative for flags; consult the dependency guide for library naming and deployment. The build verification matrix is the intended record of actual results, not this table.

## 7. Visual Studio workspace

1. Prepare the matching MSVC dependencies using the dependency guide.
2. Set `WXWIN` to the absolute path of `ThirdParty/wxWidgets` in the environment visible to the IDE. Restart the IDE if needed to pick up environment changes.
3. Open `Workplaces/VS18/WinRuler.slnx` and select Debug or Release and x86 or x64. The 32-bit project platform is Win32.
4. Confirm the selected toolset and SDK are installed and that the project uses the intended submodule paths.
5. Build the solution and inspect the build output and post-build messages. Confirm the executable and expected wxWidgets DLLs in the selected output directory.
6. Configure the debugger working directory to the actual output directory (for example `$(OutDir)` if supported by the local debugger configuration). This is a recommended local setting, not a verified tracked debugger property.
7. Start debugging or run without debugging. Verify startup using Section 9.

## 8. Code::Blocks workspace

1. Open `Workplaces/CodeBlocks/WinRuler.workspace` (or `WinRuler.cbp`). Select the appropriate x64 compiler and target for the host operating system.
2. On Windows, configure the global variable `wx` to the checked-out wxWidgets root and prepare the matching MinGW libraries. On Linux, ensure `wx-config` resolves the intended GTK3 installation; follow the candidate Linux procedure in the dependency guide.
3. Build the selected target and inspect compiler, linker and post-build output. Confirm the executable in the configured output directory. On Windows confirm the expected DLLs; keep unrelated DLLs outside the output directory because the post-build cleanup removes all `*.dll` there.
4. Run or debug using the configured target working directory. Check it if launching through a different mechanism.

Linux Debug and Release have configured targets but require independent build and runtime verification. Do not interpret the target list as a platform support guarantee.

## 9. Development execution and first-run checks

The working directory is significant: `CApplication` resolves `WinRuler.db` in the current working directory, language packages through `../../../../Languages`, and the icon through `../../../../Resources/WinRuler.ico`. The About image also uses a relative resource path. Launching from the repository root or IDE workspace directory can therefore fail even when compilation succeeds.

For example, from the repository root in PowerShell, after a successful VS x64 Debug build:

```powershell
Push-Location Binaries/Windows/x64/Debug
try { .\WinRuler.exe } finally { Pop-Location }
```

Check that the application opens, the ruler is visible, the context menu and Options dialog open, language switching works, and settings survive a normal close and restart. These are candidate smoke checks, not recorded test results. A fresh settings database is expected to be created through normal application operation; first-execution detection is based on database file existence. Keep test settings separate from valuable user settings and back up any database before intentional reset or modification. See the [application core specification](../Technical/application-core-technical-specification.md), [resources specification](../Technical/application-resources.md) and [settings database specification](../Technical/settings-database-specification.md).

## 10. Debugging and diagnostics

Prefer a matching Debug build for source-level investigation. `CApplication` creates a wxLogWindow in `_DEBUG` builds and uses debug logging for DLE initialization diagnostics. Set breakpoints in startup, frame initialization, language activation or settings load/save as appropriate. Record the first error rather than assuming a later symptom is the cause.

| Symptom | First investigation |
|---|---|
| Build cannot find a header or library | Dependency preparation and selected target; see dependency guide |
| Executable cannot load a DLL | Output deployment, compiler runtime and ABI compatibility |
| Startup fails after linking | Working directory, icon and language package paths; inspect startup logs |
| Settings differ between targets | Each working directory can contain a separate WinRuler.db |
| Localization does not update | DLE activation, translation keys and GUI refresh paths |
| Unexpected ruler measurements | Orientation, PPI calibration and conversion logic; see ruler specification |

Avoid modifying production settings or language databases during diagnostics. Record OS, IDE, compiler version, target, commit, dependency revisions, working directory, reproduction steps and relevant sanitized logs. Do not report a build as passing unless it was executed successfully.

## 11. Development workflow

Identify the intended change, work on develop or an appropriate optional topic branch, inspect relevant architecture and technical specifications, implement according to the coding style guide, build and test affected configurations, and update related documentation. Follow the contribution workflow for commits, review and release integration. Keep documentation metadata synchronized when required. A local commit is distinct from a push and release merge.

For language work consult WR-TEC-003, WR-TEC-005, the [Language Package Development Guide](language-package-development-guide.md) and [Language Package Consistency Verification](../QualityAssurance/language-package-verification.md). For build selection, verification and evidence consult [Test Strategy and Regression Testing](../QualityAssurance/test-strategy.md) and [Build Verification Matrix](../QualityAssurance/build-verification-matrix.md).

## 12. Candidate onboarding checklist

- Confirm the intended branch and commit and initialized submodules.
- Prepare matching dependency artifacts and select a declared build target.
- Build the application and inspect output and deployment logs.
- Launch from the correct working directory and perform the smoke checks in Section 9.
- Record actual results and limitations separately for each configuration.
- Review coding and contribution standards before making the first logical change.

## 13. Source references and maintenance

Repository baseline: [develop commit 1e5e9be3187b01730d30dd4526901f37bb00ed3c](https://github.com/dompiotr85/WinRuler/tree/1e5e9be3187b01730d30dd4526901f37bb00ed3c), tree `dcd0eefe666544fc514a61fd9d3644cd2e1267a9`, verified 2026-12-20. The target development-guide.md is empty at this revision. Inspected sources include Version.txt, repository tree, Workplaces/VS18/WinRuler.vcxproj, Workplaces/CodeBlocks/WinRuler.cbp and Source/CApplication.cpp. Approved companion revisions WR-DEV-004, WR-GOV-001 and WR-DEV-002 (0.1) are used as policy and procedural references; owner-confirmed local commits are not independently inspected or verified as published.

No local environment setup, build or runtime test was executed for this document. Update the guide when workspace paths, toolchains, target configurations, startup resource resolution or onboarding requirements change. Follow the [documentation standard](../Governance/documentation-standard.md).

## Documentation review record

Revision 0.2 (2026-12-21): Documentation consistency review against the pinned develop revision; Replaced obsolete placeholder guidance with active document links; project config and pins unchanged. Review evidence: develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; this correction has not yet been published or runtime-tested.

## Cross-platform documentation review

Revision 0.3 (2026-12-25): Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed.
