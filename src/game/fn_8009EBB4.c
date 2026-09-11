#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/MaybeGetConfigField0x30.h"

extern void fn_800AEFDC(s32 a, void *b); /* no shared header exists project-wide for this one yet - real
                                           * role not confirmed, always called with a constant 0 and a
                                           * pointer to state+0x520, same shape as the sibling call in
                                           * src/game/sweep/sweep_8009CCE8.c's own fn_8009CCE8 */
s32 MaybeGetConfigField0x38(void);
s32 MaybeGetConfigFieldRatio0x34Over0x3C(void); /* real return type is u32 (include/game/GetConfigFields0x38To0x64.h),
                                                  * but THIS call site's own `>= 4` comparison needs a signed
                                                  * cmpwi to match retail - same per-call-site divergence
                                                  * src/game/sweep/sweep_8009CCE8.c's own fn_8009CCE8 already
                                                  * documents, kept local instead of using the shared header. */
s32 MaybeGetConfigField0x64(void);

/**
 * @note Address: 0x8009EBB4
 * @note Size: 0xDC
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entry 6 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->unk0`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency). One-time init (guarded by the
 * byte flag at `state->unk2`) calls `fn_800AEFDC(0, state+0x520)`, then every
 * tick dispatches on `MaybeGetConfigField0x30()`'s result to pick the next
 * sub-state (`state->unk72`) and a return status code - the SAME shape as
 * `src/game/sweep/sweep_8009CCE8.c`'s own `fn_8009CCE8` (an unrelated entry
 * of a different 13-entry table at .data:0x8016F000), confirming this is a
 * shared "config-driven sub-state" pattern reused across multiple dispatch
 * tables in this game, not something specific to Save-screen state.
 *
 * Matching: TRUE 100% (0 real word diffs).
 */
s32 fn_8009EBB4(void *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 cfg64;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        fn_800AEFDC(0, (u8 *) state + 0x520);
        *(u8 *) ((u8 *) state + 2) = 1;
    }

    result = MaybeGetConfigField0x30();
    switch (result) {
    case -3:
        *(s16 *) ((u8 *) state + 0x72) = 1;
    default:
        return 1;

    case 0:
        cfg64 = MaybeGetConfigField0x64();
        if (cfg64 > 0) {
            *(s8 *) ((u8 *) state + 0x6B) = cfg64;
            return 7;
        }
        if (MaybeGetConfigField0x38() >= 2) {
            if (MaybeGetConfigFieldRatio0x34Over0x3C() >= 4) {
                return 8;
            }
            *(s16 *) ((u8 *) state + 0x72) = 7;
            return 0xC;
        }
        *(s16 *) ((u8 *) state + 0x72) = 6;
        return 0xC;

    case -1:
        return -1;
    }
}
