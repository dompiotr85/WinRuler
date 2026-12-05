/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CNewRulerLengthDialog.h"
#include "CMainFrame.h"

namespace WinRuler
{
    BEGIN_EVENT_TABLE(CNewRulerLengthDialog, wxDialog)
    EVT_CLOSE(CNewRulerLengthDialog::OnClose)
    EVT_BUTTON(wxID_OK, CNewRulerLengthDialog::OnOKButtonClicked)
    END_EVENT_TABLE()

    CNewRulerLengthDialog::CNewRulerLengthDialog(
        wxWindow* Parent, const CLanguageManager& LanguageMgr, 
        wxWindowID Id, const wxString& Title, const wxPoint& Pos, const wxSize& Size, long Style) :
        wxDialog(Parent, Id, Title, Pos, Size, Style),
        CLanguageWrapper(LanguageMgr)
    {
        // Initialize class.
        Init();

        // Set the localized dialog title if no custom title was provided.
        if (Title.IsEmpty())
        {
            SetTitle(translate("dialog.new_ruler_length.title"));
        }

        // Create class controls.
        CreateControls();

        // Setup sizers.
        SetupSizers();

        // Centre dialog.
        Centre();
    }

    CNewRulerLengthDialog::~CNewRulerLengthDialog()
    {
        // Release all instances from heap.
        wxDELETE(m_pOKButton);
        wxDELETE(m_pSpinCtrl);
        wxDELETE(m_pChooseStaticText);
    }

    void CNewRulerLengthDialog::Init()
    {
        // Set default values for class variables.
        m_pChooseStaticText = nullptr;
        m_pSpinCtrl = nullptr;
        m_pOKButton = nullptr;
    }

    void CNewRulerLengthDialog::CreateControls()
    {
        // Retrieve CMainFrame instance.
        CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

        // Set client size.
        SetClientSize(400, 200);

        // Create localized Choose static text.
        m_pChooseStaticText = new wxStaticText(this, wxID_ANY, translate("dialog.new_ruler_length.prompt"));

        // Create Spin control.
        m_pSpinCtrl =
            new wxSpinCtrl(
                this, wxID_ANY, wxString::Format("%d", static_cast<int>(pMainFrame->m_iRulerLength)),
                wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, pMainFrame->m_iRulerMinimumLengthLimit, 2000);

        // Create localized OK button.
        m_pOKButton = new wxButton(this, wxID_OK, translate("common.button.ok"));
    }

    void CNewRulerLengthDialog::SetupSizers()
    {
        // Create wxBoxSizer and fit all components.
        wxBoxSizer* pBoxSizer = new wxBoxSizer(wxVERTICAL);

        pBoxSizer->Add(m_pChooseStaticText, wxSizerFlags().Proportion(0).Expand().Border(wxALL, 5));
        pBoxSizer->Add(m_pSpinCtrl, wxSizerFlags().Proportion(1).Expand().Border(wxALL, 5));
        pBoxSizer->AddSpacer(8);
        pBoxSizer->Add(m_pOKButton, wxSizerFlags().Proportion(0).Center().Border(wxALL, 5));

        SetSizerAndFit(pBoxSizer);
    }

    void CNewRulerLengthDialog::OnOKButtonClicked(wxCommandEvent& WXUNUSED(Event))
    {
        // Retrieve CMainFrame instance.
        CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

        // Change ruler's length.
        pMainFrame->ChangeRulerLength(m_pSpinCtrl->GetValue());

        // End the modal dialog without destroying its instance.
        EndModal(wxID_OK);
    }

    void CNewRulerLengthDialog::OnClose(wxCloseEvent& WXUNUSED(Event))
    {
        // End the modal dialog without destroying its instance.
        EndModal(wxID_CANCEL);

#ifdef _DEBUG
        wxLogInfo(wxString("NewRulerLength dialog canceled."));
#endif
    }
} // end namespace WinRuler
