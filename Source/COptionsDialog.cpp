/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include <stdexcept>

#include "COptionsDialog.h"
#include "CMainFrame.h"
#include "CLanguageManager.h"

#include <wx/clntdata.h>
#include <wx/wupdlock.h>
#include <wx/msgdlg.h>

namespace WinRuler
{
	BEGIN_EVENT_TABLE(COptionsDialog, wxDialog)

	EVT_CLOSE(COptionsDialog::OnClose)
	EVT_CHOICE(ID_LanguageChoice, COptionsDialog::OnLanguageChoiceChanged)
	EVT_CHOICE(ID_BackgroundTypeChoice, COptionsDialog::OnBackgroundTypeChoiceChanged)
	EVT_CHECKBOX(ID_RulerTransparency, COptionsDialog::OnRulerTransparencyCheckBoxClicked)
	EVT_CHOICE(ID_CalibrateUnitOfMeasurementTypeChoice, COptionsDialog::OnCalibrateUnitOfMeasurementTypeChoiceChanged)
	EVT_BUTTON(ID_VerticalRulerIncreaseButton, COptionsDialog::OnVerticalRulerIncreaseButtonClicked)
	EVT_BUTTON(ID_VerticalRulerDecreaseButton, COptionsDialog::OnVerticalRulerDecreaseButtonClicked)
	EVT_BUTTON(ID_HorizontalRulerIncreaseButton, COptionsDialog::OnHorizontalRulerIncreaseButtonClicked)
	EVT_BUTTON(ID_HorizontalRulerDecreaseButton, COptionsDialog::OnHorizontalRulerDecreaseButtonClicked)

#ifdef WR_WINDOWS // If platform is Windows.
	EVT_CHECKBOX(ID_SnapToEdgesOfScreen, COptionsDialog::OnSnapToEdgesOfScreenCheckBoxClicked)
	EVT_CHECKBOX(ID_SnapToOtherWindows, COptionsDialog::OnSnapToOtherWindowsCheckBoxClicked)
#endif

	END_EVENT_TABLE()

	COptionsDialog::COptionsDialog(
		wxWindow* Parent, CLanguageManager& LanguageMgr, CSettingsManager& SettingsMgr, wxWindowID Id,
		const wxString& Title, const wxPoint& Pos, const wxSize& Size, long Style) :
		wxDialog(Parent, Id, Title, Pos, Size, Style),
		CLanguageWrapper(LanguageMgr),
		m_LanguageMgr(LanguageMgr),
		m_SettingsMgr(SettingsMgr),
		m_bUseLocalizedTitle(Title.IsEmpty())
	{
		// Initialize class.
		Init();

		// Set the localized dialog title if no custom title was provided.
		if (m_bUseLocalizedTitle)
		{
			SetTitle(translate("dialog.options.title"));
		}

		// Create class controls.
		CreateControls();

		// Setup sizers.
		SetupSizers();

		// Update the dialog localization.
		UpdateLocalization();

		// Centre dialog.
		Centre();
	}

	COptionsDialog::~COptionsDialog()
	{
		// Release all instances from heap. The release order is important.
		wxDELETE(m_pHPPIStaticText);
		wxDELETE(m_pVPPIStaticText);
		wxDELETE(m_pVRulerPanel);
		wxDELETE(m_pV_IncButton);
		wxDELETE(m_pV_DecButton);
		wxDELETE(m_pHRulerPanel);
		wxDELETE(m_pH_IncButton);
		wxDELETE(m_pH_DecButton);
		wxDELETE(m_pCalibrateInfoText);
		wxDELETE(m_pCalibrateStaticBox);

		wxDELETE(m_pRulerTransparencyCheckBox);
		wxDELETE(m_pRulerTransparencyText);
		wxDELETE(m_pRulerTransparencySlider);
		wxDELETE(m_pSpecialOptionsStaticBox);

		wxDELETE(m_pRulerScaleColourText);
		wxDELETE(m_pRulerScaleColourPicker);
		wxDELETE(m_pRulerFirstMarkerColourText);
		wxDELETE(m_pRulerSecondMarkerColourText);
		wxDELETE(m_pFirstMarkerColourPicker);
		wxDELETE(m_pSecondMarkerColourPicker);
		wxDELETE(m_pScaleAndMarkersStaticBox);

		wxDELETE(m_pBackgroundTypeText);
		wxDELETE(m_pBackgroundTypeChoice);
		wxDELETE(m_pBackgroundColourText);
		wxDELETE(m_pBackgroundStartEndColourText);
		wxDELETE(m_pBackgroundImageText);
		wxDELETE(m_pBackgroundColourPicker);
		wxDELETE(m_pBackgroundStartColourPicker);
		wxDELETE(m_pBackgroundEndColourPicker);
		wxDELETE(m_pBackgroundImagePicker);
		wxDELETE(m_pBackgroundStaticBox);

		wxDELETE(m_pOKButton);
		wxDELETE(m_pBottomPanel);

		//wxDELETE(m_pRulerPanel);
		//wxDELETE(m_pCalibrationPanel);

		wxDELETE(m_pNotebook);
	}

	void COptionsDialog::Init()
	{
		// Set default values for class variables.
		m_pGeneralPanel = nullptr;
		m_pRulerPanel = nullptr;
		m_pCalibrationPanel = nullptr;
		m_pAdditionalFeaturesPanel = nullptr;
		m_pBottomPanel = nullptr;
		m_pOKButton = nullptr;
		m_pNotebook = nullptr;
		m_pLanguageStaticBox = nullptr;
		m_pLanguageText = nullptr;
		m_pLanguageChoice = nullptr;
		m_pLanguageInfoText = nullptr;
		m_pBackgroundStaticBox = nullptr;
		m_pBackgroundTypeText = nullptr;
		m_pBackgroundTypeChoice = nullptr;
		m_pBackgroundColourText = nullptr;
		m_pBackgroundStartEndColourText = nullptr;
		m_pBackgroundImageText = nullptr;
		m_pBackgroundColourPicker = nullptr;
		m_pBackgroundStartColourPicker = nullptr;
		m_pBackgroundEndColourPicker = nullptr;
		m_pBackgroundImagePicker = nullptr;
		m_pScaleAndMarkersStaticBox = nullptr;
		m_pRulerScaleColourText = nullptr;
		m_pRulerScaleColourPicker = nullptr;
		m_pRulerFirstMarkerColourText = nullptr;
		m_pRulerSecondMarkerColourText = nullptr;
		m_pFirstMarkerColourPicker = nullptr;
		m_pSecondMarkerColourPicker = nullptr;
		m_pSpecialOptionsStaticBox = nullptr;
		m_pRulerTransparencyCheckBox = nullptr;
		m_pRulerTransparencyText = nullptr;
		m_pRulerTransparencySlider = nullptr;
		m_pCalibrateStaticBox = nullptr;
		m_pCalibrateInfoText = nullptr;
		m_pVRulerPanel = nullptr;
		m_pV_IncButton = nullptr;
		m_pV_DecButton = nullptr;
		m_pHRulerPanel = nullptr;
		m_pH_IncButton = nullptr;
		m_pH_DecButton = nullptr;
		m_pVPPIStaticText = nullptr;
		m_pHPPIStaticText = nullptr;
	}

