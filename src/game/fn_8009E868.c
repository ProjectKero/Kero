#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/fn_8009D334.h"
#include "game/fn_800BC10C.h"
#include "game/fn_800BC618.h"

extern void fn_8009C40C(void *ctx, s32 code); /* no shared header exists project-wide for this one yet -
                                                * real 2-arg signature confirmed via this call site (r3 is
                                                * never reloaded between function entry and the `bl`, so it's
                                                * still the live `state` argument) - same call shape already
                                                * confirmed by the address-adjacent game/fn_8009E2E8.c. */
extern s32 fn_80099F2C(s32 a, s32 b, s32 c); /* no shared header exists project-wide for this one yet - same
                                               * call shape as game/fn_8009E2E8.c's own fn_80099F2C(0x1B3,
                                               * 0x154, 1) call (an "open/start something, cache the handle"
                                               * helper, per that file's own comment). */

/**
 * @note Address: 0x8009E868
 * @note Size: 0x104
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entry 8 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency).
 *
 * One-time init (guarded by the byte flag at `state->unk2`): calls
 * `fn_8009C40C(state, 0x11)`, opens/starts something via
 * `fn_80099F2C(0x1B3, 0x154, 0)` caching its handle into `state->unk14` -
 * the SAME `fn_8009C40C`/`fn_80099F2C` "open" pair the address-adjacent
 * game/fn_8009E2E8.c's own state-0 case already uses (different trailing
 * constants: 0x11 vs 2, and a 0 vs 1 3rd `fn_80099F2C` arg).
 *
 * Every tick: polls `fn_8009D334(state, 0)` (same family as
 * game/fn_8009ED88.c/game/fn_8009E03C.c/game/fn_8009E2E8.c) - result 3 also
 * sets `state->unk72` to 1; results 2/3/anything>=4/negative all set the
 * return value to 1, results 0/1 leave it at -1. If still -1, additionally
 * polls `fn_800BC10C(state->unk14, &result)`: a nonzero poll result with a
 * zero `result` sets the return value to 0xB, a nonzero `result` sets it to
 * 0 and clears `state->unk71`. Once the return value is no longer -1, sets
 * bit 0x4 on `state->unk10`'s own `+0x20` u16 field, closes the handle via
 * `fn_800BC618(state->unk14)`, and clears `state->unk14`.
 *
 * Matching: TRUE 100% (0 real word diffs). m2c's raw guess had 2 real bugs:
 * dropped `fn_8009C40C`'s leading `state` argument (same bug class
 * game/fn_8009E2E8.c's own comment already documents for this exact
 * function), and reconstructed the switch without explicit `case 0:`/
 * `case 1:` no-op arms - m2c's own `default: case 2:` catch-all would have
 * incorrectly set the return value to 1 for results 0/1 too, which retail's
 * real compare-chain does NOT do (confirmed via direct disasm: results 0/1
 * fall straight through to the `fn_800BC10C` poll below with the return
 * value still -1).
 */
s32 fn_8009E868(void *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;

    result = -1;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        fn_8009C40C(state, 0x11);
        *(s32 *) ((u8 *) state + 0x14) = fn_80099F2C(0x1B3, 0x154, 0);
        *(u8 *) ((u8 *) state + 2) = 1;
    }

    switch (fn_8009D334(state, 0)) {
    case 0:
    case 1:
        break;

    case 3:
        *(s16 *) ((u8 *) state + 0x72) = 1;
        /* fallthrough */
    default:
        result = 1;
        break;
    }

    if (result == -1 && fn_800BC10C(*(void **) ((u8 *) state + 0x14), &pollResult) != 0) {
        if (pollResult == 0) {
            result = 0xB;
        } else {
            result = 0;
            *(s8 *) ((u8 *) state + 0x71) = 0;
        }
    }

    if (result != -1) {
        void *rec = *(void **) ((u8 *) state + 0x10);
        *(u16 *) ((u8 *) rec + 0x20) |= 4;
        fn_800BC618(*(void **) ((u8 *) state + 0x14));
        *(s32 *) ((u8 *) state + 0x14) = 0;
    }

    return result;
}
