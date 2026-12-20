# Documentation Standards and Governance

| Property | Value |
|---|---|
| Document ID | WR-GOV-002 |
| Document version | 0.3 |
| Category | GOV — Project Governance Documentation |
| Target audiences | ARC, DEV, CON, MNT |
| Priority | P1 — High |
| Status | Published |
| Distribution targets | source-code |
| Primary documentation requirement | DGR-078 |
| Last updated | 2026-12-20 |

## 1. Purpose and scope

This standard defines how WinRuler documentation is classified, identified, authored, reviewed, maintained and distributed. It applies to all project documentation, including architecture descriptions, technical specifications, developer and user guides, operational procedures, governance policies and structured documentation metadata.

The standard establishes the documentation operating model. It does not replace coding standards, contribution policies, technical specifications or release procedures. It applies to the complete source repository and to the selection of documentation distributed with compiled releases.

The normative terms **must** and **must not** express requirements; **should** expresses a recommended practice that may be adapted when justified.

## 2. Documentation principles

1. Every document must have exactly one primary category.
2. A document may target multiple audiences.
3. Classification must be determined by a document's purpose, not by its repository location.
4. Architecture documentation must describe structure, responsibilities and design decisions.
5. Technical documentation must describe implementation details.
6. Developer documentation must explain how to develop and extend the application.
7. User documentation must not require knowledge of the source code.
8. Structured project metadata must be kept separate from descriptive documentation.
9. Information must not be unnecessarily duplicated across documents.
10. Documentation must remain consistent with the actual implementation.

Documents must distinguish observed behavior, verified results, design intent and future work. A planned feature or configured build target must not be described as implemented, tested or supported without appropriate evidence.

## 3. Documentation Classification Model (DCM)

Each document has exactly one primary category from the following classification model.

| Code | Category | Purpose |
|---|---|---|
| PRJ | Project Documentation | Project overview, scope, platform support, release history and documentation navigation. |
| ARC | Architecture Documentation | System structure, subsystem boundaries, responsibilities, dependencies, ownership and architectural decisions. |
| TEC | Technical Documentation | Concrete implementation, interfaces, algorithms, data schemas, resource handling and behavior. |
| DEV | Developer Documentation | Development setup, build instructions, coding conventions and procedures for extending the application. |
| QAS | Quality Assurance Documentation | Test strategy, verification procedures, regression coverage and recorded verification results. |
| USR | User Documentation | Installation, operation, configuration and troubleshooting from the user's perspective. |
| OPS | Project Operations Documentation | Packaging, distribution, maintenance, recovery and operational workflows or plans. |
| GOV | Project Governance Documentation | Project rules, contribution practices, policies, licensing and documentation governance. |
| MET | Project Metadata | Structured project and documentation records used for identification, traceability and management. |

A document that serves multiple purposes must be classified according to its principal purpose. Secondary subjects should be addressed through references to the corresponding authoritative documents.

For example, the Dynamic Localization Engine (DLE) architecture belongs to ARC, its implementation specification belongs to TEC, and the language package development guide belongs to DEV. A root-level project policy may belong to GOV even though it is not located under the Governance directory.

Category and audience codes are separate namespaces. Identical codes in the two models do not have the same meaning.

## 4. Target Audience Classification

Every document must identify its intended audience or audiences.

| Code | Audience | Information needs |
|---|---|---|
| END | End Users | Installation, everyday use, configuration and troubleshooting. |
| DEV | Developers | Implementation, development environment, building and extending WinRuler. |
| ARC | Software Architects | System design, responsibilities, interfaces and design decisions. |
| QAE | Quality Assurance Engineers | Verification criteria, test cases, configurations and results. |
| CON | Contributors | Contribution workflow, development conventions and project policies. |
| MNT | Maintainers | Maintenance, release procedures, consistency, governance and long-term evolution. |
| ALL | All Audiences | General information applicable to all audience groups. |

Select audiences according to the actual content. A document may have multiple specific audience codes. Use ALL for a genuinely general-purpose document; it already encompasses the six specific audiences and does not need to be combined with them.

Audience assignment does not determine distribution. A document accessible in the source repository may address end users without being included in a compiled release.

## 5. Document Lifecycle Model (DLM)

