WINRULER CODING STYLE GUIDE
===========================

1. PURPOSE AND SCOPE
--------------------
This document defines the coding conventions for the WinRuler project.
Its purpose is to keep C++ source code consistent, readable, maintainable, and approachable for contributors.

The conventions are based on the existing source code implementation. Existing code may contain legacy constructs; the preferred rules for new code
are explicitly identified below.

2. LANGUAGE AND SOURCE FILES
----------------------------
- Use C++ for application code and wxWidgets for the graphical user interface.
- Use .h for declarations and .cpp for implementations.
- Use English for identifiers, comments, documentation, and commit messages.
- Use UTF-8 encoding for source files to support copyright and localized text.
- Keep each principal class in a matching pair of files when practical, for example CAboutDialog.h and CAboutDialog.cpp.
- Prefer one primary class per header and implementation pair.

3. COPYRIGHT AND LICENSE HEADER
-------------------------------
Begin every project-owned C++ header and implementation file with the following comment, updating the year range when appropriate:

/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

Keep the license header at the top of the file, before include guards or #include directives. The project's LICENSE file contains the full terms.

4. HEADER FILE ORGANIZATION
---------------------------
Organize headers in the following order:
1. Copyright and license comment.
2. Include guard.
3. Required third-party or standard-library includes.
4. Required project-local includes.
5. WinRuler namespace.
6. Class documentation and declaration.
7. Closing namespace comment.
8. Closing include-guard comment.

Use an uppercase include guard based on the filename. The existing project uses identifiers such as _CABOUTDIALOG_H_; however, names beginning with
an underscore followed by an uppercase letter are reserved in C++. For new headers, use the safe form WINRULER_CABOUTDIALOG_H instead.

Example:

#ifndef WINRULER_CABOUTDIALOG_H
#define WINRULER_CABOUTDIALOG_H

#include <wx/wx.h>

#include "CLicenseDialog.h"

namespace WinRuler
{
    class CAboutDialog : 
      public wxDialog
    {
        // Class declaration.
    };
} // end namespace WinRuler

#endif // WINRULER_CABOUTDIALOG_H

Include only the dependencies required by a file. Use forward declarations when appropriate and when complete types are not needed.

5. IMPLEMENTATION FILE ORGANIZATION
-----------------------------------
Organize .cpp files in the following order:
1. Copyright and license comment.
2. Corresponding class header.
3. Additional required includes.
4. File-local constants and definitions, if necessary.
5. WinRuler namespace.
6. wxWidgets event table, if used.
7. Constructor and destructor definitions.
8. Initialization and control-creation methods.
9. Layout methods.
10. Event handlers and other method implementations.
11. Closing namespace comment.

Include the matching header first, for example:

#include "CAboutDialog.h"

Avoid unnecessary preprocessor macros for constants. Prefer appropriately scoped constexpr constants or wxWidgets-supported identifiers where practical.

6. NAMESPACES
-------------
Place WinRuler-owned application classes and functions in the WinRuler namespace. Use the following brace and closing-comment style:

namespace WinRuler
{
    // Declarations or definitions.
} // end namespace WinRuler

Avoid global using-directives in header files.

7. IDENTIFIER NAMING
--------------------
Use descriptive English names and preserve the naming style of the project.

Element                         Convention                  Example
-------                         ----------                  -------
Class                           C + PascalCase              CAboutDialog
Method                          PascalCase                  CreateControls
Event handler                   On + descriptive action     OnClose
Method parameter                PascalCase                  Parent, Event, Size
Private member variable         m_ + descriptive name       m_pCloseButton
Pointer member variable         m_p + PascalCase            m_pLicenseDialog
Local pointer variable          p + PascalCase              pSizer1
Compile-time constant           Descriptive uppercase or    ID_LICENSE_BUTTON
                                project-consistent name
Namespace                       PascalCase                  WinRuler
Header / implementation file    Match primary class         CAboutDialog.h

The m_p and p prefixes are part of the current project style for pointer variables. Use them consistently where that convention applies.

Prefer meaningful names over numbered placeholders. For example, prefer pMainSizer and pButtonSizer over pSizer1 and pSizer2.

