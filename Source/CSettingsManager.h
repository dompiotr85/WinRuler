/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CSETTINGSMANAGER_H_
#define _CSETTINGSMANAGER_H_

#include <wx/string.h>
#include <map>

namespace WinRuler
{
	/**
	 * Settings manager class definition.
	 *
	 * Provides an independent mechanism for loading and saving application settings stored in an SQLite database.
	 */
	class CSettingsManager
	{
	public:
		//! Application settings represented as key-value pairs.
		using TSettingsMap = std::map<wxString, wxString>;

		/**
		 * Represents the result of loading a single application setting.
		 */
		enum class ESettingLoadResult
		{
			Success,
			NotFound,
			Error
		};

		/**
		 * CSettingsManager constructor.
		 *
		 * \param DatabasePath	Reference to the application settings database path.
		 */
		explicit CSettingsManager(const wxString& DatabasePath);

		/**
		 * Default destructor.
		 */
		~CSettingsManager() = default;

		/**
		 * Loads all application settings from the database.
		 *
		 * \param Settings	Reference to the map where loaded settings will be stored.
		 *
		 * \return	Returns true if the load operation was successful, otherwise false.
		 */
		bool loadSettings(TSettingsMap& Settings) const;

		/**
		 * Saves application settings to the database within a single transaction.
		 *
		 * Existing settings with matching keys are updated. Settings not included in the supplied map remain unchanged.
		 *
		 * \param Settings	Reference to the map containing settings to be saved.
		 *
		 * \return	Returns true if the save operation was successful, otherwise false.
		 */
		bool saveSettings(const TSettingsMap& Settings) const;

		/**
		 * Loads a single application setting from the database.
		 *
		 * The output value remains unchanged if the setting does not exist or the load operation fails.
		 *
		 * \param Key		Reference to the setting key.
		 * \param Value		Reference to the string where the loaded value will be stored.
		 *
		 * \return	Result of the setting load operation.
		 */
		ESettingLoadResult loadSetting(const wxString& Key, wxString& Value) const;

		/**
		 * Saves a single application setting to the database.
		 *
		 * \param Key		Reference to the setting key.
		 * \param Value		Reference to the setting value.
		 *
		 * \return	Returns true if the setting was successfully saved, otherwise false.
		 */
		bool saveSetting(const wxString& Key, const wxString& Value) const;

		/**
		 * Returns the application settings database path.
		 *
		 * \return	Constant reference to the database path.
		 */
		const wxString& getDatabasePath() const;
	private:
		//! Absolute path to the application settings database.
		wxString m_DatabasePath;
	};
} // end namespace WinRuler

#endif // _CSETTINGSMANAGER_H_
