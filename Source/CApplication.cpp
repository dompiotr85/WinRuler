/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CApplication.h"
#include "WRUtilities.h"

#include <wx/display.h>

namespace WinRuler
{
	bool CApplication::OnInit()
	{
		// Set frame appearance to use system theme.
		SetAppearance(wxApp::Appearance::System);

		// Only in Debug, create our wxLog instance and set it as active target.
#ifdef _DEBUG
		m_pLogger = new wxLogWindow(nullptr, "Log", true, false);
		wxLog::SetActiveTarget(m_pLogger);
#endif

		// Initialize all supported image handlers.
		::wxInitAllImageHandlers();

		// Retrieve PPI information for all screen detected.
		g_vPixelPerInch.clear();
		for (unsigned int i = 0; i < wxDisplay::GetCount(); ++i)
		{
			const wxDisplay display(i);

			g_vPixelPerInch.emplace_back();
			g_vPixelPerInch.back() = display.GetPPI();
		}

		// If our application is executed for the first time, store bool true here, otherwise store false. We will need that information bellow.
		bool bAppExecForTheFirstTime = ApplicationExecutedForTheFirstTime();

		// Create the application settings manager.
		m_pSettingsMgr = new CSettingsManager(wxGetCwd() + "/WinRuler.db");

		// Create dynamically (on heap) new CLanguageManager class.
		m_pLanguageMgr = new CLanguageManager(wxGetCwd() + "/../../../../Languages");

		// Initialize the application language before creating localized controls.
		if (!InitializeApplicationLanguage())
		{
			// Release the allocated managers.
			wxDELETE(m_pLanguageMgr);
			wxDELETE(m_pSettingsMgr);
			return false;
		}

		// Load application icon before creating the main frame.
		m_pIcon = new wxIcon();
		if (!m_pIcon->LoadFile(wxString("../../../../Resources/WinRuler.ico"), wxBITMAP_TYPE_ICO))
		{ // In case of error, log error message and release m_pIcon instance.
			wxLogError("%s", m_pLanguageMgr->translate("error.application.icon.load"));

			wxDELETE(m_pIcon);

			wxDELETE(m_pLanguageMgr);
			wxDELETE(m_pSettingsMgr);
			return false;
		}

		// Create the main frame using the shared language manager.
		m_pMainFrame = new CMainFrame("WinRuler", *m_pLanguageMgr, *m_pSettingsMgr);

		// Set MainFrame client size depending on ruler scale position and centre it on the screen.
		switch (m_pMainFrame->m_eRulerPosition)
		{
		case ERulerPosition::rpLeft:
		case ERulerPosition::rpRight:
			m_pMainFrame->SetClientSize(60, m_pMainFrame->m_iRulerLength);

			break;
		case ERulerPosition::rpTop:
		case ERulerPosition::rpBottom:
			m_pMainFrame->SetClientSize(m_pMainFrame->m_iRulerLength, 60);

			break;
		}

		// Centre MainFrame if application is executed for the first time.
		if (bAppExecForTheFirstTime)
		{
			m_pMainFrame->Centre();
		}

		m_pMainFrame->SetIcon(*m_pIcon);

		// Show mainFrame.
		m_pMainFrame->Show();

		// Return true.
		return true;
	}


	bool CApplication::InitializeApplicationLanguage()
	{
		// Retrieve the default locale identifier.
		const wxString DefaultLocaleIdentifier = m_pLanguageMgr->getDefaultLocaleIdentifier();

		// Retrieve the saved locale identifier.
		wxString SavedLocaleIdentifier;

		const auto LoadResult = m_pSettingsMgr->loadSetting("locale_identifier", SavedLocaleIdentifier);

		// Determine the requested application language.
		wxString RequestedLocaleIdentifier = DefaultLocaleIdentifier;

		switch (LoadResult)
		{
		case CSettingsManager::ESettingLoadResult::Success:
			RequestedLocaleIdentifier = SavedLocaleIdentifier;

#ifdef _DEBUG
			wxLogDebug("[DLE] Saved locale identifier: %s", SavedLocaleIdentifier);
#endif
			break;

		case CSettingsManager::ESettingLoadResult::NotFound:
#ifdef _DEBUG
			wxLogDebug("[DLE] No saved locale identifier found. Using the default language.");
#endif
			break;

		case CSettingsManager::ESettingLoadResult::Error:
#ifdef _DEBUG
			wxLogDebug("[DLE] Unable to retrieve the saved locale identifier. Using the default language.");
#endif
			break;
		}

		// Attempt to activate the requested application language.
		if (!m_pLanguageMgr->loadLanguage(RequestedLocaleIdentifier))
		{
			// If the requested language is the default language, initialization has failed.
			if (RequestedLocaleIdentifier == DefaultLocaleIdentifier)
			{
				wxLogError("[DLE] Failed to initialize the default language.");
				return false;
			}

#ifdef _DEBUG
			// Report that the requested language could not be activated.
			wxLogDebug("[DLE] Unable to activate the requested language: %s", RequestedLocaleIdentifier);

			// Report the fallback language.
			wxLogDebug("[DLE] Falling back to the default language: %s", DefaultLocaleIdentifier);
#endif

			// Attempt to activate the default application language.
			if (!m_pLanguageMgr->loadLanguage(DefaultLocaleIdentifier))
			{
				wxLogError("[DLE] Failed to initialize the default language.");
				return false;
			}
		}

#ifdef _DEBUG
		// Report the successfully initialized application language.
		wxLogDebug("[DLE] Active application language: %s", m_pLanguageMgr->getCurrentLocaleIdentifier());
#endif

		// Return true if the application language was successfully initialized.
		return true;
	}

	int CApplication::OnExit()
	{
#ifdef _DEBUG
		// Clean our wxLog instance.
		wxLog::SetActiveTarget(nullptr);
		if (m_pLogger != nullptr)
		{
			wxDELETE(m_pLogger);
		}
#endif

		// Release m_pIcon instance.
		if (m_pIcon != nullptr)
		{
			wxDELETE(m_pIcon);
		}

		// Release m_pMainFrame instance.
		/*
		if (m_pMainFrame != nullptr)
		{
			wxDELETE(m_pMainFrame);
		}
		*/

		// Clear h_vPixelPerInch vector.
		g_vPixelPerInch.clear();

		// Release m_pLanguageMgr instance.
		wxDELETE(m_pLanguageMgr);

		// Release m_pSettingsMgr instance.
		wxDELETE(m_pSettingsMgr);

		// Execute and return inherited method OnExit() value.
		return wxApp::OnExit();
	}

	int CApplication::FilterEvent(wxEvent& Event)
	{
		// Retrieve event type.
		auto Type = Event.GetEventType();

		// If retrieved event type is motion or left button down or left button up, then ...
		if (Type == wxEVT_MOTION || Type == wxEVT_LEFT_DOWN || Type == wxEVT_LEFT_UP)
		{
			// ... have only go up once; then this subroutine will be called again.
			//Event.ResumePropagation(100);
			Event.ResumePropagation(1);

			// Don't return Event_Ignore or Event_Processed, have to let it to propagate up instead.
			//return Event_Processed;
		}

		// Return Event_Skip.
		return Event_Skip;
	}

	bool CApplication::ApplicationExecutedForTheFirstTime()
	{
		// Prepare path to our database file.
		wxString dbPath = wxGetCwd() + "/WinRuler.db";

		// If database file exists, it means that our application was executed before and database file was already created. Return false.
		if (wxFileExists(dbPath))
			return false;

		// If we reach this point, it means that our application is executed for the first time.
		return true;
	}

} // end namespace WinRuler
