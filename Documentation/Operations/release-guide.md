# Release Packaging and Distribution Guide

| Property | Value |
|---|---|
| Document ID | WR-OPS-001 |
| Document version | 0.1 |
| Category | OPS |
| Target audiences | END, DEV, MNT, QAE |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Purpose
Prepare a reproducible release from the accepted release state on `main`. Follow WR-GOV-001 and WR-QAS-001; this guide does not establish that a release pipeline already exists.

## Release preparation
Select the release version and scope on develop. Compare Version.txt, WRVersion.h, VS18/WinRuler.rc and all other version-bearing files at the selected revision. Check numeric and display versions, product/file metadata, About dialog, copyright and release notes; preserve intentional formatting differences. Resolve inconsistencies before acceptance. Confirm dependency pins, clean source state, approved changes and release-required build targets. Run QG-03 before integration and QG-04 on the final release state. Record commit and tag if used; never move an existing published tag silently.

## Runtime requirements and staging
Use clean staging directories per architecture. Collect the freshly built executable and required runtime libraries from the accepted build, not arbitrary DLLs from another installation. Determine dynamic dependencies using the build configuration and dependency inspection; verify architecture and runtime compatibility. Include required Languages and Resources content in the layout actually expected by the executable. The last known development layout uses relative paths and a significant working directory; do not assume copying the executable alone is sufficient. Include applicable license notices and release-selected documents from WR-MET-001. Exclude source-only documents, debug artifacts unless intentionally distributed, developer paths, personal data and developer WinRuler.db. Binaries/ is a known project area, not proof of the final package layout.

## Package verification
Extract or install into a clean test directory; test on representative supported Windows environments without relying on developer-only dependencies. Verify startup, language switching, settings creation/persistence, basic ruler operation, version display, resource access and normal exit. Check package architecture, file inventory, archive integrity and SHA-256 checksum. Test upgrade with a backed-up disposable settings database; document incompatible schemas and recovery instructions. Apply WR-QAS-003 and WR-QAS-002. Record results and block release if mandatory checks fail.

## Distribution
Publish only accepted artifacts to the intended GitHub Releases entry or other explicitly approved channel. Provide version, supported platforms, installation instructions, changes, known issues, checksums and applicable notices. Do not imply an installer, signing or automatic updates exist unless verified. Keep source and release documentation distributions separate. Verify uploaded assets by downloading and checking checksums. Retain release evidence and record publication date and source revision.

## Corrections and rollback
If a published package is defective, document impact, notify users, withdraw or clearly mark the affected asset as appropriate and prepare a corrected version through the same gates. Preserve release history and avoid silently replacing different bytes under the same identity. Recommend restoring backed-up settings only with a compatible application version.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
