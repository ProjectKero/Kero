#include <dolphin/types.h>
#include "game/GetLanguage.h"
#include "game/DrawText.h"
#include "game/BindTextRenderState.h"
#include "game/DrawFormattedLevelMessage.h"

/* Matches the real definition (src/MSL/printf.c: int(const char *s, const
 * char *format, ...)) more precisely than the shared SDK header
 * (include/dolphin/stl.h: int(char*, char*, ...), non-const) - kept
 * local rather than switching to the weaker-typed header. */
extern s32 sprintf(char *dst, const char *fmt, ...);
extern void *lbl_8016A0A0[18]; /* 6 languages x 3 fields (sprintf format, line-1 text, optional line-2 text) - see game/sweep_data/sweep_data_801696EC.c */
extern s32 lbl_8029BCC0[2]; /* real type/meaning unconfirmed - a small per-`b` (0/1) sprintf argument table */
extern f32 lbl_8029C9AC; /* DrawText scale, shared with many other draw call sites */
extern f32 lbl_8029C9E4; /* DrawText centerX, shared */
extern f32 lbl_8029C9E8; /* line-1 y */
extern f32 lbl_8029C9EC; /* line-2 y */
extern f32 lbl_8029C9F0; /* line-3 y */

/**
 * @note Address: 0x8000D988
 * @note Size: 0xE4
 * @note Match: 85.18%
 *
 * Called once per frame from `UpdateLevelState` as `DrawFormattedLevelMessage(ctx[
 * 0x861B], (s8) ctx[0x861A])`. A no-op unless `b >= 0`. Formats a
 * message string via `sprintf` using the current language's format
 * string (`lbl_8016A0A0[lang*3+0]`) and `lbl_8029BCC0[b]`, draws it,
 * then draws the current language's fixed line-1/line-2 text
 * (`lbl_8016A0A0[lang*3+1]`/`[lang*3+2]`) - the line-2 draw is skipped
 * when that language's own line-2 string is empty (first byte 0). The
 * 2nd `DrawText` arg (`0xF2F264FF`, an integer packed-color value, same
 * at all 3 call sites) is loaded into a GPR, not an FPU register -
 * confirmed via disasm that `DrawText`'s real signature has a plain
 * `s32 colorArg` 2nd parameter, not a float.
 */
void DrawFormattedLevelMessage(u8 a, s8 b) {
    char buf[0x100];
    s32 lang;

    if (b < 0) {
        return;
    }

    lang = MaybeGetLanguage(a);
    MaybeBindTextRenderState();

    sprintf(buf, (char *) lbl_8016A0A0[lang * 3 + 0], lbl_8029BCC0[b]);
    DrawText((u8 *) buf, 0xF2F264FF, NULL, lbl_8029C9AC, lbl_8029C9E4, lbl_8029C9E8);
    DrawText((u8 *) lbl_8016A0A0[lang * 3 + 1], 0xF2F264FF, NULL, lbl_8029C9AC, lbl_8029C9E4, lbl_8029C9EC);
    if (*(s8 *) lbl_8016A0A0[lang * 3 + 2] != 0) {
        DrawText((u8 *) lbl_8016A0A0[lang * 3 + 2], 0xF2F264FF, NULL, lbl_8029C9AC, lbl_8029C9E4, lbl_8029C9F0);
    }
}
