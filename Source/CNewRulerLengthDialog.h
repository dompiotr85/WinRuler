/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CNEWRULERLENGTHDIALOG_H_
#define _CNEWRULERLENGTHDIALOG_H_

#include "CLanguageWrapper.h"

#include <wx/wx.h>
#include <wx/spinctrl.h>

namespace WinRuler
{
	/**
	 * New Ruler Length Dialog class definition.
	 */
	class CNewRulerLengthDialog :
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
		 * \param Id			Window Id. Default: wxID_ANY
		 * \param Title			Reference to dialog title string. If empty, the localized dialog title is used.
		 * \param Pos			Dialog position. (Default is wxDefaultPosition)
		 * \param Size			Dialog size. (Default is wxSize(200, 150))
		 * \param Style			Dialog style. (Default is wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL)
		 */
		CNewRulerLengthDialog(
			wxWindow* Parent, const CLanguageManager& LanguageMgr, wxWindowID Id = wxID_ANY,
			const wxString& Title = wxEmptyString, const wxPoint& Pos = wxDefaultPosition, const wxSize& Size = wxDefaultSize,
			long Style = wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL);

		/**
		 * Default destructor.
		 */
		~CNewRulerLengthDialog();

		/**
		 * Initializes new ruler length dialog with default values.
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

		/**
		 * OnOKButtonClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnOKButtonClicked(wxCommandEvent& Event);
	private:
		//! Choose static text.
		wxStaticText* m_pChooseStaticText = nullptr;

		//! Spin control.
		wxSpinCtrl* m_pSpinCtrl = nullptr;

		//! OK button.
		wxButton* m_pOKButton = nullptr;
	};
} // end namespace WinRuler

#endif // _CNEWRULERLENGTHDIALOG_H_
