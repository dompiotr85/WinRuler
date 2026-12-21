# Contributing to WinRuler

| Property | Value |
|---|---|
| Document ID | WR-GOV-001 |
| Document title | Contribution and Branch Workflow |
| Document version | 0.1 |
| Category | GOV — Project Governance Documentation |
| Target audiences | DEV, CON, MNT |
| Status | Published |
| Priority | P1 — High |
| Distribution targets | source-code |
| Last updated | 2026-12-20 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and Scope

WinRuler welcomes bug reports, enhancement suggestions, code changes and documentation improvements. This guide describes how to prepare contributions and how the project manages development and release changes. Contributions are subject to maintainer review; submission does not guarantee acceptance or a delivery date.

## 2. Conduct, Licensing, and Security

Follow the [Code of Conduct](CODE_OF_CONDUCT.md). Report unacceptable conduct using the contact specified there.

Contribute content you have authored and for which you hold the necessary rights, and agree that it may be distributed under the [project license](LICENSE). Discuss third-party material with the maintainer before incorporating it; preserve applicable notices and do not assume that public availability grants redistribution rights.

Report vulnerabilities privately according to the [Security Reporting Policy](SECURITY.md). Do not publish sensitive information in issues, pull requests, screenshots or logs. The security policy is authoritative for reporting channels.

## 3. Questions and Issue Reporting

