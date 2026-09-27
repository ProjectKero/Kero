#include <dolphin/types.h>
#include "game/TextLinePair.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/AccessBitfieldFlagRecord.h"
#include "game/AppendWidgetEntry.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/InitPadTriggerPopupRecord.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/sweep_800BC148.h"
#include "game/fn_80008E08.h"
#include "game/AllocPadTriggerPopupRecord.h"

#include "game/GetLanguage.h"

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;

/**
 * @note Address: 0x80008C5C
 * @note Size: 0x1AC
 * @note Match: 100.00% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 5 - Champion mode's per-turn UI-dialog
 * setup/poll/teardown state (called `(ctx)`, no `pad`/`dt`). Same overall
 * shape as game/UpdateAttractModeDialogPhase.c's own Attract Mode sibling (`lbl_8016E77C[
 * 5]`), reusing several of the same callees.
 *
 * On the first call for this state (`ctx->2 == 0`): allocates a widget
 * (`AllocPadTriggerPopupRecord`, stored at `ctx->708`) and, if it succeeded, feeds it 2
 * fields from a per-language table (`lbl_80169FC8`, indexed by
 * `GetLanguage() * 8`) via 2 `AppendWidgetEntry` calls (flags `0`/`8` -
 * NOTE the opposite flags order from game/UpdateAttractModeDialogPhase.c's own identical-
 * looking pair, confirmed via disasm, not a transcription slip).
 * Positions it via `fn_800BC158`/`fn_800BC148`, clears 2 bits on its own
 * `+0x28` halfword (`~0x4005`), registers a callback
 * (`InitPadTriggerPopupRecord(widget, fn_80008E08, 0x10, 0)`), configures pad-repeat
 * (`ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA)`), then sets 1 bit back on
 * `+0x28` (`|= 5`) and advances to state 1.
 *
 * Every call thereafter: polls `AccessBitfieldFlagRecord(ctx->708, &result)`. While
 * pending, stays (-1). Once resolved, tears the widget down
 * (`ReleasePadTriggerPopupRecord`, clears `ctx->708`), clears pad-repeat state
 * (`ClearPadSlotFlags(1)`), and - only if the result was exactly 0 -
 * routes the transition based on `ctx->85F1` (the same "mode" byte
 * `MaybeInitLevelStateAttractMode`'s own init copies from
 * `g_levelTransitionParams[0]`): modes 0/1/3 go to
 * `GAME_STATE_COURSE_SELECT`, any other mode bails to
 * `GAME_STATE_LOADING`. Either way returns 0 (done).
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots) + full ground-
 * truth disasm cross-check - the only real correction needed was
 * `InitPadTriggerPopupRecord`'s true 4-arg call shape (m2c's own raw
 * output guessed a spurious 5th trailing void* argument from a
 * leftover-live register, r7, reloaded fresh from ctx->708 right before
 * the real call but not actually read by it).
 *
 * The `+0x28` flags-clear stays a wide `s32` computation truncated back to
 * `u16` (a plain `&=` on the `u16` lvalue emits a 16-bit `andi.` where
 * retail has `li`+`and`), and each `mode` branch requests its own
 * transition rather than sharing it after the `if`/`else`, as retail does.
 */
s32 UpdateChampionDialogPhase(void *ctx_) {
    u8 *ctx = (u8 *) ctx_;

    if (ctx[2] == 0) {
        s32 language = GetLanguage();

        *(void **) (ctx + 0x708) = AllocPadTriggerPopupRecord();

        if (*(void **) (ctx + 0x708) != NULL) {
            AppendWidgetEntry(*(void **) (ctx + 0x708), 0, lbl_80169FC8[language].line1, 0);
            AppendWidgetEntry(*(void **) (ctx + 0x708), 1, lbl_80169FC8[language].line0, 8);
        }

        fn_800BC158(*(s16 **) (ctx + 0x708), 0xE0, 0xC4, 1);
        fn_800BC148(*(s16 **) (ctx + 0x708), 0xDE, 0xC4, 1);

        {
            u16 *flags = (u16 *) (*(u8 **) (ctx + 0x708) + 0x28);
            *flags = (u16) (*flags & ~0x4005);
        }
        InitPadTriggerPopupRecord(*(void **) (ctx + 0x708), fn_80008E08, 0x10, 0);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);

        *(u16 *) (*(u8 **) (ctx + 0x708) + 0x28) |= 5;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    {
        s32 result;

        if (AccessBitfieldFlagRecord(*(void **) (ctx + 0x708), &result) != 0) {
            ReleasePadTriggerPopupRecord(*(void **) (ctx + 0x708));
            *(void **) (ctx + 0x708) = NULL;
            ClearPadSlotFlags(1);

            if (result == 0) {
                u8 mode = ctx[0x85F1];
                if (mode != 1 && mode != 0 && mode != 3) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_LOADING;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                }
            }
            return 0;
        }
    }

    return -1;
}
