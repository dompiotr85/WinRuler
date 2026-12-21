# Test Strategy and Regression Testing

| Property | Value |
|---|---|
| Document ID | WR-QAS-001 |
| Document version | 0.1 |
| Category | QAS — Quality Assurance Documentation |
| Target audiences | QAE, DEV, MNT |
| Status | Published |
| Priority | P1 — High |
| Distribution targets | source-code |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This document defines the application-wide quality assurance and regression testing strategy for WinRuler. It covers the application core, ruler and measurement accuracy, Dynamic Localization Engine (DLE), Settings Persistence Engine (SPE), graphical user interface (GUI), resources, dependency integration, builds and release artifacts. It establishes how tests are selected, described, executed, evaluated, traced and progressively automated.

The project owner completed the eleven strategy decisions on 2026-12-21. This revision presents their consolidated application, approved by the project owner on 2026-12-21. The source and documentation baseline for this revision is remote `develop` commit `2867d6ce0410c2e7c1c70a9f543bcdd04339d7ae`, which includes the approved Language Package Development Guide.

The strategy describes intended QA practice, not a claim that the test suite, automation, build matrix, evidence repository or release verification already exists or has been executed. No runtime tests were performed for this document. The test strategy does not change application requirements, platform support, release distribution or the existing documentation governance model.

## 2. Test strategy model

WinRuler adopts the **Risk-Based Hybrid Testing Model with Progressive Automation** (decision 6.1).

Select the test approach according to the consequences of failure, change impact, affected components, available evidence and the cost of verification. Combine:

- Static review of source, configuration, SQL, documentation and dependency changes.
- Functional and non-functional dynamic testing, including manual GUI and measurement checks.
- Component, integration, system and acceptance tests.
- Build and artifact verification, distinct from application execution.
- Risk-based regression testing and progressively introduced automation.

Give particular attention to measurement accuracy, data integrity, localization, startup and shutdown, and interactions between DLE, SPE and GUI components. Evaluate changes on the relevant branch, preserve reproducible evidence, and record limitations rather than assuming success. Use existing tools where suitable; improve the strategy from defects, regression findings and experience. Testing effort must remain proportionate without waiving mandatory acceptance requirements.

A defect or verification limitation involving a critical behavior takes priority over routine cosmetic improvements. The risk assessment is qualitative and context-dependent; this strategy introduces no numerical coverage threshold.

## 3. Test classification

WinRuler adopts the **Layered Multidimensional Test Classification Model** (decision 6.2). Classifications describe an independent combination of perspectives, not an exclusive hierarchy.

| Layer | Dimension | Values or interpretation |
|---|---|---|
| Verification approach | Review or execution | Static; Dynamic |
| Verification approach | Verification target | Build/artifact verification; runtime software verification, as applicable |
| Core | Level | Component (including unit); Integration; System; Acceptance |
| Core | Objective | Functional; Non-Functional |
| Core | Execution method | Manual; Semi-Automated; Automated |
| Contextual | Risk and change | Risk, impact and regression relevance |
| Contextual | Feature or property | Localization, GUI, data integrity, measurement accuracy and other relevant areas |
| Contextual | Baseline | Branch and revision alignment |

Select the core test level from the scope and architecture rather than the number of source files or the tool used. More than one component can participate in an integration test. A system test evaluates the integrated application; acceptance verifies suitability against intended criteria. Unit tests are a subset of component tests. Static and build checks need not be forced into runtime-oriented classifications that do not apply.

Examples (illustrative, not executed tests):

| Scenario | Approach and core classification | Context |
|---|---|---|
| Compare translation key sets and format contracts | Static, functional verification; script-assisted where implemented | Localization, data integrity, branch alignment |
| Switch language with an open application configuration workflow | Dynamic, integration, functional, manual | DLE, SPE, GUI, regression |
| Compare ruler marker position and scale in horizontal and vertical orientations | Dynamic, system, functional, manual | Measurement accuracy, display/PPI |
| Build a declared configuration and inspect its output and libraries | Build/artifact verification; manual or semi-automated | Toolchain, dependencies, release readiness |

