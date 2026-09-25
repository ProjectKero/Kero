#include <dolphin/types.h>
#include "game/sweep_data/fn_8006C68C.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"

extern TexturedRect lbl_8016BF88[2];

/**
 * @note Address: 0x8006C68C
 * @note Size: 0x90
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-shape twin of game/sweep_data/fn_8006C4F0.c's own fn_8006C4F0:
 * `a` is dead. Calls MaybeSetTevPresetB(1), then draws
 * `lbl_8016BF88[0]` via DrawQuadAtCorners with corners offset from the
 * truncated (round-toward-zero) x/y read from `b[0]`/`b[4]`
 * (x+0x12,y+0xc,x+0x157,y+0x44), then draws `lbl_8016BF88[1]` via
 * DrawQuadOffsetXY using the same x/y unmodified. Was previously
 * unclaimed; the pre-existing header stub's `void(void)` signature was
 * stale/wrong (fixed to its real 2-arg shape here) - only stored as a
 * function-pointer table entry (game/sweep_data/sweep_data_8016A5F8.c's
 * own table), so no other file needed updating.
 */
void fn_8006C68C(s32 a, f32 *b) {
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];

    MaybeSetTevPresetB(1);
    DrawQuadAtCorners(&lbl_8016BF88[0], 1, x + 0x12, y + 0xc, x + 0x157, y + 0x44);
    DrawQuadOffsetXY(&lbl_8016BF88[1], 1, x, y);
}
