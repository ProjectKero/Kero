#include <dolphin/types.h>
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/TextureCacheEntry.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/GetIndirectArrayField0x8.h"
#include "game/fn_800B9AEC.h"
#include "game/GameStates_3.h"
#include "game/SharedConstants.h"

/* game/FlushActorMarkerQueue.c's own/* GetStride0xCArrayElementAddress */
/* game/GetIndirectArrayField0x8.c's own extern */

/**
 * @note Address: 0x8000DA6C
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from `UpdateLevelState` (with the message
 * pending-flag byte and value from `ctx[0x861A]`, plus a computed 3rd
 * arg - `b`/`c` are both dead here, real retail never reads them).
 * Lazily kicks a resource load (`fn_800B9B10(8)` -> `LoadTextureCacheEntry`) the
 * first time `fn_800B9AEC(8)` reports not-yet-loaded, then always sets
 * up a fixed TEV/texture render state and draws the `a`'th
 * `lbl_801662F8` rect via `DrawFloatUvRectQuad`.
 *
 * `BindTextTexture`'s argument is `GetIndirectArrayField0x8(8)`'s
 * OWN return value (real retail never sets up a fresh `r3` between the
 * 2 calls, letting the first call's return value fall straight through
 * as the second's argument) - not 2 independent calls, confirmed via
 * disasm.
 */
void DrawIndexedLevelBox(u32 a, s8 b, u8 c) {
    if (fn_800B9AEC(8) == 0) {
        LoadTextureCacheEntry(fn_800B9B10(8), 1, 0x430);
    }

    BindTextTexture(GetIndirectArrayField0x8(8));
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 4, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();

    DrawFloatUvRectQuad(&lbl_801662F8[a], lbl_8029C9AC);
}
