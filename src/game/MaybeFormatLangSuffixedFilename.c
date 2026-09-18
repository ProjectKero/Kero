#include <dolphin/types.h>
#include "game/GetLanguage.h"

int sprintf(char *s, const char *format, ...);

/* Real global table, confirmed at .data:0x80164714 - see
 * game/sweep_data/sweep_data_80164714.c (independently re-derived via
 * decomp-toolkit's own relocation-confirmed reference object for the
 * unclaimed span this address used to sit in, matching this function's
 * own m2c-derived content exactly). Was a `static` local copy of this
 * file's own guess at the content with no confirmed address; now wired to
 * the one real global instead of duplicating it. */
extern char lbl_80164714[6][4];

/**
 * @note Address: 0x800056C0
 * @note Size: 0x64
 * @note Match: 100%
 *
 * True 100%. Builds a language-suffixed string into dst via sprintf(dst,
 * fmt, suffix), where suffix is one of "", "_en", "_sp", "_fr", "_ge", "_it"
 * indexed by GetLanguage() - except language 1 also maps to index 1
 * (a no-op clamp in source, but present in the real compiled code, so kept
 * here verbatim). GetLanguage's own `unused` parameter happens to be
 * called with whatever is still in r3 at that point (dst, untouched since
 * function entry) - not a real intentional argument, just incidental
 * register reuse; matches GetLanguage's documented "unused" parameter.
 * 2 callers found (0x8012E744, 0x8012EBF4), both still unclaimed.
 */
void MaybeFormatLangSuffixedFilename(char *dst, const char *fmt) {
    s32 lang;

    lang = GetLanguage((s32) dst);
    if (lang == 1) {
        lang = 1;
    }
    sprintf(dst, fmt, lbl_80164714[lang]);
}
