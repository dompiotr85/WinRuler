# Application Installation Guide

| Property | Value |
|---|---|
| Document ID | WR-USR-001 |
| Document version | 0.1 |
| Category | USR |
| Target audiences | END, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Before installing
WinRuler is a Windows desktop ruler. Consult the release notes and Platform Support Matrix for the architectures and operating systems actually offered by your release. Linux configurations are not evidence of an available supported Linux package. Obtain the release from the official project distribution channel; avoid untrusted repackaged copies.

## Installation
1. Select the release package matching your Windows architecture and read its release-specific instructions.
2. If a checksum is supplied, compare it with the downloaded file (PowerShell: `Get-FileHash -Algorithm SHA256 -LiteralPath 'path-to-package'`). A mismatch means the file should not be used.
3. If supplied as an archive, extract the complete package to a writable directory; do not run it directly from the archive or copy only the executable. If a release provides an installer, follow that release's instructions instead.
4. Preserve the supplied directory layout, including language and resource files and any required runtime libraries. Use the supplied launch method and working directory.
5. Start WinRuler and confirm the ruler appears, options open and language resources are available. Close and restart to verify settings persistence.

No specific installer, administrator requirement, runtime redistributable version or minimum Windows version is asserted by this guide; consult the release-specific requirements. Do not disable security software to launch an unknown binary.

## Updating
Close WinRuler. Back up `WinRuler.db` from the actual working directory before replacing files. Keep the previous package until the new version is verified. Install or extract the new package according to its release instructions; do not mix incompatible runtime libraries or language databases. If settings are incompatible, follow the recovery guide or release instructions. Verify startup and settings after updating.

## Removing the application
Close WinRuler. For an extracted package, remove the application directory only after preserving any desired settings and user files. For an installed package, use its documented uninstall procedure. Check the actual settings location separately. Do not delete unrelated shared runtime libraries.

## Troubleshooting installation
If startup fails, check architecture, package integrity, required libraries, resource layout, working directory and write permissions. Re-extract a clean package if files are missing. Record the version, OS, architecture and exact error for a project issue report. See the User Guide and Troubleshooting document for operation and settings issues.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
