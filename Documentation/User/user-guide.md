# User Guide and Troubleshooting

| Property | Value |
|---|---|
| Document ID | WR-USR-002 |
| Document version | 0.1 |
| Category | USR |
| Target audiences | END, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-21 |
| Last reviewed | 2026-12-21 |

## Getting started
WinRuler provides an on-screen ruler for measuring screen distances. Open the application using the release's documented launch method. The ruler and its menus provide measurement and appearance controls. Exact menu labels depend on the selected language and application version.

## Measuring
Place the ruler alongside the screen object to be measured. Select the available measurement unit through the ruler controls and align the zero point with the start of the object. Read the scale at the end point. Use the available ruler length and orientation controls where applicable. Markers provide reference positions; check their labels against the selected unit and orientation. Pixel measurements describe screen pixels as interpreted by the application; physical units depend on display density and scaling. For physical measurements compare the displayed scale with a known physical reference on the same display. If a calibration control is available in your version, follow its instructions and recheck accuracy. Do not assume a calibration on one monitor applies to another.

## Appearance and preferences
Open Options to inspect available ruler appearance, colors and other preferences. Use the supplied color picker; its native dialog may follow the operating system language. Change only settings you understand and verify the resulting ruler. The extended file picker, where exposed by the version, allows selecting a file through its control. Do not assume every setting is available in every release.

## Language
Choose an available language in Options. The Dynamic Localization Engine updates supported interface text without requiring a restart in the known implementation. Check menus, tooltips and dialogs after switching. Native operating system dialogs may remain in the OS language. Keep the supplied language database files intact. Settings Persistence Engine stores preferences across sessions when the settings database is accessible.

## Troubleshooting
| Symptom | Checks and action |
|---|---|
| Application does not start | Verify package, architecture, runtime libraries and working directory. |
| Ruler scale seems inaccurate | Check unit, orientation, display scaling and physical reference; retest after moving monitors. |
| Marker label differs from scale | Record unit, orientation, marker position, display configuration and version; report reproducible discrepancy. |
| Language missing or text incomplete | Verify supplied language files and version; re-extract matching package. |
| Preferences do not persist | Close normally; verify actual working directory and write permissions. |
| Settings fail after update | Back up WinRuler.db; use the documented reset or compatible restore procedure. |
| Native color dialog uses another language | Expected OS-managed behavior; not necessarily a localization defect. |

## Reporting a problem
Provide application version, Windows version, architecture, display scaling/monitor details if relevant, selected language, reproduction steps, expected and actual result, and relevant error text. Remove personal data from screenshots and logs. For security issues follow the project's security reporting policy. Do not attach private settings databases unless necessary and explicitly safe to share.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
