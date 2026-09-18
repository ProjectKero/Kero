#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/AccessBitfieldFlagRecord.h"
#include "game/fn_800BC53C.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/sweep_800BC148.h"
#include "game/fn_80008E08.h"

extern void ClearPadSlotFlags(u32 mask);
/* GetLanguage's real signature (s32 unused) - game/GetLanguage.h -
 * takes one parameter it's confirmed (True 100%) to ignore entirely,
 * always returning g_gameSettings.language. This call site's own
 * compiled bytes call it with zero C-visible arguments; kept local. */
extern s32 GetLanguage(void);
extern void *fn_800BC6D0(void);
extern void fn_800BC59C(void *widget, void (*callback)(void), s32 a, s32 b); /* real 4-arg call shape confirmed via this call site - m2c's own raw output guessed a spurious 5th trailing void* argument from a leftover-live register (r7, reloaded fresh from ctx->708 right before the real call, not actually read by it) */
/* still-unclaimed callback target, passed by address only */

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern u8 lbl_80169FC8[]; /* real per-language table, 8-byte stride (indexed by GetLanguage()*8) - same shape as game/UpdateAttractModeDialogPhase.c's own lbl_80169FF8, shape unconfirmed beyond the 2 s32 fields (+0/+4) this function reads */

/**
 * @note Address: 0x80008C5C
 * @note Size: 0x1AC
 * @note Match: 95.84%
 *
 * `lbl_80164760+0x14`'s own state 5 - Champion mode's per-turn UI-dialog
 * setup/poll/teardown state (called `(ctx)`, no `pad`/`dt`). Same overall
 * shape as game/UpdateAttractModeDialogPhase.c's own Attract Mode sibling (`lbl_8016E77C[
 * 5]`), reusing several of the same callees.
 *
 * On the first call for this state (`ctx->2 == 0`): allocates a widget
 * (`fn_800BC6D0`, stored at `ctx->708`) and, if it succeeded, feeds it 2
 * fields from a per-language table (`lbl_80169FC8`, indexed by
 * `GetLanguage() * 8`) via 2 `fn_800BC53C` calls (flags `0`/`8` -
 * NOTE the opposite flags order from game/UpdateAttractModeDialogPhase.c's own identical-
 * looking pair, confirmed via disasm, not a transcription slip).
 * Positions it via `fn_800BC158`/`fn_800BC148`, clears 2 bits on its own
 * `+0x28` halfword (`~0x4005`), registers a callback
 * (`fn_800BC59C(widget, fn_80008E08, 0x10, 0)`), configures pad-repeat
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
 * `fn_800BC59C`'s true 4-arg call shape (see its own extern comment
 * above).
 *
 * NonMatching, 95.8% fuzzy match (our compile 424 bytes vs retail's real
 * 428) after 2 real fixes: the `+0x28` flags-clear needed to stay a wide
 * `s32` computation before truncating back to `u16` (a plain `&=` on the
 * `u16` lvalue made MWCC emit a compact 16-bit `andi.` immediate instead
 * of retail's real full-register `li`+`and` pair), and the final
 * `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING` needed to be duplicated into both
 * `mode`-branches rather than shared after the `if`/`else` (matches this
 * project's own recurring "don't share code retail duplicated per-branch"
 * gotcha). Remaining gap is the SAME accepted `lbl_80169FC8`/
 * `lbl_80169FF8`-address CSE class already documented in this cluster's
 * sibling game/UpdateAttractModeDialogPhase.c - our compiler merges the repeated table-
 * address computation across both `fn_800BC53C` calls, retail keeps them
 * separate; not chased further. Also confirmed here (not just on the
 * sibling) that this isn't a wrong optimization level: -O4,p scores
 * 32/109 mismatches vs 56/120 for both -O2 and -O3 on this exact file.
 */
s32 UpdateChampionDialogPhase(void *ctx_) {
    u8 *ctx = (u8 *) ctx_;

    if (ctx[2] == 0) {
        s32 language = GetLanguage();

        *(void **) (ctx + 0x708) = fn_800BC6D0();

        if (*(void **) (ctx + 0x708) != NULL) {
            u8 *entry = lbl_80169FC8 + language * 8;

            fn_800BC53C(NULL, 0, *(s32 *) (entry + 4), 0);
            fn_800BC53C(*(void **) (ctx + 0x708), 1, *(s32 *) entry, 8);
        }

        fn_800BC158(*(s16 **) (ctx + 0x708), 0xE0, 0xC4, 1);
        fn_800BC148(*(s16 **) (ctx + 0x708), 0xDE, 0xC4, 1);

        {
            u16 *flags = (u16 *) (*(u8 **) (ctx + 0x708) + 0x28);
            *flags = (u16) (*flags & ~0x4005);
        }
        fn_800BC59C(*(void **) (ctx + 0x708), fn_80008E08, 0x10, 0);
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
                    g_nextGameStateIndex = GAME_STATE_LOADING;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                } else {
                    g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
            }
            return 0;
        }
    }

    return -1;
}
