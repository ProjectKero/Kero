#include <dolphin/types.h>
#include "game/sweep_data/fn_8006C8D0.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"

extern TexturedRect lbl_8016BEE8[3];
extern TexturedRect lbl_8016BF18[2];

/**
 * @note Address: 0x8006C8D0
 * @note Size: 0xF8
 * @note Match: 100.00% (fuzzy)
 *
 * The same three-piece frame as fn_8006C7D4, with an icon that is the first
 * picture when the byte at a[0xB] is 0 and the second otherwise.
 */
void fn_8006C8D0(u8 *a, f32 *b) {
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];
    s32 right;

    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BEE8[0], 1, x, y);
    right = x + 0x78;
    DrawQuadAtCorners(&lbl_8016BEE8[1], 1, x + 0x18, y + 1, right, y + 0x2F);
    DrawQuadOffsetXY(&lbl_8016BEE8[2], 1, right, y);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BF18[a[0xB] != 0], 1, x + 0x1C, y + 0xC);
}