## 4. Test case management

WinRuler adopts the **Repository-Centered Hybrid Test Case Management Model** (decision 6.3).

Maintain logically identified, version-controlled test case definitions in Git. A manually executed checklist item is a test case when its identity, procedure and expected outcome are sufficiently clear; automation is another execution method, not a replacement for the definition. Maintain reusable cases independently of individual test runs, and retain their identity when moving files or changing tools.

Assign each test case a globally unique, stable sequential identifier of the form `WR-TC-NNNN` (for example `WR-TC-0001`), with at least four digits. Never reuse an identifier. A change of procedure or tool does not in itself change the test identity.

| Lifecycle status | Meaning |
|---|---|
| Draft | The case is being prepared or revised before acceptance. |
| Active | The case is accepted and ready for applicable execution. |
| Requires Update | Changes have made the definition inaccurate or incomplete. |
| Retired | The case is retained for history but is no longer actively maintained. |

The approved logical test case metadata is listed below. Required information is present for every case; conditional information is required when applicable; optional information may be recorded when useful. These are logical fields, not an imposed storage format.

| Field | Applicability |
|---|---|
| `test_case_id` | Required |
| `title` | Required |
| `status` | Required |
| `objective` | Required |
| `verification_approach` | Required |
| `test_level` | Conditional |
| `test_type` | Conditional |
| `test_scope` | Required |
| `test_techniques` | Optional |
| `preconditions` | Conditional |
| `test_data` | Conditional |
| `procedure` | Required |
| `expected_result` | Required |
| `postconditions` | Conditional |
| `traceability` | Required |
| `automation_reference` | Conditional |
| `notes` | Optional |

Keep classifications independent and specify expected results explicitly. Link requirements, specifications, changes or defects through traceability. More detail is appropriate for complex or high-risk behaviors; simple checks may be concise if they remain reproducible. Do not treat lifecycle status as an execution verdict. Maintain version history in Git, and update existing cases instead of generating new identities for unchanged intent. A materially different test objective needs its own case. A case must be sufficiently complete, repeatable and reviewable before it is relied on for acceptance.

A repository location, file serialization, schema enforcement system or test management framework is not mandated by this strategy. Git is the durable reference for definitions and revisions; Kanboard coordinates associated work. Link records that live in different tools by their stable identifiers.

## 5. Test execution and results

WinRuler adopts the **Context-Aware Hybrid Test Execution and Result Model** (decision 6.4). A test run is an identified group of planned executions in a bounded context; an execution is an attempt to evaluate a test case revision in that context. Assign unique stable test run identifiers `WR-TR-NNNN` and execution identifiers `WR-TE-NNNNNN`.

### 5.1. Execution states and verdicts

| Execution state | Meaning |
|---|---|
| Not Run | Planned, but execution has not started. |
| In Progress | Execution is underway. |
| Completed | The intended execution finished. Completion does not imply a pass. |
| Blocked | A prerequisite or obstacle prevents execution or completion. |
| Aborted | An attempt started but was terminated before completion. |
| Skipped | A planned execution was intentionally omitted with a recorded reason. |

| Verdict | Meaning |
|---|---|
| Passed | Observed evidence satisfies the applicable expected result. |
| Failed | Observed evidence demonstrates that an applicable expected result was not met. |
| Inconclusive | Evidence is insufficient or conflicting for a reliable pass/fail conclusion. |
| Not Evaluated | No verdict has been established. |

Record state independently of verdict. Tests that have not been evaluated must not contribute a pass. A completed execution may pass, fail or be inconclusive. An infrastructure failure or invalid setup must not be reported as a product defect merely because execution could not be completed. Record the observed failure and investigate whether it concerns the product, environment, test or prerequisite. Record a rationale for blocked, aborted, skipped and inconclusive outcomes.

### 5.2. Execution and run records

