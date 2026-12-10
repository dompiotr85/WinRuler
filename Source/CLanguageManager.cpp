/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CLanguageManager.h"

#include <wx/dir.h>
#include <wx/filename.h>
#include <wx/log.h>

#include <sqlite3.h>

namespace WinRuler
{
	CLanguageManager::CLanguageManager(const wxString& LanguageDirectory) :
		m_LanguageDirectory(LanguageDirectory)
	{
		// Convert the language directory path to an absolute path.
		wxFileName Directory = wxFileName::DirName(m_LanguageDirectory);
		if (Directory.MakeAbsolute())
		{
			m_LanguageDirectory = Directory.GetPath();
#ifdef _DEBUG
			wxLogInfo("[DLE] Language directory is: %s", m_LanguageDirectory);
#endif
		}
		
		// Discover available language files.
		scanLanguageDirectory();
	}

	CLanguageManager::~CLanguageManager() = default;

	bool CLanguageManager::loadLanguage(const wxString& LocaleIdentifier)
	{
		// Validate the locale identifier format.
		if (!isLocaleIdentifierValid(LocaleIdentifier))
		{
			return false;
		}

		// Ignore the request if the specified language is already active.
		if (isLanguageLoaded() && m_CurrentLocaleIdentifier == LocaleIdentifier)
		{
			return true;
		}

		// Find the requested language file.
		const auto Language = m_AvailableLanguages.find(LocaleIdentifier);

		if (Language == m_AvailableLanguages.end())
		{
			return false;
		}

		// Ensure that the default language translations are available.
		if (!loadDefaultLanguage())
		{
			return false;
		}

		// Create a temporary translation map.
		TTranslationMap Translations;

		if (LocaleIdentifier == m_DefaultLocaleIdentifier)
		{
			// Reuse the cached default language translations.
			Translations = m_DefaultTranslations;
		}
		else
		{
			// Load translations from the requested language database.
			if (!readLanguageDatabase(Language->second.DatabasePath, LocaleIdentifier, Translations))
			{
				return false;
			}
		}

		// Activate the successfully loaded translations.
		m_Translations.swap(Translations);

		// Update the current locale identifier.
		m_CurrentLocaleIdentifier = LocaleIdentifier;

		return true;
	}

	wxString CLanguageManager::translate(const wxString& TranslateCode) const
	{
		// Search for the translation in the active language.
		const auto Translation = m_Translations.find(TranslateCode);

		if (Translation != m_Translations.end())
		{
			return Translation->second;
		}

		// Search for the translation in the default language.
		const auto DefaultTranslation = m_DefaultTranslations.find(TranslateCode);

		if (DefaultTranslation != m_DefaultTranslations.end())
		{
			return DefaultTranslation->second;
		}

		// Return the original translation code if no translation is available.
		return TranslateCode;
	}

	const wxString& CLanguageManager::getLanguageDirectory() const
	{
		return m_LanguageDirectory;
	}

	const wxString& CLanguageManager::getCurrentLocaleIdentifier() const
	{
		return m_CurrentLocaleIdentifier;
	}

	const wxString& CLanguageManager::getDefaultLocaleIdentifier() const
	{
		return m_DefaultLocaleIdentifier;
	}

	const CLanguageManager::TLanguageMap* CLanguageManager::getAvailableLanguages() const
	{
		return &m_AvailableLanguages;
	}

	const CLanguageManager::TTranslationMap* CLanguageManager::getTranslations() const
	{
		return &m_Translations;
	}

	const CLanguageManager::TTranslationMap* CLanguageManager::getDefaultTranslations() const
	{
		return &m_DefaultTranslations;
	}

	bool CLanguageManager::isLanguageAvailable(const wxString& LocaleIdentifier) const
	{
		return m_AvailableLanguages.find(LocaleIdentifier) != m_AvailableLanguages.end();
	}

	bool CLanguageManager::isLanguageLoaded() const
	{
		return !m_CurrentLocaleIdentifier.IsEmpty();
	}

