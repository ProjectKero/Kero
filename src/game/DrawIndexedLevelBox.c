#include <dolphin/types.h>
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/fn_8012D7E0.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/GetIndirectArrayField0x8.h"
#include "game/fn_800B9AEC.h"

/* game/MaybeFlushActorMarkerQueue.c's own/* GetStride0xCArrayElementAddress */
/* game/GetIndirectArrayField0x8.c's own extern */
extern u8 lbl_801662F8[0x108]; /* array of 0x18-byte "box" records, same stride fn_8000E3A4.c's own DrawFloatUvRectQuad call sites use */
extern f32 lbl_8029C9AC;

/**
 * @note Address: 0x8000DA6C
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from `UpdateLevelState` (with the message
 * pending-flag byte and value from `ctx[0x861A]`, plus a computed 3rd
 * arg - `b`/`c` are both dead here, real retail never reads them).
 * Lazily kicks a resource load (`fn_800B9B10(8)` -> `fn_8012D7E0`) the
 * first time `fn_800B9AEC(8)` reports not-yet-loaded, then always sets
 * up a fixed TEV/texture render state and draws the `a`'th
 * `lbl_801662F8` box (stride `0x18`) via `DrawFloatUvRectQuad`.
 *
 * `BindTextTexture`'s argument is `GetIndirectArrayField0x8(8)`'s
 * OWN return value (real retail never sets up a fresh `r3` between the
 * 2 calls, letting the first call's return value fall straight through
 * as the second's argument) - not 2 independent calls, confirmed via
 * disasm.
 */
void DrawIndexedLevelBox(u32 a, s8 b, u8 c) {
    if (fn_800B9AEC(8) == 0) {
        fn_8012D7E0((void *) fn_800B9B10(8), 1, 0x430);
    }

    BindTextTexture(GetIndirectArrayField0x8(8));
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    DrawFloatUvRectQuad(lbl_801662F8 + a * 0x18, lbl_8029C9AC);
}
