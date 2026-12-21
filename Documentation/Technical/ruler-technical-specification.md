# Ruler Technical Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-008 |
| Document version | 0.1 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, QAE, MNT, CON |
| Status | Published |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-20 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification defines the implemented WinRuler ruler geometry, measurement units, PPI management, conversion functions, drawing pipeline, scale and markers, surface rendering, mouse interaction, length configuration, snapping and transparency. It describes current source behavior, including limitations; it is not a new ruler design or a claim of calibrated physical measurement accuracy.

[WR-ARC-002](../Architecture/application-core-architecture.md) and [WR-ARC-006](../Architecture/gui-architecture.md) establish the component responsibilities. [WR-TEC-001](application-core-technical-specification.md) specifies lifecycle and core coordination; [WR-TEC-002](application-resources.md) owns graphical image format and preparation; [WR-TEC-003](dle-technical-specification.md) and [WR-TEC-005](translation-key-registry.md) own translation contracts; [WR-TEC-007](settings-database-specification.md) owns persisted keys and serialization. Detailed dialog/control interfaces belong to WR-TEC-009 and WR-TEC-010.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1e5e9be3187b01730d30dd4526901f37bb00ed3c`; Git tree `dcd0eefe666544fc514a61fd9d3644cd2e1267a9`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static source analysis; the previous full source assessment is carried forward using a remote commit comparison (nine commits ahead, zero behind). Only Source/WRUtilities.cpp and Source/CDrawPanel.cpp changed outside Documentation. Both changed files were retrieved at the new pinned revision; the conversion expressions and all 24 marker conversion calls were checked.
- No local user repository, build, running application, physical ruler or user settings database was inspected or modified. The project owner reported successful compilation, PPI-axis consistency checks and measurement tests after both fixes, followed by commits and push. These are owner-reported results, not independently executed tests; exact test inputs and logs were not supplied. No independent physical accuracy or display-scaling test was performed.

## 2. Component and state model

| Component | Ruler-specific responsibility |
|---|---|
| CApplication | Initial display PPI snapshot and initial ruler client dimensions. |
| CMainFrame | Own ruler settings, geometry, marker positions, prepared background bitmaps and border resize state; coordinate snapping and settings persistence. |
| CDrawPanel | Paint the ruler from parent state; create context menu; process marker and drag interaction. |
| WRUtilities | Define orientation, units and background enumerations; store global PPI; calculate conversions; enumerate visible Windows windows. |
| COptionsDialog | Modify appearance and calibration, present preview rulers and configure snapping. |
| CNewRulerLengthDialog | Accept a requested ruler length through a bounded spin control. |
| DLE | Supply localized menu labels and unit symbols. |
| SPE | Persist selected frame and calibration settings. |

The primary state is held in CMainFrame and the namespace-level PPI vector. There is no separate ruler model class, rendering thread or independent service. CDrawPanel uses its parent as CMainFrame, obtains its client rectangle and reads frame state at paint time.

### 2.1. Initial values

| State | Initialized value |
|---|---|
| Orientation | rpTop |
| Measurement unit | ruCentimeters |
| Length / minimum length | 800 / 100 |
| Thickness used in geometry | 60 |
| Background mode | btGradient (Init replaces in-class btSolid value) |
| Scale color | RGB(0,0,0) |
| Solid background color | RGB(255,164,119) |
| Gradient start / end | RGB(255,196,119) / RGB(255,142,61) |
| First / second marker position | 0 / -1 |
| First / second marker color | RGB(0,0,255) / RGB(255,0,0) |
| Always on top | true |
| Transparency enabled / value | false / 255 |
| Screen / other-window snapping | true / true |
| Screen / other-window snapping distance | 4 / 4 |
| Background image path | empty |

Lengths and positions in this specification refer to integer wxWidgets/window coordinate units used as pixels by the implementation. No additional device-independent-coordinate to physical-pixel correction is identified in these operations. Actual device mapping is framework/platform dependent. Saved settings can replace the initialized values; WR-TEC-007 owns the complete persisted-state table.

## 3. Geometry and scale position

### 3.1. Position model

`ERulerPosition` distinguishes the edge carrying the scale, not a screen docking position.

| Value | Numeric declaration order | Ruler geometry | Measurement axis | Origin direction | Scale points toward |
|---|---:|---|---|---|---|
| rpLeft | 0 | 60 × L | Y (vertical) | Top to bottom | Right |
| rpTop | 1 | L × 60 | X (horizontal) | Left to right | Down |
| rpRight | 2 | 60 × L | Y (vertical) | Top to bottom | Left |
| rpBottom | 3 | L × 60 | X (horizontal) | Left to right | Up |

L is the ruler length member, initially 800. The initial application uses SetClientSize; subsequent orientation and length changes use SetSize. A paint uses the actual CDrawPanel client dimensions rather than assuming this member equals the displayed rectangle. The frame uses borderless style and the drawing panel expands via a sizer.

The main scale origin lies four coordinate units from the beginning of the long axis. For physical-unit scale rendering, let D be the actual long-axis panel extent; sT = D - 10 and the final graduation is at 4 + sT. Pixel scale follows a separate algorithm (section 6). Measurement markers use a four-unit origin offset and a valid input range based on L, not directly on D. These distinctions must be preserved when interpreting the displayed length.

### 3.2. Length configuration

`CMainFrame::ChangeRulerLength(int NewLength)` rejects a request equal to the current length or below m_iRulerMinimumLengthLimit. Otherwise it updates the length, resizes the frame along its current orientation and refreshes it. The method does not enforce a maximum.

The New Ruler Length dialog creates a wxSpinCtrl with the current length as its initial text, the frame's minimum as the lower bound and 2000 as the upper bound. On OK it invokes ChangeRulerLength with the spin control value and ends the dialog with wxID_OK; the frame then saves its settings. On close the dialog ends with wxID_CANCEL.

The dialog's 2000 upper bound is not a global maximum: the border-resize algorithm has only a minimum clamp. Stored length values are assigned directly by settings loading, so these controls do not establish validation of arbitrary persisted data. Changing orientation does not reset marker offsets.

## 4. Display PPI management and calibration

### 4.1. Shared state and initialization

`g_vPixelPerInch` is a std::vector of wxSize declared in WRUtilities.h and defined with one zero-valued pair. On startup CApplication clears the vector and appends each detected display's GetPPI() result, indexed in wxDisplay enumeration order. The x member represents horizontal PPI and y vertical PPI.

| API | Contract |
|---|---|
| GetPixelPerInch(unsigned int DisplayNo) | Return a mutable reference to vector entry using unchecked indexing. |
| SetPixelPerInch(unsigned int DisplayNo, wxSize& NewPPIValue) | Replace entry only if both x and y differ from the current values (logical AND). |
| LoadApplicationSettings | Restore horizontal_ppi and vertical_ppi at index zero. |
| SaveApplicationSettings | Persist the x and y components of index zero. |

The drawing functions consistently pass index zero to measurement conversion routines, including both calibration previews. Detecting multiple displays therefore does not imply per-monitor dynamic calibration; no refresh of the vector on display change is implemented in the inspected core. The screen-snapping operation independently selects a display with GetFromWindow.

### 4.2. Calibration controls

The Options dialog creates a vertical preview with requested size 60 × 200 and a horizontal preview 200 × 60. Each invokes the same DrawRulerSurface, DrawRulerScale and DrawRulerMarkers routines used by the main ruler. Preview orientation is rpLeft and rpTop respectively. Both use the current frame background and scale colors. The calibration choice selects centimeters (index 0, initially selected) or inches (index 1); invalid selection falls back to centimeters. Marker calls pass -1 for both positions to suppress marker rendering.

Vertical increase/decrease handlers increment/decrement g_vPixelPerInch[0].y by one; horizontal handlers do the same to x. They refresh the corresponding preview and update both PPI labels. They directly mutate shared state, not a private editable copy. Acceptance saves the frame snapshot; closing the dialog without acceptance does not explicitly roll back these adjustments. The calibration update paths do not call SetPixelPerInch.

No positive-range limit, division-by-zero protection or display-index validation is provided by these handlers and utility functions. A value causing forward conversions to remain zero can prevent the physical-scale loop from reaching its termination threshold. Negative or extreme values can also violate assumptions about integer conversion and loop bounds. These are source-derived boundaries, not runtime test outcomes.

## 5. Measurement units and conversions

### 5.1. Supported units

| Unit | ERulerUnits | Numeric declaration order | Localized symbol key |
|---|---|---:|---|
| Centimeters | ruCentimeters | 0 | common.unit.centimeters.symbol |
| Inches | ruInches | 1 | common.unit.inches.symbol |
| Picas | ruPicas | 2 | common.unit.picas.symbol |
| Pixels | ruPixels | 3 | common.unit.pixels.symbol |

Millimeters are not a separate enumeration value. Unit changes alter scale generation and marker label formatting, not the underlying pixel-coordinate length or stored marker offsets.

### 5.2. Implemented equations

Let P be the selected axis PPI (x for Horizontal functions, y for Vertical functions), u the physical input distance, and n the integer pixel distance. The following equations reproduce the source arithmetic, rather than substituting idealized conversions.

| Conversion | Forward result (int) | Inverse result (double) |
|---|---|---|
| Inches | trunc(P × u) | n / P |
| Centimeters | trunc((P / 2.54) × u) | n / (P / 2.54) |
| Picas | trunc((P / 6.0) × u) | n / (P / 6.0) |
| Pixels | Identity coordinate distance; no PPI conversion routine needed in the drawing branches. | Same |

Here trunc denotes truncation toward zero for representable integer results. InchesToPixels explicitly uses std::trunc before integer cast. CentimetersToPixels preserves the floating-point factor P/2.54 through multiplication, explicitly truncates the final product and casts it to int. PicasToPixels casts the product directly. Inverse routines use double division; they do not round to the display precision internally.

For each physical unit the utility interface has both axis variants, e.g. CentimetersToPixelsHorizontal, CentimetersToPixelsVertical, PixelsToCentimetersHorizontal and PixelsToCentimetersVertical. Corresponding Inches and Picas functions follow the same naming model. All take a display index and distance.

### 5.3. Arithmetic examples

Illustrative inputs only, not measured display calibration or runtime test results. For P = 96:

| Input | Forward result | Inverse of that result |
|---|---:|---:|
| 1 inch | 96 px | 1 inch |
| 0.125 inch | 12 px | 0.125 inch |
| 1 cm | 37 px | 0.97896 cm (approximately 0.98) |
| 10 cm | 377 px | 9.97479 cm (approximately 9.97) |
| 1 pica | 16 px | 1 pica |
| 6 picas | 96 px | 6 picas |

Both centimeter conversions use the same untruncated PPI factor. Forward conversion still quantizes the result to an integer pixel; for nonnegative representable distances and positive PPI, the ideal arithmetic quantization error is less than one pixel, subject to floating-point precision. The previous systematic error from premature factor truncation has been removed.

### 5.4. Precision and terminology

Physical scale and marker labels request two decimal places using wxString::FromDouble; zero labels on the physical scale are literal "0.00". Pixel labels use integer formatting. Localized unit symbols are appended to marker labels, not to the numeric scale tick labels. Displaying two decimal places does not prove physical accuracy or precision; calibration, pixel quantization, framework scaling and axis choice affect the result.

The comparison helper AreSame(a,b,epsilon) uses fabs(a-b) < epsilon with default double machine epsilon. Scale generation uses it for zero and fmod remainder detection; the 0.125 increment is exactly representable in binary floating point. There is no tolerance proportional to value magnitude.

## 6. Rendering pipeline and scale generation

### 6.1. Paint sequence

CDrawPanel::OnPaintEvent constructs wxPaintDC and calls Render; PaintNow constructs wxClientDC and calls the same method. Render obtains a rectangle (0,0,width,height) from the panel's current client size and executes:

```mermaid
flowchart TD
    A["Paint event or PaintNow"] --> B["Read parent ruler state and client rectangle"]
    B --> C["DrawRulerSurface"]
    C --> D["DrawRulerScale"]
    D --> E["DrawRulerMarkers"]
