/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CFILEPICKERCTRL_H_
#define _CFILEPICKERCTRL_H_

#include "CLanguageWrapper.h"

#include <wx/filepicker.h>

namespace WinRuler
{
	// Forward declaration.
	class CFilePickerButton;

	/**
	 * Provides a dynamically localized file picker control.
	 *
	 * This class extends wxFilePickerCtrl with support for the WinRuler Dynamic Localization Engine [DLE].
	 * The internal picker button is created using CFilePickerButton, allowing dynamic localization without recreating the control.
	 */
	class CFilePickerCtrl :
		public wxFilePickerCtrl,
		protected CLanguageWrapper
	{
	public:
		/**
		 * Initializes the localized file picker control.
		 *
		 * \param LanguageMgr           Reference to the shared language manager.
		 * \param LabelTranslateCode    Translation code of the button label.
		 * \param MessageTranslateCode  Translation code of the file dialog message.
		 */
		CFilePickerCtrl(const CLanguageManager& LanguageMgr, const wxString& LabelTranslateCode, const wxString& MessageTranslateCode);

		/**
		 * Creates the localized file picker control.
		 *
		 * \param Parent     Pointer to the parent window.
		 * \param Id         Window identifier.
		 * \param Path       Initial file path.
		 * \param Wildcard   File dialog wildcard.
		 * \param Pos        Control position.
		 * \param Size       Control size.
		 * \param Style      File picker control style.
		 * \param Validator  Window validator.
		 * \param Name       Window name.
		 *
		 * \return Returns true if the control was created successfully.
		 */
		bool Create(
			wxWindow* Parent,
			wxWindowID Id,
			const wxString& Path = wxEmptyString,
			const wxString& Wildcard = wxASCII_STR(wxFileSelectorDefaultWildcardStr),
			const wxPoint& Pos = wxDefaultPosition,
			const wxSize& Size = wxDefaultSize,
			long Style = wxFLP_DEFAULT_STYLE,
			const wxValidator& Validator = wxDefaultValidator,
			const wxString& Name = wxASCII_STR(wxFilePickerCtrlNameStr));

		/**
		 * Updates the localization and layout of the file picker control.
		 */
		void UpdateLocalization();
	protected:
		/**
		 * Creates the internal localized file picker button.
		 *
		 * \param Parent    Pointer to the parent window.
		 * \param Path      Initial file path.
		 * \param Message   File dialog message provided by wxWidgets.
		 * \param Wildcard  File dialog wildcard.
		 *
		 * \return Pointer to the picker interface or nullptr on failure.
		 */
		wxFileDirPickerWidgetBase* CreatePicker(wxWindow* Parent, const wxString& Path, const wxString& Message, const wxString& Wildcard) override;
	private:
		//! Translation code of the button label.
		const wxString m_LabelTranslateCode;

		//! Translation code of the file dialog message.
		const wxString m_MessageTranslateCode;

		//! Non-owning pointer to the internal localized file picker button.
		CFilePickerButton* m_pFilePickerButton = nullptr;
	};
} // end namespace WinRuler

#endif // _CFILEPICKERCTRL_H_