	void CLanguageManager::scanLanguageDirectory()
	{
		// Clear previously discovered language files.
		m_AvailableLanguages.clear();

		// Check whether the language directory exists.
		if (!wxDir::Exists(m_LanguageDirectory))
		{
			wxLogWarning("[DLE] Language directory does not exist: %s", m_LanguageDirectory);

			return;
		}

		// Open the language directory.
		wxDir Directory(m_LanguageDirectory);

		if (!Directory.IsOpened())
		{
			wxLogWarning("[DLE] Failed to open the language directory: %s", m_LanguageDirectory);
			
			return;
		}

		wxString FileName;

		// Find the first SQLite language database.
		bool Found = Directory.GetFirst(&FileName, "*.db", wxDIR_FILES);

		while (Found)
		{
			// Construct the absolute language file path.
			wxFileName LanguageFile(m_LanguageDirectory, FileName);

			// Retrieve the locale identifier from the file name.
			const wxString LocaleIdentifier = LanguageFile.GetName();

			// Register files matching the supported naming convention.
			if (LanguageFile.GetExt() == "db" && isLocaleIdentifierValid(LocaleIdentifier))
			{
				SLanguageInfo LanguageInfo;

				// Read and validate language metadata.
				if (readLanguageInfo(LanguageFile.GetFullPath(), LocaleIdentifier, LanguageInfo))
				{
					m_AvailableLanguages.emplace(LocaleIdentifier, LanguageInfo);

#ifdef _DEBUG
					wxLogInfo("[DLE] Language file found: %s (%s)", LanguageInfo.DatabasePath, LanguageInfo.NativeLanguageName);
#endif
				}
			}

			// Find the next language database.
			Found = Directory.GetNext(&FileName);
		}
	}

	bool CLanguageManager::isLocaleIdentifierValid(const wxString& LocaleIdentifier) const
	{
		// Validate the locale identifier length.
		if (LocaleIdentifier.Length() != 5)
		{
			return false;
		}

		// Validate the language and country code separator.
		if (LocaleIdentifier[2] != '_')
		{
			return false;
		}

		// Validate the lowercase language code.
		for (size_t Index = 0; Index < 2; ++Index)
		{
			if (LocaleIdentifier[Index] < 'a' || LocaleIdentifier[Index] > 'z')
			{
				return false;
			}
		}

		// Validate the uppercase country code.
		for (size_t Index = 3; Index < 5; ++Index)
		{
			if (LocaleIdentifier[Index] < 'A' || LocaleIdentifier[Index] > 'Z')
			{
				return false;
			}
		}

		return true;
	}

	bool CLanguageManager::loadDefaultLanguage()
	{
		// Ignore the request if the default translations are already cached.
		if (!m_DefaultTranslations.empty())
		{
			return true;
		}

		// Find the default language file.
		const auto Language = m_AvailableLanguages.find(m_DefaultLocaleIdentifier);

		if (Language == m_AvailableLanguages.end())
		{
			wxLogError("[DLE] Default language file not found: %s.db", m_DefaultLocaleIdentifier);

			return false;
		}

		// Load the default translations into a temporary map.
		TTranslationMap Translations;

		if (!readLanguageDatabase(Language->second.DatabasePath, m_DefaultLocaleIdentifier, Translations))
		{
			return false;
		}

		// Cache the successfully loaded default translations.
		m_DefaultTranslations.swap(Translations);

		return true;
	}