	void COptionsDialog::UpdateLocalization()
	{
		// Freeze the dialog to reduce visual flickering.
		wxWindowUpdateLocker UpdateLocker(this);

		// Update the dialog title if the localized title is used.
		if (m_bUseLocalizedTitle)
		{
			SetTitle(translate("dialog.options.title"));
		}

		// Update the notebook page labels.
		m_pNotebook->SetPageText(0, translate("dialog.options.tab.general"));
		m_pNotebook->SetPageText(1, translate("dialog.options.tab.ruler"));
		m_pNotebook->SetPageText(2, translate("dialog.options.tab.calibration"));

#ifdef WR_WINDOWS // If platform is Windows.
		m_pNotebook->SetPageText(3, translate("dialog.options.tab.additional_features"));
#endif // WR_WINDOWS

		// Update the localization of all notebook pages.
		UpdateGeneralPageLocalization();
		UpdateRulerPageLocalization();
		UpdateCalibrationPageLocalization();
		UpdateAdditionalFeaturesPageLocalization();

		// Update the OK button label.
		m_pOKButton->SetLabel(translate("common.button.ok"));

		// Synchronize the language choice with the active language.
		SynchronizeLanguageChoice();

		// Update the dialog layout.
		UpdateLocalizationLayout();
	}

	void COptionsDialog::UpdateLocalizationLayout()
	{
		// Update the layout of a window and its child windows.
		const auto UpdateWindowLayout = [](auto&& Self, wxWindow* pWindow) -> void
			{
				// Update child windows first.
				for (wxWindow* pChild : pWindow->GetChildren())
				{
					Self(Self, pChild);
				}

				// Invalidate the cached best size.
				pWindow->InvalidateBestSize();

				// Recalculate the window minimum size and layout.
				if (wxSizer* pSizer = pWindow->GetSizer())
				{
					pSizer->SetSizeHints(pWindow);
					pWindow->Layout();
				}
			};

		// Preserve the current dialog size.
		const wxSize CurrentSize = GetSize();

		// Update the layout of all dialog windows.
		UpdateWindowLayout(UpdateWindowLayout, this);

		// Preserve the current size unless the localized content requires more space.
		const wxSize MinimumSize = GetMinSize();

		SetSize(wxSize(wxMax(CurrentSize.GetWidth(), MinimumSize.GetWidth()), wxMax(CurrentSize.GetHeight(), MinimumSize.GetHeight())));

		// Update and refresh the dialog layout.
		Layout();
		Refresh();
	}

	void COptionsDialog::UpdateGeneralPageLocalization()
	{
		// Update the application language static box label.
		m_pLanguageStaticBox->SetLabel(translate("dialog.options.general.language.title"));

		// Update the application language static text.
		m_pLanguageText->SetLabel(translate("dialog.options.general.language.label"));

		// Update the application language information text.
		m_pLanguageInfoText->SetLabel(translate("dialog.options.general.language.info"));

		// Wrap the application language information text.
		m_pLanguageInfoText->Wrap(FromDIP(600));
	}

	void COptionsDialog::UpdateRulerPageLocalization()
	{
		// Update the ruler background static box label.
		m_pBackgroundStaticBox->SetLabel(translate("dialog.options.ruler.background.title"));

		// Update the ruler background type static text.
		m_pBackgroundTypeText->SetLabel(translate("dialog.options.ruler.background.type"));

		// Update the ruler background type choices.
		const int SelectedBackgroundType = m_pBackgroundTypeChoice->GetSelection();
		m_pBackgroundTypeChoice->SetString(btSolid, translate("common.background.solid"));
		m_pBackgroundTypeChoice->SetString(btGradient, translate("common.background.gradient"));
		m_pBackgroundTypeChoice->SetString(btImage, translate("common.background.image"));

		// Restore the selected ruler background type.
		m_pBackgroundTypeChoice->SetSelection(SelectedBackgroundType);

		// Update the ruler background colour static text.
		m_pBackgroundColourText->SetLabel(translate("dialog.options.ruler.background.color"));

		// Update the ruler background start and end colour static text.
		m_pBackgroundStartEndColourText->SetLabel(translate("dialog.options.ruler.background.gradient_colors"));

		// Update the ruler background image static text.
		m_pBackgroundImageText->SetLabel(translate("dialog.options.ruler.background.image"));

		// Update the ruler background image picker localization.
		m_pBackgroundImagePicker->UpdateLocalization();

		// Update the scale and markers static box label.
		m_pScaleAndMarkersStaticBox->SetLabel(translate("dialog.options.ruler.scale_and_markers.title"));

		// Update the ruler scale colour static text.
		m_pRulerScaleColourText->SetLabel(translate("dialog.options.ruler.scale_and_markers.scale_color"));

		// Update the ruler first marker colour static text.
		m_pRulerFirstMarkerColourText->SetLabel(translate("dialog.options.ruler.scale_and_markers.first_marker_color"));

		// Update the ruler second marker colour static text.
		m_pRulerSecondMarkerColourText->SetLabel(translate("dialog.options.ruler.scale_and_markers.second_marker_color"));

		// Update the special options static box label.
		m_pSpecialOptionsStaticBox->SetLabel(translate("dialog.options.ruler.special_options.title"));

		// Update the ruler transparency check box label.
		m_pRulerTransparencyCheckBox->SetLabel(translate("dialog.options.ruler.special_options.transparency"));

		// Update the ruler transparency value static text.
		m_pRulerTransparencyText->SetLabel(translate("dialog.options.ruler.special_options.transparency_value"));
	}

	void COptionsDialog::UpdateCalibrationPageLocalization()
	{
		// Update the calibration static box label.
		m_pCalibrateStaticBox->SetLabel(translate("dialog.options.calibration.title"));

		// Update the calibration information text.
		m_pCalibrateInfoText->SetLabel(translate("dialog.options.calibration.info"));

		// Wrap the calibration information text.
		m_pCalibrateInfoText->Wrap(FromDIP(600));

		// Update the unit of measurement type static text.
		m_pCalibrateUnitOfMeasurementTypeText->SetLabel(translate("dialog.options.calibration.unit"));

		// Preserve the currently selected unit of measurement.
		const int SelectedUnit = m_pCalibrateUnitOfMeasurementTypeChoice->GetSelection();

		// Update the unit of measurement choices.
		m_pCalibrateUnitOfMeasurementTypeChoice->SetString(0, translate("common.unit.centimeters"));
		m_pCalibrateUnitOfMeasurementTypeChoice->SetString(1, translate("common.unit.inches"));

		// Restore the selected unit of measurement.
		m_pCalibrateUnitOfMeasurementTypeChoice->SetSelection(SelectedUnit);

		// Retrieve the localized calibration button labels.
		const wxString IncreaseLabel = translate("common.button.increase");
		const wxString DecreaseLabel = translate("common.button.decrease");

		// Update the vertical calibration button labels.
		m_pV_IncButton->SetLabel(IncreaseLabel);
		m_pV_DecButton->SetLabel(DecreaseLabel);

		// Update the horizontal calibration button labels.
		m_pH_DecButton->SetLabel(DecreaseLabel);
		m_pH_IncButton->SetLabel(IncreaseLabel);

		// Update the vertical and horizontal PPI labels.
		UpdateCalibrationPPILabels();
	}

	void COptionsDialog::UpdateCalibrationPPILabels()
	{
		// Update the vertical PPI label.
		m_pVPPIStaticText->SetLabel(wxString::Format(translate("dialog.options.calibration.vertical_ppi"), g_vPixelPerInch[0].GetY()));

		// Update the horizontal PPI label.
		m_pHPPIStaticText->SetLabel(wxString::Format(translate("dialog.options.calibration.horizontal_ppi"), g_vPixelPerInch[0].GetX()));
	}

	void COptionsDialog::UpdateAdditionalFeaturesPageLocalization()
	{
#ifdef WR_WINDOWS // If platform is Windows.
		// Update the snap to edges of the screen static box label.
		m_pSnapToEdgesOfScreenStaticBox->SetLabel(translate("dialog.options.additional_features.snap_to_edges.title"));

		// Update the snap to edges of the screen check box label.
		m_pSnapToEdgesOfScreenCheckBox->SetLabel(translate("dialog.options.additional_features.snap_to_edges.enable"));

		// Update the snap to edges of the screen static text.
		m_pSnapToEdgesOfScreenStaticText->SetLabel(translate("dialog.options.additional_features.snap_to_edges.distance"));

		// Update the snap to other windows static box label.
		m_pSnapToOtherWindowsStaticBox->SetLabel(translate("dialog.options.additional_features.snap_to_other_windows.title"));

		// Update the snap to other windows check box label.
		m_pSnapToOtherWindowsCheckBox->SetLabel(translate("dialog.options.additional_features.snap_to_other_windows.enable"));

		// Update the snap to other windows static text.
		m_pSnapToOtherWindowsStaticText->SetLabel(translate("dialog.options.additional_features.snap_to_other_windows.distance"));
#endif // WR_WINDOWS
	}