Lifecycle status describes the state of a document, independently of its priority, implementation maturity and documentation gap coverage.

| Status | Meaning |
|---|---|
| Planned | Content is identified but substantive authoring has not started. An empty placeholder remains Planned. |
| Draft | Substantive content is being written or revised and has not completed review. |
| In Review | A reviewable draft has been prepared and submitted for verification and acceptance. |
| Approved | The project owner has accepted the reviewed content and any explicitly recorded limitations. |
| Published | Approved content has been made available at the authorized repository or distribution location. |
| Requires Update | Changes or discoveries have made an existing document inaccurate, incomplete or in need of revision. |
| Superseded | A newer document or formally designated replacement has taken over the document's role. |
| Archived | A document is retained for historical reference and is no longer actively maintained. |

The normal lifecycle is Planned → Draft → In Review → Approved → Published.

Review findings return a document to Draft when revision is necessary. A document that requires revision enters Requires Update and then follows the authoring and review cycle again. Superseded documents must identify their replacement when one exists. Archived material must not be presented as current guidance.

Approval and publication are distinct. A file's presence in a directory or repository does not establish approval. Publishing documentation does not authorize or certify a software release.

The document register records lifecycle status. Status must be updated on actual transitions, not in anticipation of completion.

## 6. Document Priority Model

| Code | Priority | Meaning |
|---|---|---|
| P0 | Critical | Documentation whose absence or inaccuracy blocks a critical activity or creates a critical project risk. |
| P1 | High | Essential documentation needed for reliable understanding, development, verification or release preparation. |
| P2 | Medium | Important documentation that improves completeness, consistency or maintainability. |
| P3 | Low | Useful supporting documentation with limited immediate impact. |
| P4 | Optional | Additional documentation that is beneficial but not essential. |

Priority determines relative importance, not lifecycle status or a calendar deadline. A document covering multiple primary gaps inherits the highest priority of those gaps. Dependencies may require a supporting document to be completed before a higher-priority document.

Retained or organizational files without a mapped gap may have no assigned DGR-derived priority. This absence is not an additional priority level and does not remove the file from the approved authoring sequence.

## 7. Document Identification System (DIS)

### 7.1 Document identifiers

Every registered document must have a unique, stable identifier in the form:

```text
WR-CATEGORY-SEQUENCE
```

CATEGORY is a DCM category code at the time of identification. SEQUENCE is a three-digit number scoped to that category, such as WR-ARC-001 or WR-GOV-002.

Identifiers must not contain lifecycle status, priority, application version or file extension. They must not be reassigned to another document. Renaming or moving a document must not change its ID. If an approved reclassification occurs, preserve the original identifier and update the current category in the register.

### 7.2 Documentation requirements

Documentation Gap Register (DGR) identifiers use the form DGR-NNN. Each gap has exactly one primary document. A primary document may cover multiple gaps. Cross-references to secondary documents are encouraged but do not constitute additional primary mappings.

The document register is the authoritative source of primary gap-to-document assignments. The reverse mapping must be derived from this record rather than independently maintained.

## 8. Document Metadata Model

### 8.1 Authoritative metadata records

Documentation metadata must be maintained consistently in the following source-code-only YAML files:

- WR-MET-001: `Documentation/Metadata/document-register.yml` — document inventory, current paths, classification, audience, lifecycle, priority, ownership, revision information, distribution targets and primary gap mappings.
- WR-MET-002: `Documentation/Metadata/gap-register.yml` — gap identifiers, item names, categories, audiences, coverage, priorities, actions and related components.

The documentation index (WR-PRJ-004) provides human-readable navigation. It is not a second editable register. Human-readable metadata displayed in a document must agree with the corresponding authoritative register record.

### 8.2 Document register field contract

The following table defines the approved document register serialization, including the field names, types and nullability accepted by the project owner.

