
/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CSettingsManager.h"

#include <wx/filename.h>
#include <wx/log.h>

#include <sqlite3.h>

#include <memory>

namespace WinRuler
{
	namespace
	{
		//! SQLite database handle with automatic resource management.
		using TDatabaseHandle = std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;

		//! SQLite statement handle with automatic resource management.
		using TStatementHandle = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;

		//! SQL statement used to create the application settings table.
		constexpr const char* CreateTableSQL = "CREATE TABLE IF NOT EXISTS Settings (Key TEXT PRIMARY KEY, Value TEXT NOT NULL);";

		/**
		 * Executes an SQL statement.
		 * 
		 * \param pDatabase		Pointer to SQLite database.
		 * \param pSQL			SQL execute statemant.
		 * 
		 * \return	Returns true if operation was successful, false otherwise.
		 */
		bool executeSQL(sqlite3* pDatabase, const char* pSQL)
		{
			const int Result = sqlite3_exec(pDatabase, pSQL, nullptr, nullptr, nullptr);

			if (Result != SQLITE_OK)
			{
				wxLogError("[Settings] SQL execution failed: %s", wxString::FromUTF8(sqlite3_errmsg(pDatabase)));

				return false;
			}

			return true;
		}

		/**
		 * Opens the application settings database and ensures that the settings table exists.
		 * 
		 * \param DatabasePath	Database Path string .
		 * 
		 * \return	Returns SQLite Database handle of opened database.
		 */
		TDatabaseHandle openDatabase(const wxString& DatabasePath)
		{
			TDatabaseHandle Database(nullptr, sqlite3_close);

			if (DatabasePath.IsEmpty())
			{
				wxLogError("[Settings] The database path is empty.");
				return Database;
			}

			// Convert the database path to UTF-8.
			const auto DatabasePathUTF8 = DatabasePath.utf8_str();

			if (!DatabasePathUTF8.data())
			{
				wxLogError("[Settings] Unable to encode the database path.");
				return Database;
			}

			// Open or create the application settings database.
			sqlite3* pDatabase = nullptr;

			const int Result = sqlite3_open_v2(DatabasePathUTF8.data(), &pDatabase, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr);

			// Transfer ownership of the database handle.
			Database.reset(pDatabase);

			if (Result != SQLITE_OK)
			{
				wxLogError("[Settings] Unable to open the database: %s", DatabasePath);

				Database.reset();
				return Database;
			}

			// Configure the database busy timeout.
			if (sqlite3_busy_timeout(Database.get(), 3000) != SQLITE_OK)
			{
				wxLogError("[Settings] Unable to configure the database busy timeout.");

				Database.reset();
				return Database;
			}

			// Ensure that the application settings table exists.
			if (!executeSQL(Database.get(), CreateTableSQL))
			{
				Database.reset();
			}

			return Database;
		}

		/**
		 * Prepares an SQLite statement.
		 * 
		 * \param pDatabase		Pointer to SQLite database.
		 * \param pSQL			Pointer to SQLite statement.
		 * 
		 * \return	Returns SQLite Statement handle.
		 */
		TStatementHandle prepareStatement(sqlite3* pDatabase, const char* pSQL)
		{
			sqlite3_stmt* pStatement = nullptr;

			const int Result = sqlite3_prepare_v2(pDatabase, pSQL, -1, &pStatement, nullptr);

			TStatementHandle Statement(pStatement, sqlite3_finalize);

			if (Result != SQLITE_OK)
			{
				wxLogError("[Settings] Unable to prepare the SQL statement: %s", wxString::FromUTF8(sqlite3_errmsg(pDatabase)));

				Statement.reset();
			}

			return Statement;
		}

		/**
		 * Binds a wxString value to an SQLite statement using UTF-8.
		 * 
		 * \param pStatement	Pointer to SQLite Statement.
		 * \param Value			wxString Value to bind.
		 * 
		 * \return	Returns true if operation was successful, false otherwise.
		 */
		bool bindText(sqlite3_stmt* pStatement, int Index, const wxString& Value)
		{
			const auto ValueUTF8 = Value.utf8_str();

			if (!ValueUTF8.data() && !Value.IsEmpty())
			{
				wxLogError("[Settings] Unable to encode the SQL parameter.");
				return false;
			}

			const char* pValue = Value.IsEmpty() ? "" : ValueUTF8.data();

			const int Result = 
				sqlite3_bind_text64(pStatement, Index, pValue, static_cast<sqlite3_uint64>(ValueUTF8.length()), SQLITE_TRANSIENT, SQLITE_UTF8);

			if (Result != SQLITE_OK)
			{
				wxLogError("[Settings] Unable to bind the SQL parameter.");
				return false;
			}

			return true;
		}

