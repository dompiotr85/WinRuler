/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CLICENSEDIALOG_H_
#define _CLICENSEDIALOG_H_

#include "CLanguageWrapper.h"

#include <wx/wx.h>
#include <wx/richtext/richtextctrl.h>

namespace WinRuler
{
	/**
	 * License Dialog class definition.
	 **/
    class CLicenseDialog :
        public wxDialog,
		protected CLanguageWrapper
    {
        DECLARE_EVENT_TABLE()
    public:
		/**
		 * Constructor with default parameters.
		 *
		 * \param Parent		Pointer to parent instance.
		 * \param LanguageMgr   Reference to the shared language manager.
		 * \param Id			Window Id. (Default is wxID_ANY)
		 * \param Title			Reference to dialog title string. (Default is the localized MIT License title)
		 * \param Pos			Dialog position. (Default is wxDefaultPosition)
		 * \param Size			Dialog size. (Default is wxSize(500, 320))
		 * \param Style			Dialog style. (Default is wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL)
		 */
		CLicenseDialog(
			wxWindow* Parent, const CLanguageManager& LanguageMgr, wxWindowID Id = wxID_ANY,
			const wxString& Title = wxEmptyString,
			const wxPoint& Pos = wxDefaultPosition, const wxSize& Size = wxSize(500, 320),
			long Style = wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL);

		/**
		 * Default destructor.
		 */
		~CLicenseDialog();

		/**
		 * Initializes license dialog with default values.
		 */
		void Init();

		/**
		 * Creates all controls and adds them to the dialog.
		 */
		void CreateControls();

		/**
		 * Sets up the layout of the dialog using sizers.
		 */
		void SetupSizers();
	private:
		/**
		 * OnClose() method event.
		 *
		 * \param Event		Reference to wxCloseEvent instance.
		 */
		void OnClose(wxCloseEvent& Event);
	public:
		//! Rich text control.
		wxRichTextCtrl* m_pTextCtrl = nullptr;

		//! Close button.
		wxButton* m_pCloseButton = nullptr;
    };
} // end namespace WinRuler

#endif // _CLICENSEDIALOG_H_
