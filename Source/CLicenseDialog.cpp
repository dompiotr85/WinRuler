/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CLicenseDialog.h"

namespace WinRuler
{
	BEGIN_EVENT_TABLE(CLicenseDialog, wxDialog)
	EVT_CLOSE(CLicenseDialog::OnClose)
	END_EVENT_TABLE()

	CLicenseDialog::CLicenseDialog(
		wxWindow* Parent, const CLanguageManager& LanguageMgr, wxWindowID Id, 
		const wxString& Title, const wxPoint& Pos, const wxSize& Size, long Style) :
		wxDialog(Parent, Id, Title, Pos, Size, Style),
		CLanguageWrapper(LanguageMgr)
	{
		// Initialize class.
		Init();

		// Set the localized dialog title if no custom title was provided.
		if (Title.IsEmpty())
		{
			SetTitle(translate("dialog.license.title"));
		}

		// Create class controls.
		CreateControls();

		// Setup sizers.
		SetupSizers();

		// Centre license dialog.
		Centre();
	}

	CLicenseDialog::~CLicenseDialog()
	{
		// Release all instances from heap.
		wxDELETE(m_pCloseButton);
		wxDELETE(m_pTextCtrl);
	}

	void CLicenseDialog::Init()
	{
		// Set default values for class variables.
		m_pTextCtrl = nullptr;
		m_pCloseButton = nullptr;
	}

	void CLicenseDialog::CreateControls()
	{
		// Set client size.
		SetClientSize(wxSize(450, 300));

		// Create localized license text control.
		m_pTextCtrl = 
			new wxRichTextCtrl(
				this, wxID_ANY, translate("dialog.license.content"),
				wxDefaultPosition, wxSize(450, 200), wxRE_MULTILINE | wxRE_READONLY);

		// Create localized Close button.
		m_pCloseButton = new wxButton(this, wxID_OK, translate("common.button.close"));
	}

	void CLicenseDialog::SetupSizers()
	{
		// Create wxBoxSizer and fit all components.
		wxBoxSizer* pSizer = new wxBoxSizer(wxVERTICAL);

		pSizer->Add(m_pTextCtrl, wxSizerFlags().Proportion(1).Expand().Border(wxALL, 5));
		pSizer->Add(m_pCloseButton, wxSizerFlags().Centre().Border(wxALL, 5));

		SetSizerAndFit(pSizer);
	}

	void CLicenseDialog::OnClose(wxCloseEvent& Event)
	{
		// End the modal dialog without destroying its instance.
		EndModal(wxID_CANCEL);

#ifdef _DEBUG
		wxLogInfo(wxString("License dialog canceled."));
#endif
	}
} // end namespace WinRuler
