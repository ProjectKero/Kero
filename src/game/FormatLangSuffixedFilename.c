#include <dolphin/types.h>
#include <stdio.h>
#include "game/FrontEnd.h"
#include "game/FormatLangSuffixedFilename.h"

/* The language-suffix table at .data:0x80164714, defined in game/GameStates.c. */
extern char g_langFileSuffixes[6][4];

/**
 * @note Address: 0x800056C0
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Builds a language-suffixed string into dst via sprintf(dst, fmt, suffix),
 * where suffix is one of "", "_en", "_sp", "_fr", "_ge", "_it" indexed by
 * GetLanguage - except language 1 also maps to index 1 (a no-op clamp in
 * source, but present in the real compiled code, so kept here verbatim).
 * 2 callers found (0x8012E744,
 * 0x8012EBF4), both still unclaimed.
 */
void FormatLangSuffixedFilename(char *dst, const char *fmt) {
    s32 lang;

    lang = GetLanguage();
    if (lang == 1) {
        lang = 1;
    }
    sprintf(dst, fmt, g_langFileSuffixes[lang]);
}