8. INDENTATION, BRACES, AND WHITESPACE
-------------------------------------
- Use four spaces per indentation level in new and reformatted code.
- Do not mix tabs and spaces within a file.
- Place opening braces on their own line for namespaces, classes, methods, and control-flow statements (Allman style).
- Place closing braces on their own lines.
- Use one space after commas and around binary operators.
- Leave a blank line between method definitions and logical code sections.
- Keep long declarations readable by wrapping parameter lists across lines.
- End statements with semicolons and class declarations with };.
- Use consistent indentation inside wxWidgets event tables.

Example:

void CAboutDialog::Init()
{
    m_pHeaderStaticBitmap = nullptr;
    m_pLicenseDialog = nullptr;
}

Existing files may use tabs; normalize indentation when intentionally
reformatting a file rather than introducing mixed indentation.

9. CLASS DECLARATIONS AND ACCESS SECTIONS
-----------------------------------------
- Document the class immediately before its declaration.
- Declare public constructors and methods before private event handlers and data members, following the established CAboutDialog layout.
- Use explicit public: and private: access labels.
- Separate groups of methods and fields with blank lines.
- Declare wxWidgets event-table macros in classes that use static event tables.
- Use inheritance formatting consistently; a multiline base-class list is acceptable for longer declarations.

Example:

/**
 * CAboutDialog class implementation.
 **/
class CAboutDialog : public wxDialog
{
    DECLARE_EVENT_TABLE()

public:
    CAboutDialog(wxWindow* Parent);
    ~CAboutDialog();

    void Init();
    void CreateControls();
    void SetupSizers();

private:
    void OnClose(wxCloseEvent& Event);

private:
    wxButton* m_pCloseButton;
};

10. COMMENTS AND DOXYGEN DOCUMENTATION
--------------------------------------
Use English for all comments. Explain intent, responsibility, and non-obvious behavior instead of merely repeating the code.

Use Doxygen-style block comments for classes, constructors, methods, and important public declarations. The current project uses backslash commands
such as \param; retain this style consistently.

Example:

/**
 * Creates all controls and adds them to the dialog.
 */
void CreateControls();

/**
 * Handles the dialog close event.
 *
 * \param Event		Reference to the wxCloseEvent object.
 */
void OnClose(wxCloseEvent& Event);

Use brief // comments to explain meaningful steps within implementations.
Use //! for concise member-variable descriptions, as in the existing code:

//! Close button.
wxButton* m_pCloseButton;

Do not add redundant comments to every obvious assignment or function call. Update documentation when behavior or parameters change.

11. CONSTRUCTORS AND INITIALIZATION
-----------------------------------
- Initialize base classes through constructor initializer lists.
- Initialize member variables before they are used.
- Preserve the established separation of responsibilities where helpful:
  Init() initializes state, CreateControls() creates widgets, and SetupSizers() configures layout.
- Prefer constructor member-initializer lists or in-class member initializers for straightforward state initialization in new code.
- Use nullptr rather than NULL for null pointers in new C++ code.
- Avoid leaving member pointers uninitialized, including m_pBottomPanel.

Example:

CAboutDialog::CAboutDialog(wxWindow* Parent) :
    wxDialog(Parent, wxID_ANY, "About WinRuler"),
    m_pCloseButton(nullptr)
{
    CreateControls();
    SetupSizers();
    Centre();
}

The example illustrates preferred initialization syntax; actual constructors
must initialize all members and match their declarations.

12. WXWIDGETS EVENT HANDLING
----------------------------
- Keep event handlers in the owning GUI class.
- Prefix event-handler names with On, for example OnClose and OnLicenseButtonClicked.
- Use wxWidgets event types such as wxCloseEvent and wxCommandEvent.
- Static wxWidgets event tables are an accepted project convention.
- Place BEGIN_EVENT_TABLE / END_EVENT_TABLE near the beginning of the .cpp implementation, inside the namespace.
- Use WXUNUSED(Event) or an unnamed parameter only when the parameter is intentionally unused and the declaration remains compatible.
- Use Event.Skip() when an event should continue through normal wxWidgets processing; do not call it automatically for every handler.

Example:

