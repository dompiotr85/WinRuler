# Platform Support Matrix

| Property | Value |
|---|---|
| Document ID | WR-PRJ-002 |
| Document version | 0.1 |
| Category | PRJ |
| Target audiences | ALL |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Platform support policy
WinRuler is a desktop ruler application developed primarily for Windows. Support is an explicit release decision backed by build and runtime evidence, not merely a project configuration. The following matrix describes the last known development scope; it is not a certification of a specific OS version.

| Platform | Architecture | Development configuration | Support position |
|---|---|---|---|
| Windows | x86 | Visual Studio 18 Debug/Release | Windows development scope; release availability depends on the package |
| Windows | x64 | Visual Studio 18 and Code::Blocks/GCC Debug/Release | Windows development scope; release availability depends on the package |
| Linux | x64 | Code::Blocks/GCC Debug/Release | Declared, experimental/unverified; no release support claim |
| macOS | — | No active workspace established | Outside current scope |

## Compatibility and release requirements
The release announcement must identify distributed architectures, tested OS versions, runtime requirements and known limitations. No minimum Windows version or specific Linux distribution is certified here. Choose a package matching the operating system and architecture. Required runtime libraries and resource layout depend on the actual build; see the installation guide. High-DPI and multi-monitor behavior must be assessed in the relevant environment; physical ruler accuracy depends on display characteristics and calibration.

## Maintenance
For each new platform or architecture, record build target, toolchain, dependencies, runtime tests, measurement accuracy checks, localization behavior, known limitations and acceptance evidence. Update this matrix and release notes only after the applicable gates are met. Refer to WR-QAS-002 for the build matrix and WR-QAS-001 for evidence. A failed or untested target must not be advertised as verified.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
