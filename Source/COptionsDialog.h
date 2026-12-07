/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _COPTIONSDIALOG_H_
#define _COPTIONSDIALOG_H_

#include "CLanguageWrapper.h"
#include "CSettingsManager.h"
#include "CFilePickerCtrl.h"
#include "WRPlatform.h"

#include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/clrpicker.h>
#include <wx/spinctrl.h>

/**
 * Enumeration of options ids.
 */
enum EOptionsIDs
{
	ID_BackgroundTypeChoice = 40,
	ID_RulerTransparency = 41,
	ID_CalibrateUnitOfMeasurementTypeChoice = 42,
	ID_VerticalRulerIncreaseButton = 43,
	ID_VerticalRulerDecreaseButton = 44,
	ID_HorizontalRulerIncreaseButton = 45,
	ID_HorizontalRulerDecreaseButton = 46,
	ID_SnapToEdgesOfScreen = 47,
	ID_SnapToOtherWindows = 48,
	ID_LanguageChoice = 49
};

namespace WinRuler
{
	// Forward declaration.
	class CMainFrame;

	/**
	 * Option Dialog class definition.
	 */
	class COptionsDialog :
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
		 * \param SettingsMgr   Reference to the shared settings manager.
		 * \param Id			Window Id. (Default is wxID_ANY)
		 * \param Title			Reference to dialog title string. (Default is the localized Options title)
		 * \param Pos			Dialog position. (Default is wxDefaultPosition)
		 * \param Size			Dialog size. (Default is wxDefaultSize)
		 * \param Style			Dialog style. (Default is wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL)
		 */
		COptionsDialog(
			wxWindow* Parent, CLanguageManager& LanguageMgr, CSettingsManager& SettingsMgr, wxWindowID Id = wxID_ANY,
			const wxString& Title = wxEmptyString, const wxPoint& Pos = wxDefaultPosition, const wxSize& Size = wxDefaultSize,
			long Style = wxCAPTION | wxSYSTEM_MENU | wxCLOSE_BOX | wxTAB_TRAVERSAL);

		/**
		 * Default destructor.
		 */
		~COptionsDialog();

		/**
		 * Initialize options dialog.
		 */
		void Init();

		/**
		 * Creates all controls for this options dialog.
		 */
		void CreateControls();

		/**
		 * Setup sizers.
		 */
		void SetupSizers();

		/**
		 * Called by wxWidgets when the panel needs to be redrawn.
		 */
		void VRulerPanel_OnPaintEvent(wxPaintEvent& Event);
		void HRulerPanel_OnPaintEvent(wxPaintEvent& Event);

		/**
		 * Alternatively, you can use a clientDC to paint on the panel at any time. Using this generally does not free you from catching paint
		 * events, since it is possible that e.g. the window manager throws away your drawing when the window comes to the background, and expects
		 * you will redraw it when the window comes back (by sending a paint event).
		 *
		 * In most cases, this will not be needed at all; simply handling paint events and calling Refresh() when a refresh is needed will do
		 * the job.
		 */
		void VRulerPanel_PaintNow();
		void HRulerPanel_PaintNow();

		/**
		 * Here we do the actual rendering. I put it in a separate method so that it can work no matter what type of DC (e.g. wxPaintDC or 
		 * wxClientDC) is used.
		 */
		void VRulerPanel_Render(wxDC& dc);
		void HRulerPanel_Render(wxDC& dc);

		/**
		 * 
		 */
		void applySettings(CMainFrame* pMF);
	private:
		/**
		 * Updates all localizable user interface elements of the dialog using the currently active language.
		 * 
		 * The current control values and dialog state are preserved.
		 */
		void UpdateLocalization();

		/**
		 * Updates the dialog layout after changing the localization of its user interface elements.
		 */
		void UpdateLocalizationLayout();

		/**
		 * Performs an update of general page localization.
		 */
		void UpdateGeneralPageLocalization();

		/**
		 * Updates the localizable user interface elements of the ruler page using the currently active language.
		 */
		void UpdateRulerPageLocalization();

		/**
		 * Updates the localizable user interface elements of the calibration page using the currently active language.
		 */
		void UpdateCalibrationPageLocalization();

		/**
		 * Updates the vertical and horizontal PPI labels using the currently active language and the current calibration values.
		 */
		void UpdateCalibrationPPILabels();

