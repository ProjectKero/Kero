#include <dolphin/types.h>
#include "game/TextLinePair.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PadTriggerPopup.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/PopupItemListCallback.h"

#include "game/GetLanguage.h"
#include "game/UpdateChampionDialogPhase.h"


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
 * `GetLanguage() * 8`) via 2 `AddPadTriggerPopupItem` calls (flags `0`/`8` -
 * NOTE the opposite flags order from game/UpdateAttractModeDialogPhase.c's own identical-
 * looking pair, confirmed via disasm, not a transcription slip).
 * Positions it via `SetPadTriggerPopupPos`/`SetPadTriggerPopupSlidePos`, clears 3 bits of its
 * flags (`~0x4005`), registers a callback
 * (`InitPadTriggerPopupRecord(widget, PopupItemListCallback, 0x10, 0)`), configures pad-repeat
 * (`ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA)`), then sets bits 0x5 of
 * its flags (`|= 5`) and advances to state 1.
 *
 * Every call thereafter: polls `GetPadTriggerPopupResult(ctx->708, &result)`. While
 * pending, stays (-1). Once resolved, tears the widget down
 * (`ReleasePadTriggerPopupRecord`, clears `ctx->708`), clears pad-repeat state
 * (`ClearPadSlotFlags(1)`), and - only if the result was exactly 0 -
 * routes the transition based on `ctx->85F1` (the same "mode" byte
 * `InitLevelStateAttractMode`'s own init copies from
 * `g_levelTransitionParams[0]`): modes 0/1/3 go to
 * `GAME_STATE_WORLD_HUB`, any other mode bails to
 * `GAME_STATE_FRONT_END`. Either way returns 0 (done).
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots) + full ground-
 * truth disasm cross-check - the only real correction needed was
 * `InitPadTriggerPopupRecord`'s true 4-arg call shape (m2c's own raw
 * output guessed a spurious 5th trailing void* argument from a
 * leftover-live register, r7, reloaded fresh from ctx->708 right before
 * the real call but not actually read by it).
 *
 * The flags-clear stays a wide `s32` computation truncated back to
 * `u16` (a plain `&=` on the `u16` lvalue emits a 16-bit `andi.` where
 * retail has `li`+`and`), and each `mode` branch requests its own
 * transition rather than sharing it after the `if`/`else`, as retail does.
 */
s32 UpdateChampionDialogPhase(void *ctx_) {
    u8 *ctx = (u8 *) ctx_;

    if (ctx[2] == 0) {
        s32 language = GetLanguage();

        *(PadTriggerPopupRecord **) (ctx + 0x708) = AllocPadTriggerPopupRecord();

        if (*(PadTriggerPopupRecord **) (ctx + 0x708) != NULL) {
            AddPadTriggerPopupItem(*(PadTriggerPopupRecord **) (ctx + 0x708), 0, lbl_80169FC8[language].line1, 0);
            AddPadTriggerPopupItem(*(PadTriggerPopupRecord **) (ctx + 0x708), 1, lbl_80169FC8[language].line0, 8);
        }

        SetPadTriggerPopupPos(*(PadTriggerPopupRecord **) (ctx + 0x708), 0xE0, 0xC4, 1);
        SetPadTriggerPopupSlidePos(*(PadTriggerPopupRecord **) (ctx + 0x708), 0xDE, 0xC4, 1);

        {
            u16 *flags = &(*(PadTriggerPopupRecord **) (ctx + 0x708))->flags;
            *flags = (u16) (*flags & ~0x4005);
        }
        InitPadTriggerPopupRecord(*(PadTriggerPopupRecord **) (ctx + 0x708), PopupItemListCallback, 0x10, 0);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);

        (*(PadTriggerPopupRecord **) (ctx + 0x708))->flags |= 5;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    {
        s32 result;

        if (GetPadTriggerPopupResult(*(PadTriggerPopupRecord **) (ctx + 0x708), &result) != 0) {
            ReleasePadTriggerPopupRecord(*(PadTriggerPopupRecord **) (ctx + 0x708));
            *(PadTriggerPopupRecord **) (ctx + 0x708) = NULL;
            ClearPadSlotFlags(1);

            if (result == 0) {
                u8 mode = ctx[0x85F1];
                if (mode != 1 && mode != 0 && mode != 3) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_FRONT_END;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
            }
            return 0;
        }
    }

    return -1;
}
