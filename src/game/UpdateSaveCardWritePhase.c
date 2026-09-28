#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/sweep_data/UpdateSaveCardWritePhase.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetCardWorkerResult.h"

#include "game/CardWorkerJobs.h"
s32 GetConfigField0x38(void);
s32 GetConfigFieldRatio0x34Over0x3C(void); /* real return type is u32 (include/game/GetConfigFields0x38To0x64.h),
                                                  * but THIS call site's own `>= 4` comparison needs a signed
                                                  * cmpwi to match retail - same per-call-site divergence
                                                  * src/game/sweep/sweep_8009CCE8.c's own fn_8009CCE8 already
                                                  * documents, kept local instead of using the shared header. */
s32 GetConfigField0x64(void);

/**
 * @note Address: 0x8009EBB4
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 6 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here). One-time init (guarded
 * by the byte flag at `state->subStep`) calls
 * `SubmitCardScanRecordsJob(0, state+0x520)`, then every tick
 * dispatches on `GetCardWorkerResult()`'s result to pick the next
 * sub-state (`state->messageKind`) and a return status code.
 */
s32 UpdateSaveCardWritePhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 cfg64;

    if (state->subStep == 0) {
        SubmitCardScanRecordsJob(0, state->records);
        state->subStep = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case -3:
        state->messageKind = 1;
    default:
        return 1;

    case 0:
        cfg64 = GetConfigField0x64();
        if (cfg64 > 0) {
            state->recordCount = cfg64;
            return 7;
        }
        if (GetConfigField0x38() >= 2) {
            if (GetConfigFieldRatio0x34Over0x3C() >= 4) {
                return 8;
            }
            state->messageKind = 7;
            return 0xC;
        }
        state->messageKind = 6;
        return 0xC;

    case -1:
        return -1;
    }
}