		/**
		 * Updates the localizable user interface elements of the additional features page using the currently active language.
		 */
		void UpdateAdditionalFeaturesPageLocalization();

		/**
		 * Creates controls for the general page.
		 */
		void CreateGeneralPageControls();

		/**
		 * Creates controls for the ruler page.
		 */
		void CreateRulerPageControls();

		/**
		 * Creates controls for the calibration page.
		 */
		void CreateCalibrationPageControls();

		/**
		 * Creates controls for the additional features page.
		 */
		void CreateAdditionalFeaturesPageControls();

		/**
		 * Setup general page sizers.
		 */
		void SetupGeneralPageSizers();

		/**
		 * Setup ruler page sizers.
		 */
		void SetupRulerPageSizers();

		/**
		 * Setup calibration page sizers.
		 */
		void SetupCalibrationPageSizers();

		/**
		 * Setup additional features page sizers.
		 */
		void SetupAdditionalFeaturesPageSizers();

		/**
		 * Populates the language choice control with available languages and selects the currently active language.
		 */
		void PopulateLanguageChoice();

		/**
		 * OnClose() method event.
		 *
		 * \param Event		Reference to wxCloseEvent instance.
		 */
		void OnClose(wxCloseEvent& Event);

		/**
		 * OnBackgroundTypeChoiceChanged() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnBackgroundTypeChoiceChanged(wxCommandEvent& Event);

		/**
		 * OnCalibrateUnitOfMeasurementTypeChoiceChanged() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnCalibrateUnitOfMeasurementTypeChoiceChanged(wxCommandEvent& Event);

		/**
		 * OnRulerTransparencyCheckBoxClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnRulerTransparencyCheckBoxClicked(wxCommandEvent& Event);

		/**
		 * OnVerticalRulerIncreaseButtonClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnVerticalRulerIncreaseButtonClicked(wxCommandEvent& Event);

		/**
		 * OnVerticalRulerDecreaseButtonClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnVerticalRulerDecreaseButtonClicked(wxCommandEvent& Event);

		/**
		 * OnHorizontalRulerIncreaseButtonClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnHorizontalRulerIncreaseButtonClicked(wxCommandEvent& Event);

		/**
		 * OnHorizontalRulerDecreaseButtonClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnHorizontalRulerDecreaseButtonClicked(wxCommandEvent& Event);

#ifdef WR_WINDOWS // If platform is Windows.
		/**
		 * OnSnapToEdgesOfScreenCheckBoxClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnSnapToEdgesOfScreenCheckBoxClicked(wxCommandEvent& Event);

		/**
		 * OnSnapToOtherWindowsCheckBoxClicked() method event.
		 *
		 * \param Event		Reference to wxCommandEvent instance.
		 */
		void OnSnapToOtherWindowsCheckBoxClicked(wxCommandEvent& Event);
#endif

		/**
		 * Handles the language selection change event.
		 *
		 * Activates the selected language and updates the localization of the dialog without recreating its user interface.
		 *
		 * \param Event		The language selection change event.
		 */
		void OnLanguageChoiceChanged(wxCommandEvent& Event);

		/**
		 * Synchronizes the language choice selection with the currently active language.
		 */
		void SynchronizeLanguageChoice();
	private:
		//! Non-owning mutable reference to the shared language manager.
		CLanguageManager& m_LanguageMgr;

		//! Non-owning reference to the shared settings manager.
		CSettingsManager& m_SettingsMgr;

		//! Indicates whether the localized dialog title should be used.
		const bool m_bUseLocalizedTitle;
	public:
		//! General panel.
		wxPanel* m_pGeneralPanel = nullptr;

		//! Ruler panel.
		wxPanel* m_pRulerPanel = nullptr;

		//! Calibration panel.
		wxPanel* m_pCalibrationPanel = nullptr;

		//! Additional features panel.
		wxPanel* m_pAdditionalFeaturesPanel = nullptr;

		//! Bottom panel.
		wxPanel* m_pBottomPanel = nullptr;

		//! Bottom OK button.
		wxButton* m_pOKButton = nullptr;

		//! Notebook.
		wxNotebook* m_pNotebook = nullptr;

		//! Application language static box.
		wxStaticBox* m_pLanguageStaticBox = nullptr;

		//! Application language static text.
		wxStaticText* m_pLanguageText = nullptr;

		//! Application language choice.
		wxChoice* m_pLanguageChoice = nullptr;