		/**
		 * Reads a UTF-8 text value from an SQLite result column.
		 * 
		 * \param pStatement	Pointer to SQLite Statement.
		 * \param Column		Column type.
		 * \param Value			wxString value.
		 * 
		 * \return	Returns true if operation was successful, false otherwise.
		 */
		bool readText(sqlite3_stmt* pStatement, int Column, wxString& Value)
		{
			// Reject NULL values.
			if (sqlite3_column_type(pStatement, Column) == SQLITE_NULL)
			{
				wxLogError("[Settings] An unexpected NULL value was encountered.");
				return false;
			}

			// Retrieve the UTF-8 text and its length.
			const unsigned char* pText = sqlite3_column_text(pStatement, Column);

			if (!pText)
			{
				wxLogError("[Settings] Unable to read the SQL text value.");
				return false;
			}

			const int Length = sqlite3_column_bytes(pStatement, Column);

			// Convert the UTF-8 text to wxString.
			wxString Text = wxString::FromUTF8(reinterpret_cast<const char*>(pText), static_cast<size_t>(Length));

			// Reject invalid UTF-8 data.
			if (Length > 0 && Text.IsEmpty())
			{
				wxLogError("[Settings] Invalid UTF-8 data was encountered.");
				return false;
			}

			Value = Text;

			return true;
		}

		/**
		 * Manages an SQLite transaction.
		 *
		 * An active transaction is automatically rolled back unless it has been successfully committed.
		 */
		class CTransaction
		{
		public:
			explicit CTransaction(sqlite3* pDatabase) :
				m_pDatabase(pDatabase),
				m_bActive(executeSQL(pDatabase, "BEGIN IMMEDIATE TRANSACTION;"))
			{
				// No code.
			}

			~CTransaction()
			{
				// Roll back the transaction if it is still active.
				if (m_bActive && !sqlite3_get_autocommit(m_pDatabase))
				{
					executeSQL(m_pDatabase, "ROLLBACK;");
				}
			}

			CTransaction(const CTransaction&) = delete;
			CTransaction& operator = (const CTransaction&) = delete;

			bool isActive() const
			{
				return m_bActive;
			}

			bool commit()
			{
				if (!m_bActive)
				{
					return false;
				}

				// Commit the transaction.
				if (!executeSQL(m_pDatabase, "COMMIT;"))
				{
					return false;
				}

				m_bActive = false;

				return true;
			}
		private:
			//! Non-owning pointer to the SQLite database.
			sqlite3* m_pDatabase;

			//! Indicates whether the transaction is active.
			bool m_bActive;
		};
	} // end anonymous namespace

	CSettingsManager::CSettingsManager(const wxString& DatabasePath) :
		m_DatabasePath(DatabasePath)
	{
		// Validate the supplied database path.
		if (m_DatabasePath.IsEmpty())
		{
			wxLogError("[Settings] The database path is empty.");
			return;
		}

		// Convert the database path to an absolute path.
		wxFileName DatabaseFile(m_DatabasePath);

		if (!DatabaseFile.MakeAbsolute())
		{
			wxLogError("[Settings] Unable to resolve the database path.");

			m_DatabasePath.Clear();
			return;
		}

		m_DatabasePath = DatabaseFile.GetFullPath();

#ifdef _DEBUG
		wxLogInfo("[Settings] Database path is: %s", m_DatabasePath);
#endif
	}

	bool CSettingsManager::loadSettings(TSettingsMap& Settings) const
	{
		// Open the application settings database.
		auto Database = openDatabase(m_DatabasePath);

		if (!Database)
		{
			return false;
		}

		// Prepare the SQL statement.
		auto Statement = prepareStatement(Database.get(), "SELECT Key, Value FROM Settings;");

		if (!Statement)
		{
			return false;
		}

		// Create a temporary map for the loaded settings.
		TSettingsMap LoadedSettings;

		int Result;

		// Read all application settings.
		while ((Result = sqlite3_step(Statement.get())) == SQLITE_ROW)
		{
			wxString Key;
			wxString Value;

			// Read the setting key and value.
			if (!readText(Statement.get(), 0, Key) || !readText(Statement.get(), 1, Value))
			{
				return false;
			}

			// Validate the setting key.
			if (Key.IsEmpty())
			{
				wxLogError("[Settings] An empty setting key was encountered.");
				return false;
			}

			// Insert the setting into the temporary map.
			if (!LoadedSettings.emplace(Key, Value).second)
			{
				wxLogError("[Settings] A duplicate setting key was encountered: %s", Key);
				return false;
			}
		}

		// Verify that all settings were successfully loaded.
		if (Result != SQLITE_DONE)
		{
			wxLogError("[Settings] Unable to load application settings: %s", wxString::FromUTF8(sqlite3_errmsg(Database.get())));

			return false;
		}

		// Replace the output map with the successfully loaded settings.
		Settings.swap(LoadedSettings);

		return true;
	}

