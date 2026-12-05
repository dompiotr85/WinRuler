/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "WRVersion.h"
#include "CAboutDialog.h"
#include "CLicenseDialog.h"

#define ID_LICENSE_BUTTON 2500

namespace WinRuler
{
    BEGIN_EVENT_TABLE(CAboutDialog, wxDialog)
    EVT_BUTTON(ID_LICENSE_BUTTON, CAboutDialog::OnLicenseButtonClicked)
    EVT_CLOSE(CAboutDialog::OnClose)
    END_EVENT_TABLE()

    CAboutDialog::CAboutDialog(
        wxWindow* Parent, const CLanguageManager& LanguageMgr, wxWindowID Id,
        const wxString& Title, const wxPoint& Pos, const wxSize& Size, long Style) :
        wxDialog(Parent, Id, Title, Pos, Size, Style),
        CLanguageWrapper(LanguageMgr)
    {
		// Initialize class variables.
        Init();

        // Set the localized dialog title if no custom title was provided.
        if (Title.IsEmpty())
        {
            SetTitle(translate("dialog.about.title"));
        }

		// Create all controls for the CAboutDialog class.
        CreateControls();

		// Setup layout of the CAboutDialog class.
        SetupSizers();

		// Centre the CAboutDialog class on the screen.
        Centre();
    }

    CAboutDialog::~CAboutDialog()
    {
		// Destroy all controls and release them from heap.
        wxDELETE(m_pLicenseDialog);

        wxDELETE(m_pCloseButton);
        wxDELETE(m_pLicenseButton);
        wxDELETE(m_pVersionStaticText);
        wxDELETE(m_pCopyrightStaticText);
        wxDELETE(m_pHeaderStaticBitmap);
    }

    void CAboutDialog::Init()
    {
		// Set default values for class variables.
        m_pHeaderStaticBitmap = nullptr;
        m_pCopyrightStaticText = nullptr;
        m_pVersionStaticText = nullptr;
        m_pBottomPanel = nullptr;
        m_pLicenseButton = nullptr;
        m_pLicenseDialog = nullptr;
        m_pCloseButton = nullptr;
    }

    void CAboutDialog::CreateControls()
    {
        // Set client size.
        SetClientSize(wxSize(600, 500));

        // Create static bitmap on top.
        m_pHeaderStaticBitmap =
            new wxStaticBitmap(
                this, wxID_ANY, wxBitmap("../../../../Resources/About.png", wxBITMAP_TYPE_PNG), wxDefaultPosition, wxSize(600, 300), 0);

        // Create localized static texts.
        m_pVersionStaticText = new wxStaticText(this, wxID_ANY, wxString::Format(translate("dialog.about.version"), wxString(WR_VERSION)));
        m_pCopyrightStaticText = new wxStaticText(this, wxID_ANY, translate("dialog.about.copyright"));

        // Create bottom panel.
        m_pBottomPanel = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(-1, 40));

        // Create localized License button.
        m_pLicenseButton = new wxButton(m_pBottomPanel, ID_LICENSE_BUTTON, translate("dialog.about.button.license"));

        // Create localized Close button.
        m_pCloseButton = new wxButton(m_pBottomPanel, wxID_OK, translate("common.button.close"));
    }

    void CAboutDialog::SetupSizers()
    {
        // Create 2 wxBoxSizers and set layout.
        wxBoxSizer* pSizer1 = new wxBoxSizer(wxVERTICAL);

        wxSizerFlags flags = wxSizerFlags().Proportion(0).Expand().Border(wxALL, 5);

        pSizer1->Add(m_pHeaderStaticBitmap, flags);
        pSizer1->Add(m_pVersionStaticText, flags);
        pSizer1->Add(m_pCopyrightStaticText, flags);
        pSizer1->Add(m_pBottomPanel, wxSizerFlags().Proportion(1).Expand().Border(wxALL, 5));

        wxBoxSizer* pSizer2 = new wxBoxSizer(wxHORIZONTAL);

        pSizer2->Add(m_pLicenseButton, flags);
        pSizer2->AddStretchSpacer();
        pSizer2->Add(m_pCloseButton, flags);

        m_pBottomPanel->SetSizerAndFit(pSizer2);

        SetSizerAndFit(pSizer1);
    }

    void CAboutDialog::OnLicenseButtonClicked(wxCommandEvent& WXUNUSED(Event))
    {
#ifdef _DEBUG
        wxLogInfo(wxString("License dialog requested."));
#endif

        // Create new CAboutDialog instance.
        m_pLicenseDialog = new CLicenseDialog(this, getLanguageManager());

        // Call CLicenseDialog::ShowModal() method.
        if (m_pLicenseDialog->ShowModal() == wxID_OK)
        {
#ifdef _DEBUG
            wxLogInfo(wxString("License dialog closed."));
#endif
        }

        // Release created CLicenseDialog instance.
        wxDELETE(m_pLicenseDialog);
    }

    void CAboutDialog::OnClose(wxCloseEvent& WXUNUSED(Event))
    {
        // End the modal dialog without destroying its instance.
        EndModal(wxID_CANCEL);

#ifdef _DEBUG
        wxLogInfo(wxString("About dialog canceled."));
#endif
    }
} // end namespace WinRuler