		//! Application language information text.
		wxStaticText* m_pLanguageInfoText = nullptr;

		//! Background static box.
		wxStaticBox* m_pBackgroundStaticBox = nullptr;
		wxStaticText* m_pBackgroundTypeText = nullptr;

		//! Background type choice.
		wxChoice* m_pBackgroundTypeChoice = nullptr;

		//! Background colours static texts.
		wxStaticText* m_pBackgroundColourText = nullptr;
		wxStaticText* m_pBackgroundStartEndColourText = nullptr;
		wxStaticText* m_pBackgroundImageText = nullptr;

		//! Background colours.
		wxColourPickerCtrl* m_pBackgroundColourPicker = nullptr;
		wxColourPickerCtrl* m_pBackgroundStartColourPicker = nullptr;
		wxColourPickerCtrl* m_pBackgroundEndColourPicker = nullptr;

		//! Background image.
		CFilePickerCtrl* m_pBackgroundImagePicker = nullptr;

		//! Scale and markers static box.
		wxStaticBox* m_pScaleAndMarkersStaticBox = nullptr;

		//! Ruler scale colour text.
		wxStaticText* m_pRulerScaleColourText = nullptr;

		//! Ruler scale colour.
		wxColourPickerCtrl* m_pRulerScaleColourPicker = nullptr;

		//! First and second marker colour text.
		wxStaticText* m_pRulerFirstMarkerColourText = nullptr;
		wxStaticText* m_pRulerSecondMarkerColourText = nullptr;

		//! First and second marker colour.
		wxColourPickerCtrl* m_pFirstMarkerColourPicker = nullptr;
		wxColourPickerCtrl* m_pSecondMarkerColourPicker = nullptr;

		//! Special options static box.
		wxStaticBox* m_pSpecialOptionsStaticBox = nullptr;

		//! Ruler transparency.
		wxCheckBox* m_pRulerTransparencyCheckBox = nullptr;

		//! Ruler transparency text.
		wxStaticText* m_pRulerTransparencyText = nullptr;

		//! Ruler transparency value.
		wxSlider* m_pRulerTransparencySlider = nullptr;

		//! Calibrate static box.
		wxStaticBox* m_pCalibrateStaticBox = nullptr;

		//! Calibrate info text.
		wxStaticText* m_pCalibrateInfoText = nullptr;

		//! Calibrate unit of measurement type text.
		wxStaticText* m_pCalibrateUnitOfMeasurementTypeText = nullptr;

		//! Calibrate unit of measurement type choice.
		wxChoice* m_pCalibrateUnitOfMeasurementTypeChoice = nullptr;

		//! Vertical and horizontal panels.
		wxPanel* m_pVRulerPanel = nullptr;
		wxPanel* m_pHRulerPanel = nullptr;

		//! Vertical increse & decrese buttons.
		wxButton* m_pV_IncButton = nullptr;
		wxButton* m_pV_DecButton = nullptr;

		//! Horizontal increse & decrese buttons.
		wxButton* m_pH_IncButton = nullptr;
		wxButton* m_pH_DecButton = nullptr;

		//! Horizontal and vertical PPI static text.
		wxStaticText* m_pVPPIStaticText = nullptr;
		wxStaticText* m_pHPPIStaticText = nullptr;

		//! Snapping to edges of the screen static box.
		wxStaticBox* m_pSnapToEdgesOfScreenStaticBox = nullptr;

		//! Snapping to edges of the screen check box.
		wxCheckBox* m_pSnapToEdgesOfScreenCheckBox = nullptr;

		//! Snapping to edges of the screen distance static text.
		wxStaticText* m_pSnapToEdgesOfScreenStaticText = nullptr;

		//! Snapping to edges of the screen distance spin control.
		wxSpinCtrl* m_pSnapToEdgesOfScreenSpinCtrl = nullptr;

		//! Snapping to other windows static box.
		wxStaticBox* m_pSnapToOtherWindowsStaticBox = nullptr;

		//! Snapping to other windows check box.
		wxCheckBox* m_pSnapToOtherWindowsCheckBox = nullptr;

		//! Snapping to other windows static text.
		wxStaticText* m_pSnapToOtherWindowsStaticText = nullptr;

		//! Snapping to other windows spin control.
		wxSpinCtrl* m_pSnapToOtherWindowsSpinCtrl = nullptr;
	};
} // end namespace WinRuler

#endif // _COPTIONSDIALOG_H_