| Field | Type | Meaning and validation |
|---|---|---|
| `document_id` | string | Required; unique, stable DIS identifier. |
| `title` | string | Required; official English document title. |
| `path` | string | Required; unique, repository-relative, case-correct path. |
| `category` | string | Required; one current DCM code. |
| `target_audiences` | list of strings | Required; one or more valid, distinct audience codes. |
| `status` | string | Required; one approved DLM status. |
| `priority` | string or null | P0–P4, or null when no priority is assigned. |
| `document_version` | string or null | Document revision, independent of application version; null until a revision exists. |
| `owner` | string or null | Accountable document owner; identify the responsible person or role before review. |
| `reviewer` | string or null | Responsible reviewer; identify before review. |
| `last_updated` | date or null | Date the document content was last substantively updated; ISO YYYY-MM-DD. |
| `last_reviewed` | date or null | Date of the most recently completed review; null if not reviewed. |
| `source_baseline` | string or null | Relevant Git revision or other evidence baseline; required when claims depend on a particular implementation revision. |
| `distribution_targets` | list of strings | Required; source-code, optionally release, without duplicates. |
| `primary_gap_ids` | list of strings | Stable DGR IDs; an empty list denotes no primary gap mapping. |

Use null for information not yet established; do not invent review dates, revisions, owners or verification results. The owner and reviewer may be the same person in a single-maintainer project, but review and acceptance remain explicit actions.

The document revision must be maintained independently of the application version. Git history remains the authoritative record of actual file changes. Source-dependent documentation must state the relevant application version or commit when needed to prevent ambiguity.

Do not insert structured front matter into files that must preserve a standard format, such as LICENSE. Their metadata belongs in the register.

## 9. Documentation coverage and traceability

The Documentation Coverage Assessment Model evaluates the actual documentary coverage of a requirement, not a document's lifecycle.

| Coverage | Meaning |
|---|---|
| Full | The required information is sufficiently and accurately documented against the relevant evidence. |
| Partial | Some required information exists, but material omissions or verification limitations remain. |
| Missing | The required information is not substantively documented. |
| Future | The requirement relates to a future capability or activity, rather than an existing implementation. |

Coverage must be assessed separately for each gap. One document may provide Full coverage for one gap and Partial coverage for another. An empty file provides no substantive coverage. An approved plan for future build automation does not prove that automation has been implemented.

Update the gap register when evidence changes. Preserve stable gap identifiers and record the actual status of coverage. The approved baseline contains 79 requirements mapped to 31 primary documents within the 39-file inventory; eight supporting files have no primary gap. These counts describe the initial inventory, not permanent limits or completion measurements.

## 10. Document Distribution Model (DDM)

### 10.1 Distribution targets

| Target | Meaning |
|---|---|
| source-code | Included in the complete source repository and its complete source-code distribution. |
| release | Included in compiled application release packages as selected documentation. |

Every registered document must include source-code in its distribution targets. A selected document may also include release. A release-only assignment is not valid.

One authoritative file must be maintained for both distribution targets. Do not maintain independently edited copies for binary and source distributions.

### 10.2 Approved initial release selection

The approved initial release documentation whitelist is:

| Document ID | Repository path |
|---|---|
| WR-PRJ-001 | `README.md` |
| WR-PRJ-002 | `Documentation/Project/platform-support-matrix.md` |
| WR-PRJ-003 | `CHANGELOG.md` |
| WR-USR-001 | `Documentation/User/installation-guide.md` |
| WR-USR-002 | `Documentation/User/user-guide.md` |
| WR-GOV-004 | `SECURITY.md` |
| WR-GOV-005 | `LICENSE` |

The initial inventory assigns source-code to all 39 files, with seven also assigned release and 32 assigned source-code only. Changes to the whitelist must be reflected in the document register and the release process.

This whitelist governs documentation selection, not the complete release package contents. Required notices, applicable third-party license obligations, runtime dependencies, executable files and resources must be assessed separately during packaging.

### 10.3 Branches and distribution

The develop branch is used for active development, including documentation. The main branch is the release branch. Both branches retain the complete documentation appropriate to their respective source revisions.

Binary release packaging selects approved, version-compatible documents from the corresponding release revision. It must not remove source-code-only documents from the main branch. Complete source-code distributions retain the documentation associated with their source revision.

Relative links within the binary package must resolve. Where a release-facing document needs to reference a source-code-only document, use an appropriate version-specific published repository link or provide sufficient standalone guidance. Do not introduce a dependency on an unavailable local file. The operational packaging procedure belongs to WR-OPS-001.

Distribution assignment is not a claim that a package has been built or published.

## 11. Repository organization and writing conventions