	bool CLanguageManager::readLanguageInfo(const wxString& DatabasePath, const wxString& LocaleIdentifier, SLanguageInfo& LanguageInfo) const
	{
		sqlite3* pDatabase = nullptr;
		sqlite3_stmt* pStatement = nullptr;

		// Open the language database in read-only mode.
		int Result = sqlite3_open_v2(DatabasePath.utf8_str(), &pDatabase, SQLITE_OPEN_READONLY, nullptr);

		if (Result != SQLITE_OK)
		{
			wxLogWarning("[DLE] Failed to open the language database: %s", DatabasePath);

			sqlite3_close(pDatabase);

			return false;
		}

		// Prepare the language information query.
		const char* pQuery = "SELECT locale_identifier, language_name, native_language_name, author, version FROM language_info;";

		Result = sqlite3_prepare_v2(pDatabase, pQuery, -1, &pStatement, nullptr);

		if (Result != SQLITE_OK)
		{
			wxLogWarning("[DLE] Invalid language information table: %s", DatabasePath);

			sqlite3_finalize(pStatement);
			sqlite3_close(pDatabase);

			return false;
		}

		// Create temporary language information.
		SLanguageInfo Info;

		bool ValidLanguage = false;

		// Retrieve the language information record.
		Result = sqlite3_step(pStatement);

		if (Result == SQLITE_ROW)
		{
			const unsigned char* pLocaleIdentifier = sqlite3_column_text(pStatement, 0);
			const unsigned char* pLanguageName = sqlite3_column_text(pStatement, 1);
			const unsigned char* pNativeLanguageName = sqlite3_column_text(pStatement, 2);
			const unsigned char* pAuthor = sqlite3_column_text(pStatement, 3);

			// Validate required language information fields.
			if (pLocaleIdentifier != nullptr &&
				pLanguageName != nullptr &&
				pNativeLanguageName != nullptr &&
				sqlite3_column_type(pStatement, 4) == SQLITE_INTEGER)
			{
				const wxString DatabaseLocaleIdentifier = wxString::FromUTF8(reinterpret_cast<const char*>(pLocaleIdentifier));

				Info.DatabasePath = DatabasePath;
				Info.LanguageName = wxString::FromUTF8(reinterpret_cast<const char*>(pLanguageName));
				Info.NativeLanguageName = wxString::FromUTF8(reinterpret_cast<const char*>(pNativeLanguageName));
				Info.Version = sqlite3_column_int(pStatement, 4);

				// Retrieve the optional author field.
				if (pAuthor != nullptr)
				{
					Info.Author = wxString::FromUTF8(reinterpret_cast<const char*>(pAuthor));
				}

				// Validate language metadata.
				ValidLanguage =
					DatabaseLocaleIdentifier == LocaleIdentifier &&
					!Info.LanguageName.IsEmpty() &&
					!Info.NativeLanguageName.IsEmpty() &&
					Info.Version > 0;

				// Ensure that the language information table contains exactly one record.
				if (ValidLanguage)
				{
					ValidLanguage = sqlite3_step(pStatement) == SQLITE_DONE;
				}
			}
		}

		// Release SQLite resources.
		sqlite3_finalize(pStatement);
		sqlite3_close(pDatabase);

		// Reject invalid language information.
		if (!ValidLanguage)
		{
			wxLogWarning("[DLE] Invalid language information: %s", DatabasePath);

			return false;
		}

		// Return the successfully loaded language information.
		LanguageInfo = Info;

		return true;
	}

