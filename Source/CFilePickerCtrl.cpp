/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CFilePickerCtrl.h"
#include "CFilePickerButton.h"

#include <memory>

namespace WinRuler
{
	CFilePickerCtrl::CFilePickerCtrl(const CLanguageManager& LanguageMgr, const wxString& LabelTranslateCode, const wxString& MessageTranslateCode) :
		wxFilePickerCtrl(),
		CLanguageWrapper(LanguageMgr),
		m_LabelTranslateCode(LabelTranslateCode),
		m_MessageTranslateCode(MessageTranslateCode)
	{
		// No code.
	}

	bool CFilePickerCtrl::Create(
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
		// Create the composite file picker control.
		return wxFilePickerCtrl::Create(Parent, Id, Path, translate(m_MessageTranslateCode), Wildcard, Pos, Size, Style, Validator, Name);
	}

	wxFileDirPickerWidgetBase* CFilePickerCtrl::CreatePicker(
		wxWindow* Parent, const wxString& Path, const wxString& WXUNUSED(Message), const wxString& Wildcard)
	{
		// Initialize the localized file picker button.
		auto pFilePickerButton = std::make_unique<CFilePickerButton>(getLanguageManager(), m_LabelTranslateCode, m_MessageTranslateCode);

		// Create the internal picker button.
		if (!pFilePickerButton->Create(Parent, wxID_ANY, Path, Wildcard, wxDefaultPosition, wxDefaultSize, GetPickerStyle(GetWindowStyle())))
		{
			return nullptr;
		}

		// Transfer ownership to the wxWidgets window hierarchy.
		m_pFilePickerButton = pFilePickerButton.release();

		// Return the internal picker interface.
		return m_pFilePickerButton;
	}

	void CFilePickerCtrl::UpdateLocalization()
	{
		if (!m_pFilePickerButton)
		{
			return;
		}

		// Update the internal picker button localization.
		m_pFilePickerButton->UpdateLocalization();

		// Invalidate the cached best size.
		InvalidateBestSize();

		// Update the internal control layout.
		Layout();
	}
} // end namespace WinRuler
