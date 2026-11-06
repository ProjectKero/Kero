#include <dolphin/types.h>
#include <stdio.h>
#include "game/FrontEnd.h"
#include "game/FormatLangSuffixedFilename.h"

/* The language-suffix table, defined in game/GameStates.c. */

/**
 * @note Address: 0x800056C0
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Builds a language-suffixed string into dst via sprintf(dst, fmt, suffix),
 * where suffix is one of "", "_en", "_sp", "_fr", "_ge", "_it" indexed by
 * GetLanguage.
 */
void FormatLangSuffixedFilename(char *dst, const char *fmt) {
    s32 lang;

    lang = GetLanguage();
    /* Retail keeps this compare (cmpwi/li), so it is in the source: most likely
     * a regional language remap whose two values are equal in the US build.
     * The PS2 build (0x10092c) folds it away. */
    if (lang == 1) {
        lang = 1;
    }
    sprintf(dst, fmt, g_langFileSuffixes[lang]);
}
