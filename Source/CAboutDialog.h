/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CABOUTDIALOG_H_
#define _CABOUTDIALOG_H_

#include "CLanguageWrapper.h"

#include <wx/wx.h>

namespace WinRuler
{
	// Forward declaration.
	class CLicenseDialog;

	/**
	 * CAboutDialog class implementation.
	 **/
	class CAboutDialog :
		public wxDialog,
		protected CLanguageWrapper
	{
		DECLARE_EVENT_TABLE()
	public:
		/**
		 * Constructor with default parameters.
		 *
		 * \param Parent		Pointer to parent instance.
		 * \param LanguageMgr	Reference to the shared language manager.
		 * \param Id			Window Id. (Default is wxID_ANY)
		 * \param Title			Reference to dialog title string. If empty, the localized dialog title is used.
		 * \param Pos			Dialog position. (Default is wxDefaultPosition)
		 * \param Size			Dialog size. (Default is wxSize(600, 440))
		 * \param Style			Dialog style. (Default is wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL)
		 */
		CAboutDialog(
			wxWindow* Parent, const CLanguageManager& LanguageMgr, wxWindowID Id = wxID_ANY,
			const wxString& Title = wxEmptyString, const wxPoint& Pos = wxDefaultPosition, const wxSize& Size = wxSize(600, 440),
			long Style = wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL);

		/**
		 * Default destructor.
		 */
		~CAboutDialog();

		/**
		 * Initializes about dialog with default values.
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
		 * \param Event		Reference to wxCloseEvent object.
		 */
		void OnClose(wxCloseEvent& Event);

		/**
		 * OnLicenseButtonClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent object.
		 */
		void OnLicenseButtonClicked(wxCommandEvent& Event);
	private:
		//! Header static bitmap.
		wxStaticBitmap* m_pHeaderStaticBitmap = nullptr;

		//! Version static text.
		wxStaticText* m_pVersionStaticText = nullptr;

		//! Copyright static text.
		wxStaticText* m_pCopyrightStaticText = nullptr;

		//! Bottom panel.
		wxPanel* m_pBottomPanel = nullptr;

		//! License button.
		wxButton* m_pLicenseButton = nullptr;

		//! CLicenseDialog instance.
		CLicenseDialog* m_pLicenseDialog = nullptr;

		//! Close button.
		wxButton* m_pCloseButton = nullptr;
	};
} // end namespace WinRuler

#endif // _CABOUTDIALOG_H_