Use the approved logical metadata below. A run groups related executions, but an execution need not belong to a run when the context does not require one. `run_state` is Planned, In Progress, Completed or Cancelled. The required `test_purposes` field has no closed vocabulary; record the applicable purposes. The metadata describes logical information rather than a prescribed physical serialization.

| Test execution (22 fields) | Applicability |
|---|---|
| `test_execution_id` | Required |
| `test_case_id` | Required |
| `test_case_revision` | Required |
| `test_run_id` | Conditional |
| `execution_state` | Required |
| `verdict` | Required |
| `execution_method` | Conditional |
| `test_purposes` | Required |
| `source_baseline` | Required |
| `build_reference` | Conditional |
| `environment_reference` | Conditional |
| `parameter_values` | Conditional |
| `test_data_reference` | Conditional |
| `executed_by` | Conditional |
| `started_at` | Conditional |
| `finished_at` | Conditional |
| `actual_result` | Conditional |
| `evidence_references` | Conditional |
| `defect_references` | Conditional |
| `state_reason` | Conditional |
| `previous_execution_id` | Conditional |
| `notes` | Optional |

| Test run (15 fields) | Applicability |
|---|---|
| `test_run_id` | Required |
| `title` | Required |
| `objective` | Required |
| `run_state` | Required |
| `test_purposes` | Required |
| `source_baseline` | Required |
| `planned_scope` | Required |
| `test_suite_references` | Conditional |
| `environment_references` | Conditional |
| `started_at` | Conditional |
| `finished_at` | Conditional |
| `responsible_party` | Conditional |
| `execution_references` | Conditional |
| `summary` | Conditional |
| `notes` | Optional |

Identify relevant fields with the precision appropriate to the test. Do not invent dates, outcomes or environment details. Preserve prior execution records and create another execution for a retest rather than overwriting a failure. A source change that affects applicability requires a new or explicitly justified execution on the relevant baseline.

### 5.3. Aggregation

For the selected planned scope, report raw counts by execution state and verdict. Count each planned execution consistently; do not inflate totals by adding repeated historical attempts to the current scope without defining a separate run.

| Metric | Definition |
|---|---|
| Completion Rate (CR) | Completed / Planned × 100% |
| Determinate Pass Rate (DPR) | Passed / (Passed + Failed) × 100% |
| Planned-Scope Pass Rate (PSPR) | Passed / Planned × 100% |

A zero denominator yields N/A, not 0% or 100%. Report the denominator, scope and relevant limitations. These metrics are auxiliary summaries, not standalone acceptance criteria. Excluded, blocked or inconclusive tests must not be hidden by a high pass rate.

## 6. Regression testing

WinRuler adopts the **Risk-Based Change-Driven Hybrid Regression Testing Model** (decision 6.5).

Regression scope begins with the change and its dependencies. Identify impacted requirements, components, shared utilities, persistent data, application interactions, build configurations and prior defects. Select direct and indirect regression cases by risk and impact, including previously verified behavior potentially affected by the change.

Use focused regression for a local change, broader cross-component regression for shared behavior and integration, and release-oriented regression across the applicable supported scope when preparing a release. Escalate when impact is unclear, multiple components interact, data compatibility changes or critical behavior is affected. Combine manual, semi-automated and automated methods; do not require a fixed suite size or a universal full-suite run for every commit.

For a defect correction, reproduce or otherwise confirm the original failure when feasible, verify its correction, and select relevant regression cases. Retain the original evidence and link the retest. Document unexpected behavior, omitted or deferred checks, justification and residual risk. A successful confirmation test does not alone establish that other behavior is unaffected.

Review the selection whenever the source baseline, change scope or findings change. Maintain regression cases with the affected specifications and changes. Consider reliable, frequently repeated, high-risk checks for automation, without abandoning manual verification where human observation is necessary.

### 6.1. Application-wide regression focus

The following areas guide selection; they are not a fixed exhaustive inventory or a report of test results.

