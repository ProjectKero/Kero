#include <dolphin/types.h>
#include "game/sweep_data/DrawSmallFrame.h"
#include "game/DrawQuad.h"
#include "game/UiFrameRects.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"

/**
 * @note Address: 0x8006C9C8
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * A three-piece frame (left cap, 0x68-wide strip, right cap) placed one pixel
 * up and left of the truncated x/y in `b[0]`/`b[4]`. `a` is dead.
 */
void DrawSmallFrame(s32 a, f32 *b) {
    s32 y;
    s32 x;
    s32 right;

    x = (s32) b[0] - 1;
    y = (s32) b[4] - 1;

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_smallFrameRects[0], 1, x, y);
    right = x + 0x80;
    DrawQuadAtCorners(&g_smallFrameRects[1], 1, x + 0x18, y + 1, right, y + 0x37);
    DrawQuadOffsetXY(&g_smallFrameRects[2], 1, right, y);
}
