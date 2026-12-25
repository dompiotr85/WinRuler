# Build Verification Matrix

| Property | Value |
|---|---|
| Document ID | WR-QAS-002 |
| Document version | 0.3 |
| Category | QAS |
| Target audiences | QAE, DEV, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and scope
Define build verification, not build instructions. Apply WR-DEV-001, WR-DEV-002 and WR-QAS-001 to each identified source baseline. A configured target is not evidence of support or a successful build.

Windows is the primary development platform; Linux and macOS are portability targets. Architectural portability does not change any target verdict or release acceptance criterion.

## 2. Build verification model
Decisions 8.1–8.11 are delegated approvals dated 2026-12-21. The selected models are risk-based, branch-aligned, multilayer verification; evidence-based target classification; repository-centered matrix management; specification-driven environment verification; version-aligned dependency verification; diagnostic-aware compilation and linking; specification-driven artifact verification; risk-based smoke verification; branch-aligned acceptance; repository-centered evidence; and tool-independent progressive automation.

| ID | Principle | Requirement |
|---|---|---|
| BVP-01 | Source Baseline Alignment | Identify revision, branch and working state. |
| BVP-02 | Matrix-Based Verification | Use the maintained target matrix. |
| BVP-03 | Multilayer Verification | Assess each applicable layer separately. |
| BVP-04 | Explicit Build Target Identification | Identify platform, architecture, toolchain and configuration. |
| BVP-05 | Declared and Supported Target Separation | Do not infer support from configuration. |
| BVP-06 | Specification and Policy Compliance | Apply governing development and QA documents. |
| BVP-07 | Build Environment Verification | Record and validate environment prerequisites. |
| BVP-08 | Toolchain Verification | Check compiler, linker and SDK compatibility. |
| BVP-09 | Dependency Verification | Validate pinned dependencies and architecture. |
| BVP-10 | Build Configuration Verification | Check effective target settings. |
| BVP-11 | Compilation Verification | Require expected compiler outcome. |
| BVP-12 | Linking Verification | Require expected linker outcome. |
| BVP-13 | Diagnostic Assessment | Assess errors and warnings. |
| BVP-14 | Build Artifact Verification | Check expected outputs. |
| BVP-15 | Post-Build Verification | Check required post-build operations. |
| BVP-16 | Runtime Smoke Verification | Exercise required executable outputs. |
| BVP-17 | Risk-Based Verification Scope | Select targets based on change impact. |
| BVP-18 | Branch-Aligned Acceptance | Apply develop and main gates. |
| BVP-19 | Release Build Verification | Verify every release-required target. |
| BVP-20 | Controlled Build Environment | Isolate build and test data. |
| BVP-21 | Build Repeatability | Record reproducible inputs and steps. |
| BVP-22 | Evidence and Traceability | Use WR-QAS-001 records. |
| BVP-23 | Tool Independence and Progressive Automation | Automate repeatable checks incrementally. |
| BVP-24 | Continuous Improvement | Update matrix and procedures as evidence changes. |

## 3. Build target classification
Track declaration, support and verification independently. A target can be declared but not supported; a supported target can have no current verification evidence. Record support decisions in WR-PRJ-002. Use WR-QAS-001 execution states and verdicts rather than a separate pass/fail vocabulary.

## 4. Build configuration matrix
| Target | Environment | Platform | Architecture | Configuration | Current evidence |
|---|---|---|---|---|---|
| BVT-01 | Visual Studio 18 | Windows | x86 | Debug | Not Evaluated |
| BVT-02 | Visual Studio 18 | Windows | x86 | Release | Not Evaluated |
| BVT-03 | Visual Studio 18 | Windows | x64 | Debug | Not Evaluated |
| BVT-04 | Visual Studio 18 | Windows | x64 | Release | Not Evaluated |
| BVT-05 | Code::Blocks / GCC | Windows | x64 | Debug | Not Evaluated |
| BVT-06 | Code::Blocks / GCC | Windows | x64 | Release | Not Evaluated |
| BVT-07 | Code::Blocks / GCC | Linux | x64 | Debug | Not Evaluated |
| BVT-08 | Code::Blocks / GCC | Linux | x64 | Release | Not Evaluated |

