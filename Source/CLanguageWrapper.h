/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#ifndef _CLANGUAGEWRAPPER_H_
#define _CLANGUAGEWRAPPER_H_

#include <wx/string.h>

namespace WinRuler
{
    // Forward declaration.
    class CLanguageManager;

    /**
     * Provides access to the WinRuler Dynamic Localization Engine [DLE].
     *
     * This class acts as a lightweight localization wrapper that allows derived classes to retrieve translations from a shared language manager.
     * The wrapper does not own the language manager or store translations. The language manager must remain valid throughout the wrapper's lifetime.
     */
    class CLanguageWrapper
    {
    protected:
        /**
         * Initializes the language wrapper.
         *
         * \param LanguageMgr   Reference to the shared language manager.
         */
        explicit CLanguageWrapper(const CLanguageManager& LanguageMgr);

        /**
         * Destroys the language wrapper.
         */
        ~CLanguageWrapper() = default;

        /**
         * Retrieves a translation for the specified translation code.
         *
         * \param TranslateCode     Unique translation code.
         * 
         * \return  Returns translated text or the translation code if no translation is available.
         */
        wxString translate(const wxString& TranslateCode) const;

        /**
         * Returns const reference to Language Manager class.
         * 
         * \return  Returns const reference to Language Manager class.
         */
        const CLanguageManager& getLanguageManager() const;
    private:
        //! Non-owning reference to the shared language manager.
        const CLanguageManager& m_LanguageMgr;
    };
} // end namespace WinRuler

#endif // _CLANGUAGEWRAPPER_H_