```

The main frame enables double buffering on the drawing panel. Scale/marker routines use a transparent brush, solid pen of width one, default font family with size 6 and normal style/weight, and scale color for text. Marker pens use their individual colors. No explicit clipping rectangle, adaptive label spacing or off-screen cache is implemented by this drawing pipeline.

### 6.2. Physical units: centimeters, inches, picas

For D equal to the current panel length along the measurement axis:

1. Set sT = D - 10, ID = 0.0 and I = forward conversion of ID using display index zero and the axis defined in section 3.
2. While I < sT, calculate pT = 4 + I, draw the tick at that long-axis coordinate and place a numeric label when applicable.
3. Increment ID by 0.125 and recalculate I (not a cumulative pixel increment).
4. Draw a final major tick at coordinate 4 + sT, labeled using the inverse conversion of sT with two decimal places.

| Tick classification | Centimeters / inches | Picas |
|---|---|---|
| Origin | Major; label 0.00 | Major; label 0.00 |
| Whole unit | Nominal 5-unit tick, labeled | Nominal 8-unit tick for whole pica not divisible by six, unlabeled |
| Every six picas | Not applicable | Nominal 5-unit tick, labeled |
| Other subdivisions | Nominal 3-unit tick | Nominal 3-unit tick |
| Terminal tick | Nominal 12-unit tick, inverse-converted label | Nominal 12-unit tick, inverse-converted label |

Major origins use nominal 12-unit ticks. Tick lengths in this table describe coordinate offsets, not guaranteed lit-pixel counts. Right and bottom branches use edge offsets with an additional minus one in many expressions, while some bottom inch/pixel branches use different offsets. Their labels are positioned within the ruler using text extents and orientation-dependent offsets; they are not generated by rotating a single common image.

The pica tick hierarchy tests multiples of six before other whole picas. Consecutive physical subdivisions can map to the same integer pixel; there is no duplicate-position suppression. Since ID is incremented regardless of conversion output, positive forward progress is an assumed condition for loop termination.

### 6.3. Pixel scale

The separate pixel branch uses sT = (D - 8) / 2 with integer division and iterates integer I from 0 through sT - 1 inclusive; pT = 4 + 2I. Origin and final tick are major (nominal 12-unit offset). Each tenth intermediate index is labeled as 2I (20-pixel intervals) with nominal offset 5, except the bottom branch uses 6. Other ticks have nominal offset 3, except the bottom branch uses 4.

The final pixel label is 2(sT - 1). For D = 800 it is 790 at coordinate 794; for D = 801 it remains 790 because of integer division. Physical branches instead use D - 10 for their terminal distance. The ruler frame length is therefore not the terminal scale reading.

The code uses unsigned variables I, sT and pT. For abnormally small panel dimensions, a negative computed extent or underflow of sT - 1 can invalidate the assumed iteration range. The usual minimum length protects ordinary interactive cases, but no explicit painting guard against arbitrary small dimensions is present in this routine.

## 7. Measurement marker model

### 7.1. State and interaction

The frame holds m_iFirstMarkerPosition and m_iSecondMarkerPosition in long-axis coordinates relative to the four-unit origin. The first is a tracking marker (initially 0), the second a click-selected reference (initially -1). A value of -1 is the drawing sentinel.

On mouse movement, the panel selects q = y for vertical rulers or q = x for horizontal rulers. If 4 <= q < L - 5 it sets the first marker to q - 4. It then requests Refresh. On a left-button press the same condition sets the second marker to q - 4 before the drag-area check. Positions outside the condition do not clear existing markers. On mouse leave the code resets the cursor if not dragging but does not hide or reset markers.

Both markers are offset from the same origin; the code draws their absolute distances from that origin independently. It does not compute or display the difference between the two markers. Their positions are not persisted by the frame's settings snapshot, while marker colors are persisted. Orientation changes and shortening the ruler do not explicitly clamp or reset existing offsets.

### 7.2. Drawing and label axis

DrawRulerMarkers returns immediately if first marker equals -1; otherwise draw it and, if second marker is not -1, draw second afterward. Vertical rulers draw horizontal lines at y = 4 + position; horizontal rulers draw vertical lines at x = 4 + position. Lines span the panel rectangle. Labels use individual marker distances and scale color, with the localized unit symbol separated by a space. Physical values are formatted to two decimal places and pixels as integer text.

| Orientation | Scale conversion axis | First marker physical label axis | Second marker physical label axis |
|---|---|---|---|
| rpLeft | Vertical | Vertical | Vertical |
| rpRight | Vertical | Vertical | Vertical |
| rpTop | Horizontal | Horizontal | Horizontal |
| rpBottom | Horizontal | Horizontal | Horizontal |

Both marker label conversions use the same measurement axis as the scale in all four branches. Equal marker offsets in a given orientation produce equal readings; ordinary pixel quantization can still affect correspondence to nominal tick values. For PPI x=96 and y=120, a 96-pixel offset corresponds to 1.00 inch using x and 0.80 inch using y. Pixel labels do not depend on these axes.

Labels for left/right rulers are centered across the region away from the scale and placed above or below the marker depending on available space at the end. Top/bottom labels sit away from the scale and switch to the left when the computed extent would exceed the right boundary. The first top-marker boundary expression differs from the other horizontal cases by omitting the additional four-unit label offset in the check. No collision avoidance between marker labels or between labels and ticks is implemented.

## 8. Background rendering and window appearance

### 8.1. Surface modes

| Mode | Enum value | Rendering |
|---|---:|---|
| Solid | btSolid = 0 | Solid brush and transparent pen; draw rectangle over the surface. |
| Gradient | btGradient = 1 | GradientFillLinear from configured start to end color. |
| Image | btImage = 2 | Use prepared cap and middle bitmap slices; tile along long axis. |

Gradient direction is wxRIGHT for rpLeft, wxDOWN for rpTop, wxLEFT for rpRight and wxUP for rpBottom. The gradient therefore proceeds away from the scale edge. Solid and gradient modes finish with a black outline (width one, transparent fill); image mode returns without this additional outline.

### 8.2. Image composition

Resource format, fixed PNG load and slice extraction are specified in WR-TEC-002. In image rendering, for D equal to the long-axis extent:

- Draw the first 4 × 60 horizontal cap (or rotated 60 × 4 vertical cap) at the origin.
- For i from 0 to (D - 8) / 2 inclusive with integer division, draw the 2-unit-long middle slice at coordinate 4 + 2i on the long axis.
- Draw the last cap at GetRight() - 3 or GetBottom() - 3.
- For rpLeft specifically, the implementation also draws the horizontal left cap at the origin immediately before the vertical top cap.

Top and bottom share horizontal slice order; left and right share the rotated slice order. There is no independent mirroring or per-orientation scaling. The inclusive middle loop can overlap the terminal cap; it is not specified as a non-overlapping tiling contract. The final cap is drawn afterward. The source identifies the simple bitmap composition as an area for improvement.

Image preparation failure and lack of fallback are documented in WR-TEC-002. The renderer does not independently verify every prepared bitmap before use.

### 8.3. Transparency and always-on-top

Transparency uses a boolean and a wxByte value (default 255). The Options slider has range 0–255. On initialization and accepted Options the code requests the configured transparency when enabled and CanSetTransparent reports true; when disabled it requests 255. In Options, the capability check is on the dialog instance and SetTransparent is called on the main frame. Neither path checks the return value of SetTransparent. This is a whole-window request, not selective background opacity.

The always-on-top menu toggles frame state via StayOnTop, which updates the wxFrame style on a changed value. The startup restoration equality guard described in WR-TEC-001 means saved false is not necessarily applied to initial style by that call. Window-manager support and appearance require runtime verification.

## 9. Mouse interaction and ruler movement

### 9.1. Context and event routing

CDrawPanel registers paint, generic mouse, left-down, left-up, motion and leave-window handlers. Right-button down constructs a localized context menu from current frame state; orientation and unit radio items and always-on-top check item reflect that state. It calls PopupMenu at the event position and deletes the menu afterward. The frame handles the commands, including New Ruler Length, Options, About and Close. Other events can propagate through Event.Skip; the application-level filter for selected mouse types is specified in WR-TEC-001.

There is no dedicated mouse-wheel ruler-length operation, independent marker dragging mode or separate two-point measurement mode in the inspected handlers.

### 9.2. Interior movement

The frame's border offset is initialized to 10. Let W,H be its client dimensions and O the offset. After marker selection, a left-button event inside the panel region O <= x < W-O and O <= y < H-O begins dragging. The panel sets m_bDragging, stores ClientToScreen(Pos) as drag start and captures mouse input. Otherwise it skips the event.

During motion the panel updates tracking marker and requests repaint, then if dragging calculates the current screen point minus the previous drag point, moves the frame by that delta and updates the previous point. On left release while dragging it clears the flag, releases capture and requests grouped settings save. The move handler can then apply snapping; no continuous save is performed on each movement event.

### 9.3. Border hit test and resize

CMainFrame::OnMouseEvent converts event coordinates from the event's originating wxWindow to screen coordinates. BorderHitTest returns HT_client if maximized. Otherwise it classifies screen x and y into three bands by comparing with frame origin + offset and frame origin + dimension - offset. The Clamp helper returns 0 for value <= lower limit, 1 for value < upper limit and 2 otherwise.

The static HotArea table is rewritten for valid orientations. The active resize zones are:

| Orientation | Active zones | Cursor |
|---|---|---|
| rpLeft / rpRight | Top-middle, bottom-middle | wxCURSOR_SIZENS |
| rpTop / rpBottom | Middle-left, middle-right | wxCURSOR_SIZEWE |
| Other zones | HT_client | Standard cursor |

Corners are not active resize zones. m_ptDirection is computed from the classified bands as (x-1, y-1). On left down in an active zone the frame captures mouse, sets cursor, stores the screen drag start and original frame rectangle. While dragging, ResizeSize receives the current screen point.

Let (dx,dy) be displacement from original drag start and (sx,sy) the recorded direction. The code computes candidate width = original width + dx*sx, height = original height + dy*sy; clamps only the long-axis dimension to the minimum; and uses original x + dx if sx=-1, original y + dy if sy=-1, otherwise unchanged origin. It calls SetSize with the resulting rectangle, Update, assigns the length member from resulting long-axis dimension, then refreshes the drawing panel.

The origin displacement is not recomputed after the minimum-size clamp. At the clamp boundary the opposite edge may therefore move, rather than remaining anchored. No maximum length or marker revalidation occurs in ResizeSize. On left-up the frame resets drag state, releases capture, restores standard cursor and requests grouped settings save.

## 10. Screen and window snapping

### 10.1. Dispatch

CMainFrame::OnMove obtains the event position, calls enabled SnapToEdges first and enabled SnapToOtherWindows second, then Event.Skip. The two enable flags are independent and both are initially true. Thresholds default to four coordinate units and are persisted. Windows Options controls update the flags immediately and the distances through ordinary accept/apply.

### 10.2. Screen-edge algorithm

SnapToEdges creates wxDisplay from GetFromWindow(this), reads GetGeometry (not work-area geometry) and the current frame size. Let screen origin be (sx,sy), screen dimensions (sw,sh), frame position (x,y), dimensions (w,h) and threshold T. The checks are sequential, with inclusive comparisons:

| Edge | Condition | Assignment |
|---|---|---|
| Left | abs(x-sx) <= T | x=sx |
| Right | abs(x+w-(sx+sw)) <= T | x=sx+sw-w |
| Top | abs(y-sy) <= T | y=sy |
| Bottom | abs(y+h-(sy+sh)) <= T | y=sy+sh-h |

SetPosition is called with the resulting coordinates even if unchanged. The checks do not constrain a window to remain within a screen; they snap only when near an edge. No explicit invalid-display guard or event recursion guard is present.

### 10.3. Other-window algorithm (Windows)

GetAllWindows uses EnumWindows, retains visible windows whose GetWindowRect succeeds and returns their handles/rectangles. The frame obtains its own rectangle and skips its own handle. For each enumerated window, it tests the ruler right edge against target left, else ruler left against target right; independently tests ruler bottom against target top, else ruler top against target bottom. Each match within the inclusive distance threshold adjusts the corresponding pair of ruler edges while preserving width or height.

After iterating the entire vector, MoveWindow applies the resulting position and dimensions and requests repaint. The routine does not require overlap on the perpendicular axis, choose the globally nearest target, stop after the first match, or explicitly inspect the success of its own GetWindowRect or MoveWindow calls. Multiple matching candidates can influence the final rectangle according to enumeration order. Screen snapping runs before this algorithm, so other-window snapping may alter the previously snapped position.

The __unix__ branch of this function is empty. This fact does not constitute a supported Linux build claim. Detailed platform support is assigned to WR-PRJ-002.

## 11. Persistence, localization and constraints

Interaction save points include orientation/unit/always-on-top selection, length dialog acceptance, border-resize completion, drag completion, Options acceptance and frame destruction. SPE saves a frame snapshot, not marker coordinates or active interaction internals. PPI index zero, geometry, colors, background, opacity and snapping settings are among the persisted data. See WR-TEC-007 for the authoritative key mapping and defaults.

The context menu is rebuilt using active DLE translations. DrawRulerMarkers resolves unit symbols each time it draws. UpdateLocalization requests Refresh without resetting length, geometry, marker state or selected unit. The calibration choice is localized independently of the main ruler unit. Details of the localization lifecycle are documented in WR-TEC-003.

The following source-derived constraints are particularly relevant to measurement verification:

- Physical scale and marker conversions now share the same axis and conversion factor; integer pixel quantization and label formatting still limit exact correspondence to nominal physical tick values.
- No universal physical accuracy tolerance, automatic per-monitor calibration, positive PPI validator or adaptive scale spacing is established by the code.
- The minimum length, dialog maximum, actual paint dimensions, scale span and marker input bounds differ in purpose.
- Image validation, unsupported transparency and platform snapping behavior depend on framework and runtime conditions.
- Existing state can be modified before modal acceptance (calibration and Windows snap flags). Saving is an explicit operation, not a guarantee of persistence on every state change.

These constraints are documentation of the inspected implementation, not newly approved requirements or code changes.

## 12. Candidate verification scenarios

The following checks are candidates for the later QA package. The owner reported successful measurement and axis consistency tests after the fixes; the specific candidate cases below have not been individually mapped to execution evidence and are not represented as independently passed.

| ID | Scenario | Source-derived expectation / verification target |
|---|---|---|
| RUL-01 | Four positions at initialized length | Client/window geometry as applicable, correct scale edge and increasing axis. |
| RUL-02 | Length dialog at minimum and maximum | Control bounds reflect minimum and 2000; valid changed requests resize. |
| RUL-03 | Border resize below minimum and above dialog maximum | Minimum clamp, origin behavior at clamp, no explicit maximum in resize routine. |
| RUL-04 | Forward/inverse conversions with controlled PPI 96 | Compare against documented arithmetic examples; verify final-pixel truncation and inverse quantization. |
| RUL-05 | PPI axes x=96 and y=120 | Different horizontal and vertical scale spacing; verify both markers use the scale axis and agree for equal offsets. |
| RUL-06 | Physical scale at odd/even lengths and low positive PPI | Tick origin, terminal distance, repeated pixel positions, label formatting. |
| RUL-07 | Pixel scale at D=800 and 801 | Terminal label 790; ticks spaced two units with intermediate labels every 20. |
| RUL-08 | Pica scale | 1/8-pica subdivisions; whole picas and six-pica labels follow branch hierarchy. |
| RUL-09 | Increase/decrease each calibration axis | One-unit modification, both labels updated, affected preview repaint. |
| RUL-10 | Move ruler to display with different PPI | Characterize index-zero measurement versus current-display snap selection. |
| RUL-11 | Controlled invalid PPI inputs in isolated test harness | Characterize unsafe conversion/loop bounds without relying on unbounded GUI execution. |
| RUL-12 | Move cursor and select second marker inside/outside valid interval | Correct stored offsets; invalid input does not clear existing marker. |
| RUL-13 | Marker persistence and orientation/length changes | Colors persisted, coordinates not saved; check off-surface labels after shortening. |
| RUL-14 | Change locale while a ruler is shown | Localized unit symbols on repaint and context menu on reconstruction; no ruler reset. |
| RUL-15 | Solid, gradient, and valid skin in four orientations | Gradient direction, outline behavior, cap tiling and left-position extra draw. |
| RUL-16 | Interior drag and border resize hit zones | Movement, cursor/capture and save on completion; corner hit zones inactive. |
| RUL-17 | Each screen edge at threshold and beyond | Inclusive threshold, screen geometry and independent axis checks. |
| RUL-18 | Multiple nearby Windows window edges; non-overlapping axes | Characterize enumeration-order effects and lack of perpendicular-overlap condition. |
| RUL-19 | Opacity 0 and 255, enabled and disabled | Verify capability handling and actual platform rendering. |
| RUL-20 | Cancel Options after PPI or snapping changes | Verify immediate state mutations and separate persistence points. |

## 13. Source references and maintenance

Primary implementation evidence at the pinned revision:

- [Source/CDrawPanel.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CDrawPanel.cpp) and [Source/CDrawPanel.h](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CDrawPanel.h) — rendering, geometry, scale, markers and input.
- [Source/CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CMainFrame.cpp) and [Source/CMainFrame.h](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CMainFrame.h) — state, resize, snapping and persistence.
- [Source/WRUtilities.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/WRUtilities.cpp) and [Source/WRUtilities.h](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/WRUtilities.h) — unit conversions, enumerations, PPI and Windows enumeration.
- [Source/CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CApplication.cpp) — initialization of geometry and display PPI.
- [Source/COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/COptionsDialog.cpp) — calibration preview, appearance, snapping and transparency.
- [Source/CNewRulerLengthDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1e5e9be3187b01730d30dd4526901f37bb00ed3c/Source/CNewRulerLengthDialog.cpp) — bounded length control.

Primary gap requirements: DGR-013 (Display PPI Management), DGR-045 (Ruler Rendering Pipeline), DGR-046 (Measurement Units Specification), DGR-047 (Ruler Scale Position Model), DGR-048 (Measurement Marker Model), DGR-049 (Ruler Background Rendering), DGR-050 (Ruler Mouse Interaction), DGR-058 (Ruler Length Configuration). The document register owns the primary assignments; the gap register records coverage after acceptance.

Review this specification when conversion arithmetic, PPI management, ruler dimensions, graduation positions, marker formatting, interaction, skin composition, opacity or snapping logic changes. Preserve the separation between observed code behavior and physically validated measurement results.