	bool CLanguageManager::readLanguageDatabase(const wxString& DatabasePath, const wxString& LocaleIdentifier, TTranslationMap& Translations) const
	{
		sqlite3* pDatabase = nullptr;
		sqlite3_stmt* pStatement = nullptr;

#ifdef _DEBUG
		wxLogInfo("[DLE] Reading language database: %s", DatabasePath);
#endif

		// Open the language database in read-only mode.
		int Result = sqlite3_open_v2(DatabasePath.utf8_str(), &pDatabase, SQLITE_OPEN_READONLY, nullptr);

		if (Result != SQLITE_OK)
		{
			wxLogError("[DLE] Failed to open the language database: %s", DatabasePath);

			sqlite3_close(pDatabase);

			return false;
		}

		// Validate the locale identifier stored in the language database.
		const char* pLanguageInfoQuery = "SELECT locale_identifier FROM language_info;";

		Result = sqlite3_prepare_v2(pDatabase, pLanguageInfoQuery, -1, &pStatement, nullptr);

		if (Result != SQLITE_OK)
		{
			wxLogError("[DLE] Invalid language information table: %s", DatabasePath);

			sqlite3_finalize(pStatement);
			sqlite3_close(pDatabase);

			return false;
		}

		Result = sqlite3_step(pStatement);

		bool ValidLanguage = false;

		if (Result == SQLITE_ROW)
		{
			const unsigned char* pLocaleIdentifier = sqlite3_column_text(pStatement, 0);

			if (pLocaleIdentifier != nullptr)
			{
				const wxString DatabaseLocaleIdentifier = wxString::FromUTF8(reinterpret_cast<const char*>(pLocaleIdentifier));

				// Check whether the database locale matches the file name.
				ValidLanguage = DatabaseLocaleIdentifier == LocaleIdentifier;

				// Ensure that the language information table contains exactly one record.
				if (ValidLanguage)
				{
					ValidLanguage = sqlite3_step(pStatement) == SQLITE_DONE;
				}
			}
		}

		sqlite3_finalize(pStatement);
		pStatement = nullptr;

		if (!ValidLanguage)
		{
			wxLogError("[DLE] Invalid language locale identifier: %s", DatabasePath);

			sqlite3_close(pDatabase);

			return false;
		}

		// Prepare the translation query.
		const char* pTranslationsQuery = "SELECT translate_code, translation FROM translations;";

		Result = sqlite3_prepare_v2(pDatabase, pTranslationsQuery, -1, &pStatement, nullptr);

		if (Result != SQLITE_OK)
		{
			wxLogError("[DLE] Invalid translations table: %s", DatabasePath);

			sqlite3_finalize(pStatement);
			sqlite3_close(pDatabase);

			return false;
		}

		// Create a temporary translation map.
		TTranslationMap LoadedTranslations;

		bool ValidTranslations = true;

		// Validate the number of columns returned by the query.
		if (sqlite3_column_count(pStatement) != 2)
		{
			wxLogError("[DLE] Invalid translation query column count: %s", DatabasePath);

			ValidTranslations = false;
		}

		// Read all translation records.
		while (ValidTranslations)
		{
			// Retrieve the next database record.
			Result = sqlite3_step(pStatement);

			// Check whether the query has been completed.
			if (Result == SQLITE_DONE)
			{
				break;
			}

			// Validate the SQLite execution result.
			if (Result != SQLITE_ROW)
			{
				wxLogError("[DLE] Failed to read a translation record: %s", wxString::FromUTF8(sqlite3_errmsg(pDatabase)));

				ValidTranslations = false;
				break;
			}

			// Validate the number of available columns.
			if (sqlite3_data_count(pStatement) != 2)
			{
				wxLogError("[DLE] Invalid translation record column count: %s", DatabasePath);

				ValidTranslations = false;
				break;
			}

			// Retrieve the translation code and its corresponding value.
			const unsigned char* pTranslateCode = sqlite3_column_text(pStatement, 0);
			const unsigned char* pTranslation = sqlite3_column_text(pStatement, 1);

			// Validate the translation record.
			if (pTranslateCode == nullptr || pTranslation == nullptr)
			{
				wxLogError("[DLE] Invalid translation record: %s", DatabasePath);

				ValidTranslations = false;
				break;
			}

			// Convert UTF-8 strings to wxString objects.
			const wxString TranslateCode = wxString::FromUTF8(reinterpret_cast<const char*>(pTranslateCode));
			const wxString Translation = wxString::FromUTF8(reinterpret_cast<const char*>(pTranslation));

			// Reject empty translation codes.
			if (TranslateCode.IsEmpty())
			{
				wxLogError("[DLE] Empty translation code: %s", DatabasePath);

				ValidTranslations = false;
				break;
			}

			// Insert the translation into the temporary map.
			if (!LoadedTranslations.emplace(TranslateCode, Translation).second)
			{
				wxLogError("[DLE] Duplicate translation code: %s", TranslateCode);

				ValidTranslations = false;
				break;
			}
		}

		// Verify that all translation records were successfully read.
		if (Result != SQLITE_DONE)
		{
			ValidTranslations = false;
		}

		// Finalize the prepared statement.
		sqlite3_finalize(pStatement);

		// Close the language database connection.
		sqlite3_close(pDatabase);

		// Reject invalid or empty translation databases.
		if (!ValidTranslations || LoadedTranslations.empty())
		{
			wxLogError("[DLE] Failed to load language translations: %s", DatabasePath);

			return false;
		}

		// Return the successfully loaded translations.
		Translations.swap(LoadedTranslations);

		return true;
	}
} // end namespace WinRuler
