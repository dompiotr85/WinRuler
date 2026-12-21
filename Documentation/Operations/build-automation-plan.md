# Build Automation Plan

| Property | Value |
|---|---|
| Document ID | WR-OPS-003 |
| Document version | 0.2 |
| Category | OPS |
| Target audiences | DEV, MNT, QAE |
| Status | Approved |
| Priority | P2 |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Purpose and status
This is a plan for progressive build automation, not an assertion that CI/CD is implemented. No tracked automation workflows were found in the repository tree at develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf` (application version 0.2.1). Apply WR-QAS-001 and WR-QAS-002. Prefer existing tools and repeatable local workflows before adding infrastructure.

## Implementation stages
| Stage | Scope | Exit evidence |
|---|---|---|
| 1 | Inventory targets, dependencies, commands and output paths | Reviewed matrix and repeatable manual build records |
| 2 | Script local environment and dependency preflight | Correct detection of missing or incompatible prerequisites |
| 3 | Script selected clean builds and diagnostic capture | Reproducible target builds with reliable exit codes and logs |
| 4 | Automate artifact, version and language package checks | Known valid and invalid fixtures produce expected results |
| 5 | Add optional hosted or self-hosted CI for supported targets | Reproducible runner setup, retained evidence and controlled failures |
| 6 | Automate release staging and selected smoke/regression checks | Verified package inventory, checksums and explicit release approval |

Stages are progressive and may overlap; no mandatory dates, CI provider or test framework are selected. Do not add a platform to supported scope merely to increase automation coverage.

## Technical design
Parameterize target ID, source revision, configuration, architecture, toolchain and output location. Resolve pinned dependencies from the repository. Keep source, build output, staging and disposable test data separate. Fail clearly on missing prerequisites; never silently change dependency versions. Capture compiler/linker diagnostics and exit status. Check artifact identity and freshness. Use read-only language package checks and isolated settings databases. Preserve manual linguistic and GUI verification where automation cannot provide reliable evidence.

### Baseline-specific automation hazards

Begin from the eight verified target declarations in WR-QAS-002. Validate the two exact gitlinks, compiler/toolset and generated SQLite amalgamation; do not resolve upstream master automatically. Treat MSVC and GCC artifacts separately. Detect Code::Blocks Windows post-build wildcard DLL deletion; do not stage unrelated DLLs in the build output directory. Verify staged CWD layout (four parent traversals to Languages/ and Resources/) and isolate generated WinRuler.db. Check actual package architecture and VS version-resource consistency; Code::Blocks has no explicit VERSIONINFO declaration. Add negative fixtures for missing resource/locale/incorrect keys, but never run invalid production data in a user's application. CI and publication remain future work.

## Evidence and security
Associate automation runs with WR-QAS-001 records and the exact source baseline. Retain logs and checksums according to evidence needs; avoid committing large transient outputs. Do not embed credentials or personal data in scripts or logs. If CI is introduced, use least-privilege credentials, controlled runner images and pinned dependencies/actions where practical. Untrusted changes must not gain release publishing privileges. Require explicit acceptance before publishing release assets; automated success alone is not release approval.

## Maintenance and acceptance
Start with the Windows targets that are actually used. Expand based on risk, repeatability and maintenance cost. Verify scripts against positive and negative cases; document prerequisites, invocation and failure recovery. Review changes to build configuration, dependencies and packaging alongside scripts. Record implementation status separately from this plan; DGR-075 remains Future until implementation evidence supports a change under the gap governance rules.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Confirmed absence of tracked workflows and added source-specific automation risks without declaring implementation. |