	void COptionsDialog::CreateControls()
	{
		// Set client size.
		// todo: Right now code below is a dirty hack.
#ifdef WR_LINUX // If platform is Linux.
		int cWidth = 700;
		int cHeight = 860;
#elif defined(WR_WINDOWS) // If platform is Windows.
		int cWidth = 700;
		int cHeight = 740;
#elif defined(WR_MACOS) // If platform is macOS.
        int cWidth = 700;
        int cHeight = 860;
#else
#warning "Unknown platform!"
		int cWidth = 700;
		int cHeight = 740;
#endif

        SetClientSize(wxSize(cWidth, cHeight));

		// Create Notebook.
		m_pNotebook = new wxNotebook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNB_TOP);
		m_pNotebook->SetMaxClientSize(wxSize(cWidth, cHeight));

		// Create Notebook pages.
		m_pGeneralPanel = new wxPanel(m_pNotebook, wxID_ANY);
		m_pRulerPanel = new wxPanel(m_pNotebook, wxID_ANY);
		m_pCalibrationPanel = new wxPanel(m_pNotebook, wxID_ANY);

#ifdef WR_WINDOWS // If platform is Windows.
		m_pAdditionalFeaturesPanel = new wxPanel(m_pNotebook, wxID_ANY);
#endif

		// Creates general page controls.
		CreateGeneralPageControls();

		// Creates ruler page controls.
		CreateRulerPageControls();

		// Creates calibration page controls.
		CreateCalibrationPageControls();

		// Creates additional features page controls.
		CreateAdditionalFeaturesPageControls();

		// Add created notebook pages to notebook.
		m_pNotebook->AddPage(m_pGeneralPanel, translate("dialog.options.tab.general"));
		m_pNotebook->AddPage(m_pRulerPanel, translate("dialog.options.tab.ruler"));
		m_pNotebook->AddPage(m_pCalibrationPanel, translate("dialog.options.tab.calibration"));

#ifdef WR_WINDOWS // If platform is Windows.
		m_pNotebook->AddPage(m_pAdditionalFeaturesPanel, translate("dialog.options.tab.additional_features"));
#endif

