# Application Installation Guide

| Property | Value |
|---|---|
| Document ID | WR-USR-001 |
| Document version | 0.3 |
| Category | USR |
| Target audiences | END, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Before installing

WinRuler is a desktop ruler currently developed primarily for Windows, with a cross-platform-oriented architecture intended to facilitate adaptation to Linux and macOS. This guide describes the current Windows installation scope; Linux and macOS installation support is not yet verified. Consult the [Platform Support Matrix](../Project/platform-support-matrix.md) and [Release Notes](../../CHANGELOG.md). Select only an actual published package matching your Windows architecture and release-specific OS requirements. Linux configurations are not a supported binary release claim. No installer, minimum Windows version or current published binary has been verified at the review baseline (develop `af62fc5fa7ae849b00b6fb189ee92642a833deaf`); the GitHub Releases listing was empty on 2026-12-21. Use the official [project releases page](https://github.com/dompiotr85/WinRuler/releases) when a release is available.

## 2. Extract and launch a compatible archive

1. Download the intended package. If a checksum is supplied, use PowerShell `Get-FileHash -Algorithm SHA256 -LiteralPath 'path-to-package'` and compare the value. Do not use a mismatched file.
2. Extract the complete archive to a directory in which you can write files. Do not run it directly from the archive or copy only WinRuler.exe. If a verified release provides different installation instructions, follow those instead.
3. The inspected 0.2.1 source requires Languages and Resources four parent levels above its **launch working directory**. A compatible example is:

```text
WinRuler/
├── Languages/en_US.db, en_GB.db, pl_PL.db
├── Resources/WinRuler.ico, About.png, Skin.png
└── Binaries/Windows/x64/Release/
    ├── WinRuler.exe
    └── runtime libraries supplied for this build
```

4. Use the supplied launch method. For the illustrated x64 Release layout, open the extracted root in PowerShell, then run:

```powershell
Push-Location 'Binaries/Windows/x64/Release'
try { .\WinRuler.exe } finally { Pop-Location }
```

For another build use its actual output folder (for example x86/Release or x64/GCC-Release). A shortcut's Start in field must point to the launch working directory. Do not launch from the repository/archive root while using this relative-path implementation. The external default language database and ICO must be available; About.png is needed for normal About presentation. Keep the supplied runtime libraries and resources intact. Any additional compiler runtime or OS requirements must come from the release's instructions; do not download DLLs from unknown sources.

5. Confirm the ruler starts. Right-click it, open Options and verify available languages. Close and reopen using the same launch method. WinRuler.db is created in the working directory by settings operations. Check that preferences persist.

## 3. Update and settings backup

Close WinRuler and identify its actual working directory. Copy the closed WinRuler.db into a separate backup location. If SQLite journal files remain or other processes are accessing the database, obtain a consistent backup before replacing anything. Keep the previous package and backup until the new release is verified. Install/extract the new complete package; do not mix DLLs and language packages across builds. If earlier settings use old color-key spellings, some colors may revert to defaults. A clean reset is performed by moving the closed WinRuler.db out of the working directory, not deleting the only copy, then launching the new application and reconfiguring preferences. To restore, close WinRuler and place a known compatible closed backup in its actual working directory after preserving the current file.

## 4. Remove or troubleshoot

For an extracted package close the application, preserve any wanted settings and remove only its extracted directory. If a future confirmed installer exists use its documented removal procedure. Do not remove shared runtime libraries from the OS. For launch problems check architecture, archive completeness, current working directory, external ICO/default language and supplied DLLs. For persistence problems check directory write permissions. Record the version, OS, architecture and exact error; see the [User Guide](user-guide.md).

Do not disable security software to run untrusted binaries. The example layout is derived from source and is not a test result for a published package.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Made installation runnable with source-derived directory example, exact CWD, PowerShell launch and standalone settings reset. |
| 0.3 | 2026-12-25 | Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed. |