	bool CSettingsManager::saveSettings(const TSettingsMap& Settings) const
	{
		// Validate all setting keys before opening the database.
		for (const auto& Setting : Settings)
		{
			if (Setting.first.IsEmpty())
			{
				wxLogError("[Settings] An empty setting key cannot be saved.");
				return false;
			}
		}

		// Open the application settings database.
		auto Database = openDatabase(m_DatabasePath);

		if (!Database)
		{
			return false;
		}

		// No settings need to be saved.
		if (Settings.empty())
		{
			return true;
		}

		// Begin the database transaction.
		CTransaction Transaction(Database.get());

		if (!Transaction.isActive())
		{
			return false;
		}

		// Prepare the SQL statement.
		auto Statement = prepareStatement(Database.get(), "INSERT OR REPLACE INTO Settings (Key, Value) VALUES (?, ?);");

		if (!Statement)
		{
			return false;
		}

		// Save all supplied application settings.
		for (const auto& [Key, Value] : Settings)
		{
			// Bind the setting key and value.
			if (!bindText(Statement.get(), 1, Key) || !bindText(Statement.get(), 2, Value))
			{
				return false;
			}

			// Execute the SQL statement.
			if (sqlite3_step(Statement.get()) != SQLITE_DONE)
			{
				wxLogError("[Settings] Unable to save setting '%s': %s", Key, wxString::FromUTF8(sqlite3_errmsg(Database.get())));

				return false;
			}

			// Reset the SQL statement for the next setting.
			if (sqlite3_reset(Statement.get()) != SQLITE_OK)
			{
				wxLogError("[Settings] Unable to reset the SQL statement.");
				return false;
			}

			// Clear previously bound SQL parameters.
			if (sqlite3_clear_bindings(Statement.get()) != SQLITE_OK)
			{
				wxLogError("[Settings] Unable to clear SQL parameter bindings.");
				return false;
			}
		}

		// Finalize the SQL statement before committing the transaction.
		Statement.reset();

		// Commit all successfully saved settings.
		if (!Transaction.commit())
		{
			return false;
		}

		return true;
	}

	CSettingsManager::ESettingLoadResult CSettingsManager::loadSetting(const wxString& Key, wxString& Value) const
	{
		// Validate the setting key.
		if (Key.IsEmpty())
		{
			wxLogError("[Settings] An empty setting key cannot be loaded.");
			return ESettingLoadResult::Error;
		}

		// Open the application settings database.
		auto Database = openDatabase(m_DatabasePath);

		if (!Database)
		{
			return ESettingLoadResult::Error;
		}

		// Prepare the SQL statement.
		auto Statement = prepareStatement(Database.get(), "SELECT Value FROM Settings WHERE Key = ?;");

		if (!Statement)
		{
			return ESettingLoadResult::Error;
		}

		// Bind the setting key.
		if (!bindText(Statement.get(), 1, Key))
		{
			return ESettingLoadResult::Error;
		}

		// Execute the SQL statement.
		const int Result = sqlite3_step(Statement.get());

		// Check whether the requested setting exists.
		if (Result == SQLITE_DONE)
		{
			return ESettingLoadResult::NotFound;
		}

		// Verify that the setting was successfully retrieved.
		if (Result != SQLITE_ROW)
		{
			wxLogError("[Settings] Unable to load setting '%s': %s", Key, wxString::FromUTF8(sqlite3_errmsg(Database.get())));

			return ESettingLoadResult::Error;
		}

		// Read the setting value into a temporary string.
		wxString LoadedValue;

		if (!readText(Statement.get(), 0, LoadedValue))
		{
			return ESettingLoadResult::Error;
		}

		// Verify that the query has completed successfully.
		if (sqlite3_step(Statement.get()) != SQLITE_DONE)
		{
			wxLogError("[Settings] Unable to complete the setting query.");
			return ESettingLoadResult::Error;
		}

		// Update the output value after a successful load operation.
		Value = LoadedValue;

		return ESettingLoadResult::Success;
	}

	bool CSettingsManager::saveSetting(const wxString& Key, const wxString& Value) const
	{
		// Create a map containing the setting to be saved.
		TSettingsMap Settings;

		Settings.emplace(Key, Value);

		// Save the setting using the common settings persistence mechanism.
		return saveSettings(Settings);
	}

	const wxString& CSettingsManager::getDatabasePath() const
	{
		return m_DatabasePath;
	}
} // end namespace WinRuler
