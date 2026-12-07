/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CFilePickerButton.h"

namespace WinRuler
{
	CFilePickerButton::CFilePickerButton(
		const CLanguageManager& LanguageMgr, const wxString& LabelTranslateCode, const wxString& MessageTranslateCode) :
		wxGenericFileButton(),
		CLanguageWrapper(LanguageMgr),
		m_LabelTranslateCode(LabelTranslateCode),
		m_MessageTranslateCode(MessageTranslateCode)
	{
		// No code.
	}

	bool CFilePickerButton::Create(
		wxWindow* Parent, 
		wxWindowID Id,
		const wxString& Path, 
		const wxString& Wildcard,
		const wxPoint& Pos, 
		const wxSize& Size,
		long Style, 
		const wxValidator& Validator, 
		const wxString& Name)
	{
		// Create the file picker button using the active language.
		return wxGenericFileButton::Create(
			Parent, Id, translate(m_LabelTranslateCode), Path, translate(m_MessageTranslateCode),
			Wildcard, Pos, Size, Style, Validator, Name);
	}

	void CFilePickerButton::UpdateLocalization()
	{
		// Update the localized button label.
		SetLabel(translate(m_LabelTranslateCode));

		// Invalidate the cached best size.
		InvalidateBestSize();
	}

	wxDialog* CFilePickerButton::CreateDialog()
	{
		// Retrieve the file dialog message using the active language.
		m_message = translate(m_MessageTranslateCode);

		// Create the native file selection dialog.
		return wxGenericFileButton::CreateDialog();
	}
} // end namespace WinRuler