| Area | Representative verification focus | Specification reference |
|---|---|---|
| Application core | Startup, initialization dependencies, main frame lifetime, shutdown and failure handling | WR-TEC-001 |
| DLE | Reference and selected package loading, fallback, format arguments, runtime language change and UI synchronization | WR-TEC-003, WR-TEC-004, WR-TEC-005, WR-DEV-003 |
| SPE | Settings initialization, read/write behavior, persistence across sessions, invalid or incompatible data, recovery behavior | WR-TEC-006, WR-TEC-007 |
| DLE/SPE integration | Persisted locale selection, restart behavior, coordinated updates, fallback and recoverable errors | WR-ARC-005 |
| Ruler | Unit conversion, PPI axis selection, rounding, scale/marker consistency, orientation, minimum length, display/calibration | WR-TEC-008 |
| GUI | Menus, commands, labels, keyboard interaction, dialog state, layout, live language changes | WR-TEC-009 |
| Extended file picker | Path selection, cancellation, dialog labels/titles, invalid paths and integration | WR-TEC-010 |
| Resources/build | Resource availability, matching dependencies, configured build targets, launch/packaged artifact checks | WR-TEC-002, WR-DEV-002, WR-QAS-002 |

Measurement tests must identify display conditions, PPI and orientation and use an explicit expected value derived from the applicable specification. Do not invent an accuracy tolerance. Verify rounding and axis selection in the relevant cases; prior reported successful tests following ruler fixes are historical evidence, not automatically results for later revisions.

Native operating-system dialog language is outside DLE scope; application-provided labels and titles remain in scope. Language verification must follow the approved branch-based key synchronization and completeness policies. The dedicated verification procedure belongs to WR-QAS-003.

## 7. Defect management

WinRuler adopts the **Risk-Based Lifecycle-Oriented Defect Management Model** (decision 6.6). Assign confirmed or reported defects stable identifiers of the form `WR-DEF-NNNN`. Track defect identity, affected baseline, observed and expected behavior, reproduction context, impact, severity, priority, evidence, work references, correction revision, verification and disposition.

The logical path is Reported → Under Analysis → Confirmed → In Progress → Resolved → Under Verification → Closed. Defects may be rejected, deferred or reopened with rationale. A deferred defect is not a correction; a resolved defect awaits verification; closure requires confirmation of the correction and applicable regression evidence. A failed verification returns the defect to active handling.

| Severity | Meaning |
|---|---|
| Critical | Failure with critical consequences for core behavior, data integrity or accepted scope. |
| High | Serious impairment of intended behavior or material risk without adequate mitigation. |
| Medium | Material but limited impairment, with bounded impact. |
| Low | Minor or cosmetic impairment with limited functional impact. |

Severity describes impact; priority describes the order or urgency of work and is independent. Assess both in the actual context. Use Kanboard to coordinate work, Git to trace implementation changes, and QA records to trace verification evidence. Do not equate ticket closure or a merged fix with independently verified behavior. Handle security reports through [SECURITY.md](../../SECURITY.md).

## 8. Quality gates

WinRuler adopts the **Risk-Based Branch-Aligned Quality Gate Model** (decision 6.7). A gate records acceptance of a defined source/artifact scope and is distinct from any individual test verdict.

| Gate | Name | Acceptance scope |
|---|---|---|
| QG-01 | Local Change Verification | Applicable local review, build and focused tests before accepting a coherent change locally |
| QG-02 | Development Acceptance | Integrated development scope on `develop`, applicable evidence and coordinated changes |
| QG-03 | Release Readiness | Candidate release scope, relevant regression and build/packaging verification before release acceptance |
| QG-04 | Release State Verification | Verify the actual release state on `main` and corresponding release artifacts |

Use one of: Accepted, Conditionally Accepted, Rejected, Not Evaluated. Record gate identity, baseline, scope, applicable criteria, evidence, defects, limitations, exceptions, responsible acceptance and rationale. Conditional acceptance does not convert an unexecuted or failed test into a pass.

