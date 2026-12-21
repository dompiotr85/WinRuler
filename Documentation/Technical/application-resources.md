# Application Resources Specification

| Property | Value |
|---|---|
| Document ID | WR-TEC-002 |
| Document version | 0.1 |
| Category | TEC — Technical Documentation |
| Target audiences | DEV, MNT, QAE |
| Status | Published |
| Priority | P1 |
| Distribution targets | source-code |
| Last updated | 2026-12-20 |
| Last reviewed | 2026-12-21 |

## 1. Purpose and scope

This specification defines the first-party graphical and localization resources of WinRuler, their formats, resource resolution contracts, runtime loading, build-time use, ownership and failure behavior. It distinguishes committed assets, user-selected files, generated application data and resources compiled into the executable.

The application architecture is described in [WR-ARC-002](../Architecture/application-core-architecture.md). The language engine, package schema and translation identifiers are covered by [WR-TEC-003](dle-technical-specification.md), [WR-TEC-004](language-database-specification.md) and [WR-TEC-005](translation-key-registry.md). The settings database is documented by [WR-TEC-007](settings-database-specification.md). This specification does not define a release installer, a new resource manager or a resource search policy.

### Source baseline

- Repository: [dompiotr85/WinRuler](https://github.com/dompiotr85/WinRuler).
- Source revision: remote `develop` commit `1b1e8237050988230fdafde4358a3833a2c927fc`; Git tree `08e729711d41898e7087aa314f2f95382aea5056`.
- Application version: 0.2.1.
- Assessment date: 2026-12-20.
- Method: static inspection of all 29 first-party source/header blobs, three language database blobs, four graphical assets and four resource/build configuration files. Retrieved bytes were matched against the pinned Git blob identifiers; image format and dimensions were inspected from the verified graphical files. The Visual Studio resource script was reconstructed in its original UTF-16 little-endian encoding with BOM and matched its blob identifier.
- No user-local repository, installed application or live user database was inspected or modified. No WinRuler execution, build, release installation or runtime failure test was performed. Owner-reported local documentation commits are not assumed to be remotely published.

## 2. Tracked resource inventory

Paths in this inventory are relative to the repository root. Size is the tracked file length in bytes, not allocation size on disk. Dimensions refer to decoded image sizes; they do not establish the size of the resource in the rendered GUI under display scaling.

### 2.1 Graphical assets

| Path | Format | Size (bytes) | Image dimensions | Observed use |
|---|---|---:|---|---|
| `Resources/About.png` | PNG, RGBA | 254,376 | 600 × 300 | External bitmap loaded when the About dialog creates its controls. |
| `Resources/Skin.png` | PNG, RGBA | 1,216 | 10 × 60 | Tracked image matching the ruler background template; not automatically selected by application code. |
| `Resources/WinRuler.ico` | ICO | 26,546 | 16, 24, 32, 48, 128 and 256 px square images | External startup icon and input to Windows resource scripts. |
| `Resources/WinRuler.icns` | ICNS | 29,494 | 128, 256 and 512 px square images | Tracked icon asset; no active first-party source or inspected build configuration reference. |

The ICNS asset's presence does not establish macOS support or an actively maintained macOS build. No automatic selection of Skin.png or runtime directory scan for graphical resources is implemented.

### 2.2 Localization resources

| Path | Format | Size (bytes) | Function |
|---|---|---:|---|
| `Languages/en_US.db` | SQLite | 28,672 | American English; required default and fallback translation source. |
| `Languages/en_GB.db` | SQLite | 28,672 | British English selectable package. |
| `Languages/pl_PL.db` | SQLite | 32,768 | Polish selectable package. |

The three databases are external data files, not embedded resources. DLE discovers candidate files using the `*.db` pattern in its configured language directory. It reads package metadata and translation data in read-only SQLite connections and maintains in-memory translations. The exact acceptance and fallback contracts remain authoritative in WR-TEC-003 and WR-TEC-004.

### 2.3 Other resource-related files

| Item | Classification | Use |
|---|---|---|
| `Workplaces/VS18/WinRuler.rc` | Build-time resource source | Windows icon and executable version information; includes wxWidgets resource declarations. |
| `Workplaces/CodeBlocks/WinRuler.rc` | Build-time resource source | Windows icon declaration; includes wxWidgets resource declarations. |
| `Source/WRVersion.h` | Compiled source constant | Application version text used in the About dialog. |
| `LICENSE` | Project distribution document | Legal license file; not opened by the License dialog. |
| `WinRuler.db` | Generated persistent application data | Settings database at startup working directory; not one of the shipped language databases. |
| User-selected image file | External runtime input | Optional ruler background; referenced by path in the settings database. |

The License dialog obtains the displayed content from DLE translation key `dialog.license.content`, not directly from the repository LICENSE file. The version and copyright labels in the About dialog are likewise driven by the version constant and localized text, independently of the external banner image.

## 3. Resource resolution contract

### 3.1 Working directory dependency

The implementation uses the process current working directory (CWD), not a directory computed from the executable's absolute path. Let R be the repository root and W the runtime working directory.

| Resource | Expression in code | Resolution if W = R/Binaries/Windows/x64/Debug |
|---|---|---|
| Language directory | `wxGetCwd() + "/../../../../Languages"` | R/Languages |
| Startup icon | `"../../../../Resources/WinRuler.ico"` | R/Resources/WinRuler.ico |
| About banner | `"../../../../Resources/About.png"` | R/Resources/About.png |
| Settings database | `wxGetCwd() + "/WinRuler.db"` | W/WinRuler.db |
| Ruler background image | `m_sRulerBackgroundImagePath` | The selected or saved file path, not a fixed repository path. |

DLE and SPE each attempt absolute path resolution when constructed. By contrast, the icon and About image are passed directly to wxWidgets as relative filenames at their respective loading times. An absolute background path refers to that file; a relative saved background path is subject to working-directory resolution when read. No resource path override, executable-relative resolver, embedded resource fallback, per-user application data relocation or resource extraction mechanism is identified in the inspected first-party source.

The four parent traversals match the current build output hierarchy. Launching from another working directory can therefore select different data and fail to find required resources even if the executable is unchanged. The settings database location is fixed for the lifetime of its manager after successful path resolution.

### 3.2 Build directory layout

Visual Studio 18 configures output under `Binaries/Windows/$(PlatformShortName)/$(Configuration)/` for its x86 and x64 Debug/Release configurations. This output location is not by itself proof of a launch working directory. Code::Blocks explicitly defines working directories and output paths under `Binaries/Windows/x64/GCC-Debug` and `Binaries/Windows/x64/GCC-Release`. Its project also contains Linux x64 GCC Debug/Release target declarations with equivalent depth; their presence does not establish verified Linux support.

Example structural layout (not an installer manifest):

```text
R/
├── Languages/
│   ├── en_GB.db
│   ├── en_US.db
│   └── pl_PL.db
├── Resources/
│   ├── About.png
│   ├── Skin.png
│   ├── WinRuler.icns
│   └── WinRuler.ico
└── Binaries/
    └── Windows/
        └── x64/
            └── Debug/       ← example W
                ├── WinRuler.exe
                ├── runtime DLLs
                └── WinRuler.db   (application-managed)
```

This hierarchy demonstrates why a flattened executable-only distribution is not sufficient evidence of a working release. A package must preserve a compatible resolution arrangement or be accompanied by an intentional implementation change. Release layout and support policy belong to WR-OPS-001 and WR-PRJ-002 respectively.

## 4. Startup graphical resource

`CApplication::OnInit()` calls `wxInitAllImageHandlers()` before initializing the shared managers and loading the icon. DLE startup activation precedes icon loading.

The application allocates a `wxIcon` instance and calls:

```cpp
m_pIcon->LoadFile(wxString("../../../../Resources/WinRuler.ico"), wxBITMAP_TYPE_ICO)
```

If loading reports failure, the code logs the localized message associated with `error.application.icon.load`, deletes the allocated icon and the shared language/settings managers, and returns false from initialization. The main frame is not constructed on this path. Successful loading permits creation of the frame, assignment through `SetIcon(*m_pIcon)` and display of the main window. The application releases the icon on normal shutdown.

The external ICO dependency is therefore mandatory for the implemented initialization path. An icon embedded in a Windows executable by the resource compiler does not satisfy this explicit external file load. No alternate icon is selected after failure.

## 5. About and License dialog resources

`CAboutDialog::CreateControls()` constructs a `wxStaticBitmap` from `wxBitmap("../../../../Resources/About.png", wxBITMAP_TYPE_PNG)` with a specified 600 × 300 control size. The dialog initially requests a 600 × 500 client area and applies its sizer layout.

The image is loaded when the dialog is created, not during application startup. The source does not explicitly check the returned bitmap for validity, replace it with a placeholder or abort dialog construction with a dedicated application error. Missing or damaged banner behavior is consequently not guaranteed by this application code; framework diagnostics or rendering behavior must be assessed separately.

The banner is a static external asset. Localized labels are resolved independently; no locale-specific banner filename or image variant is selected. `CLicenseDialog` presents localized text in a read-only multiline rich text control. It does not resolve an external graphical or license text file of its own.

## 6. Ruler background image resource

### 6.1 Selection and persistence

The implemented ruler background modes are solid color, gradient and image (`btSolid`, `btGradient`, `btImage`). The initialized mode is gradient, with an empty `m_sRulerBackgroundImagePath`. Consequently Skin.png is an optional tracked template, not an automatically loaded default.

The Options dialog creates a localized `CFilePickerCtrl` with the current background image path. It uses the control declaration's default wildcard and style, rather than specifying a PNG-only wildcard at this call site. The initial dialog message and browse label use DLE translations. Native file dialog behavior is delegated to wxWidgets.

On acceptance, `COptionsDialog::applySettings()` copies the selected path using `GetFileName().GetFullPath()` and stores the selected background mode. If image mode is active it requests image preparation. The main frame subsequently saves ordinary settings and refreshes itself. The setting `ruler_background_image_path` stores a path string, not an embedded copy of the image. Moving or deleting the selected file can invalidate the saved reference. See WR-TEC-007 for the authoritative key registry.

### 6.2 Image format and slice geometry

`CMainFrame::LoadAndPrepareRulerBackgroundImage()` first checks file existence with `wxFile::Exists()`. It then creates a temporary `wxBitmap` using `wxBITMAP_TYPE_PNG`. This is a fixed PNG decoder request, not generic format autodetection.

The loader extracts the following rectangles from the top-left 10 × 60 region of the image. Coordinates are zero-based; the rectangle entries are x, y, width, height.

| Slice | Rectangle | Horizontal dimensions | Vertical dimensions after Rotate90() |
|---|---|---|---|
| Left / top | (0, 0, 4, 60) | 4 × 60 | 60 × 4 |
| Middle | (4, 0, 2, 60) | 2 × 60 | 60 × 2 |
| Right / bottom | (6, 0, 4, 60) | 4 × 60 | 60 × 4 |

```text
        4 px      2 px      4 px
      ┌─────────┬─────┬─────────┐
60 px │  left   │mid  │  right  │
      └─────────┴─────┴─────────┘
         horizontal template
```

The six prepared bitmaps are stored as main-frame members: LeftH, MiddleH, RightH, TopV, MiddleV and BottomV (each prefixed `m_RulerBackgroundBitmap`). The temporary source bitmap is deleted after extracting the slices and generating the rotated copies. A valid PNG containing this region is necessary for the described operations. A 10 × 60 PNG is the matching template geometry; the code does not enforce exact dimensions or specify scaling for alternative template formats.

### 6.3 Rendering

`CDrawPanel::DrawRulerSurface()` uses horizontal slices for top and bottom positions and rotated slices for left and right positions. It draws the first cap at the surface origin, tiles the two-pixel middle section along the ruler length and draws the last cap at the end. The implementation uses integer iteration bounds based on the surface width or height minus eight pixels and draws the final cap at the right/bottom coordinate minus three.

The left-position branch additionally draws the horizontal left slice at the origin before the vertical top slice. This is an observed implementation detail, not a requirement for new skin assets. The source marks image composition as an area for improvement. Rendering correctness at extreme lengths, orientation changes, different display scaling and transparency settings has not been established by runtime testing in this assessment.

### 6.4 Validation and failure boundaries

- A non-existent file produces `error.ruler.background_image.not_found` and returns false from the loader.
- The startup constructor and Options acceptance path log `error.ruler.background_image.load` when the loader returns false. Neither explicitly changes the selected mode to gradient or solid color. The Options path still proceeds with other settings.
- After the existence check, the loader does not explicitly validate `wxBitmap::IsOk()`, decoded dimensions, extracted sub-bitmap validity or rotation results before returning true. File existence alone is not proof of successfully prepared images.
- No automatic default skin fallback, image content copy, size-adaptive composition or transactional restoration of prior bitmap state is implemented in this function.
- A malformed, unsupported or undersized image can therefore reach framework operations without application-level validation. The precise resulting diagnostic, assertion or rendering behavior is not established by static inspection.

These statements describe current behavior, not a request to change implementation. Detailed measurement and drawing algorithms belong to WR-TEC-008; picker internals belong to WR-TEC-010.

## 7. Compiled Windows resources

### 7.1 Visual Studio 18

`Workplaces/VS18/WinRuler.vcxproj` defines `WinRuler.rc` as a ResourceCompile item. The script includes Windows and wxWidgets resource headers and declares:

- `IDI_ICON1 ICON "../../Resources/WinRuler.ico"`.
- `VS_VERSION_INFO VERSIONINFO`, with numeric file and product version 0, 2, 1, 0.
- String file and product versions 0.2.1.0, internal/product name WinRuler, original filename WinRuler.exe, file description and copyright information.
- String table `040904b0` and translation values `0x409, 1200`.

These are build-time declarations rather than evidence from an inspected compiled executable. Application version labels and executable metadata are separate sources and must be kept consistent when changing the version.

### 7.2 Code::Blocks

`Workplaces/CodeBlocks/WinRuler.cbp` includes the resource script as a WINDRES unit. The script includes `wx/msw/wx.rc` and declares `MAINICON ICON "../../Resources/WinRuler.ico"`. It does not itself declare the Visual Studio version information block. The Windows target resource compiler settings include the Resources directory. The resulting executable has not been inspected.

### 7.3 Build and distribution separation

Both inspected project definitions contain Windows runtime DLL copy commands. Neither defines an application-resource copy step that relocates the four first-party graphical assets or the language packages into the executable output directory. Their current location and the runtime relative path contracts must therefore be considered separately from linked or copied dependencies.

The icon source is needed for Windows resource compilation and the external runtime icon remains needed for startup. Resource scripts, headers and IDE files belong to the source build context; the runtime application does not open these scripts. wxWidgets resources included from dependency headers are outside the first-party asset inventory.

## 8. Resource lifetime and release considerations

| Resource | Initial access | Intended lifetime / modification |
|---|---|---|
| Default language package | DLE activation at startup | Read-only connection while loading; translation data retained in memory. |
| Other language packages | Discovery and activation | Read-only metadata and translation access as required by DLE. |
| External ICO | Startup after language activation | In-memory icon retained by application; external file not written by application. |
| About PNG | About dialog construction | Bitmap retained by the dialog's control; external file not written by application. |
| Skin or other chosen PNG | Startup if saved image mode; Options application if image mode | Temporary source bitmap; prepared slices retained by the main frame. File itself remains external. |
| Settings DB | Explicit SPE operation | Application-managed mutable data, created/opened according to SPE; distinct from language packages. |
| Compiled resources | Build and OS/framework use | Part of the produced executable when resource compilation succeeds. |

For a release using the unchanged implementation, a compatible working directory, accessible default language package and external ICO are necessary for the described startup path. The other language packages preserve the supplied localization choices, About.png preserves normal About presentation, and Skin.png makes the shipped template available for optional user selection. ICNS is not an observed Windows runtime prerequisite. The writable application data location and correct dependency DLL set must also be considered.

This is an implementation-derived resource dependency assessment, not an approved release file list or a revision of the Document Distribution Model. Documentation distribution remains the responsibility of the document register; asset packaging and installation are addressed separately by WR-OPS-001 and WR-USR-001.

## 9. Verification scenarios

The following cases are candidate checks for QA and release verification; none is recorded as executed here.

| ID | Scenario | Source-derived expectation or observation to verify |
|---|---|---|
| RES-01 | Launch with compatible working directory, available default package and icon | Resource-related startup prerequisites satisfied; other startup requirements may still fail. |
| RES-02 | Remove only external ICO in an isolated test layout | Initialization reports icon load error and returns false, even if an executable icon exists. |
| RES-03 | Start from an incompatible working directory | Check resolved language, icon and settings paths; default activation or icon loading may prevent startup. |
| RES-04 | Open About with valid banner, then with missing banner | Normal 600 × 300 source image; characterize missing-image behavior without assuming a placeholder. |
| RES-05 | Select Skin.png in image mode and apply | Six expected slice dimensions and correct ruler composition in each orientation. |
| RES-06 | Select missing PNG or move a saved image | Loader returns false on missing file; verify diagnostics, mode and persisted path. |
| RES-07 | Try corrupt, non-PNG and undersized files in a disposable test | Characterize unchecked bitmap/slice failure behavior; no guaranteed graceful fallback. |
| RES-08 | Restart with a valid saved image path | Verify path restoration and image preparation; database contains the path only. |
| RES-09 | Check VS and Code::Blocks built executables | Confirm actual icon and version metadata per toolchain. |
| RES-10 | Verify candidate release independently of source tree | Confirm compatible resource resolution, language availability, About display, optional skin and writable settings location. |

## 10. References and maintenance

Primary source evidence at the pinned revision:

- [Source/CApplication.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CApplication.cpp) — initialization, icon and paths.
- [Source/CAboutDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CAboutDialog.cpp) and [Source/CLicenseDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CLicenseDialog.cpp) — About banner and localized text.
- [Source/CMainFrame.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CMainFrame.cpp), [Source/COptionsDialog.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/COptionsDialog.cpp) and [Source/CDrawPanel.cpp](https://github.com/dompiotr85/WinRuler/blob/1b1e8237050988230fdafde4358a3833a2c927fc/Source/CDrawPanel.cpp) — image selection, preparation and rendering.
- [Resources/](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Resources) and [Languages/](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Languages) — tracked assets.
- [Workplaces/VS18/](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Workplaces/VS18) and [Workplaces/CodeBlocks/](https://github.com/dompiotr85/WinRuler/tree/1b1e8237050988230fdafde4358a3833a2c927fc/Workplaces/CodeBlocks) — build configuration and resource declarations.

Primary gap requirements: DGR-010 (Application Resource Resolution) and DGR-062 (Application Resource Inventory). The document register owns their assignments; coverage is maintained in the gap register after acceptance.

Review this specification when resource paths, formats, supported locales, loading and fallback behavior, skin geometry, build-time resource declarations or executable output locations change. Update asset inventory values from the actual tracked bytes rather than from filenames, and distinguish implemented behavior from proposed changes.