### 11.1 Directory and file naming

The Documentation directory contains the following PascalCase category directories: Project, Architecture, Technical, Development, QualityAssurance, User, Operations, Governance and Metadata.

Use lowercase English kebab-case filenames for new category documents, with .md for Markdown and .yml for YAML. Preserve the established root filenames README.md, CHANGELOG.md, CONTRIBUTING.md, CODE_OF_CONDUCT.md, SECURITY.md and LICENSE. The documentation entry point is Documentation/README.md.

Do not encode IDs, dates, priority, lifecycle status or release versions into target filenames. Keep paths stable when possible; update affected links and register records when a move is approved.

### 11.2 Content and formatting

Write repository documentation and commit messages in English. Use clear, consistent technical terminology and UTF-8 text. Preserve meaningful product and code identifiers exactly.

A descriptive document should start with a clear title and purpose, then organize content using meaningful Markdown headings in logical order. Include scope, prerequisites, procedures, behavior, limitations and references only where appropriate for its category and audience.

Use fenced code blocks with a suitable language identifier for commands, source excerpts and data examples. Clearly distinguish examples from actual values and tested procedures. Use tables for structured comparisons and small reference lists. Use diagrams when they clarify architecture or behavior; keep their labels and relationships consistent with the verified implementation.

Use relative Markdown links to documents in the same repository or package. Refer to stable document IDs for traceability. During phased authoring, identify pending references by document ID and avoid presenting empty placeholders as available guidance. Resolve necessary links before publication.

Keep descriptions concise without omitting information needed to use, reproduce or verify the documented behavior. Mandatory legal and policy formats are preserved rather than forced into a generic descriptive template.

## 12. Sources of truth and content ownership

Source code, actual build configuration, pinned dependency revisions, runtime data contracts and recorded verification results provide the evidence for implementation claims. Descriptive documentation interprets and explains this evidence; it must not become an independently maintained copy of implementation data.

| Shared information | Authoritative documentation or source |
|---|---|
| Application architecture and component relationships | WR-ARC-001 and the relevant subsystem architecture documents |
| DLE language package schema and translation key meanings | WR-TEC-004 and WR-TEC-005; actual language packages and source |
| Settings Persistence Engine (SPE) data contract | WR-TEC-007; actual settings implementation |
| Application version | Version.txt, WRVersion.h and Windows version resources; synchronization explained in WR-OPS-001 |
| Third-party dependency origins and revisions | Git submodule configuration and pinned gitlinks; preparation described in WR-DEV-002 |
| Verified platform support | WR-PRJ-002, supported by WR-QAS-002 evidence |
| Build and release procedure | WR-DEV-001, WR-DEV-002 and WR-OPS-001 according to their respective scopes |
| Documentation rules and metadata | WR-GOV-002 and WR-MET-001 |
| Release history | WR-PRJ-003 and corresponding published releases |

When implementation evidence conflicts with a descriptive document, investigate the discrepancy. Correct the documentation or raise an implementation issue as appropriate; do not assume that either an intended design or an outdated description reflects actual behavior.

## 13. Roles and responsibilities

| Role | Responsibility |
|---|---|
| Project owner | Accepts documentation standards and inventory changes, approves documents, authorizes publication and resolves policy decisions. |
| Document owner | Maintains accuracy, scope, relevance, traceability and updates for assigned documentation. |
| Author | Produces substantive English content using the approved model and relevant evidence. |
| Reviewer | Checks accuracy, completeness, consistency, audience suitability, format and traceability. |
| Maintainer | Keeps repository files, metadata records, navigation and distribution assignments synchronized. |
| Contributor | Follows project documentation and contribution standards, identifies affected documents and submits accurate changes. |

These are responsibilities, not a requirement for separate personnel. One person may perform several roles. No automated or independent approval is implied.

## 14. Authoring, review and change management

### 14.1 Authoring workflow

Follow the approved work-package order: DWP-01 Documentation Foundations; DWP-02 Software Architecture; DWP-03 Technical Specifications; DWP-04 Development and Quality Assurance; DWP-05 Release and User Documentation; DWP-06 Future Build Automation.

Work-in-progress limits are one active document being authored, one document under review and one active work package. Review prerequisites before beginning dependent documents. The project owner may reprioritize unblocked work when necessary, while preserving traceability and verification.

