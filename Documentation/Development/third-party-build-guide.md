# Third-Party Dependency and Build Guide

| Property | Value |
|---|---|
| Document ID | WR-DEV-002 |
| Document version | 0.2 |
| Category | DEV — Developer Documentation |
| Target audiences | DEV, CON, MNT |
| Status | Approved |
| Priority | P1 — High |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and scope

This guide describes dependency acquisition, preparation, integration and troubleshooting for WinRuler 0.2.1 at develop commit `1e5e9be3187b01730d30dd4526901f37bb00ed3c`. It distinguishes repository configuration from executed build verification. No build was executed for this revision of the guide. Platform support and test results belong in the platform support and build verification documents; a declared target is not evidence of support.

wxWidgets and SQLite facilitate the intended portability to Linux and macOS. Windows remains the primary development platform; platform-specific build settings, native integration and deployment must be adapted and verified independently.

## 2. Dependency inventory

| Dependency | Source version | Integration | Path |
|---|---|---|---|
| wxWidgets | 3.3.5 | Shared GUI libraries | `ThirdParty/wxWidgets` |
| SQLite | 3.55.0 | C amalgamation compiled into application | `ThirdParty/sqlite` |

The versions are declared by the pinned upstream `include/wx/version.h` and `VERSION` files respectively. They do not establish the version of any previously built binary or the release status of the upstream commits. SQLite serves the Dynamic Localization Engine (DLE) and Settings Persistence Engine (SPE). No separate SQLite runtime DLL is specified by the inspected project files.

## 3. Git submodule management

Both dependencies are Git submodules. The superproject records these gitlinks:

| Submodule | Pinned commit |
|---|---|
| wxWidgets | `83fbc5abedb8b651a19fa7a3537aafe158df1aed` |
| SQLite | `7dbc51b920798d4e44195e57c42a26c9c0bd2598` |

The `.gitmodules` URLs are `git@github.com:wxWidgets/wxWidgets.git` and `git@github.com:sqlite/sqlite.git`; both declare `branch = master`. The branch setting does not override the recorded gitlink during normal checkout. SSH access to GitHub must be configured, or a suitable local HTTPS URL override may be used if needed.

From the root of an existing checkout of the intended WinRuler revision:

```sh
git submodule update --init --recursive
git submodule status --recursive
```

For a new development checkout, an example is:

```sh
git clone --branch develop --recurse-submodules https://github.com/dompiotr85/WinRuler.git
```

Check the selected superproject commit and submodule revisions before building. Do not use `git submodule update --remote` as a routine preparation step. Preserve local changes before switching revisions. Generated build products are not a substitute for the recorded source revisions.

## 4. Build configuration inventory

| Workspace | Declared targets | Compiler configuration |
|---|---|---|
| `Workplaces/VS18/WinRuler.slnx` | Debug and Release, Win32/x64 | MSVC v145, Windows SDK 10.0, latest C and C++ modes |
| `Workplaces/CodeBlocks/WinRuler.cbp` | Windows-Debug, Windows-Release | GCC/MinGW, x64, C++17 and C17 options |
| Same Code::Blocks project | Linux-Debug, Linux-Release | GCC, x64, C++17 and C17 options |

The VS solution lists x86 and x64; the project names the 32-bit platform Win32. Code::Blocks globally specifies `-m64` for compilation and linking. Its Windows x86 commands in the historical dependency guide do not correspond to a current application target. No active macOS workspace is established by these files. The Code::Blocks project declares both language-standard options globally; confirm the actual compiler command lines and applicability to each language during build verification.

## 5. wxWidgets — Windows MSVC

Use the Visual Studio Native Tools Command Prompt matching the target architecture. The application project requires toolset v145 and Windows SDK 10.0. Build the matching shared, Unicode, non-monolithic libraries with the vendor identifier `WinRuler`. From the repository root:

```bat
cd ThirdParty\wxWidgets\build\msw
```

Select the required command (use the corresponding architecture prompt):

```bat
nmake /f makefile.vc BUILD=debug SHARED=1 UNICODE=1 MONOLITHIC=0 TARGET_CPU=X64 VENDOR=WinRuler
nmake /f makefile.vc BUILD=release SHARED=1 UNICODE=1 MONOLITHIC=0 TARGET_CPU=X64 VENDOR=WinRuler
nmake /f makefile.vc BUILD=debug SHARED=1 UNICODE=1 MONOLITHIC=0 TARGET_CPU=X86 VENDOR=WinRuler
nmake /f makefile.vc BUILD=release SHARED=1 UNICODE=1 MONOLITHIC=0 TARGET_CPU=X86 VENDOR=WinRuler
```