- No unresolved Critical defect may affect the accepted scope.
- A High defect may be a controlled, justified and tracked exception on `develop` only; no unresolved High defect may affect release scope.
- Medium and Low defects require documented disposition and acceptance of relevant residual risk.
- Apply relevant static review, build, regression, documentation, traceability and artifact requirements; exact applicability is risk- and change-dependent.
- Existing mandatory language package policies are not waived by conditional acceptance.
- Release readiness must establish evidence for the intended release artifact and configuration. Verify the actual release state after transfer to `main`; a development acceptance is not a release authorization.

The strategy defines no universal numerical threshold, automatic commit block, mandatory CI workflow or automatic merge approval. Follow [CONTRIBUTING.md](../../CONTRIBUTING.md) and [WR-GOV-002](../Governance/documentation-standard.md) for branch, commit and documentation policy.

## 9. Evidence and traceability

WinRuler adopts the **Repository-Centered Hybrid Evidence and Traceability Model** (decision 6.8).

Maintain the durable QA definitions, essential acceptance records and traceable references in Git. Detailed logs, screenshots, recordings, diagnostic output and large reports may remain outside Git when appropriate, provided the evidence supporting a decision is retrievable and linked to its execution and baseline. Preserve sufficient context to interpret it, including relevant dates, configuration, test data and limitations. A reference to a temporary path alone is insufficient if the referenced data cannot be recovered.

Trace a requirement, change or defect to the applicable case, run, individual execution and evidence, then to the relevant gate or disposition. In reverse, an acceptance record must explain which scope and evidence support it. Use stable IDs and exact Git revisions; a branch name alone does not identify a historical source state.

Preserve prior results even when a later attempt passes. Retain release acceptance evidence throughout the applicable release support period; apply context-aware retention to other evidence. Do not delete the support for an active acceptance decision. The model establishes no fixed universal retention period. Avoid unnecessary sensitive data in evidence and use access appropriate to the contents.

## 10. Progressive test automation

WinRuler adopts the **Risk-Based Progressive Hybrid Test Automation Model** (decision 6.9).

Automation is introduced when it improves reproducibility, efficiency or risk coverage. A test remains governed by its stable case identity, expected result and the execution/evidence model regardless of execution method. Start with existing capabilities and reliable, repeatable checks; consider maintenance cost and false outcomes before expanding.

| Progression | Focus |
|---|---|
| 1 — Manual | Establish repeatable procedures and expected outcomes |
| 2 — Script-Assisted | Automate deterministic inspection and data comparison |
| 3 — Component | Automate selected isolated component behaviors |
| 4 — Integration | Verify interactions across components and data boundaries |
| 5 — Regression | Reuse reliable automated cases for change-driven regression |
| 6 — Build/Workflow | Integrate appropriate verification with repeatable build and workflow activities |

The stages express progressive capability development, not accomplished milestones or an enforced timetable. Failure of automation infrastructure must be distinguishable from failure of the product. Preserve manual or semi-automated checks for behavior requiring meaningful human assessment. Ensure automated checks identify the tested baseline, configuration and evidence and can be evaluated against the same criteria as manual checks.

No mandatory framework, CI/CD system, code coverage threshold or additional dependency is introduced. Selection of a C++ test framework belongs to the future implementation activity when justified. The Build Automation Plan (WR-OPS-003) owns planned build automation scope.

## 11. Test environment and data

WinRuler adopts the **Controlled Context-Aware Test Environment and Data Model** (decision 6.10).

Select an environment that represents the intended verification context. Record relevant operating system and version, architecture, toolchain/IDE, configuration and artifact, Git revision, pinned dependencies, display and PPI/calibration, orientation, selected language package and version, settings state and test data. Not every field is relevant to every test; record what materially affects reproducibility and interpretation.

Use the documented workspaces and configurations in [WR-DEV-001](../Development/development-guide.md) and dependency preparation in [WR-DEV-002](../Development/third-party-build-guide.md). Declared configurations are not evidence of successful builds or formal platform support. Formal build results belong to WR-QAS-002 and support statements to WR-PRJ-002.

