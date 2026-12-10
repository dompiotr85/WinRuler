/**
 * Copyright © 2024-2026 Piotr Domanski
 * Licensed under the MIT license.
 **/

#include "CLanguageWrapper.h"
#include "CLanguageManager.h"

namespace WinRuler
{
    CLanguageWrapper::CLanguageWrapper(const CLanguageManager& LanguageMgr) :
        m_LanguageMgr(LanguageMgr)
    {
        // No code.
    }

    wxString CLanguageWrapper::translate(const wxString& TranslateCode) const
    {
        return m_LanguageMgr.translate(TranslateCode);
    }

    const CLanguageManager& CLanguageWrapper::getLanguageManager() const
    {
        return m_LanguageMgr;
    }
} // end namespace WinRuler