BEGIN_EVENT_TABLE(CAboutDialog, wxDialog)
EVT_BUTTON(ID_LICENSE_BUTTON, CAboutDialog::OnLicenseButtonClicked)
EVT_CLOSE(CAboutDialog::OnClose)
END_EVENT_TABLE()

13. WXWIDGETS OWNERSHIP AND MEMORY MANAGEMENT
---------------------------------------------
- Follow wxWidgets parent-child ownership rules for windows and controls.
- Do not manually delete every child widget in a dialog destructor: wxWidgets normally destroys child windows when their parent is destroyed.
- Use wxDELETE only when it is appropriate for the object's ownership and lifecycle; avoid double deletion.
- Prefer stack allocation for temporary modal dialogs when appropriate.
- Prefer RAII and standard smart pointers for non-wxWidgets owned resources.
- Do not store a pointer to a temporary dialog unless its lifetime requires it.

Example of a temporary modal dialog:

void CAboutDialog::OnLicenseButtonClicked(wxCommandEvent& WXUNUSED(Event))
{
    CLicenseDialog LicenseDialog(this);
    LicenseDialog.ShowModal();
}

The example assumes CLicenseDialog supports construction and destruction
with automatic storage duration.

14. GUI CONSTRUCTION AND LAYOUT
-------------------------------
- Create widgets in CreateControls() when using the established class pattern.
- Configure sizers and attach them to windows in SetupSizers().
- Prefer sizers over fixed-position layouts to support resizing and different display environments.
- Use wxSizerFlags and wxWidgets layout constants consistently.
- Avoid unexplained hard-coded spacers or fixed dimensions when a responsive sizer arrangement is possible.
- Keep user-visible text ready for localization when the application supports it; avoid spreading hard-coded interface strings throughout GUI code.

15. CONSTANTS, MACROS, AND TYPES
--------------------------------
- Use wxWidgets types where required by its API, including wxString, wxPoint, wxSize, wxWindowID, and event classes.
- Prefer constexpr or scoped constants for new application-defined values.
- Reserve preprocessor macros for include guards, platform configuration, and wxWidgets macros that require them.
- Use nullptr for null pointers.
- Avoid magic numbers; name meaningful dimensions and identifiers.

16. ERROR HANDLING AND RESOURCE SAFETY
--------------------------------------
- Validate operations that can fail, such as loading images, opening files, accessing databases, or allocating external resources.
- Keep error reporting consistent with the application's wxWidgets logging and error-display conventions.
- Do not silently ignore failures that affect user-visible functionality.
- Ensure that temporary resources are released on every exit path.

17. CONSISTENCY AND CODE REVIEW
-------------------------------
Before submitting changes, verify that:
- New identifiers follow the established naming conventions.
- The license header and include guards are correct.
- Headers include only required dependencies.
- Braces, indentation, and spacing are consistent.
- Public methods and non-obvious behavior are documented in English.
- Members are initialized and ownership is clear.
- GUI controls use appropriate wxWidgets ownership and layout mechanisms.
- No unnecessary magic numbers, macros, or redundant comments were added.
- Code builds in the relevant supported WinRuler configurations.

When modifying legacy code, prefer focused changes. Do not combine unrelated formatting rewrites with functional fixes unless the change explicitly calls
for a style cleanup.

18. LOGGING AND DIAGNOSTIC MESSAGES
-----------------------------------

Diagnostic and informational messages intended exclusively for developers must be enclosed within the #ifdef _DEBUG and #endif preprocessor directives.
This rule applies to diagnostic calls to wxLogDebug(), wxLogInfo(), wxLogMessage(), and wxLogVerbose().

Release builds must not display diagnostic messages describing normal application execution, internal component initialization, configuration values,
database operations, or other implementation details.

Warnings must be evaluated individually to determine whether they are relevant to the end user.

Error reporting and essential user-facing notifications must remain available in both Debug and Release builds. User-facing messages should be localized
using the WinRuler Dynamic Localization Engine (DLE) whenever applicable. Logging must not introduce side effects or contain operations required for
correct application execution.

The application must maintain consistent functional behavior in both Debug and Release configurations, regardless of whether diagnostic logging is enabled.

END OF DOCUMENT