| Data condition | Verification purpose |
|---|---|
| Clean | New installation or initial application state |
| Existing | Normal behavior with persisted settings or existing packages |
| Valid | Expected supported data and legal input |
| Boundary | Limits and transitions defined by the applicable specification |
| Invalid | Malformed, inconsistent or unsupported data, with expected error handling |
| Compatibility | Relevant differences between revisions or data versions |
| Regression | Reproducible conditions for a previously observed defect or impacted behavior |

Isolate test data and use disposable or backed-up copies for modifying or destructive checks. Never alter production or a user's actual settings database for a negative test. Keep test language databases separate from maintained packages until a coordinated change is explicitly accepted. Restore or recreate the necessary baseline between tests when state could affect subsequent results. Record data provenance and modifications. Preserve only relevant evidence.

## 12. Recommended QA tools

WinRuler adopts the **Tool-Independent Recommended QA Toolset** (decision 6.11). Apply existing tools first; equivalent tools can be used if they satisfy the applicable QA requirements.

| Tool | Recommended role |
|---|---|
| Visual Studio 18 | Build, debug, source inspection and manual verification |
| Code::Blocks | Verification of declared Code::Blocks configurations and debugging |
| Git / TortoiseGit | Source baseline, change review, traceability and durable history |
| Kanboard | QA work, defect coordination and follow-up activities |
| DB Browser for SQLite / SQLiteStudio | Database schema, contents and metadata inspection |
| SQLite CLI | Deterministic database checks and scriptable queries |
| Python with sqlite3 (optional) | Script-assisted inspection and comparison |
| PowerShell (optional) | Windows script-assisted environment, artifact and verification tasks |

A tool is not itself a test result. Confirm that it is compatible with the intended source, data and environment, capture the context needed to interpret results, and preserve the applicable model's traceability. The list introduces no mandatory new dependency. Future automation frameworks may be assessed when needed rather than selected prematurely.

## 13. Implementation boundaries and related documents

The strategy is implemented iteratively; it does not assert completion of its future automation capabilities or establish results for unexecuted tests.

- [Documentation Standards and Governance (WR-GOV-002)](../Governance/documentation-standard.md) — documentation ownership, review and publication.
- [Contribution and Branch Workflow (WR-GOV-001)](../../CONTRIBUTING.md) — repository work and branch policy.
- [Development Guide (WR-DEV-001)](../Development/development-guide.md) — setup, build context and diagnostics.
- [Third-Party Dependency and Build Guide (WR-DEV-002)](../Development/third-party-build-guide.md) — pinned dependencies and preparation.
- [Language Package Development Guide (WR-DEV-003)](../Development/language-package-development-guide.md) — mandatory language package policies.
- [Software Architecture Overview (WR-ARC-001)](../Architecture/software-architecture-overview.md) — application boundaries.
- [Documentation Index (WR-PRJ-004)](../README.md) — technical specifications and related documentation.

The following registered documents remain separate and are not represented as completed by this strategy: WR-QAS-003 — Language Package Consistency Verification; WR-QAS-002 — Build Verification Matrix; WR-PRJ-002 — Platform Support Matrix; WR-OPS-001 — Release Packaging and Distribution Guide; WR-OPS-003 — Build Automation Plan.

## 14. Document review

The project owner reviewed and approved document version 0.1 on 2026-12-21. The eleven model decisions have been incorporated without selecting new frameworks, automated acceptance thresholds or platform commitments. The identifiers, state/verdict distinctions and logical metadata field names have been recovered from the approved decision records. The review was performed with the disclosed limitation that the complete verbatim decision records and the exact applicability of the last four run metadata fields were not independently recovered in full. Owner acceptance establishes the approved document revision; it is not an independent verification of every original decision statement. Documentation acceptance and coverage assessment are separate from implementation or runtime verification.
