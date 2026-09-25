#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_80062300.h"
#include "game/SetChannelMtx.h"
#include "game/TevStageSetters.h"

extern Mtx44 lbl_80263D50; /* real Mtx44 - see game/DolphinRuntimeState.c
                             * (declared u8[0x40] there); game/
                             * fn_80062460.c's own function rebuilds it
                             * every frame. */
extern u8 lbl_8029A810[0x1420]; /* real shared render-state global - see
                                  * game/TevStageSetters.c/game/TevSlotPresets.c */

/**
 * @note Address: 0x80062300
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetChannelMtx(6, lbl_80263D50) (whatever that shared matrix
 * currently holds), marks bit 0 of the shared render-state global's
 * own `unk6EB` per-slot pending-copy bitmask (include/game/
 * RenderPipelineState.h's own documented field), and calls
 * SetTexCoordGenValue(0, 0x1e). Always returns 1. Was previously
 * unclaimed; no real caller found via static analysis. New dedicated
 * file - NOT address-contiguous with game/fn_80062460.c despite being
 * nearby: a real, still-unclaimed function (fn_80062350, size 0x110)
 * occupies the gap between them.
 */
s32 fn_80062300(void) {
    SetChannelMtx(6, lbl_80263D50);

    lbl_8029A810[0x6EB] |= 1;

    SetTexCoordGenValue(0, 0x1e);

    return 1;
}