These eight declared targets were verified statically in Workplaces/VS18/WinRuler.slnx, Workplaces/VS18/WinRuler.vcxproj and Workplaces/CodeBlocks/WinRuler.cbp at develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf` (application 0.2.1). No target build was executed during this review. No macOS target is established. Maintain stable identifiers; retire rather than reuse identifiers. Compare actual project files to this matrix before selecting targets. Record additions and removals with their source revision.

The matrix's verdict is Not Evaluated for each target; no QA execution record is implied by declaration. An execution is recorded as Not Run only when a specific test is planned under WR-QAS-001. The owner previously reported successful Windows compilation and measurement tests, but no complete per-target build logs are available for this review.

| Target | Repository-relative output / candidate working directory |
|---|---|
| BVT-01 | Binaries/Windows/x86/Debug |
| BVT-02 | Binaries/Windows/x86/Release |
| BVT-03 | Binaries/Windows/x64/Debug |
| BVT-04 | Binaries/Windows/x64/Release |
| BVT-05 | Binaries/Windows/x64/GCC-Debug |
| BVT-06 | Binaries/Windows/x64/GCC-Release |
| BVT-07 | Binaries/Linux/x64/GCC-Debug |
| BVT-08 | Binaries/Linux/x64/GCC-Release |

The Code::Blocks resource script provides the icon but no explicit application VERSIONINFO block. For release evidence inspect the binary; do not assume the MSVC version-resource declaration applies to every toolchain. Code::Blocks Windows post-build deletes every DLL in the target output folder before copying its five named wxWidgets DLLs. Keep unrelated DLLs outside that folder. VS pre-build removal targets the five named DLLs. Verify the actual runtime working directory separately from executable location.

## 5. Environment and toolchain
Record OS/version, architecture, IDE/compiler/linker versions, SDK, working directory, build configuration, dependency revisions and relevant environment settings. Inspected VS18 settings: v145, Windows SDK 10, latest C/C++ language modes; Code::Blocks uses GCC with C++17/C17. Verify effective settings rather than assuming defaults. Isolate output directories across configurations. Use a clean build for release evidence and when stale objects could invalidate results.

## 6. Third-party dependencies
Check wxWidgets 3.3.5 and the pinned SQLite submodule against WR-DEV-002 and the selected source revision. The pinned SQLite VERSION file declares 3.55.0 (7dbc51b920798d4e44195e57c42a26c9c0bd2598); the pinned wxWidgets version header declares 3.3.5 (83fbc5abedb8b651a19fa7a3537aafe158df1aed). The actual gitlinks control, not a previously compiled binary version. Check headers, libraries, architecture, compiler/runtime compatibility and Debug/Release linkage. Initialize missing submodules using the documented development workflow. Do not silently upgrade dependencies to make a build pass.

## 7. Compilation and linking
Capture the actual build command or IDE configuration and exit status. Check compiler and linker diagnostics, missing symbols, duplicate symbols and incompatible libraries. Errors fail the relevant check; assess warnings by risk and change impact, recording disposition. A successful incremental build does not prove a clean build succeeds. Do not suppress diagnostics merely to pass a gate.

## 8. Artifact and post-build verification
Compare output files with the target's expected output configuration; check executable architecture, configuration, version metadata, required runtime libraries, language databases and resources. Verify required post-build operations and confirm they do not remove necessary runtime files. Do not infer success from a stale executable. Record output paths and, for release artifacts, checksums.

## 9. Runtime smoke verification
Launch the freshly built executable in an isolated representative environment with the intended working directory. Confirm startup, visible ruler, basic interaction, options, language loading and normal exit. Check settings persistence using disposable data; apply WR-QAS-003 to localization changes. Record unexpected errors and missing resources. Smoke verification is not a substitute for regression or measurement accuracy tests.

## 10. Branch-based acceptance
For develop select directly affected targets and relevant regression targets; expand scope for shared code, dependency or build-system changes. Apply QG-01 and QG-02. Before release, identify every distributed target and perform clean build, artifact checks and applicable runtime checks under QG-03; verify the final main state under QG-04. Do not waive mandatory gates or treat untested Linux targets as supported. Apply WR-QAS-001 defect disposition rules.

## 11. Procedure
1. Identify baseline and working state; inspect target definitions.
2. Select targets and justify exclusions; record environment and dependency pins.
3. Prepare isolated outputs and test data; build each selected target.
4. Evaluate diagnostics, artifacts and post-build operations.
5. Run applicable smoke and regression checks.
6. Record results, evidence, defects and gate decision; repeat failed checks after correction.

## 12. Results and evidence
Use WR-QAS-001 test case, execution and run identifiers. Record target ID, source baseline, environment, commands, timestamps, diagnostics, output references, expected and actual results, execution state, verdict and defect links. A blocked prerequisite does not imply a failed compilation that never ran. Preserve retrievable evidence; no results are asserted by this matrix.

## 13. Automation
Begin with reproducible local commands and structured logs. Automate dependency checks, target builds and artifact checks before expanding to runtime automation. WR-OPS-003 defines the plan. No CI service or new framework is required.

## 14. Related documents
WR-DEV-001, WR-DEV-002, WR-GOV-001, WR-QAS-001, WR-QAS-003, WR-PRJ-002, WR-OPS-001 and WR-OPS-003.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Confirmed all eight targets, pins, output paths and post-build behavior; distinguished declared configuration from actual results. |
| 0.3 | 2026-12-25 | Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed. |
