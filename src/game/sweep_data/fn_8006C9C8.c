#include <dolphin/types.h>
#include "game/sweep_data/fn_8006C9C8.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"

extern TexturedRect lbl_8016BEB8[3];

/**
 * @note Address: 0x8006C9C8
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * A three-piece frame (left cap, 0x68-wide strip, right cap) placed one pixel
 * up and left of the truncated x/y in `b[0]`/`b[4]`. `a` is dead.
 */
void fn_8006C9C8(s32 a, f32 *b) {
    s32 y;
    s32 x;
    s32 right;

    x = (s32) b[0] - 1;
    y = (s32) b[4] - 1;

    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BEB8[0], 1, x, y);
    right = x + 0x80;
    DrawQuadAtCorners(&lbl_8016BEB8[1], 1, x + 0x18, y + 1, right, y + 0x37);
    DrawQuadOffsetXY(&lbl_8016BEB8[2], 1, right, y);
}
