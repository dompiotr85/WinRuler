/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CLANGUAGEMANAGER_H_
#define _CLANGUAGEMANAGER_H_

#include <wx/string.h>

#include <map>

namespace WinRuler
{
	/**
	 * CLanguageManager class implementation.
	 * 
	 * Core component of the WinRuler Dynamic Localization Engine (DLE). Provides automatic language discovery, SQLite-based translation loading,
	 * in-memory translation caching, runtime language switching and default language fallback.
	 * 
	 */
	class CLanguageManager
	{
	public:
        /**
         * Contains metadata and the absolute database path of a discovered language.
         */
        struct SLanguageInfo
        {
            //! Absolute path to the language database.
            wxString DatabasePath;

            //! English name of the language.
            wxString LanguageName;

            //! Native name of the language.
            wxString NativeLanguageName;

            //! Author of the language translation.
            wxString Author;

            //! Version of the language translation.
            int Version = 1;
        };

        //! Map containing locale identifiers and their corresponding language information.
        using TLanguageMap = std::map<wxString, SLanguageInfo>;

		//! Map containing translation codes and their corresponding translations.
		using TTranslationMap = std::map<wxString, wxString>;

		/**
		 * Constructor.
		 * 
		 * Scans the specified directory for available language files and validates their language metadata.
		 * 
		 * \param LanguageDirectory		Reference to the language directory path.
		 */
		explicit CLanguageManager(const wxString& LanguageDirectory);

		/**
		 * Default destructor.
		 * 
		 * Releases all resources allocated by the language manager.
		 */
		~CLanguageManager();

        /**
         * Loads the specified language into memory.
         *
         * Language databases are opened in read-only mode. Previously loaded translations are replaced only after the requested language has been
         * successfully loaded.
         *
         * If the requested language is already active, the loading operation is ignored and the method returns true.
         *
         * \param LocaleIdentifier  Reference to the locale identifier.
         *
         * \return  Returns true if the language was successfully loaded or is already active; otherwise, false.
         */
        bool loadLanguage(const wxString& LocaleIdentifier);

        /**
         * Returns the translation associated with the specified translation code.
         *
         * If the translation is not available in the active language, the method attempts to retrieve it from the default language.
         *
         * If the translation is unavailable in both languages, the original translation code is returned.
         *
         * \param TranslateCode     Reference to the translation code.
         *
         * \return  Returns translated string or the original translation code.
         */
        wxString translate(const wxString& TranslateCode) const;

        /**
         * Returns the absolute path to the language directory.
         *
         * \return  Returns constant reference to the language directory path.
         */
        const wxString& getLanguageDirectory() const;

        /**
         * Returns the locale identifier of the currently loaded language.
         *
         * \return  Returns constant reference to the current locale identifier.
         */
        const wxString& getCurrentLocaleIdentifier() const;

        /**
         * Returns the locale identifier of the default language.
         *
         * \return  Returns constant reference to the default locale identifier.
         */
        const wxString& getDefaultLocaleIdentifier() const;

        /**
         * Returns the map of discovered languages and their metadata.
         *
         * \return  Returns constant pointer to the available language map.
         */
        const TLanguageMap* getAvailableLanguages() const;

        /**
         * Returns the map of currently loaded translations.
         *
         * \return  Returns constant pointer to the active translation map.
         */
        const TTranslationMap* getTranslations() const;

        /**
         * Returns the map of default language translations.
         *
         * \return  Returns constant pointer to the default translation map.
         */
        const TTranslationMap* getDefaultTranslations() const;

        /**
         * Checks whether the specified language has been discovered and its metadata has been validated.
         *
         * This method checks the available language map without opening or validating the corresponding SQLite database.
         *
         * \param LocaleIdentifier  Reference to the locale identifier.
         *
         * \return  Returns true if the language is available; otherwise, false.
         */
        bool isLanguageAvailable(const wxString& LocaleIdentifier) const;

        /**
         * Checks whether a language has been successfully loaded.
         *
         * \return  Returns true if a language is currently loaded; otherwise, false.
         */
        bool isLanguageLoaded() const;
    private:
        /**
         * Discovers language databases matching the ll_CC.db naming convention and validates their metadata before registration.
         *
         * Only files matching the ll_CC.db naming convention are registered. Database contents are not opened or validated during this operation.
         */
        void scanLanguageDirectory();

        /**
         * Checks whether the specified locale identifier matches the supported ll_CC naming convention.
         *
         * \param LocaleIdentifier  Reference to the locale identifier.
         *
         * \return  Returns true if the locale identifier format is valid; otherwise, false.
         */
        bool isLocaleIdentifierValid(const wxString& LocaleIdentifier) const;

        /**
         * Loads the default language translations into memory.
         *
         * \return  Returns true if the default language was successfully loaded; otherwise, false.
         */
        bool loadDefaultLanguage();

        /**
         * Reads and validates metadata from the specified language database.
         *
         * The database is opened in read-only mode and closed immediately after the language information has been retrieved.
         *
         * \param DatabasePath      Reference to the language database path.
         * \param LocaleIdentifier  Reference to the expected locale identifier.
         * \param LanguageInfo      Reference to the destination language information.
         *
         * \return  Returns true if the language information was successfully read and validated; otherwise, false.
         */
        bool readLanguageInfo(const wxString& DatabasePath, const wxString& LocaleIdentifier, SLanguageInfo& LanguageInfo) const;

        /**
         * Reads translations from the specified SQLite language database.
         *
         * The database is opened in read-only mode and closed immediately after the loading operation has been completed.
         *
         * \param DatabasePath      Reference to the language database path.
         * \param LocaleIdentifier  Reference to the expected locale identifier.
         * \param Translations      Reference to the destination translation map.
         *
         * \return  Returns true if the database was successfully read and validated; otherwise, false.
         */
        bool readLanguageDatabase(const wxString& DatabasePath, const wxString& LocaleIdentifier, TTranslationMap& Translations) const;
    private:
        //! Absolute path to the language directory.
        wxString m_LanguageDirectory;

        //! Locale identifier of the currently loaded language.
        wxString m_CurrentLocaleIdentifier;

        //! Locale identifier of the default language.
        const wxString m_DefaultLocaleIdentifier = "en_US";

        //! Map containing all discovered languages and their metadata.
        TLanguageMap m_AvailableLanguages;

        //! Map containing translations of the currently loaded language.
        TTranslationMap m_Translations;

        //! Map containing translations of the default language.
        TTranslationMap m_DefaultTranslations;
	};
} // end namespace WinRuler

#endif // _CLANGUAGEMANAGER_H_
