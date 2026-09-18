#include <dolphin/types.h>
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013331C
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Sets one TevSwapModeRecord (`lbl_8029A810+0x1150`, stride 4 - see
 * game/DrawEngineFlush.c's own TevSwapModeRecord, consumed there by a
 * real `GXSetTevSwapModeTable(i, p->red, p->green, p->blue, p->alpha)`
 * flush loop over 4 slots), matches GXSetTevSwapModeTable(index, red,
 * green, blue, alpha)'s own argument shape exactly, dirtying
 * pendingRenderFlags bit `0x4000000 << index` (one of the 4 bits in
 * the documented 0x3C000000 range) only when a field actually
 * changes. TRUE 100%, confirmed via raw_bytes_match. Called from
 * game/TevSlotPresets.c.
 */
/* Folding the +0x1150 offset into `p`'s own declaration (rather than
 * indexing a base pointer as `base[0x1150]`) is what makes MWCC emit
 * retail's `lbzu` (load-with-update) addressing here: with the offset
 * baked into one pointer value used for every access, the first load
 * folds the whole address into the load instruction and the rest
 * become small offsets off that same register. */
void SetTevSwapModeTable(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    u8 *p = lbl_8029A810 + index * 4 + 0x1150;

    if (*p != red || p[1] != green || p[2] != blue || p[3] != alpha) {
        p[0] = (u8) red;
        p[1] = (u8) green;
        p[2] = (u8) blue;
        p[3] = (u8) alpha;
        ((RenderState *) lbl_8029A810)->pendingRenderFlags |= 0x4000000 << index;
    }
}
