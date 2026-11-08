#include <dolphin/types.h>
#include <stdio.h>
#include "game/FormatLangSuffixedFilename.h"
#include "game/GameSettings.h"

/* The language-suffix table, defined in game/GameStates.c. */

/**
 * @note Address: 0x800056C0
 * @note Size: 0x64
 *
 * Builds a language-suffixed string into dst via sprintf(dst, fmt, suffix),
 * where suffix is one of "", "_en", "_sp", "_fr", "_ge", "_it" indexed by
 * GetLanguage.
 */
void FormatLangSuffixedFilename(char *dst, const char *fmt) {
    s32 lang;

    lang = GetLanguage();
    /* Most likely a regional language remap whose two values are equal in
     * the US build. */
    if (lang == 1) {
        lang = 1;
    }
    sprintf(dst, fmt, g_langFileSuffixes[lang]);
}
