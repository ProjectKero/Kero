#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8013338C
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the render state's windingFlipped byte (+0x1164) to 0 or 1 and,
 * when it changes, re-applies the cull mode via SetRenderOption so the
 * front/back swap takes effect. Any other value is ignored.
 */
void SetWindingFlipped(s32 flipped) {
    if (lbl_8029A810[0x1164] != flipped) {
        switch (flipped) {
        case 0:
            SetRenderOption(RENDER_OPTION_CULL_MODE, ((RenderState *) lbl_8029A810)->cullModeValue);
            lbl_8029A810[0x1164] = (u8) flipped;
            break;
        case 1:
            lbl_8029A810[0x1164] = (u8) flipped;
            SetRenderOption(RENDER_OPTION_CULL_MODE, ((RenderState *) lbl_8029A810)->cullModeValue);
            break;
        }
    }
}