These commands are retained from the existing guide; they have not been executed for this document. Set `WXWIN` to the absolute path of the checked-out wxWidgets root in the environment visible to Visual Studio. The project includes `$(WXWIN)\include` and `$(WXWIN)\include\msvc`, and searches `$(WXWIN)\lib\vc_dll` for Win32 or `$(WXWIN)\lib\vc_x64_dll` for x64. Keep WXWIN aligned with the repository submodule: DLL copy commands use repository-relative paths, not WXWIN.

## 6. wxWidgets — Windows GCC/MinGW

Use a compatible 64-bit MinGW toolchain, including `mingw32-make`, and select the same compiler in Code::Blocks. From the repository root:

```bat
cd ThirdParty\wxWidgets\build\msw
mingw32-make -f makefile.gcc BUILD=debug SHARED=1 UNICODE=1 MONOLITHIC=0 TARGET_CPU=X64 VENDOR=WinRuler
mingw32-make -f makefile.gcc BUILD=release SHARED=1 UNICODE=1 MONOLITHIC=0 TARGET_CPU=X64 VENDOR=WinRuler
```

Set the Code::Blocks global variable `wx` to the submodule root. The current project expects `$(#wx)/lib/gcc_dll/mswud` or `mswu` for configuration headers, and import libraries `libwxbase33ud.a`, `libwxmsw33ud_core.a`, `libwxmsw33ud_richtext.a` for Debug (remove the `d` suffix for Release). The resource compiler uses `$(#wx)/include`. Verify the generated library directory and filenames: the historical make command does not prove that the selected MinGW toolchain produces exactly these paths. Do not mix MSVC and GCC artifacts or architectures.

## 7. wxWidgets — Linux GCC (candidate procedure)

The existing guide describes a GTK3 build on a Debian-family system. It lists build-essential, GTK2 and GTK3 development packages and OpenGL support. GTK2 is not established as necessary for the GTK3 configuration. Additional prerequisites may be needed depending on the distribution and configure results. Example preparation, subject to local administrator approval:

```sh
sudo apt install build-essential libgtk-3-dev
cd ThirdParty/wxWidgets
mkdir -p gtk-build
cd gtk-build
../configure --enable-debug --with-gtk=3 --with-opengl
make -j3
```

The historical guide then uses `sudo make install` and `sudo ldconfig`. These affect the system installation; use only in an appropriate development environment. The Code::Blocks Linux targets obtain flags through `wx-config --cflags` and `wx-config --libs` and explicitly link `wx_gtk3u_richtext-3.3`. Check `wx-config --version`, `wx-config --cflags` and `wx-config --libs` before building. A separate Release-compatible wxWidgets configuration may be needed; the historical guide only gives a debug configure example. Linux Debug and Release are declared, not verified here. No Linux build success or complete package prerequisite list is claimed.

## 8. SQLite amalgamation generation

Both application projects reference `ThirdParty/sqlite/sqlite3.c` and `sqlite3.h`. The source submodule must be prepared to generate these files before application compilation. SQLite is compiled as C; Code::Blocks explicitly assigns `compilerVar="CC"` to sqlite3.c.

The existing Windows procedure uses the Visual Studio Native Tools Command Prompt:

```bat
cd ThirdParty\sqlite
nmake /f Makefile.msc sqlite3.c
```

The existing Linux procedure uses:

```sh
cd ThirdParty/sqlite
./configure
make sqlite3.c
```

Run each example from the repository root in the appropriate shell. Check that both generated files exist and correspond to the pinned source revision. Generation may require additional upstream build tools (including Tcl tooling depending on the revision); consult the pinned upstream build instructions and actual errors. No dedicated MinGW amalgamation-generation procedure is established by the existing guide. Generating the matching portable C amalgamation with the documented MSVC procedure and compiling it with MinGW is a candidate workflow, not an executed verification result. Do not substitute an unrelated system SQLite library or stale amalgamation files.

## 9. Application build and runtime deployment

After preparing both dependencies, open the relevant workspace and select the matching configuration. Build the project using its IDE. The output locations are:

| Configuration | Output directory |
|---|---|
| VS Win32 Debug/Release | `Binaries/Windows/x86/Debug` or `Release` |
| VS x64 Debug/Release | `Binaries/Windows/x64/Debug` or `Release` |
| Code::Blocks Windows | `Binaries/Windows/x64/GCC-Debug` or `GCC-Release` |
| Code::Blocks Linux | `Binaries/Linux/x64/GCC-Debug` or `GCC-Release` |

VS uses `_DEBUG` or `NDEBUG`, `__WXMSW__` and `WXUSINGDLL`; Code::Blocks Windows uses the corresponding definitions. Windows projects copy five wxWidgets DLLs: base, base XML, core, HTML and richtext. The configured names are represented by these patterns (substitute the actual suffix):

