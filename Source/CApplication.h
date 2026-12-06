/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CAPPLICATION_H_
#define _CAPPLICATION_H_

#include <wx/wx.h>

#include <CMainFrame.h>
#include <CLanguageManager.h>
#include <CSettingsManager.h>

namespace WinRuler
{
	/**
	 * Application class definition.
	 **/
	class CApplication :
		public wxApp
	{
	public:
		/**
		 * This function is called when application is initialized and returns true if initialization process was successful.
		 * 
		 * \return	Returns true if initialization process was successful, otherwise false.
		 */
		bool OnInit() override;

		/**
		 * This function is called when application is closed.
		 * 
		 * \return	Returns 0 if application is closed successfully, otherwise error code is returned.
		 */
		int OnExit() override;

		/**
		 * Override FilterEvent method for our mouse events pre-processing.
		 * 
		 * \param Event		Reference to wxEvent object.
		 */
		int FilterEvent(wxEvent& Event);

		/**
		 * Detects that our application is executed for the first time.
		 *
		 * \return	Returns true if our application is executed for the first time, otherwise false.
		 *
		 * \note	This function determines that our application is executed for the first time by checking that application database file exists or
		 *			not. If database file don't exists, it means that our application is executed for the first time.
		 */
		bool ApplicationExecutedForTheFirstTime();
	private:
		/**
		 * Initializes the application language using the saved locale identifier.
		 *
		 * If the saved language is unavailable or cannot be loaded, the default application language is used.
		 *
		 * \return Returns true if an application language was successfully initialized, otherwise false.
		 */
		bool InitializeApplicationLanguage();
	public:
		//! Pointer to CMainFrame instance.
		CMainFrame* m_pMainFrame = nullptr;

		//! Pointer to wxIcon.
		wxIcon* m_pIcon = nullptr;

		//! Pointer to wxLog.
		wxLog* m_pLogger = nullptr;

		//! Language manager.
		CLanguageManager* m_pLanguageMgr = nullptr;

		//! Settings manager.
		CSettingsManager* m_pSettingsMgr = nullptr;
	};
} // end namespace WinRuler

#endif // _CAPPLICATION_H_
