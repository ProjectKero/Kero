#include <dolphin/types.h>
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"


/**
 * @note Address: 0x8013331C
 * @note Size: 0x70
 * @note Match: 100.00% (fuzzy)
 *
 * Sets one TevSwapModeRecord (`g_renderState+0x1150`, stride 4 - see
 * game/DrawEngineFlush.c's own TevSwapModeRecord, consumed there by a real
 * `GXSetTevSwapModeTable(i, p->red, p->green, p->blue, p->alpha)` flush loop
 * over 4 slots), matches GXSetTevSwapModeTable(index, red, green, blue,
 * alpha)'s own argument shape exactly, dirtying pendingRenderFlags bit
 * `0x4000000 << index` (one of the 4 bits in the documented 0x3C000000 range)
 * only when a field actually changes. Called from game/thp/ThpDraw.c.
 */
void SetTevSwapModeTable(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    TevSwapModeRecord *p = &g_renderState.tevSwapTables[index];

    if (p->red != red || p->green != green || p->blue != blue || p->alpha != alpha) {
        p->red = (u8) red;
        p->green = (u8) green;
        p->blue = (u8) blue;
        p->alpha = (u8) alpha;
        g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEV_SWAP0 << index;
    }
}
