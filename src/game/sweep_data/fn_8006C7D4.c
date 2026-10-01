#include <dolphin/types.h>
#include "game/sweep_data/fn_8006C7D4.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"

extern TexturedRect lbl_8016BEE8[3];
extern TexturedRect lbl_8016BF38[2];

/**
 * @note Address: 0x8006C7D4
 * @note Size: 0xFC
 * @note Match: 100.00% (fuzzy)
 *
 * A three-piece frame (left cap, strip, right cap) with an icon on it: the
 * icon is the second picture unless the byte at a[0xB] is 1.
 */
void fn_8006C7D4(u8 *a, f32 *b) {
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];
    s32 right;

    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BEE8[0], 1, x, y);
    right = x + 0x78;
    DrawQuadAtCorners(&lbl_8016BEE8[1], 1, x + 0x18, y + 1, right, y + 0x2F);
    DrawQuadOffsetXY(&lbl_8016BEE8[2], 1, right, y);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016BF38[a[0xB] != 1], 1, x + 0x1C, y + 0xC);
}
