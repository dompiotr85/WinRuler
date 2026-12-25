# Documentation Index

| Property | Value |
|---|---|
| Document ID | WR-PRJ-004 |
| Document version | 0.3 |
| Category | PRJ — Project Documentation |
| Target audiences | ALL — All Audiences |
| Status | Approved |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

Welcome to the WinRuler documentation index. This page is the navigation entry point for the complete project documentation in the source repository. Use it to find the appropriate guide, specification, policy or metadata record.

Windows is the primary development platform. Linux and macOS are portability targets; see the [Platform Support Matrix](Project/platform-support-matrix.md) for the distinction between architectural portability and verified support.

## Start here

Choose the section that best matches what you need.

| Audience | Where to start |
|---|---|
| End Users (END) | [User Documentation](#user-documentation-usr) for installation, operation and troubleshooting; [Project Documentation](#project-documentation-prj) for platform support and release history. |
| Developers (DEV) | [Developer Documentation](#developer-documentation-dev) for setup, building and coding conventions; [Technical Documentation](#technical-documentation-tec) for implementation details. |
| Software Architects (ARC) | [Architecture Documentation](#architecture-documentation-arc) for structure, responsibilities and subsystem integration. |
| Quality Assurance Engineers (QAE) | [Quality Assurance Documentation](#quality-assurance-documentation-qas) for test strategy and verification. |
| Contributors (CON) | [Developer Documentation](#developer-documentation-dev) and [Project Governance Documentation](#project-governance-documentation-gov) for contribution, coding and project rules. |
| Maintainers (MNT) | [Project Operations Documentation](#project-operations-documentation-ops), [Project Governance Documentation](#project-governance-documentation-gov) and [Project Metadata](#project-metadata-met) for maintenance, release preparation and documentation management. |
| All Audiences (ALL) | [Project Documentation](#project-documentation-prj) for the project overview and release information. |

## Documentation by category

This index follows the approved Documentation Classification Model. Each registered document appears in exactly one category. The audience navigation above may direct several audiences to the same category.

The availability column is a navigation snapshot derived from the document register, not an independent lifecycle record:

- **Approved; publication pending:** content has been accepted. The relative link points to its approved target location and becomes usable once the corresponding file has been placed there. Repository publication has not yet been verified.
- **Published; verified on develop:** the approved document revision was verified at its repository path on the remote development branch. This does not imply publication in a binary release.
- **Approved; local commit reported:** the project owner confirms a local commit; remote publication has not been verified.
- **In Review; owner acceptance pending:** the reviewable revision is submitted for owner acceptance; its link resolves once placed in the repository.
- **Draft; review pending:** a substantive draft is being prepared for owner review and is not yet approved guidance.
- **Planned target revision:** the target document is not ready to be presented as current guidance. The title is listed without an active link. A legacy file or policy may already exist.
- **This document (approved; publication pending):** the accepted index awaiting verified placement in the repository.
- **Existing policy; approved:** the retained policy exists in the repository and has been accepted by the project owner.

All 39 registered paths were verified at remote develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf` on 2026-12-21. Unchanged approved substantive revisions are recorded as Published; corrected substantive revisions in this review package are Approved under delegated review and await repository integration and remote publication. This does not imply runtime verification or a published binary.

Do not use a planned item as a source of instructions or assume that a configured feature, build, platform or release has been verified simply because its documentation is listed.

### Project Documentation (PRJ)

| Document ID | Document | Availability |
|---|---|---|
| WR-PRJ-001 | [Project Overview](../README.md) | Approved; publication pending |
| WR-PRJ-002 | [Platform Support Matrix](Project/platform-support-matrix.md) | Approved; publication pending |
| WR-PRJ-003 | [Release Notes and Changelog](../CHANGELOG.md) | Approved; publication pending |
| WR-PRJ-004 | Documentation Index | This document (approved; publication pending) |

### Architecture Documentation (ARC)

| Document ID | Document | Availability |
|---|---|---|
| WR-ARC-001 | [Software Architecture Overview](Architecture/software-architecture-overview.md) | Approved; publication pending |
| WR-ARC-002 | [Application Core Architecture](Architecture/application-core-architecture.md) | Approved; publication pending |
| WR-ARC-003 | [DLE Architecture](Architecture/dle-architecture.md) | Approved; publication pending |
| WR-ARC-004 | [SPE Architecture](Architecture/spe-architecture.md) | Approved; publication pending |
| WR-ARC-005 | [DLE and SPE Integration Architecture](Architecture/dle-spe-integration.md) | Approved; publication pending |
| WR-ARC-006 | [GUI Architecture](Architecture/gui-architecture.md) | Approved; publication pending |

### Technical Documentation (TEC)

| Document ID | Document | Availability |
|---|---|---|
| WR-TEC-001 | [Application Core Technical Specification](Technical/application-core-technical-specification.md) | Approved; publication pending |
| WR-TEC-002 | [Application Resources Specification](Technical/application-resources.md) | Published; verified on develop |
| WR-TEC-003 | [DLE Technical Specification](Technical/dle-technical-specification.md) | Approved; publication pending |
| WR-TEC-004 | [Language Database Specification](Technical/language-database-specification.md) | Published; verified on develop |
| WR-TEC-005 | [Translation Key Registry](Technical/translation-key-registry.md) | Approved; publication pending |
| WR-TEC-006 | [SPE Technical Specification](Technical/spe-technical-specification.md) | Approved; publication pending |
| WR-TEC-007 | [Settings Database Specification and Key Registry](Technical/settings-database-specification.md) | Approved; publication pending |
| WR-TEC-008 | [Ruler Technical Specification](Technical/ruler-technical-specification.md) | Published; verified on develop |
| WR-TEC-009 | [GUI Components Technical Specification](Technical/gui-components-technical-specification.md) | Published; verified on develop |
| WR-TEC-010 | [Extended File Picker Technical Specification](Technical/extended-file-picker-technical-specification.md) | Published; verified on develop |

### Developer Documentation (DEV)

| Document ID | Document | Availability |
|---|---|---|
| WR-DEV-001 | [Development Guide](Development/development-guide.md) | Approved; publication pending |
| WR-DEV-002 | [Third-Party Dependency and Build Guide](Development/third-party-build-guide.md) | Approved; publication pending |
| WR-DEV-003 | [Language Package Development Guide](Development/language-package-development-guide.md) | Published; verified on develop |
| WR-DEV-004 | [Coding Style Guide](Development/coding-style.md) | Approved; publication pending |

### Quality Assurance Documentation (QAS)

| Document ID | Document | Availability |
|---|---|---|
| WR-QAS-001 | [Test Strategy and Regression Testing](QualityAssurance/test-strategy.md) | Published; verified on develop |
| WR-QAS-002 | [Build Verification Matrix](QualityAssurance/build-verification-matrix.md) | Approved; publication pending |
| WR-QAS-003 | [Language Package Consistency Verification](QualityAssurance/language-package-verification.md) | Approved; publication pending |

### User Documentation (USR)

| Document ID | Document | Availability |
|---|---|---|
| WR-USR-001 | [Application Installation Guide](User/installation-guide.md) | Approved; publication pending |
| WR-USR-002 | [User Guide and Troubleshooting](User/user-guide.md) | Approved; publication pending |

### Project Operations Documentation (OPS)

| Document ID | Document | Availability |
|---|---|---|
| WR-OPS-001 | [Release Packaging and Distribution Guide](Operations/release-guide.md) | Approved; publication pending |
| WR-OPS-002 | [Settings Data Lifecycle and Recovery](Operations/settings-data-recovery.md) | Approved; publication pending |
| WR-OPS-003 | [Build Automation Plan](Operations/build-automation-plan.md) | Approved; publication pending |

### Project Governance Documentation (GOV)

| Document ID | Document | Availability |
|---|---|---|
| WR-GOV-001 | [Contribution and Branch Workflow](../CONTRIBUTING.md) | Published; verified on develop |
| WR-GOV-002 | [Documentation Standards and Governance](Governance/documentation-standard.md) | Published; verified on develop |
| WR-GOV-003 | [Code of Conduct](../CODE_OF_CONDUCT.md) | Published; verified on develop |
| WR-GOV-004 | [Security Reporting Policy](../SECURITY.md) | Published; verified on develop |
| WR-GOV-005 | [Project License](../LICENSE) | Published; verified on develop |

### Project Metadata (MET)

| Document ID | Document | Availability |
|---|---|---|
| WR-MET-001 | [Document Register](Metadata/document-register.yml) | Approved; publication pending |
| WR-MET-002 | [Documentation Gap Register](Metadata/gap-register.yml) | Approved; publication pending |

## Documentation distribution

The complete source repository contains the documentation appropriate to its source revision. The compiled release includes only documents selected for the release target in the document register. This index itself belongs to the source-code distribution.

Readers of a compiled release should use the accompanying user and project documentation. Developer guides, architecture and technical specifications, internal operational procedures and structured metadata remain in the full source distribution.

## Keeping this index current

The Document Register (WR-MET-001) is the authoritative document inventory, including classifications, lifecycle statuses, distribution targets and primary requirement mappings. The Documentation Gap Register (WR-MET-002) records documentary coverage.

When a document becomes available, verify its repository path and replace its unlinked title with a repository-relative link. Update its availability label to match the verified state. Keep the document in its primary category, and update this index when a registered title, path or availability changes. Do not copy document specifications, requirement records or detailed metadata into the index.

For the governing rules, see the Documentation Standards and Governance document (WR-GOV-002) in the governance category above.