		// Add BottomPanel and OKButton.
		m_pBottomPanel = new wxPanel(this, wxID_ANY);
		m_pOKButton = new wxButton(m_pBottomPanel, wxID_OK, wxEmptyString);
	}

	void COptionsDialog::SetupSizers()
	{
		// Setup general page sizers.
		SetupGeneralPageSizers();

		// Setup ruler page sizers.
		SetupRulerPageSizers();

		// Setup calibration page sizers.
		SetupCalibrationPageSizers();

		// Setup additional features page sizers.
		SetupAdditionalFeaturesPageSizers();

		// Create bottom panel sizer.
		wxBoxSizer* pBottomBoxSizer = new wxBoxSizer(wxHORIZONTAL);

		// Add the OK button to the bottom panel sizer.
		pBottomBoxSizer->AddStretchSpacer();
		pBottomBoxSizer->Add(m_pOKButton, wxSizerFlags(0).Border(wxALL, 5));
		pBottomBoxSizer->AddStretchSpacer();

		// Assign the sizer to the bottom panel.
		m_pBottomPanel->SetSizerAndFit(pBottomBoxSizer);

		// Create wxBoxSizer and fit our Notebook and Bottom panel.
		wxBoxSizer* pBoxSizer = new wxBoxSizer(wxVERTICAL);

		wxSizerFlags flags1 = wxSizerFlags().Proportion(0).Expand().Border(wxALL, 5);
		wxSizerFlags flags2 = wxSizerFlags().Proportion(1).Expand().Border(wxALL, 5);

		pBoxSizer->Add(m_pNotebook, flags2);
		pBoxSizer->Add(m_pBottomPanel, flags1);

		SetSizerAndFit(pBoxSizer);
	}

	void COptionsDialog::VRulerPanel_OnPaintEvent(wxPaintEvent& Event)
	{
		// Create wxPaintDC.
		wxPaintDC dc(m_pVRulerPanel);

		// Draw on created DC.
		VRulerPanel_Render(dc);
	}

	void COptionsDialog::HRulerPanel_OnPaintEvent(wxPaintEvent& Event)
	{
		// Create wxPaintDC.
		wxPaintDC dc(m_pHRulerPanel);

		// Draw on created DC.
		HRulerPanel_Render(dc);
	}

	void COptionsDialog::VRulerPanel_PaintNow()
	{
		// Create wxPaintDC.
		wxClientDC dc(m_pVRulerPanel);

		// Draw on created DC.
		VRulerPanel_Render(dc);
	}

	void COptionsDialog::HRulerPanel_PaintNow()
	{
		// Create wxPaintDC.
		wxClientDC dc(m_pHRulerPanel);

		// Draw on created DC.
		HRulerPanel_Render(dc);
	}

	void COptionsDialog::VRulerPanel_Render(wxDC& dc)
	{
		// Retrieve pointer to CMainFrame class.
		CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

		// Retrieve surface size.
		wxSize size(m_pVRulerPanel->GetClientSize());
		wxRect surfaceRect(0, 0, size.GetWidth(), size.GetHeight());

		// Draw ruler's surface on specified display context.
		pMainFrame->m_pDrawPanel->DrawRulerSurface(
			dc, surfaceRect, ERulerPosition::rpLeft, 
			pMainFrame->m_eRulerBackgroundType, 
			pMainFrame->m_cRulerBackgroundColour,
			pMainFrame->m_cRulerBackgroundStartColour,
			pMainFrame->m_cRulerBackgroundEndColour,
			pMainFrame->m_RulerBackgroundBitmapLeftH,
			pMainFrame->m_RulerBackgroundBitmapMiddleH,
			pMainFrame->m_RulerBackgroundBitmapRightH,
			pMainFrame->m_RulerBackgroundBitmapTopV,
			pMainFrame->m_RulerBackgroundBitmapMiddleV,
			pMainFrame->m_RulerBackgroundBitmapBottomV);

		// Draw ruler's scale.
		int nSelection = m_pCalibrateUnitOfMeasurementTypeChoice->GetSelection();
		ERulerUnits rulerUnits = ERulerUnits::ruCentimetres;

		// If selection is valid, set ruler units to selected one.
		if (nSelection != wxNOT_FOUND)
		{
			switch (nSelection)
			{
			case 0:	// Centimetres.
				rulerUnits = ERulerUnits::ruCentimetres;

				break;
			case 1:	// Inches.
				rulerUnits = ERulerUnits::ruInches;

				break;
			}
		}
		else // If selection is invalid, set ruler units to default one.
		{
			rulerUnits = ERulerUnits::ruCentimetres;
		}

		pMainFrame->m_pDrawPanel->DrawRulerScale(dc, surfaceRect, pMainFrame->m_cRulerScaleColour, ERulerPosition::rpLeft, rulerUnits);

		// Draw ruler's markers.
		pMainFrame->m_pDrawPanel->DrawRulerMarkers(
			dc, surfaceRect, ERulerPosition::rpLeft,
			pMainFrame->m_eRulerUnits,
			pMainFrame->m_cRulerScaleColour,
			pMainFrame->m_cFirstMarkerColour, pMainFrame->m_cSecondMarkerColour,
			-1, -1);
	}

	void COptionsDialog::HRulerPanel_Render(wxDC& dc)
	{
		// Retrieve pointer to CMainFrame class.
		CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

		// Retrieve surface size.
		wxSize size(m_pHRulerPanel->GetClientSize());
		wxRect surfaceRect(0, 0, size.GetWidth(), size.GetHeight());

		// Draw ruler's surface.
		pMainFrame->m_pDrawPanel->DrawRulerSurface(
			dc, surfaceRect, ERulerPosition::rpTop,
			pMainFrame->m_eRulerBackgroundType,
			pMainFrame->m_cRulerBackgroundColour,
			pMainFrame->m_cRulerBackgroundStartColour, pMainFrame->m_cRulerBackgroundEndColour,
			pMainFrame->m_RulerBackgroundBitmapLeftH, pMainFrame->m_RulerBackgroundBitmapMiddleH, pMainFrame->m_RulerBackgroundBitmapRightH, 
			pMainFrame->m_RulerBackgroundBitmapTopV, pMainFrame->m_RulerBackgroundBitmapMiddleV, pMainFrame->m_RulerBackgroundBitmapBottomV);

		// Draw ruler's scale.
		int nSelection = m_pCalibrateUnitOfMeasurementTypeChoice->GetSelection();
		ERulerUnits rulerUnits = ERulerUnits::ruCentimetres;

		// If selection is valid, set ruler units to selected one.
		if (nSelection != wxNOT_FOUND)
		{
			switch (nSelection)
			{
			case 0:	// Centimetres.
				rulerUnits = ERulerUnits::ruCentimetres;

				break;
			case 1:	// Inches.
				rulerUnits = ERulerUnits::ruInches;

				break;
			}
		}
		else // If selection is invalid, set ruler units to default one.
		{
			rulerUnits = ERulerUnits::ruCentimetres;
		}

		pMainFrame->m_pDrawPanel->DrawRulerScale(dc, surfaceRect, pMainFrame->m_cRulerScaleColour, ERulerPosition::rpTop, rulerUnits);

		// Draw ruler's markers.
		pMainFrame->m_pDrawPanel->DrawRulerMarkers(
			dc, surfaceRect, ERulerPosition::rpTop,
			pMainFrame->m_eRulerUnits,
			pMainFrame->m_cRulerScaleColour,
			pMainFrame->m_cFirstMarkerColour, pMainFrame->m_cSecondMarkerColour,
			-1, -1);
	}

	void COptionsDialog::CreateGeneralPageControls()
	{
		// Create application language static box.
		m_pLanguageStaticBox = new wxStaticBox(m_pGeneralPanel, wxID_ANY, wxEmptyString);

		// Create application language static text.
		m_pLanguageText = new wxStaticText(m_pLanguageStaticBox, wxID_ANY, wxEmptyString);

		// Create application language choice.
		m_pLanguageChoice = new wxChoice(m_pLanguageStaticBox, ID_LanguageChoice, wxDefaultPosition, wxDefaultSize);

		// Create application language information text.
		m_pLanguageInfoText = new wxStaticText(m_pLanguageStaticBox, wxID_ANY, wxEmptyString);

		// Populate the language choice control with available languages.
		PopulateLanguageChoice();

		// Update the localization of the general page.
		UpdateGeneralPageLocalization();
	}

	void COptionsDialog::CreateRulerPageControls()
	{
		// Retrieve pointer to CMainFrame class.
		CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

		// Create ruler background StaticBox.
		m_pBackgroundStaticBox = new wxStaticBox(m_pRulerPanel, wxID_ANY, wxEmptyString);

		// Create ruler background type choice.
		wxArrayString Choices;
		Choices.Add(wxEmptyString);
		Choices.Add(wxEmptyString);
		Choices.Add(wxEmptyString);

		m_pBackgroundTypeText = new wxStaticText(m_pBackgroundStaticBox, wxID_ANY, wxEmptyString);
		m_pBackgroundTypeChoice = new wxChoice(m_pBackgroundStaticBox, ID_BackgroundTypeChoice, wxDefaultPosition, wxDefaultSize, Choices);

		// Select current ruler background type.
		m_pBackgroundTypeChoice->Select(pMainFrame->m_eRulerBackgroundType);

		// Create ruler background colours picker.
		m_pBackgroundColourText = new wxStaticText(m_pBackgroundStaticBox, wxID_ANY, wxEmptyString);
		m_pBackgroundColourPicker = 
			new wxColourPickerCtrl(
				m_pBackgroundStaticBox, wxID_ANY, pMainFrame->m_cRulerBackgroundColour,
				wxDefaultPosition, wxDefaultSize, wxCLRP_SHOW_LABEL);

		// Create ruler background start and end colour picker.
		m_pBackgroundStartEndColourText = new wxStaticText(m_pBackgroundStaticBox, wxID_ANY, wxEmptyString);
		m_pBackgroundStartColourPicker =
			new wxColourPickerCtrl(
				m_pBackgroundStaticBox, wxID_ANY, pMainFrame->m_cRulerBackgroundStartColour, wxDefaultPosition, wxDefaultSize, wxCLRP_SHOW_LABEL);
		m_pBackgroundEndColourPicker =
			new wxColourPickerCtrl(
				m_pBackgroundStaticBox, wxID_ANY, pMainFrame->m_cRulerBackgroundEndColour, wxDefaultPosition, wxDefaultSize, wxCLRP_SHOW_LABEL);

		// Create ruler background image picker.
		m_pBackgroundImageText = new wxStaticText(m_pBackgroundStaticBox, wxID_ANY, wxEmptyString);

		m_pBackgroundImagePicker = new CFilePickerCtrl(getLanguageManager(), "common.button.browse", "dialog.options.ruler.background.image_picker");

		if (!m_pBackgroundImagePicker->Create(m_pBackgroundStaticBox, wxID_ANY, pMainFrame->m_sRulerBackgroundImagePath))
		{
			wxDELETE(m_pBackgroundImagePicker);

			throw std::runtime_error("Failed to create the localized background image picker.");
		}

		m_pScaleAndMarkersStaticBox = new wxStaticBox(m_pRulerPanel, wxID_ANY, wxEmptyString);

		// Create ruler scale colour picker.
		m_pRulerScaleColourText = new wxStaticText(m_pScaleAndMarkersStaticBox, wxID_ANY, wxEmptyString);
		m_pRulerScaleColourPicker = new wxColourPickerCtrl(m_pScaleAndMarkersStaticBox, wxID_ANY, pMainFrame->m_cRulerScaleColour);

		// Create ruler first and second marker colour.
		m_pRulerFirstMarkerColourText = new wxStaticText(m_pScaleAndMarkersStaticBox, wxID_ANY, wxEmptyString);
		m_pFirstMarkerColourPicker = new wxColourPickerCtrl(m_pScaleAndMarkersStaticBox, wxID_ANY, pMainFrame->m_cFirstMarkerColour);

		m_pRulerSecondMarkerColourText = new wxStaticText(m_pScaleAndMarkersStaticBox, wxID_ANY, wxEmptyString);
		m_pSecondMarkerColourPicker = new wxColourPickerCtrl(m_pScaleAndMarkersStaticBox, wxID_ANY, pMainFrame->m_cSecondMarkerColour);

		// Create wxStaticBox for Special options.
		m_pSpecialOptionsStaticBox = new wxStaticBox(m_pRulerPanel, wxID_ANY, wxEmptyString);

		// Create new ruler transparency check box.
		m_pRulerTransparencyCheckBox = new wxCheckBox(m_pSpecialOptionsStaticBox, ID_RulerTransparency, wxEmptyString);
		m_pRulerTransparencyCheckBox->SetValue(pMainFrame->m_bRulerTransparency);

		// Create new ruler transparency slider.
		m_pRulerTransparencyText = new wxStaticText(m_pSpecialOptionsStaticBox, wxID_ANY, wxEmptyString);

		m_pRulerTransparencySlider =
			new wxSlider(
				m_pSpecialOptionsStaticBox, wxID_ANY, static_cast<int>(pMainFrame->m_iRulerTransparencyValue), 0, 255, 
				wxDefaultPosition, wxDefaultSize, wxSL_HORIZONTAL | wxSL_VALUE_LABEL);

		// At the end of ruler page creation, enable proper items depending on current settings.
		switch (pMainFrame->m_eRulerBackgroundType)
		{
		case btSolid:
			m_pBackgroundColourText->Enable(true);
			m_pBackgroundColourPicker->Enable(true);
			m_pBackgroundStartEndColourText->Enable(false);
			m_pBackgroundStartColourPicker->Enable(false);
			m_pBackgroundEndColourPicker->Enable(false);
			m_pBackgroundImageText->Enable(false);
			m_pBackgroundImagePicker->Enable(false);

			break;
		case btGradient:
			m_pBackgroundColourText->Enable(false);
			m_pBackgroundColourPicker->Enable(false);
			m_pBackgroundStartEndColourText->Enable(true);
			m_pBackgroundStartColourPicker->Enable(true);
			m_pBackgroundEndColourPicker->Enable(true);
			m_pBackgroundImageText->Enable(false);
			m_pBackgroundImagePicker->Enable(false);

			break;
		case btImage:
			m_pBackgroundColourText->Enable(false);
			m_pBackgroundColourPicker->Enable(false);
			m_pBackgroundStartEndColourText->Enable(true);
			m_pBackgroundStartColourPicker->Enable(false);
			m_pBackgroundEndColourPicker->Enable(false);
			m_pBackgroundImageText->Enable(true);
			m_pBackgroundImagePicker->Enable(true);

			break;
		}

		if (m_pRulerTransparencyCheckBox->IsChecked())
		{
			m_pRulerTransparencyText->Enable(true);
			m_pRulerTransparencySlider->Enable(true);
		}
		else
		{
			m_pRulerTransparencyText->Enable(false);
			m_pRulerTransparencySlider->Enable(false);
		}

		// Update Ruler Page Localization.
		UpdateRulerPageLocalization();
	}

	void COptionsDialog::CreateCalibrationPageControls()
	{
		// Create Calibrate static box.
		m_pCalibrateStaticBox = new wxStaticBox(m_pCalibrationPanel, wxID_ANY, wxEmptyString);

		// Create Calibrate information text.
		m_pCalibrateInfoText = new wxStaticText(m_pCalibrateStaticBox, wxID_ANY, wxEmptyString);

		// Create unit of measurement type choice.
		wxArrayString Choices;
		Choices.Add(wxEmptyString);
		Choices.Add(wxEmptyString);

		m_pCalibrateUnitOfMeasurementTypeText = new wxStaticText(m_pCalibrateStaticBox, wxID_ANY, wxEmptyString);

		m_pCalibrateUnitOfMeasurementTypeChoice =
			new wxChoice(m_pCalibrateStaticBox, ID_CalibrateUnitOfMeasurementTypeChoice, wxDefaultPosition, wxDefaultSize, Choices);

		// Select current unit of measurement type.
		m_pCalibrateUnitOfMeasurementTypeChoice->Select(0);

		// Create vertical ruler panel and calibration buttons.
		m_pVRulerPanel = new wxPanel(m_pCalibrateStaticBox, wxID_ANY, wxDefaultPosition, wxSize(60, 200));
		m_pVRulerPanel->Bind(wxEVT_PAINT, &COptionsDialog::VRulerPanel_OnPaintEvent, this);

		m_pV_IncButton = new wxButton(m_pCalibrateStaticBox, ID_VerticalRulerIncreaseButton, wxEmptyString);
		m_pV_DecButton = new wxButton(m_pCalibrateStaticBox, ID_VerticalRulerDecreaseButton, wxEmptyString);

		// Create horizontal ruler panel and calibration buttons.
		m_pHRulerPanel = new wxPanel(m_pCalibrateStaticBox, wxID_ANY, wxDefaultPosition, wxSize(200, 60));
		m_pHRulerPanel->Bind(wxEVT_PAINT, &COptionsDialog::HRulerPanel_OnPaintEvent, this);

		m_pH_DecButton = new wxButton(m_pCalibrateStaticBox, ID_HorizontalRulerDecreaseButton, wxEmptyString);
		m_pH_IncButton = new wxButton(m_pCalibrateStaticBox, ID_HorizontalRulerIncreaseButton, wxEmptyString);

		// Create vertical and horizontal PPI static texts.
		m_pVPPIStaticText = new wxStaticText(m_pCalibrateStaticBox, wxID_ANY, wxEmptyString);
		m_pHPPIStaticText = new wxStaticText(m_pCalibrateStaticBox, wxID_ANY, wxEmptyString);

		// Update the localization of the calibration page.
		UpdateCalibrationPageLocalization();
	}

	void COptionsDialog::CreateAdditionalFeaturesPageControls()
	{
#ifdef WR_WINDOWS // If platform is Windows.
		// Retrieve pointer to CMainFrame class.
		CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

		// Create snap to edges of the screen static box.
		m_pSnapToEdgesOfScreenStaticBox = new wxStaticBox(m_pAdditionalFeaturesPanel, wxID_ANY, wxEmptyString);

		// Create snap to edges of the screen check box.
		m_pSnapToEdgesOfScreenCheckBox = new wxCheckBox(m_pSnapToEdgesOfScreenStaticBox, ID_SnapToEdgesOfScreen, wxEmptyString);
		m_pSnapToEdgesOfScreenCheckBox->SetValue(pMainFrame->m_bSnapToEdgesOfScreen);

		// Create snap to edges of the screen static text.
		m_pSnapToEdgesOfScreenStaticText = new wxStaticText(m_pSnapToEdgesOfScreenStaticBox, wxID_ANY, wxEmptyString);

		// If snap to edges of the screen is enabled, enable also our static text. Otherwise disable it.
		m_pSnapToEdgesOfScreenStaticText->Enable(pMainFrame->m_bSnapToEdgesOfScreen);

		// Create snap to edges of the screen spin control.
		m_pSnapToEdgesOfScreenSpinCtrl =
			new wxSpinCtrl(
				m_pSnapToEdgesOfScreenStaticBox, wxID_ANY, wxString::Format("%d", pMainFrame->m_iSnapToEdgesOfScreenDistance),
				wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 2, 10);

		// If snap to edges of the screen is enabled, enable also our spin control. Otherwise disable it.
		m_pSnapToEdgesOfScreenSpinCtrl->Enable(pMainFrame->m_bSnapToEdgesOfScreen);

		// Create snap to other windows static box.
		m_pSnapToOtherWindowsStaticBox = new wxStaticBox(m_pAdditionalFeaturesPanel, wxID_ANY, wxEmptyString);

		// Create snap to other windows check box.
		m_pSnapToOtherWindowsCheckBox = new wxCheckBox(m_pSnapToOtherWindowsStaticBox, ID_SnapToOtherWindows, wxEmptyString);
		m_pSnapToOtherWindowsCheckBox->SetValue(pMainFrame->m_bSnapToOtherWindows);

		// Create snap to other windows static text.
		m_pSnapToOtherWindowsStaticText = new wxStaticText(m_pSnapToOtherWindowsStaticBox, wxID_ANY, wxEmptyString);

		// If snap to other windows is enabled, enable also our static text. Otherwise disable it.
		m_pSnapToOtherWindowsStaticText->Enable(pMainFrame->m_bSnapToOtherWindows);

		// Create snap to other windows spin control.
		m_pSnapToOtherWindowsSpinCtrl =
			new wxSpinCtrl(
				m_pSnapToOtherWindowsStaticBox, wxID_ANY, wxString::Format("%d", pMainFrame->m_iSnapToOtherWindowsDistance),
				wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 2, 10);

		// If snap to other windows is enabled, enable also our spin control. Otherwise disable it.
		m_pSnapToOtherWindowsSpinCtrl->Enable(pMainFrame->m_bSnapToOtherWindows);

		// Update the localization of the additional features page.
		UpdateAdditionalFeaturesPageLocalization();
#endif // WR_WINDOWS
	}

	void COptionsDialog::SetupGeneralPageSizers()
	{
		// Create static box sizer for application language controls.
		wxStaticBoxSizer* pLanguageBoxSizer = new wxStaticBoxSizer(m_pLanguageStaticBox, wxVERTICAL);

		wxSizerFlags flags1 = wxSizerFlags().Proportion(0).Expand().Border(wxALL, 5);

		pLanguageBoxSizer->Add(m_pLanguageText, flags1);
		pLanguageBoxSizer->Add(m_pLanguageChoice, flags1);
		pLanguageBoxSizer->AddSpacer(5);
		pLanguageBoxSizer->Add(m_pLanguageInfoText, flags1);

		// Create general page sizer.
		wxBoxSizer* pGeneralBoxSizer = new wxBoxSizer(wxVERTICAL);

		pGeneralBoxSizer->Add(pLanguageBoxSizer, flags1);

		// Set general page sizer.
		m_pGeneralPanel->SetSizerAndFit(pGeneralBoxSizer);
	}

	void COptionsDialog::SetupRulerPageSizers()
	{
		// Create wxBoxSizer and apply it on all components inside m_pBackgroundStaticBox.
		wxBoxSizer* pBackgroundBoxSizer = new wxBoxSizer(wxVERTICAL);

		wxSizerFlags flags1 = wxSizerFlags().Proportion(0).Expand().Border(wxALL, 5);
		wxSizerFlags flags2 = wxSizerFlags().Proportion(1).Expand().Border(wxALL, 5);

		pBackgroundBoxSizer->AddSpacer(20);
		pBackgroundBoxSizer->Add(m_pBackgroundTypeText, flags1);
		pBackgroundBoxSizer->Add(m_pBackgroundTypeChoice, flags2);
		pBackgroundBoxSizer->AddSpacer(5);
		pBackgroundBoxSizer->Add(m_pBackgroundColourText, flags1);
		pBackgroundBoxSizer->Add(m_pBackgroundColourPicker, flags2);
		pBackgroundBoxSizer->AddSpacer(5);
		pBackgroundBoxSizer->Add(m_pBackgroundStartEndColourText, flags1);
		pBackgroundBoxSizer->Add(m_pBackgroundStartColourPicker, flags2);
		pBackgroundBoxSizer->Add(m_pBackgroundEndColourPicker, flags2);
		pBackgroundBoxSizer->AddSpacer(5);
		pBackgroundBoxSizer->Add(m_pBackgroundImageText, flags1);
		pBackgroundBoxSizer->Add(m_pBackgroundImagePicker, flags2);
		pBackgroundBoxSizer->AddSpacer(20);

		m_pBackgroundStaticBox->SetSizerAndFit(pBackgroundBoxSizer);

		// Create wxBoxSizer and apply it on all components inside m_pRulerStaticBox.
		wxBoxSizer* pScaleAndMarkersBoxSizer = new wxBoxSizer(wxVERTICAL);

		pScaleAndMarkersBoxSizer->AddSpacer(20);
		pScaleAndMarkersBoxSizer->Add(m_pRulerScaleColourText, flags1);
		pScaleAndMarkersBoxSizer->Add(m_pRulerScaleColourPicker, flags2);
		pScaleAndMarkersBoxSizer->AddSpacer(5);
		pScaleAndMarkersBoxSizer->Add(m_pRulerFirstMarkerColourText, flags1);
		pScaleAndMarkersBoxSizer->Add(m_pFirstMarkerColourPicker, flags2);
		pScaleAndMarkersBoxSizer->Add(m_pRulerSecondMarkerColourText, flags1);
		pScaleAndMarkersBoxSizer->Add(m_pSecondMarkerColourPicker, flags2);
		pScaleAndMarkersBoxSizer->AddSpacer(20);

		m_pScaleAndMarkersStaticBox->SetSizerAndFit(pScaleAndMarkersBoxSizer);

		// Create new wxBoxSizer and apply it on all components inside m_pSpecialOptionsStaticBox.
		wxBoxSizer* pSpecialOptionsBoxSizer = new wxBoxSizer(wxVERTICAL);

		pSpecialOptionsBoxSizer->AddSpacer(20);
		pSpecialOptionsBoxSizer->Add(m_pRulerTransparencyCheckBox, flags1);
		pSpecialOptionsBoxSizer->Add(m_pRulerTransparencyText, flags1);
		pSpecialOptionsBoxSizer->Add(m_pRulerTransparencySlider, flags2);
		pSpecialOptionsBoxSizer->AddSpacer(20);

		m_pSpecialOptionsStaticBox->SetSizerAndFit(pSpecialOptionsBoxSizer);

		// Create wxBoxSizer and fit all static boxes on pRulerPanel.
		wxBoxSizer* pStaticBoxSizer = new wxBoxSizer(wxVERTICAL);

		pStaticBoxSizer->Add(m_pBackgroundStaticBox, flags2);
		pStaticBoxSizer->Add(m_pScaleAndMarkersStaticBox, flags2);
		pStaticBoxSizer->Add(m_pSpecialOptionsStaticBox, flags2);

		m_pRulerPanel->SetSizerAndFit(pStaticBoxSizer);
	}

	void COptionsDialog::SetupCalibrationPageSizers()
	{
		// Create wxBoxSizer and fit all calibrate components.
		wxBoxSizer* pCalibrateBoxSizer = new wxBoxSizer(wxVERTICAL);

		wxSizerFlags flags1 = wxSizerFlags().Proportion(0).Expand().Border(wxALL, 5);
		wxSizerFlags flags2 = wxSizerFlags().Proportion(1).Expand().Border(wxALL, 5);

		pCalibrateBoxSizer->AddSpacer(20);
		pCalibrateBoxSizer->Add(m_pCalibrateInfoText, flags2);
		pCalibrateBoxSizer->AddSpacer(5);
		pCalibrateBoxSizer->Add(m_pCalibrateUnitOfMeasurementTypeText, flags1);
		pCalibrateBoxSizer->Add(m_pCalibrateUnitOfMeasurementTypeChoice, flags1);

		wxBoxSizer* pVerticalSizer = new wxBoxSizer(wxVERTICAL);

		wxSizerFlags flags3 = wxSizerFlags().Border(wxALL, 5);

		pVerticalSizer->Add(m_pV_IncButton, flags3);
		pVerticalSizer->Add(m_pVRulerPanel, flags3);
		pVerticalSizer->Add(m_pV_DecButton, flags3);

		wxBoxSizer* pHorizontalSizer = new wxBoxSizer(wxHORIZONTAL);

		pHorizontalSizer->Add(m_pH_DecButton, flags3);
		pHorizontalSizer->Add(m_pHRulerPanel, flags3);
		pHorizontalSizer->Add(m_pH_IncButton, flags3);

		wxBoxSizer* pRulersSizer = new wxBoxSizer(wxHORIZONTAL);

		pRulersSizer->AddSpacer(30);
		pRulersSizer->Add(pVerticalSizer, flags2);
		pRulersSizer->AddSpacer(30);
		pRulersSizer->Add(pHorizontalSizer, flags2);
		pRulersSizer->AddSpacer(30);

		pCalibrateBoxSizer->Add(pRulersSizer, flags2);
		pCalibrateBoxSizer->AddSpacer(20);

		wxBoxSizer* pInfoSizer = new wxBoxSizer(wxHORIZONTAL);

		pInfoSizer->Add(m_pVPPIStaticText, flags2);
		pInfoSizer->Add(m_pHPPIStaticText, flags2);

		pCalibrateBoxSizer->Add(pInfoSizer, flags2);

		m_pCalibrateStaticBox->SetSizerAndFit(pCalibrateBoxSizer);

		// Create wxBoxSizer and fit all static boxes on pCalibrationPanel.
		wxBoxSizer* pStaticBoxSizer2 = new wxBoxSizer(wxVERTICAL);

		pStaticBoxSizer2->Add(m_pCalibrateStaticBox, flags2);

		m_pCalibrationPanel->SetSizerAndFit(pStaticBoxSizer2);
	}

	void COptionsDialog::SetupAdditionalFeaturesPageSizers()
	{
#ifdef WR_WINDOWS // If platform is Windows.
		wxBoxSizer* pSnappingBoxSizer = new wxBoxSizer(wxVERTICAL);

		wxSizerFlags flags = wxSizerFlags().Proportion(0).Expand().Border(wxALL, 5);

		pSnappingBoxSizer->Add(m_pSnapToEdgesOfScreenStaticBox, flags);
		pSnappingBoxSizer->Add(m_pSnapToOtherWindowsStaticBox, flags);

		m_pAdditionalFeaturesPanel->SetSizerAndFit(pSnappingBoxSizer);

		wxBoxSizer* pSnapToEdgesBoxSizer = new wxBoxSizer(wxVERTICAL);

		pSnapToEdgesBoxSizer->AddSpacer(20);
		pSnapToEdgesBoxSizer->Add(m_pSnapToEdgesOfScreenCheckBox, flags);
		pSnapToEdgesBoxSizer->Add(m_pSnapToEdgesOfScreenStaticText, flags);
		pSnapToEdgesBoxSizer->Add(m_pSnapToEdgesOfScreenSpinCtrl, flags);

		m_pSnapToEdgesOfScreenStaticBox->SetSizerAndFit(pSnapToEdgesBoxSizer);

		wxBoxSizer* pSnapToOtherWindowsBoxSizer = new wxBoxSizer(wxVERTICAL);

		pSnapToOtherWindowsBoxSizer->AddSpacer(20);
		pSnapToOtherWindowsBoxSizer->Add(m_pSnapToOtherWindowsCheckBox, flags);
		pSnapToOtherWindowsBoxSizer->Add(m_pSnapToOtherWindowsStaticText, flags);
		pSnapToOtherWindowsBoxSizer->Add(m_pSnapToOtherWindowsSpinCtrl, flags);

		m_pSnapToOtherWindowsStaticBox->SetSizerAndFit(pSnapToOtherWindowsBoxSizer);
#endif
	}

	void COptionsDialog::applySettings(CMainFrame* pMF)
	{
		// Set ruler background type.
		pMF->m_eRulerBackgroundType = static_cast<ERulerBackgroundType>(m_pBackgroundTypeChoice->GetSelection());

		// Set ruler background colour.
		pMF->m_cRulerBackgroundColour = static_cast<wxColour>(m_pBackgroundColourPicker->GetColour());

		// Set ruler background start colour and end colour.
		pMF->m_cRulerBackgroundStartColour = static_cast<wxColour>(m_pBackgroundStartColourPicker->GetColour());
		pMF->m_cRulerBackgroundEndColour = static_cast<wxColour>(m_pBackgroundEndColourPicker->GetColour());

		// Set ruler background image.
		pMF->m_sRulerBackgroundImagePath = static_cast<wxString>(m_pBackgroundImagePicker->GetFileName().GetFullPath());

		// Load and prepare ruler background images.
		if ((pMF->m_eRulerBackgroundType == ERulerBackgroundType::btImage) && (!pMF->LoadAndPrepareRulerBackgroundImage()))
		{
			wxLogError("%s", translate("error.ruler.background_image.load"));
		}

		// Set ruler scale colour.
		pMF->m_cRulerScaleColour = static_cast<wxColour>(m_pRulerScaleColourPicker->GetColour());

		// Set first and second marker colour.
		pMF->m_cFirstMarkerColour = static_cast<wxColour>(m_pFirstMarkerColourPicker->GetColour());
		pMF->m_cSecondMarkerColour = static_cast<wxColour>(m_pSecondMarkerColourPicker->GetColour());

		// Set ruler transparency.
		pMF->m_bRulerTransparency = static_cast<bool>(m_pRulerTransparencyCheckBox->IsChecked());
		pMF->m_iRulerTransparencyValue = static_cast<wxByte>(m_pRulerTransparencySlider->GetValue());
		if (pMF->m_bRulerTransparency)
		{
			if (CanSetTransparent())
			{
				pMF->SetTransparent(pMF->m_iRulerTransparencyValue);
			}
		}
		else
		{
			pMF->SetTransparent(255);
		}

		// If platform is Windows.
#ifdef WR_WINDOWS 
		// Set snap to edges of the screen distance and snap to other
		// windows distance.
		pMF->m_iSnapToEdgesOfScreenDistance = m_pSnapToEdgesOfScreenSpinCtrl->GetValue();
		pMF->m_iSnapToOtherWindowsDistance = m_pSnapToOtherWindowsSpinCtrl->GetValue();
#endif
	}

	void COptionsDialog::PopulateLanguageChoice()
	{
		// Clear the existing language choice items.
		m_pLanguageChoice->Clear();

		// Retrieve available languages.
		const auto* pLanguages = m_LanguageMgr.getAvailableLanguages();

		// Populate the language choice control.
		for (const auto& [LocaleIdentifier, LanguageInfo] : *pLanguages)
		{
			m_pLanguageChoice->Append(LanguageInfo.NativeLanguageName, new wxStringClientData(LocaleIdentifier));
		}

		// Synchronize the selection with the currently active language.
		SynchronizeLanguageChoice();

		// Enable the language choice control if languages are available.
		m_pLanguageChoice->Enable(m_pLanguageChoice->GetCount() > 0);
	}

	void COptionsDialog::SynchronizeLanguageChoice()
	{
		// Retrieve the currently active locale identifier.
		const wxString& CurrentLocaleIdentifier = m_LanguageMgr.getCurrentLocaleIdentifier();

		// Find the currently active language in the language choice control.
		for (unsigned int Index = 0; Index < m_pLanguageChoice->GetCount(); ++Index)
		{
			const auto* pLanguageData = static_cast<const wxStringClientData*>(m_pLanguageChoice->GetClientObject(Index));

			// Check whether the language matches the currently active language.
			if (pLanguageData && pLanguageData->GetData() == CurrentLocaleIdentifier)
			{
				m_pLanguageChoice->SetSelection(Index);
				return;
			}
		}

		// Clear the selection if the active language is not available.
		m_pLanguageChoice->SetSelection(wxNOT_FOUND);
	}

	void COptionsDialog::OnLanguageChoiceChanged(wxCommandEvent& Event)
	{
		// Retrieve the selected language index.
		const int SelectedIndex = Event.GetSelection();

		// Validate the selected language index.
		if (SelectedIndex == wxNOT_FOUND || SelectedIndex < 0 || static_cast<unsigned int>(SelectedIndex) >= m_pLanguageChoice->GetCount())
		{
			SynchronizeLanguageChoice();
			return;
		}

		// Retrieve the selected language client data.
		const auto* pLanguageData = static_cast<const wxStringClientData*>(m_pLanguageChoice->GetClientObject(SelectedIndex));

		// Validate the selected language client data.
		if (!pLanguageData)
		{
			wxLogError("[DLE] Unable to retrieve the selected language identifier.");
			SynchronizeLanguageChoice();
			return;
		}

		// Retrieve the selected locale identifier.
		const wxString LocaleIdentifier = pLanguageData->GetData();

		// Ignore the request if the selected language is already active.
		if (m_LanguageMgr.isLanguageLoaded() && LocaleIdentifier == m_LanguageMgr.getCurrentLocaleIdentifier())
		{
			return;
		}

		// Attempt to activate the selected language.
		if (!m_LanguageMgr.loadLanguage(LocaleIdentifier))
		{
			// Restore the selection of the currently active language.
			SynchronizeLanguageChoice();

#ifdef _DEBUG
			// Report the language loading error.
			wxLogDebug("[DLE] Unable to activate language: %s", LocaleIdentifier);
#endif

			// Create the localized language activation error dialog.
			wxMessageDialog LanguageActivationErrorDialog(
				this,
				translate("dialog.options.general.language.load_error.message"),
				translate("dialog.options.general.language.load_error.title"),
				wxOK | wxICON_ERROR);

			// Set the localized OK button label.
			LanguageActivationErrorDialog.SetOKLabel(translate("common.button.ok"));

			// Display the language activation error dialog.
			LanguageActivationErrorDialog.ShowModal();

			return;
		}

		// Update the localization of the entire dialog.
		UpdateLocalization();

		// Retrieve pointer to CMainFrame class.
		CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

		// Update the localization of the main application window.
		if (pMainFrame != nullptr)
		{
			pMainFrame->UpdateLocalization();
		}

#ifdef _DEBUG
		// Report the successfully activated language.
		wxLogDebug("[DLE] Language successfully activated: %s", LocaleIdentifier);
#endif

		// Save the currently active locale identifier.
		if (!m_SettingsMgr.saveSetting("locale_identifier", m_LanguageMgr.getCurrentLocaleIdentifier()))
		{
			// Create the localized language settings error dialog.
			wxMessageDialog LanguageSettingsErrorDialog(
				this,
				translate("dialog.options.general.language.save_error.message"),
				translate("dialog.options.general.language.save_error.title"),
				wxOK | wxICON_ERROR);

			// Set the localized OK button label.
			LanguageSettingsErrorDialog.SetOKLabel(translate("common.button.ok"));

			// Display the language settings error dialog.
			LanguageSettingsErrorDialog.ShowModal();

			return;
		}

#ifdef _DEBUG
		// Report the successfully saved language preference.
		wxLogDebug("[DLE] Active locale identifier successfully saved: %s", m_LanguageMgr.getCurrentLocaleIdentifier());
#endif
	}

	void COptionsDialog::OnRulerTransparencyCheckBoxClicked(wxCommandEvent& Event)
	{
		// Retrieve our check box by static casting of Event object.
		wxCheckBox* pCheckBox = static_cast<wxCheckBox*>(Event.GetEventObject());

		// If our check box is checked, enable controls bellow. Otherwise disable controls below.
		m_pRulerTransparencyText->Enable(pCheckBox->IsChecked());
		m_pRulerTransparencySlider->Enable(pCheckBox->IsChecked());
	}

	void COptionsDialog::OnVerticalRulerIncreaseButtonClicked(wxCommandEvent& WXUNUSED(Event))
	{
		// Increment vertical PPI value by 1.
		g_vPixelPerInch[0].y++;

		// Update the calibration PPI labels.
		UpdateCalibrationPPILabels();

		// Redraw vertical ruler panel.
		m_pVRulerPanel->Refresh();
	}

	void COptionsDialog::OnVerticalRulerDecreaseButtonClicked(wxCommandEvent& WXUNUSED(Event))
	{
		// Decrement vertical PPI value by 1.
		g_vPixelPerInch[0].y--;

		// Update the calibration PPI labels.
		UpdateCalibrationPPILabels();

		// Redraw vertical ruler panel.
		m_pVRulerPanel->Refresh();
	}

	void COptionsDialog::OnHorizontalRulerIncreaseButtonClicked(wxCommandEvent& WXUNUSED(Event))
	{
		// Increment horizontal PPI value by 1.
		g_vPixelPerInch[0].x++;

		// Update the calibration PPI labels.
		UpdateCalibrationPPILabels();

		// Redraw horizontal ruler panel.
		m_pHRulerPanel->Refresh();
	}

	void COptionsDialog::OnHorizontalRulerDecreaseButtonClicked(wxCommandEvent& WXUNUSED(Event))
	{
		// Decrement horizontal PPI value by 1.
		g_vPixelPerInch[0].x--;

		// Update the calibration PPI labels.
		UpdateCalibrationPPILabels();

		// Redraw horizontal ruler panel.
		m_pHRulerPanel->Refresh();
	}

