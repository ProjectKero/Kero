#include <dolphin/types.h>
#include "game/sweep_data/fn_8006C580.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"

extern TexturedRect lbl_8016BFA8[6];

/**
 * @note Address: 0x8006C580
 * @note Size: 0x10C
 * @note Match: 100.00% (fuzzy)
 *
 * A six-piece frame (a 200-wide left half, a 32-wide right cap): left cap,
 * body strip, bottom-left corner, top of the right half, its strip and its
 * bottom corner, all placed from the truncated x/y in `b[0]`/`b[4]`. `a` is dead.
 */
void fn_8006C580(s32 a, f32 *b) {
    s32 bottom;
    s32 mid;
    s32 shelf;
    s32 x;
    s32 y;

    x = (s32) b[0];
    y = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BFA8[0], 1, x, y);
    shelf = y + 0x20;
    /* mid and bottom are first assigned inside the call, which is where retail
     * computes them (after the next quad address is formed). */
    DrawQuadAtCorners(&lbl_8016BFA8[1], 1, x, shelf, mid = x + 0xC8, bottom = y + 0x38);
    DrawQuadOffsetXY(&lbl_8016BFA8[2], 1, x, bottom);
    DrawQuadOffsetXY(&lbl_8016BFA8[3], 1, mid, y);
    DrawQuadAtCorners(&lbl_8016BFA8[4], 1, mid, shelf, x + 0xE8, bottom);
    DrawQuadOffsetXY(&lbl_8016BFA8[5], 1, mid, bottom);
}
