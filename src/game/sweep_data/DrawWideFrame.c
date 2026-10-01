#include <dolphin/types.h>
#include "game/sweep_data/DrawWideFrame.h"
#include "game/DrawQuad.h"
#include "game/UiFrameRects.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"

/**
 * @note Address: 0x8006C71C
 * @note Size: 0xB8
 * @note Match: 100.00% (fuzzy)
 *
 * A three-piece wide frame (top cap, a 0x170-wide strip, bottom cap) placed
 * from the truncated x/y in `b[0]`/`b[4]`. `a` is dead.
 */
void DrawWideFrame(s32 a, f32 *b) {
    s32 bottom;
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_wideFrameRects[0], 1, x, y);
    bottom = y + 0x38;
    DrawQuadAtCorners(&g_wideFrameRects[1], 1, x, y + 0x20, x + 0x170, bottom);
    DrawQuadOffsetXY(&g_wideFrameRects[2], 1, x, bottom);
}