#ifdef WR_WINDOWS // If platform is Windows.
	void COptionsDialog::OnSnapToEdgesOfScreenCheckBoxClicked(wxCommandEvent& Event)
	{
		// Retrieve our MainFrame.
		CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

		// Retrieve our check box by static casting of Event object.
		wxCheckBox* pCheckBox = static_cast<wxCheckBox*>(Event.GetEventObject());

		// If our check box is checked, enable controls below. Otherwise disable controls below.
		m_pSnapToEdgesOfScreenStaticText->Enable(pCheckBox->IsChecked());
		m_pSnapToEdgesOfScreenSpinCtrl->Enable(pCheckBox->IsChecked());

		// Store snap to edges of the screen enable state.
		pMainFrame->m_bSnapToEdgesOfScreen = pCheckBox->IsChecked();
	}

	void COptionsDialog::OnSnapToOtherWindowsCheckBoxClicked(wxCommandEvent& Event)
	{
		// Retrieve CMainFrame pointer.
		CMainFrame* pMainFrame = static_cast<CMainFrame*>(this->GetParent());

		// Retrieve our check box by static casting of Event object.
		wxCheckBox* pCheckBox = static_cast<wxCheckBox*>(Event.GetEventObject());

		// If our check box is checked, enable controls below. Otherwise disable controls below.
		m_pSnapToOtherWindowsStaticText->Enable(pCheckBox->IsChecked());
		m_pSnapToOtherWindowsSpinCtrl->Enable(pCheckBox->IsChecked());

		// Store snap to other windows enable state.
		pMainFrame->m_bSnapToOtherWindows = pCheckBox->IsChecked();
	}