For each document:

1. Confirm its identifier, path, purpose, category, audiences, primary requirements and distribution.
2. Establish the relevant source baseline and inspect existing content before making changes.
3. Write substantive content and note unverified claims or limitations.
4. Check the draft against the evidence and resolve unnecessary duplication.
5. Submit it for review and address findings.
6. Obtain explicit owner acceptance.
7. Synchronize metadata, gap coverage and the documentation index.
8. Publish through the authorized repository workflow and verify the resulting location.

Until the structured registers exist, maintain these decisions in the reviewed planning baseline and record them in the registers when they are created. Do not mark a document as published merely because it has been drafted, reviewed or approved.

### 14.2 Maintenance triggers

Review affected documentation when changes occur in architecture, implementation, interfaces, database schemas, resources, dependencies, build configuration, supported platforms, user-visible behavior, packaging, security policies or governance rules.

Evaluate the impact on linked documents and release-facing guidance. A change to a shared contract must update its primary specification and any affected references, rather than creating duplicate descriptions.

For changes to classification, identification, metadata, priorities, primary mappings, distribution or lifecycle rules, obtain owner acceptance and update the relevant standard and register records. Preserve historical identifiers and Git history.

Existing policy and guide content must be preserved during migration. Do not remove legacy documentation until the replacement has been reviewed and the relevant links are updated. Retain the established license and policy texts unless a separately authorized change is necessary.

### 14.3 Definition of Done

A document is ready for approval when:

- Its identifier, title, category, audience and metadata are correct.
- Its primary requirements are addressed, or remaining coverage limitations are explicitly identified.
- Its implementation claims agree with the relevant evidence; assumptions and unverified behavior are distinguished.
- Terminology, scope, cross-references and formatting are consistent.
- Review findings are resolved or their remaining limitations explicitly accepted.
- The owner has accepted the content.

After authorized publication, verify the repository path, links, register lifecycle status and gap coverage. A document is not considered Published until that verification is complete.

Documentation completion does not establish software release readiness. Actual build verification, package integrity, version consistency and release authorization are separate requirements.

### 14.4 Documentation Commit Policy

WinRuler follows the principle of **One Logical Change — One Commit**.

- Commit each completed, logically coherent documentation change after the project owner has approved the document or change. Draft edits and individual formatting corrections need not produce separate commits.
- Include the approved document and the related changes to the document register, gap register and documentation index in the same commit when those records are affected. Update gap coverage only when supported by evidence; do not mark a document as Published before verifying its publication.
- A small group of interdependent foundation documents may be committed together when that constitutes one coherent change. In particular, the initial standard, gap register, document register and index establish the documentation management baseline together.
- Do not include unrelated implementation changes, generated files, empty future-document placeholders or unnecessary modifications to retained policies in the documentation commit.
- Write clear English commit messages describing the logical change. Do not rely on internal documentation identifiers as the commit subject.
- Perform active documentation work and commits on develop. Review selected changes before committing and verify each resulting local commit. The documentation workflow must propose a logical commit and a clear English commit message after each approved documentation change.
- A push is a separate, owner-directed operation, not a required step after each local commit. Accumulate coherent local commits as needed; push to the authorized remote develop branch only when the project owner decides to synchronize, for example at a work-package milestone. Do not force-push as part of routine documentation work.
- After the push, verify the expected repository paths and content. Record the resulting lifecycle and coverage changes in a subsequent metadata commit or the next related logical documentation commit, without claiming publication before it occurs.
- Integrate documentation from develop into main through the existing release workflow; do not merge to main merely because an individual document has been approved.

A retained document that requires no content changes must not be artificially modified to create a commit. Record its accepted state through the affected metadata and navigation files instead.

## 15. Related governance records

The following registered documents provide the supporting records and procedures for this standard:

- WR-MET-001 — Document Register.
- WR-MET-002 — Documentation Gap Register.
- WR-PRJ-004 — Documentation Index.
- WR-GOV-001 — Contribution and Branch Workflow.
- WR-OPS-001 — Release Packaging and Distribution Guide.

During the initial documentation work packages, these references identify planned or existing related documents without asserting that their target contents are already approved or published.