| Component | Filename stem |
|---|---|
| Base | `wxbase335u[d]` |
| XML | `wxbase335u[d]_xml` |
| Core | `wxmsw335u[d]_core` |
| HTML | `wxmsw335u[d]_html` |
| Richtext | `wxmsw335u[d]_richtext` |

Here `[d]` means `d` for Debug and no character for Release. Append `_vc_WinRuler.dll` (MSVC x86), `_vc_x64_WinRuler.dll` (MSVC x64) or `_gcc_WinRuler.dll` (MinGW x64). The source directories are `vc_dll`, `vc_x64_dll` or `gcc_dll` under `ThirdParty/wxWidgets/lib`.

VS deletes the five named DLLs in pre-build commands and copies them in post-build commands. Code::Blocks Windows deletes **all** `*.dll` files in the target output directory in its post-build commands before copying the five named DLLs; keep unrelated files outside these build directories. Its post-build commands are configured to run always. The existing commands use paths that may need quoting if the checkout path contains spaces; no project-file fix is made by this guide. Neither workspace establishes complete deployment of compiler runtime dependencies or relocates the application resources. Linux targets rely on configured system library discovery.

Run from the intended development output directory so the relative resource and language paths resolve. The application expects `../../../../Resources/WinRuler.ico` and `../../../../Languages` relative to its working directory. See the [Application Resources Specification](../Technical/application-resources.md) for runtime resource details. A successful link does not establish a successful launch.

## 10. Dependency updates and troubleshooting

Dependency updates are deliberate changes on develop. Review the intended upstream revision, version and license; update the gitlink, regenerate SQLite files or rebuild wxWidgets as applicable, and check workspace paths and version-specific DLL names. Verify affected configurations and runtime behavior before release integration. Keep related documentation aligned. Follow [Contribution and Branch Workflow](../../CONTRIBUTING.md) and [Coding Style Guide](coding-style.md).

| Symptom | Check |
|---|---|
| Empty dependency directory | Submodule initialization, SSH access and pinned gitlink |
| Missing sqlite3.c or sqlite3.h | Amalgamation generation and required upstream tools |
| Missing wx/setup.h | Matching architecture/configuration header directory and WXWIN or wx variable |
| Link errors | Compiler ABI, architecture, debug/release pairing and import-library names |
| DLL copy failure | Actual output directories, version/vendor suffixes, path quoting and file locks |
| Missing DLL at launch | Copied wxWidgets modules and compiler runtime dependencies |
| Missing icon or language package | Application working directory and repository resource layout |
| Linux link failure | wx-config selection, GTK3 richtext library and toolchain dependencies |

## 11. Candidate verification checklist

These checks are proposed, not executed results:

- Confirm the superproject commit, both gitlinks and upstream source versions.
- Initialize dependencies in a clean checkout and generate the SQLite amalgamation.
- Build each intended wxWidgets architecture/configuration and confirm generated paths and names.
- Build VS Win32/x64 Debug and Release, and Code::Blocks Windows x64 Debug and Release where available.
- Verify DLL deployment and application startup, language loading and settings persistence.
- Investigate and record Linux Debug/Release separately, including actual wx-config and compiler commands.
- Record compiler versions, operating system, commands, build logs and runtime results in the build verification matrix when available.

## 12. Source references and maintenance

Baseline: [WinRuler develop commit](https://github.com/dompiotr85/WinRuler/tree/1e5e9be3187b01730d30dd4526901f37bb00ed3c), tree `dcd0eefe666544fc514a61fd9d3644cd2e1267a9`. Inspected files: `.gitmodules`, previous `Documentation/Development/third-party-build-guide.md`, `Workplaces/VS18/WinRuler.slnx`, `Workplaces/VS18/WinRuler.vcxproj`, `Workplaces/CodeBlocks/WinRuler.cbp`. The guide is based on static inspection and retained historical commands; it is not a build certification.

Upstream references: [wxWidgets pinned source](https://github.com/wxWidgets/wxWidgets/tree/83fbc5abedb8b651a19fa7a3537aafe158df1aed), [SQLite pinned source](https://github.com/sqlite/sqlite/tree/7dbc51b920798d4e44195e57c42a26c9c0bd2598). Consult the upstream license notices at those revisions before distribution. wxWidgets uses the wxWindows Library Licence and SQLite core is generally public domain; this guide does not certify the licensing of every bundled third-party component. Preserve applicable notices and review release packaging separately.

Update this guide when dependency gitlinks, workspace configurations, generated-file requirements or runtime deployment change. Follow the [documentation standard](../Governance/documentation-standard.md).

## Cross-platform documentation review

Revision 0.2 (2026-12-25): Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed.