Consult the [documentation index](Documentation/README.md) and search [existing issues](https://github.com/dompiotr85/WinRuler/issues) before opening a new issue. If a relevant issue exists, add useful context there. Otherwise, use the appropriate available [issue template](https://github.com/dompiotr85/WinRuler/issues/new/choose).

For bug reports, provide:

- WinRuler version or source revision, operating system version and architecture.
- Expected and actual behavior, reproducible steps and relevant settings.
- Relevant compiler, SDK, wxWidgets or SQLite versions for build-related issues.
- Sanitized diagnostic output, screenshots or a minimal reproduction when useful.
- Whether the issue also occurs in other tested versions; distinguish tested results from assumptions.

Check the latest applicable release or development revision where practical. Do not assign severity or claim a confirmed defect without evidence. Maintainers determine issue classification and may request additional reproduction details. The guide does not establish mandatory labels or response-time guarantees.

## 4. Enhancement Suggestions

Search for existing proposals and check whether the feature already exists. Describe the current behavior, the proposed behavior, its intended users and practical benefit. Include alternatives and relevant constraints where known. Screenshots or mockups may help explain GUI proposals. Discuss substantial changes before investing in implementation. Acceptance remains a maintainer decision.

## 5. Repository Organization and Branch Policy

The repository is [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).

| Branch | Role |
|---|---|
| `main` | Release branch; contains the source and documentation appropriate to releases. |
| `develop` | Active development branch; integration target for ongoing implementation and documentation work. |

Do not treat `main` as the routine target for development contributions. Both branches retain complete documentation appropriate to their revisions; binary distribution selection is a separate concern governed by the documentation standard.

Temporary topic branches or forks may be useful for isolated contributions. This is a suggested technique, not a mandatory branch taxonomy. No feature, hotfix or release branch naming convention is established by this guide.

## 6. Preparing a Code Contribution

For external contributions, a typical workflow is to fork the repository, clone the fork and base the work on `develop`. Contributors with authorized repository access may work according to the maintainer's instructions. Review the current source, build instructions and applicable documentation before editing.

Keep changes focused. Follow the [Coding Style Guide](Documentation/Development/coding-style.md), including context-based method naming, American English and the established formatting rules. Preserve external API names and locale-specific translations. Avoid unrelated refactoring, generated build outputs, credentials and machine-specific configuration.

Build and test the affected configurations where practical. Report what was tested and what remains unverified. Consult the current dependency build instructions and development documentation through the index as they become available. Respect the repository's existing submodule configuration; do not silently replace dependency revisions.

## 7. Commit Message Guidelines

WinRuler follows **One Logical Change — One Commit**. Group related changes into a coherent commit; separate unrelated changes. Review selected files before committing and inspect the resulting local commit.

Write clear English commit messages. Use a concise descriptive subject and add a body when it helps explain scope, rationale or verification. Do not use internal documentation, architecture decision or test-suite identifiers as the subject or rely on them to explain the change. Examples:

```text
Fix centimeter-to-pixel conversion precision

Update coding style guide and naming conventions
```

These are examples, not a mandatory prefix or Conventional Commits scheme. Sign-off has been used in the project owner's documented workflow; this guide does not establish a new mandatory DCO or cryptographic signing policy.

## 8. Documentation Contributions

Follow [Documentation Standards and Governance](Documentation/Governance/documentation-standard.md) for classification, identification, lifecycle, metadata, coverage and distribution. The documentation standard is authoritative for detailed documentation rules.

Work on `develop`. Prepare a draft, obtain project-owner approval, and commit the approved logical change with affected document register, gap register and documentation index updates. Do not mark coverage Full without supporting evidence or mark a document Published before verifying publication. Do not modify retained policies solely to create a commit.

A local commit is separate from publication. Push only when the project owner chooses to synchronize. Verify expected paths and content after publication and record lifecycle changes in the next appropriate metadata commit. Do not force-push during routine documentation work or merge to `main` solely because a document was approved.

## 9. Pull Requests and Review

For external changes, submit a pull request targeting `develop` unless the maintainer explicitly directs a different target for a particular operation. Explain the problem, proposed solution, relevant issue references, verification results and known limitations. Include screenshots for relevant GUI changes when useful. Keep unrelated work out of the pull request.

Reviewers should assess correctness, scope, maintainability, compatibility, coding style, resource ownership, localization, settings persistence and documentation impact as applicable. Resolve review feedback or explain remaining disagreements. Do not represent unexecuted tests as passed.

The project owner determines acceptance and integration. This guide does not assert that GitHub branch protection, required CI checks, a fixed number of reviewers or mandatory pull requests for owner commits are configured.

## 10. Release Integration

Integrate completed development work from `develop` into `main` as part of the release workflow, at the project owner's direction. Review the intended changes, resolve conflicts, build and test relevant configurations, and verify the resulting revision before publishing. Push and merge are separate decisions from a local commit.

The previously used owner workflow included a non-fast-forward merge prepared without an automatic commit (`git merge --no-ff --no-commit develop`), review, commit, build and test, push and remote verification. This records an established example, not a mandatory merge strategy for every contribution. Return to `develop` for active development after release integration. Release packaging and distribution details belong to the release guide, not this contribution policy.

## 11. Contribution Review Checklist

- [ ] The change addresses a clear problem or agreed objective.
- [ ] The target branch is appropriate.
- [ ] The change is focused and follows the applicable coding and documentation standards.
- [ ] Relevant build and test results, including limitations, are reported.
- [ ] Localization, settings persistence and GUI effects have been considered where applicable.
- [ ] Affected documentation and metadata are updated where required.
- [ ] Commit messages explain the logical changes in English.
- [ ] No secrets, unrelated generated files or unauthorized third-party material are included.

This checklist supports review; it does not introduce new automated merge gates.

## 12. Source References and Maintenance

- Existing `CONTRIBUTING.md`, remote `develop`, Git blob `8321f08436af4019417a39d2ac7457de0cc31d80`.
- Documentation Standards and Governance, remote `develop`, Git blob `21f98f9e5206b4d4962b69f4194983000567776e`, especially sections 10.3 and 14.4.
- Project-owner decisions on branch roles, local documentation commits and owner-directed publication.
- Owner-confirmed Coding Style Guide approval and local commit.

The inspected blobs identify the source documents, not a newly verified branch-head commit. This revision is a draft policy update; repository settings and local Git state were not inspected. Review this guide when approved branch, contribution or release policies change.

## Attribution

The previous contribution guide was based on [contributing-gen](https://github.com/bttger/contributing-gen). This revision retains that attribution.
