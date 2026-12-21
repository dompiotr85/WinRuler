# Language Package Consistency Verification

| Property | Value |
|---|---|
| Document ID | WR-QAS-003 |
| Document version | 0.2 |
| Category | QAS — Quality Assurance Documentation |
| Target audiences | QAE, DEV, CON |
| Status | Approved |
| Priority | P1 — High |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This document defines the verification of WinRuler language packages used by the Dynamic Localization Engine (DLE). It covers database accessibility and integrity, schema, metadata, translation keys and values, format contracts, linguistic completeness, runtime localization, acceptance and evidence. It applies to the reference package `en_US.db` and all maintained packages, including `en_GB.db` and `pl_PL.db`.

The document consolidates decisions 7.1–7.11 made on 2026-12-21. Decisions 7.1 and 7.2 were explicitly approved by the project owner; decisions 7.3–7.11 were approved under the owner's delegation. The project owner approved the document on 2026-12-21. It does not redefine the database schema, translation key registry, language package development policies or application-wide QA model.

This review uses remote develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`, application version 0.2.1. The source and packages are byte-identical to the earlier implementation baseline `2867d6ce0410c2e7c1c70a9f543bcdd04339d7ae`. This is a verification specification with a static database evidence snapshot (section 14), not a claim of runtime or linguistic acceptance.

## 2. Verification model

WinRuler adopts the **Reference-Based Branch-Aligned Hybrid Verification Model** (decision 7.1). Technical checks may be manual, semi-automated or automated; linguistic and runtime checks require suitable contextual evidence. Risk-based selection must not waive mandatory acceptance criteria.

| ID | Principle | Requirement |
|---|---|---|
| LPV-01 | Reference-Based Verification | Use en_US as the reference key set aligned with source and WR-TEC-005. |
| LPV-02 | Multilayer Verification | Evaluate distinct layers of package correctness. |
| LPV-03 | Database Integrity | Each maintained package must be an integral SQLite database. |
| LPV-04 | Schema Compliance | Verify against WR-TEC-004. |
| LPV-05 | Metadata Validity | Verify metadata against the applicable specification. |
| LPV-06 | Translation Key Synchronization | Apply TKS-01–TKS-15 in WR-DEV-003. |
| LPV-07 | Translation Value Validity | Require nonempty, technically valid values. |
| LPV-08 | Format Contract Compatibility | Preserve required formatting contracts. |
| LPV-09 | Linguistic Completeness | Apply TCP-01–TCP-18 in WR-DEV-003. |
| LPV-10 | Runtime Localization Verification | Verify actual DLE behavior. |
| LPV-11 | Branch-Aligned Acceptance | Apply the criteria for develop and main. |
| LPV-12 | Risk-Based Verification Scope | Select checks by risk and impact without omitting mandatory criteria. |
| LPV-13 | Coordinated Change Verification | Verify coordinated source, registry and package changes. |
| LPV-14 | Non-Destructive Verification | Do not automatically modify verified packages. |
| LPV-15 | Tool Independence | Do not mandate a particular tool or framework. |
| LPV-16 | Progressive Automation | Progressively automate repeatable technical checks. |
| LPV-17 | Evidence and Traceability | Manage results and evidence under WR-QAS-001. |
| LPV-18 | Repeatability | Make verification repeatable against an identified Source Baseline. |
| LPV-19 | Explicit Acceptance | A successful individual check does not imply package acceptance. |
| LPV-20 | Continuous Improvement | Improve procedures from defects and experience. |

## 3. Reference baseline and verification scope

Decision 7.2 adopts the **Revision-Aligned Coordinated Reference Baseline and Risk-Based Verification Scope Model**. A Source Baseline identifies the source revision and relevant working state. A Reference Baseline is the coordinated set of reference inputs. Verification Scope identifies the packages, changes and checks being evaluated.

The core reference consists of source code, `en_US.db` and WR-TEC-005. WR-TEC-003 and WR-TEC-004 define technical requirements; WR-DEV-003 defines package policies; WR-QAS-001 governs verification and acceptance. Resolve conflicts through coordinated correction rather than silently treating any one conflicting source as correct. Identify the branch, commit and relevant uncommitted changes; preserve a reproducible snapshot or equivalent evidence when checking a working tree. A commit identifier alone does not identify uncommitted content.

| ID | Scope | Application |
|---|---|---|
| VS-01 | Targeted Verification Scope | A particular change, package value or group of keys. |
| VS-02 | Package-Level Verification Scope | All applicable layers for an individual package. |
| VS-03 | Cross-Package Verification Scope | Consistency of maintained packages with the coordinated reference. |
| VS-04 | Integrated Localization Verification Scope | Interactions of packages, DLE, SPE and GUI. |
| VS-05 | Release Verification Scope | All maintained packages and mandatory release criteria. |

Scopes may overlap and do not replace WR-QAS-001 test classification. A typo correction may use VS-01; adding a package may require VS-02–04; changing a shared key or format contract requires VS-03 and relevant runtime checks; release verification uses VS-05. Expand scope when impact is uncertain or unexpected discrepancies arise.

| ID | Principle | Requirement |
|---|---|---|
| RBVS-01 | Coordinated Reference Baseline | Align source, en_US and WR-TEC-005. |
| RBVS-02 | Source Code Alignment | Match implementation requirements of the relevant revision. |
| RBVS-03 | Reference Package Authority | Use en_US as reference for keys and values. |
| RBVS-04 | Translation Key Registry Alignment | Align WR-TEC-005 with source and reference package. |
| RBVS-05 | Specification Compliance | Apply WR-TEC-003 and WR-TEC-004. |
| RBVS-06 | Policy Compliance | Apply WR-DEV-003 and WR-QAS-001. |
| RBVS-07 | Reference Baseline Validation | Establish reference correctness before accepting other packages against it. |
| RBVS-08 | Reference Conflict Resolution | Analyze and coordinate corrections to conflicting reference inputs. |
| RBVS-09 | Revision Identification | Identify the Source Baseline unambiguously. |
| RBVS-10 | Working State Identification | Identify relevant uncommitted changes. |
| RBVS-11 | Branch Context Awareness | Apply branch-specific acceptance criteria. |
| RBVS-12 | Cross-Revision Consistency | Do not combine incompatible source, package and documentation revisions. |
| RBVS-13 | Temporary Divergence Handling | Permit temporary divergence only under WR-DEV-003. |
| RBVS-14 | Maintained Package Identification | Identify maintained packages in scope. |
| RBVS-15 | Explicit Verification Scope | Define objective and scope. |
| RBVS-16 | Risk-Based Scope Selection | Select scope according to risk and consequences. |
| RBVS-17 | Change Impact Analysis | Consider direct and indirect effects. |
| RBVS-18 | Multilayer Scope Selection | Select all applicable verification layers. |
| RBVS-19 | Cross-Package Consistency Scope | Check all maintained packages for shared key or contract changes. |
| RBVS-20 | Integrated Localization Scope | Perform relevant functional and integration checks for DLE changes. |
| RBVS-21 | Release Scope Completeness | Cover all maintained packages and mandatory release criteria. |
| RBVS-22 | Scope Escalation | Expand scope for unexpected results, uncertain impact or discrepancies. |
| RBVS-23 | Scope Limitation Transparency | Record and justify exclusions and limitations. |
| RBVS-24 | Scope Traceability and Repeatability | Make scope, reference and results traceable and repeatable under WR-QAS-001. |

## 4. Database integrity verification

Decision 7.3 adopts the **Specification-Driven Multilayer Database Integrity and Schema Verification Model**.

| ID | Layer | Objective |
|---|---|---|
| DVL-01 | Database Accessibility | Verify file availability and readability. |
| DVL-02 | Database Integrity | Verify SQLite internal integrity. |
| DVL-03 | Schema Compliance | Verify the normative schema. |
| DVL-04 | Structural Consistency | Compare logical structure against the validated reference. |
| DVL-05 | Application Compatibility | Verify compatibility with DLE database access requirements. |

Open existing files read-only where possible; avoid accidentally creating a missing database. Distinguish access failures caused by paths, permissions or environment from confirmed corruption. Use a consistent snapshot, including any relevant SQLite journal state, rather than copying a database during active writes without appropriate safeguards.

```sql
PRAGMA quick_check;
PRAGMA integrity_check;
PRAGMA foreign_key_check;
```

These are illustrative SQLite checks. A successful integrity or quick check returns `ok`; foreign key checking returns no violation rows when applicable. `quick_check` omits some checks performed by `integrity_check`, and neither replaces foreign key verification. Use full integrity checks for all maintained packages before release; select appropriate checks during development according to risk. Capture diagnostic output. A failed prerequisite may block subsequent checks; do not report unexecuted checks as failed or passed.

## 5. Database schema verification

WR-TEC-004 is the normative schema authority. Inspect required tables, columns, declared types, primary keys, constraints, indexes, defaults and other applicable objects. Evaluate additional objects against the specification and DLE compatibility. Do not infer new mandatory schema elements from an example or from an unvalidated reference package.

```sql
SELECT type, name, tbl_name, sql
FROM sqlite_schema
ORDER BY type, name;
PRAGMA table_info('language_info');
PRAGMA table_info('translations');
PRAGMA index_list('translations');
```

Use additional inspection such as `table_xinfo`, `index_xinfo`, `foreign_key_list` and examination of schema SQL where needed to establish constraints or properties not exposed by the basic queries. Compare logical structure, not binary file identity or SQL whitespace. Confirm DLE-required read operations against WR-TEC-003 and source; runtime verification remains separate. Negative tests must use isolated copies or dedicated fixtures.

| ID | Principle | Requirement |
|---|---|---|
| DISV-01 | Database Accessibility Verification | Verify accessibility and readability in the relevant environment. |
| DISV-02 | SQLite Format Validity | Require a valid SQLite database. |
| DISV-03 | Database Integrity Verification | Verify internal integrity. |
| DISV-04 | Risk-Based Integrity Check Selection | Select integrity checks by risk and scope. |
| DISV-05 | Release Integrity Verification | Perform full integrity checks on all maintained release packages. |
| DISV-06 | Conditional Referential Integrity Verification | Check foreign keys where applicable. |
| DISV-07 | Specification-Driven Schema Verification | Use WR-TEC-004 as normative schema authority. |
| DISV-08 | Required Table Verification | Check all required tables. |
| DISV-09 | Required Column Verification | Check required columns and their compliance. |
| DISV-10 | Declared Data Type Verification | Check declared types against specification. |
| DISV-11 | Primary Key Verification | Check required primary keys. |
| DISV-12 | Constraint Verification | Check all required constraints. |
| DISV-13 | Conditional Schema Element Verification | Check indexes, defaults and other applicable elements. |
| DISV-14 | Additional Schema Element Assessment | Evaluate additional elements against specification and compatibility. |
| DISV-15 | Validated Reference Schema | Validate en_US against WR-TEC-004 before using its schema as reference. |
| DISV-16 | Cross-Package Structural Consistency | Require common structural requirements across maintained packages. |
| DISV-17 | Logical Schema Comparison | Compare logical schema rather than binary files. |
| DISV-18 | Application Database Compatibility | Verify DLE database access requirements. |
| DISV-19 | Coordinated Schema Change Verification | Verify coordinated package, documentation and application changes. |
| DISV-20 | Non-Destructive Database Verification | Standard verification must not modify packages. |
| DISV-21 | Read-Only Verification Preference | Prefer read-only controls where technically possible. |
| DISV-22 | Isolated Negative Testing | Use isolated copies or dedicated negative fixtures. |
| DISV-23 | Verification Dependency Awareness | Record checks blocked by failed prerequisites correctly. |
| DISV-24 | Branch-Aligned Structural Acceptance | Accepted develop and main states meet mandatory integrity and structural requirements. |
| DISV-25 | Independent Verification Results | Distinguish integrity, schema and compatibility results under WR-QAS-001. |
| DISV-26 | Database Verification Traceability | Link results to package, baseline, scope and evidence. |

## 6. Language package metadata verification

Decision 7.4 adopts the **Specification-Driven Context-Aware Metadata Verification Model**. Verify the `language_info` structure and records according to WR-TEC-004. Inspect required field presence, cardinality, declared and actual value types where applicable, nonempty values and domain restrictions. The following field inventory is based on the established package design; exact types and constraints remain governed by WR-TEC-004.

| Field | Verification objective |
|---|---|
| locale_identifier | Valid identifier under the specification; consistent with package filename and intended locale. |
| language_name | Correct language designation according to the specification. |
| native_language_name | Correct native-language designation. |
| author | Optional TEXT authorship metadata; NULL or empty is allowed by WR-TEC-004. Preserve legitimate differences. |
| version | INTEGER, positive, within signed 32-bit range; default 1. This is not the application version or schema migration version. |

Check for conflicting locale identifiers across maintained packages and verify discovery/display behavior where relevant. Do not require package-specific names, authors or versions to equal en_US unless an existing requirement explicitly mandates it. Do not invent a version increment rule or locale grammar. Record metadata defects separately from translation defects.

## 7. Translation key consistency verification

Decision 7.5 adopts the **Coordinated Reference-Based Translation Key Verification Model**. Apply TKS-01–TKS-15 without alteration. Derive the expected key inventory from the coordinated source, WR-TEC-005 and validated reference package. Account for indirect or dynamically constructed keys if present; a simple text search is not proof of completeness.

For expected set E and package set P, identify missing keys E minus P and unexpected keys P minus E. E is the coordinated registered set, including explicitly retained identifiers not currently consumed by code: at this baseline, common.button.cancel is recorded as retained/unreferenced in WR-TEC-005. It is not an unexpected package discrepancy, and its presence is not a reason to delete it. Separately report unreferenced registry entries for review. Independently check duplicates using the actual key column and applicable comparison semantics. A set comparison alone hides duplicates. Respect exact key identity and the application's lookup semantics; do not normalize case or whitespace unless required by the specification.

Report each discrepancy with package, key, expected and actual state, baseline and relevant source or registry reference. For additions, removals and renames, verify coordinated changes across source, registry and maintained packages. Preserve valid translations and metadata. Do not automatically delete, rename or populate keys as part of verification. Temporary working-state divergence does not qualify as accepted develop or release state.

## 8. Translation value verification

Decision 7.6 adopts the **Context-Aware Translation Value and Format Contract Verification Model**. Verify values against WR-DEV-003 and their actual use in DLE. Check missing, NULL, empty or otherwise invalid values according to the specification, valid text decoding and Unicode handling, unintended control characters, technical placeholders and contextually inappropriate whitespace. Whitespace, line breaks and punctuation may be meaningful; evaluate rather than indiscriminately trim or normalize.

A valid reference value temporarily retained under the controlled develop policy is not a technical placeholder merely because it is untranslated. Technical validity and linguistic completeness are separate outcomes. Do not require equal lengths or identical text across locales. Verify actual SQLite value types where relevant rather than relying solely on declared column affinity.

## 9. Translation format contract verification

For each key with a formatting contract, identify the consuming source operation and expected argument types, counts, positions and escaping rules. Verify compatible placeholders, literal percent signs, mnemonic markers, line breaks and other required tokens using the actual formatting mechanism. Do not impose a universal placeholder syntax on all translations. Allow locale-specific argument reordering only when supported by the consuming API and contract.

For example, a printf-style string consuming an integer must retain a compatible integer conversion; a literal percent sign must follow that formatter's escaping rules. A menu mnemonic may differ between languages while preserving the required mnemonic behavior. Accelerators defined in code must not be confused with translated mnemonic markers. Verify collisions or unusable mnemonics in their actual GUI context where relevant.

Static checks should be supplemented by controlled runtime formatting tests for changed or high-risk contracts. Do not execute malformed format strings with incompatible arguments merely to observe failure; use safe validation or isolated negative fixtures. Report key, locale, expected contract, actual contract and source location.

## 10. Linguistic completeness verification

Decision 7.7 adopts the **Controlled Branch-Aligned Linguistic Completeness Verification Model**. Apply TCP-01–TCP-18 and the release checklist in WR-DEV-003. Review meaning, terminology, grammar, locale conventions and UI context. Distinguish confirmed translations, valid intentionally identical values, pending translation and pending review. Identical text is not proof of incompleteness (for example, product names or shared terminology).

The reference package must be fully linguistically complete on develop and main. Other maintained packages on develop may contain only consciously accepted, tracked pending translation or review items using technically valid reference values or preserved valid existing values. Record affected keys, locale, reason and disposition using the existing project workflow. No empty values or technical placeholders are permitted as an exception. Main requires full linguistic completeness and no unresolved pending items. Automated equality checks can identify review candidates but cannot establish linguistic correctness. A reviewer with suitable language competence must assess uncertain cases before release acceptance.

## 11. Runtime localization verification

Decision 7.8 adopts the **Risk-Based Integrated Runtime Localization Verification Model**. Use the actual build, package set and controlled environment associated with the Source Baseline. Select cases according to risk, change impact and release scope. The following is a scenario catalogue, not a set of allocated test case IDs or executed results.

| Scenario | Expected verification objective |
|---|---|
| Package discovery and loading | Maintained packages are recognized and loaded as specified. |
| Startup language | Startup behavior follows DLE and SPE requirements. |
| Dynamic language switching | Supported language changes update applicable components without unintended state loss. |
| Main frame and menus | Labels, tooltips, mnemonics and code-defined accelerators remain correct. |
| Context menus | Rebuilt menus use the selected language and retain correct actions. |
| Dialogs | About, License, New Ruler Length and Options dialogs follow their localization requirements. |
| Extended file picker | Applicable titles, labels and controls update according to DLE requirements. |
| Ruler and markers | Localized labels and measurement symbols remain correct without affecting measurement behavior. |
| Application messages | Applicable messages use correct values and formatting. |
| Settings persistence | Selected language persists and is restored according to SPE requirements. |
| Repeated switching | Relevant GUI components remain synchronized and application state remains valid. |
| Invalid or unavailable package | Behavior conforms to documented error handling; no assumed fallback policy. |
| Layout and readability | Text is usable in relevant GUI contexts, including supported display conditions. |

The native color dialog remains outside DLE scope under the accepted architecture decision; its operating-system language is not a DLE defect. Verify the localized surrounding controls where applicable. Test malformed or unavailable packages only in isolated environments. Record environment, build, locale transitions, expected and actual results and evidence under WR-QAS-001.

## 12. Branch-based acceptance criteria

Decision 7.9 adopts the **Risk-Based Branch-Aligned Language Package Acceptance Model**. Apply WR-QAS-001 quality gates QG-01 through QG-04 and WR-DEV-003 policies. The table concerns accepted branch states, not every intermediate local edit.

| Criterion | develop | main |
|---|---|---|
| Accessibility and integrity | Required | Required |
| Full integrity check | Risk-based | Required for all maintained packages |
| Schema and structural consistency | Required | Required |
| Metadata validity | Required | Required |
| Coordinated key consistency | Required | Required |
| Technical value and format validity | Required | Required |
| Reference linguistic completeness | 100% | 100% |
| Other package linguistic completeness | Only controlled tracked exceptions | 100%; no unresolved items |
| Runtime verification | Risk and impact based | Release scope |
| Evidence and traceability | Required | Required |

A conditional acceptance under the general QA model cannot waive mandatory language package policies. Apply the existing defect severity and disposition rules; unresolved mandatory structural or technical violations prevent acceptance. Temporary divergence in working copies or temporary branches is not an accepted develop state. Release readiness and release state verification must use the relevant release baseline; earlier evidence is reusable only when its applicability is established.

## 13. Verification procedure

1. Identify the verification objective, Source Baseline, branch, working state, maintained packages and applicable scopes.
2. Review change impact and mandatory acceptance criteria; identify applicable test cases and environment.
3. Establish and validate the coordinated Reference Baseline; resolve or record conflicts before relying on it for acceptance.
4. Verify database accessibility, integrity, schema and DLE access compatibility using non-destructive controls.
5. Verify metadata, translation key inventory, values and formatting contracts.
6. Review linguistic completeness and reconcile pending items with WR-DEV-003.
7. Execute applicable runtime and regression cases on the identified build and environment.
8. Record individual execution states, verdicts, evidence, limitations and defects under WR-QAS-001.
9. Correct defects through the normal development workflow; reverify affected scope and regression impact against the updated baseline.
10. Evaluate the applicable quality gate and record explicit acceptance or rejection. Do not infer acceptance from a partial successful check.

For release verification, confirm all maintained packages, full integrity checks, structural and technical compliance, full linguistic completeness, relevant runtime results, evidence and closure of mandatory issues. Use the existing release checklist in WR-DEV-003 rather than replacing it.

## 14. Verification results and evidence

Decision 7.10 adopts the **Repository-Centered Hybrid Verification Evidence and Reporting Model**. Use WR-QAS-001 test case, execution, run and defect identifiers and metadata; this document introduces no competing identifiers or verdict vocabulary.

Record the package or package set, source baseline, scope, relevant test case revision, verification method, environment/build when applicable, expected and actual results, execution state, verdict, evidence references, defect references and limitations through the existing QA model. Preserve SQL output, key difference reports, review records, screenshots or logs as appropriate. Evidence may be stored outside Git where permitted by WR-QAS-001, provided it remains retrievable and traceable.

Use execution states Not Run, In Progress, Completed, Blocked, Aborted and Skipped, and verdicts Passed, Failed, Inconclusive and Not Evaluated according to WR-QAS-001. For example, an inaccessible database may fail an accessibility test while a dependent schema test is Blocked and Not Evaluated. Do not conflate a tool error with a proven package defect. Record an inconclusive result where the evidence does not establish the expected outcome.

A verification summary should identify baseline, package inventory, scope, individual results or references, unresolved defects and pending linguistic items, limitations, and the applicable gate decision. Use WR-QAS-001 metrics only as supporting information; a high pass rate cannot override a mandatory failure. Retain evidence supporting active acceptance and do not claim a test was executed without evidence.

### Baseline inspection (2026-12-21)

The following read-only checks were performed on the tracked SQLite blobs at `af62fc5fa7ae849b00b6fb189ee92642a833deaf` in an isolated review environment, not within the running Windows application.

| Package | Integrity | UTF-8 | Metadata records | Keys / distinct | Empty or wrong-type values | Unmatched registry keys |
|---|---|---|---:|---:|---:|---:|
| en_US.db | ok | Yes | 1 | 82 / 82 | 0 | 0 |
| en_GB.db | ok | Yes | 1 | 82 / 82 | 0 | 0 |
| pl_PL.db | ok | Yes | 1 | 82 / 82 | 0 | 0 |

All package schemas match, locale metadata matches the filename, versions are integer 1, and no foreign key violations or embedded NULs were observed. The three format contracts are `dialog.about.version` (%s), `dialog.options.calibration.horizontal_ppi` (%d) and `dialog.options.calibration.vertical_ppi` (%d). Their signatures match across packages. All 81 source-consumed identifiers occur in the registered 82-key set; the intentionally retained unreferenced key is `common.button.cancel`. This snapshot does not constitute a QG decision, complete linguistic review, GUI verification or evidence of current release artifacts.

## 15. Verification tools and automation

Decision 7.11 adopts the **Tool-Independent Progressive Hybrid Verification Automation Model**. Use existing tools where suitable; no additional framework, CI/CD system or dependency is mandatory.

| Tool | Suggested application |
|---|---|
| SQLite CLI | Read-only integrity and schema inspection, SQL queries. |
| SQLiteStudio / DB Browser for SQLite | Manual database inspection. |
| Python / sqlite3 | Optional repeatable metadata, key and contract checks. |
| PowerShell | Optional orchestration and report collection. |
| Visual Studio 18 | Runtime verification and debugging. |
| Git / TortoiseGit | Baseline identification and change review. |
| Kanboard | Existing task and defect workflow. |

Progressively automate deterministic checks first: file inventory, integrity, schema, metadata, duplicate/missing/unexpected keys, and technically verifiable value contracts. Then introduce repeatable reports and regression integration as justified by risk and effort. Keep linguistic review and context-sensitive GUI assessment manual or assisted where automation cannot establish correctness. Validate any verifier against known valid and invalid isolated fixtures, distinguish tool failures from package failures, and version its implementation and configuration when introduced. A verifier must not silently repair or overwrite packages. Record tool versions and inputs where needed for reproducibility. Follow the progressive automation and environment models in WR-QAS-001.

## 16. Related documents

| Document ID | Document title |
|---|---|
| WR-TEC-003 | DLE Technical Specification |
| WR-TEC-004 | Language Database Specification |
| WR-TEC-005 | Translation Key Registry |
| WR-DEV-003 | Language Package Development Guide |
| WR-QAS-001 | Test Strategy and Regression Testing |

## 17. Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision consolidating decisions 7.1–7.11; approved by the project owner on 2026-12-21. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Replaced outdated baseline, fixed optional author and version details, clarified retained key and added read-only evidence. |
