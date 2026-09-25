#include <dolphin/types.h>
#include "game/sweep_data/fn_8006CAF4.h"
#include "game/DrawQuad.h"

extern void MaybeSetTevPresetB(s32 flush);
extern void DrawQuadOffsetXY(TexturedRect *rect, s16 depth, s32 dx, s32 dy);
extern TexturedRect lbl_8016BE88[2];

/**
 * @note Address: 0x8006CAF4
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is dead (retail's own body overwrites r3 before ever reading it).
 * Calls MaybeSetTevPresetB(1), then draws both rects of
 * `lbl_8016BE88` (a 2-element array) via DrawQuadOffsetXY, each with
 * the same truncated (round-toward-zero) offsets read from `b[0]`/
 * `b[4]` (except the 2nd call's dy offset has 0x30 added). Was previously unclaimed; the pre-existing header stub's
 * `void(void)` signature was stale/wrong (fixed to its real 2-arg
 * shape here) - only stored as a function-pointer table entry (game/
 * sweep_data/sweep_data_8016A5F8.c's own table), so no other file
 * needed updating.
 */
void fn_8006CAF4(s32 a, f32 *b) {
    s32 dx = (s32) b[0];
    s32 dy = (s32) b[4];

    MaybeSetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BE88[0], 1, dx, dy);
    DrawQuadOffsetXY(&lbl_8016BE88[1], 1, dx, dy + 0x30);
}
