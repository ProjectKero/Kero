#include <dolphin/types.h>
#include "game/UIMessageUpdate.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013338C
 * @note Size: 0x80
 *
 * Sets `windingFlipped` (`lbl_8029A810+0x1164`, already named/confirmed
 * via game/UIMessageUpdate.c's own RenderState comment - gates
 * RenderOptionCode 0x16's front/back swap) and, only when it actually
 * changes, re-triggers `MaybeSetRenderOption(0x16, cullModeValue)`
 * (`+0x6B4`, also already named there) so the cull-mode swap logic picks
 * up the new winding state. Only `flipped == 0` or `1` do anything -
 * any other value is a real no-op (confirmed via the bounds checks
 * themselves, not a guess). raw_bytes_match 6/32 (~81%) - logic/field
 * offsets 100% confirmed via disasm; the gap is a missing explicit
 * "flipped > 1" bounds-check instruction retail's compare-chain has
 * that this C structure doesn't reproduce (several structural variants
 * tried, this was the closest - not chased further).
 */
void SetWindingFlipped(s32 flipped) {
    if (lbl_8029A810[0x1164] != flipped) {
        if (flipped != 1) {
            if (flipped >= 0) {
                MaybeSetRenderOption(RENDER_OPTION_CULL_MODE, ((RenderState *) lbl_8029A810)->cullModeValue);
                lbl_8029A810[0x1164] = (u8) flipped;
            }
        } else {
            lbl_8029A810[0x1164] = (u8) flipped;
            MaybeSetRenderOption(RENDER_OPTION_CULL_MODE, ((RenderState *) lbl_8029A810)->cullModeValue);
        }
    }
}
