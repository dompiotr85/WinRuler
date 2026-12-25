# User Guide and Troubleshooting

| Property | Value |
|---|---|
| Document ID | WR-USR-002 |
| Document version | 0.3 |
| Category | USR |
| Target audiences | END, MNT |
| Status | Approved |
| Priority | P1 |
| Distribution targets | source-code, release |
| Last updated | 2026-12-25 |
| Last reviewed | 2026-12-25 |

## 1. Getting started

WinRuler is currently developed primarily for Windows, with an architecture intended to facilitate adaptation to Linux and macOS. This guide describes current behavior, not verified support on those additional platforms. WinRuler displays an adjustable on-screen ruler. This guide describes the inspected WinRuler 0.2.1 source at develop `af62fc5fa7ae849b00b6fb189ee92642a833deaf`; a published release may differ. Use the [Installation Guide](installation-guide.md) and [Platform Support Matrix](../Project/platform-support-matrix.md). Right-click the ruler to open the context menu. Menu labels below are the American English labels; other maintained locales are British English and Polish.

| Context menu item | Action |
|---|---|
| Ruler position → Scale on left/right/top/bottom | Choose vertical (left/right) or horizontal (top/bottom) scale. |
| Pixels / Centimeters / Inches / Picas as unit | Change displayed unit; underlying ruler length is in pixels. |
| Always on top | Toggle the frame's topmost state. |
| Set new ruler length... | Enter the length in pixels. Default 800, current minimum initially 100; the dialog upper bound is 2000, not a global maximum. |
| Options... | Configure language, appearance, calibration and Windows snapping. |
| About... | View application version and license information. |
| Close (Alt+F4) | Request closing and respond to the confirmation. |

## 2. Measure and move the ruler

1. Choose orientation and unit. Position the visible zero mark (not the outer frame edge) at the start of the object.
2. Move the pointer along the scale to position the first marker; left-click within the usable scale range to set the second marker. A left-button press within the interior also starts dragging; moving with the button held can reposition the ruler. Read marker labels as distances from the scale origin, not as an automatically computed difference between markers.
3. Drag the interior to move the ruler; release the mouse. Resize from the appropriate border along its long axis, or use the length dialog. Marker positions are runtime state, not persisted settings.
4. For physical lengths calibrate and verify with a known physical reference. Pixel coordinates may be affected by display scaling; physical accuracy is not guaranteed by two displayed decimal places.

## 3. Calibration

Right-click → Options → Calibration. Choose centimeters or inches for the preview. Place a physical ruler against the display without pressing hard on it. Use the horizontal Increase/Decrease buttons to adjust horizontal PPI and the vertical buttons for vertical PPI, comparing each preview with the physical reference. Each press changes the corresponding density by one. Keep PPI positive; the current program does not enforce a positive minimum and very low or invalid values can cause incorrect rendering or nontermination of scale generation. Do not intentionally set zero or negative values. Verify both orientations at several distances. Click OK, then verify on the main ruler. Current drawing and calibration use the first display PPI entry; moving to another monitor or changing display scaling may require recalibration. Calibration takes effect immediately and closing Options does not guarantee rollback.

## 4. Appearance and additional features

Options → Ruler controls solid/gradient/image background, scale and marker colors, and transparency. Select the corresponding background type to enable its controls; confirm ordinary appearance changes with OK. Image mode uses a PNG with at least the 10 × 60 template region; the supplied Resources/Skin.png is a suitable example. Keep the selected file accessible because settings store its path, not its contents. The picker may allow selecting other files, but the loader requests PNG and does not fully validate bitmap dimensions or decoding. Avoid invalid images. Transparency is a 0–255 value, with 255 opaque; low values can make the ruler hard to see, and platform support varies. Native color dialog text follows the operating system.

Options → Additional Features on Windows contains screen-edge and other-window snapping and distances. Changing enable checkboxes updates live frame flags; closing without OK may not undo those flags. Distances are applied on acceptance.

## 5. Language and persistence

In Options → General choose the language. The application-controlled interface updates immediately on successful activation. Native file and color dialog internals may remain in OS language. A language save failure can leave the new language active for this session without persisting it. Ordinary options are saved on OK and at other frame save points; normal close may save current preferences. The settings file is `WinRuler.db` in the launch working directory. Launching with another CWD may use different preferences. Options close is not a universal undo for live language, calibration and snapping changes.

## 6. Troubleshooting

| Symptom | Checks and action |
|---|---|
| Startup fails | Check full package, working directory, external icon and default language, architecture and runtime DLLs. |
| Scale inaccurate | Recheck unit, orientation, both PPI axes and monitor/scaling. Compare with a physical reference. |
| Marker differs from scale | Note unit, orientation, marker position, display settings and app version; report reproducible details. |
| Skin not displayed | Select valid PNG template and keep chosen path accessible; use gradient/solid mode if image preparation fails. |
| Ruler too transparent | If controls remain accessible, disable transparency or increase value; if inaccessible, use a backed-up settings reset. |
| Language missing/incomplete | Keep supplied language databases and exact layout. Re-extract the correct release files; default en_US is required. |
| Preferences do not persist | Verify writable CWD, normal close and database access; another launch folder may use another database. |
| Settings incompatible after update | Close the application and back up the actual WinRuler.db. Move it out of CWD, restart and configure defaults; restore only a known compatible backup after closing. |
| Native color dialog uses another language | Expected OS-managed behavior, not necessarily a DLE defect. |

## 7. Report a problem

Provide version, OS/architecture, selected language, display configuration, reproducible steps, expected and actual result, and sanitized screenshots or errors. Use the [project issues page](https://github.com/dompiotr85/WinRuler/issues) for ordinary issues and [Security Reporting Policy](../../SECURITY.md) for vulnerabilities. Do not publish private settings data. The review did not execute these GUI interactions.

## Revision history

| Version | Date | Description |
|---|---|---|
| 0.1 | 2026-12-21 | Initial revision under delegated documentation approval; current repository and runtime behavior not independently reverified. |
| 0.2 | 2026-12-21 | Documentation consistency review against the pinned develop revision; Added actual menu names and interactions, calibration limitations, image geometry, transparency, snapping, language/persistence behavior. |
| 0.3 | 2026-12-25 | Clarified primary Windows development and Linux/macOS portability targets; no new platform support or build evidence claimed. |
