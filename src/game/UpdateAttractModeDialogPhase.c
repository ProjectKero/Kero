#include <dolphin/types.h>
#include "game/TextLinePair.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/StoreDualSlotValue.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/AccessBitfieldFlagRecord.h"
#include "game/AppendWidgetEntry.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/sweep_800BC148.h"
#include "game/AllocPadTriggerPopupRecord.h"
#include "game/fn_800BAF1C.h"
#include "game/fn_800BAF28.h"
#include "game/AllocWidgetRecord.h"

#include "game/GetLanguage.h"
/* real signature confirmed via game/DrawableQuadSetters.c's own definition */
/* real signature confirmed via game/DrawableQuadSetters.c's own definition */
/* Real ground-truth disasm at this file's own call site shows NO explicit
 * argument setup at all (r3/r4/r5 all untouched before the `bl`) - a
 * genuine 0-arg call here, confirmed matching AllocPadTriggerPopupRecord's
 * own canonical header. */
extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern f32 lbl_8014C830[]; /* real shape unconfirmed - address passed directly as MaybeStoreDualSlotValue's own u32 "value" arg (reinterpreted, not dereferenced) */
extern f32 lbl_8029E9F8;
extern f32 lbl_8029E9FC;

/**
 * @note Address: 0x80095194
 * @note Size: 0x1A0
 * @note Match: 98.08% (fuzzy)
 *
 * `lbl_8016E77C[5]` - Attract Mode's own dispatch-table slot 5, called as
 * `(ctx, pad, dt)` like every sibling entry (only `ctx` actually read,
 * matching game/UpdateAttractModeRetryPhase.c's own dead-2nd/3rd-arg shape).
 *
 * On the first call for this sub-state (`ctx->2 == 0`): allocates a UI
 * widget via `AllocWidgetRecord(0, 0, 0x1E, 4)` (stored at `ctx->704`),
 * positions/sizes it (`fn_800BAF1C`/`fn_800BAF28`), registers it via
 * `MaybeStoreDualSlotValue` (passed `&lbl_8014C830` reinterpreted as the
 * raw `u32` "value" argument, not dereferenced - a real pointer-as-value
 * store, same class as this callee's own already-documented "can't
 * distinguish pointer vs integer at the codegen level" caveat on
 * `AppendWidgetEntry`), then allocates a 2nd widget (`AllocPadTriggerPopupRecord`, stored at
 * `ctx->708`) and - if that succeeded - feeds it 2 fields (offsets +0/+4)
 * out of a per-language table (`lbl_80169FF8`, indexed by
 * `GetLanguage() * 8`) via 2 `AppendWidgetEntry` calls. Finishes the
 * first-frame setup with 2 more widget-position calls
 * (`fn_800BC158`/`fn_800BC148`), a pad-repeat config
 * (`ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA)`), and an OR'd flag bit on the
 * 2nd widget's own `+0x28` halfword field.
 *
 * Every call thereafter: polls `AccessBitfieldFlagRecord(ctx->708, &result)` (the same
 * "has this UI widget been dismissed, and how" pattern this project's own
 * already-confirmed header documents). While still pending, returns -1
 * (stay). Once it resolves, tears down both widgets
 * (`ToggleRecordFlagAndTeardown`/`ReleasePadTriggerPopupRecord`, clearing `ctx->704`/`ctx->708`), clears
 * pad-slot repeat state (`ClearPadSlotFlags(1)`), and - only if the
 * dismiss result was exactly 1 - bails straight to `GAME_STATE_LOADING`
 * by setting the real global transition bits directly (matching
 * game/UpdateAttractModeRetryPhase.c's own identical bail-out shape); either way returns
 * 0 (done).
 *
 * Confirmed via m2c + full ground-truth disasm cross-check: every callee
 * here already has a real, independently-confirmed header elsewhere in
 * this project (`fn_800BAF1C`/`fn_800BAF28`/`ToggleRecordFlagAndTeardown`/`AccessBitfieldFlagRecord`/
 * `fn_800BC148`/`fn_800BC158`/`AppendWidgetEntry`/`ReleasePadTriggerPopupRecord`/`ConfigurePadRepeatState`/
 * `MaybeStoreDualSlotValue`/`ClearPadSlotFlags`), so every argument count/
 * type above is a real cross-check against those, not an m2c guess -
 * only `AllocPadTriggerPopupRecord`'s own real arg count needed resolving (0, not m2c's
 * guessed 0-with-unclear-type or either of the project's 2 existing
 * conflicting extern declarations for other call sites at this address).
 *
 * Retail re-reads `ctx->704`/`ctx->708` at every use; caching them in
 * locals costs an extra callee-saved register.
 *
 * NonMatching: retail loads `lbl_8029E9F8` for fn_800BAF1C before
 * re-reading `ctx->704`; this compile loads it after.
 */
s32 UpdateAttractModeDialogPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 language = GetLanguage();

    if (ctx[2] == 0) {
        *(void **) (ctx + 0x704) = AllocWidgetRecord(0, 0, 0x1E, 4);
        fn_800BAF1C(*(f32 **) (ctx + 0x704), lbl_8029E9F8, lbl_8029E9FC);
        fn_800BAF28(*(s16 **) (ctx + 0x704), 0x140, 0x140);
        MaybeStoreDualSlotValue(*(void **) (ctx + 0x704), (u32) lbl_8014C830);

        *(void **) (ctx + 0x708) = AllocPadTriggerPopupRecord();

        if (*(void **) (ctx + 0x708) != NULL) {
            AppendWidgetEntry(*(void **) (ctx + 0x708), 0, lbl_80169FF8[language].line1, 8);
            AppendWidgetEntry(*(void **) (ctx + 0x708), 1, lbl_80169FF8[language].line0, 0);
        }

        fn_800BC158(*(s16 **) (ctx + 0x708), 0xC4, 0xCC, 1);
        fn_800BC148(*(s16 **) (ctx + 0x708), -0xC8, 0x14, 1);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);

        *(u16 *) (*(u8 **) (ctx + 0x708) + 0x28) |= 5;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    {
        s32 result;

        if (AccessBitfieldFlagRecord(*(void **) (ctx + 0x708), &result) != 0) {
            ToggleRecordFlagAndTeardown(*(void **) (ctx + 0x704));
            *(void **) (ctx + 0x704) = NULL;
            ReleasePadTriggerPopupRecord(*(void **) (ctx + 0x708));
            *(void **) (ctx + 0x708) = NULL;
            ClearPadSlotFlags(1);

            if (result == 1) {
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_LOADING;
            }
            return 0;
        }
    }

    return -1;
}