#endif

	void COptionsDialog::OnBackgroundTypeChoiceChanged(wxCommandEvent& Event)
	{
		// Depending on selected background type, enable or disable proper controls.
		switch (Event.GetSelection())
		{
		case btSolid:
			m_pBackgroundColourText->Enable(true);
			m_pBackgroundColourPicker->Enable(true);
			m_pBackgroundStartEndColourText->Enable(false);
			m_pBackgroundStartColourPicker->Enable(false);
			m_pBackgroundEndColourPicker->Enable(false);
			m_pBackgroundImageText->Enable(false);
			m_pBackgroundImagePicker->Enable(false);

			break;
		case btGradient:
			m_pBackgroundColourText->Enable(false);
			m_pBackgroundColourPicker->Enable(false);
			m_pBackgroundStartEndColourText->Enable(true);
			m_pBackgroundStartColourPicker->Enable(true);
			m_pBackgroundEndColourPicker->Enable(true);
			m_pBackgroundImageText->Enable(false);
			m_pBackgroundImagePicker->Enable(false);

			break;
		case btImage:
			m_pBackgroundColourText->Enable(false);
			m_pBackgroundColourPicker->Enable(false);
			m_pBackgroundStartEndColourText->Enable(false);
			m_pBackgroundStartColourPicker->Enable(false);
			m_pBackgroundEndColourPicker->Enable(false);
			m_pBackgroundImageText->Enable(true);
			m_pBackgroundImagePicker->Enable(true);

			break;
		}
	}

	void COptionsDialog::OnCalibrateUnitOfMeasurementTypeChoiceChanged(wxCommandEvent& Event)
	{
		// When this event is triggered, we need to redraw both vertical and horizontal ruler panels.
		m_pVRulerPanel->Refresh();
		m_pHRulerPanel->Refresh();
	}

	void COptionsDialog::OnClose(wxCloseEvent& Event)
	{
		// End the modal dialog without destroying its instance.
		EndModal(wxID_CANCEL);

#ifdef _DEBUG
		wxLogInfo(wxString("Options dialog closed."));
#endif
	}
} // end namespace WinRuler
