# Platform Support Matrix

| Property | Value |
|---|---|
| Document ID | WR-PRJ-002 |
| Document version | 0.3 |
| Category | PRJ |
| Target audiences | ALL |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Purpose and source baseline

This matrix separates declared build configurations, development scope, and evidence-backed release support. Source reviewed at develop commit `af62fc5fa7ae849b00b6fb189ee92642a833deaf`, application version 0.2.1. No OS version, architecture-specific binary or platform has been independently runtime-certified in this review.

| Platform | Architecture | Declared targets | Support position |
|---|---|---|---|
| Windows | x86 | VS18 Win32 Debug / Release (BVT-01/02) | Primary development platform; distribution requires release-specific evidence |
| Windows | x64 | VS18 Debug / Release (BVT-03/04); Code::Blocks Windows Debug / Release (BVT-05/06) | Primary development platform; distribution requires release-specific evidence |
| Linux | x64 | Code::Blocks Linux Debug / Release (BVT-07/08) | Portability target; declared builds unverified; no supported binary promised |
| macOS | — | No active workspace | Portability target; outside current build and release scope |

WinRuler is currently developed primarily for Windows. Its C++, wxWidgets and SQLite architecture is oriented toward cross-platform portability, with Linux and macOS as portability targets. Adaptation is expected to require relatively limited platform-specific modifications; the actual effort and compatibility must be established through implementation and verification.

The Windows platform-specific snapping feature is compiled under WR_WINDOWS. Native dialogs and transparency are toolkit/OS-dependent. Windows ICO loading and the working-directory-dependent resource contract apply to the inspected common startup implementation; configured Linux targets do not prove successful execution. An ICNS file and platform macros do not establish macOS support.

## 2. Selecting an actual release

The release entry must state the exact Windows OS versions tested, architecture, toolchain, package filename, needed runtime libraries and known limitations. No minimum Windows version or currently published binary is established by this matrix. The GitHub Releases listing was empty during this review; the presence of the main branch is not a downloadable release.

Use the [Installation Guide](../User/installation-guide.md) for runtime layout and launch instructions and [User Guide](../User/user-guide.md) for measurement limitations. Physical accuracy depends on display density; the current implementation uses calibration entry zero for drawing rather than automatically adapting to every monitor.

## 3. Support acceptance and maintenance

Maintainers record OS/build evidence under WR-QAS-002 and WR-QAS-001 before adding or claiming a supported release target. Document startup, GUI, measurement, localization, persistence and packaging limitations. Maintain this matrix when project files, support decisions or test evidence change. Source-only QA documentation is available in the corresponding source repository; it is not required in binary packages.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Made platform/architecture status evidence-specific; preserved Windows primary scope, excluded unverified Linux and macOS support. |
| 0.3 | 2026-12-25 | Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed. |
