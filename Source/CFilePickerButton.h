/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CFILEPICKERBUTTON_H_
#define _CFILEPICKERBUTTON_H_

#include "CLanguageWrapper.h"

#include <wx/filepicker.h>
#include <wx/generic/filepickerg.h>

namespace WinRuler
{
	/**
	 * Provides a dynamically localized file picker button.
	 *
	 * This class extends the generic wxWidgets file picker button with support for the WinRuler Dynamic Localization Engine [DLE].
	 * The button label can be updated dynamically, while the file dialog message is translated immediately before the dialog is created.
	 */
	class CFilePickerButton :
		public wxGenericFileButton,
		protected CLanguageWrapper
	{
	public:
		/**
		 * Initializes the localized file picker button.
		 *
		 * \param LanguageMgr           Reference to the shared language manager.
		 * \param LabelTranslateCode    Translation code of the button label.
		 * \param MessageTranslateCode  Translation code of the file dialog message.
		 */
		CFilePickerButton(const CLanguageManager& LanguageMgr, const wxString& LabelTranslateCode, const wxString& MessageTranslateCode);

		/**
		 * Creates the localized file picker button.
		 *
		 * \param Parent     Pointer to the parent window.
		 * \param Id         Window identifier.
		 * \param Path       Initial file path.
		 * \param Wildcard   File dialog wildcard.
		 * \param Pos        Button position.
		 * \param Size       Button size.
		 * \param Style      File picker button style.
		 * \param Validator  Window validator.
		 * \param Name       Window name.
		 *
		 * \return Returns true if the button was created successfully.
		 */
		bool Create(
			wxWindow* Parent, wxWindowID Id = wxID_ANY,
			const wxString& Path = wxEmptyString, 
			const wxString& Wildcard = wxASCII_STR(wxFileSelectorDefaultWildcardStr),
			const wxPoint& Pos = wxDefaultPosition, 
			const wxSize& Size = wxDefaultSize,
			long Style = wxFILEBTN_DEFAULT_STYLE,
			const wxValidator& Validator = wxDefaultValidator,
			const wxString& Name = wxASCII_STR(wxFilePickerWidgetNameStr));

		/**
		 * Updates the localization of the file picker button.
		 */
		void UpdateLocalization();

		/**
		 * Creates the native file selection dialog using the active language.
		 *
		 * \return Pointer to the newly created file selection dialog.
		 */
		wxDialog* CreateDialog() override;
	private:
		//! Translation code of the button label.
		const wxString m_LabelTranslateCode;

		//! Translation code of the file dialog message.
		const wxString m_MessageTranslateCode;
	};
} // end namespace WinRuler

#endif // _CFILEPICKERBUTTON_H_
