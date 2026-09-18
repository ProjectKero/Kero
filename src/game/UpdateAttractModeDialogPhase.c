#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/StoreDualSlotValue.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/AccessBitfieldFlagRecord.h"
#include "game/fn_800BC53C.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/sweep_800BC148.h"
#include "game/fn_800BAF1C.h"
#include "game/fn_800BAF28.h"

/* GetLanguage's real signature (s32 unused) - game/GetLanguage.h -
 * takes one parameter it's confirmed (True 100%) to ignore entirely,
 * always returning g_gameSettings.language. This call site's own
 * compiled bytes call it with zero C-visible arguments; kept local. */
extern s32 GetLanguage(void);
extern void *fn_800BB0F4(s32 a, s32 b, s32 c, s32 d); /* real return type - see game/CharacterSelectState.c's own identical local extern; include/game/fn_800BB0F4.h's shared header instead types it s32, a separate-compilation historical mismatch this project already tolerates rather than reconciling */
/* real signature confirmed via game/DrawableQuadSetters.c's own definition */
/* real signature confirmed via game/DrawableQuadSetters.c's own definition */
/* Real ground-truth disasm at this file's own call site shows NO explicit
 * argument setup at all (r3/r4/r5 all untouched before the `bl`) - a
 * genuine 0-arg call here, distinct from both of this project's existing
 * conflicting extern declarations for the same address
 * (game/ActorEventHandlerCluster_80029A40.c's 1-arg `(void *a)` and
 * game/SetupHubTransitionHintWidget.c's 3-arg `(u32, s32, u32)`) - not
 * reconciled here, out of scope, flagged honestly rather than guessed. */
extern void *fn_800BC6D0(void);

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern f32 lbl_8014C830[]; /* real shape unconfirmed - address passed directly as MaybeStoreDualSlotValue's own u32 "value" arg (reinterpreted, not dereferenced) */
extern u8 lbl_80169FF8[];  /* real per-language table, 8-byte stride (indexed by GetLanguage()*8) - shape unconfirmed beyond the 2 s32 fields (+0/+4) this function reads */
extern f32 lbl_8029E9F8;
extern f32 lbl_8029E9FC;

/**
 * @note Address: 0x80095194
 * @note Size: 0x1A0
 * @note Match: 93.98%
 *
 * `lbl_8016E77C[5]` - Attract Mode's own dispatch-table slot 5, called as
 * `(ctx, pad, dt)` like every sibling entry (only `ctx` actually read,
 * matching game/UpdateAttractModeRetryPhase.c's own dead-2nd/3rd-arg shape).
 *
 * On the first call for this sub-state (`ctx->2 == 0`): allocates a UI
 * widget via `fn_800BB0F4(0, 0, 0x1E, 4)` (stored at `ctx->704`),
 * positions/sizes it (`fn_800BAF1C`/`fn_800BAF28`), registers it via
 * `MaybeStoreDualSlotValue` (passed `&lbl_8014C830` reinterpreted as the
 * raw `u32` "value" argument, not dereferenced - a real pointer-as-value
 * store, same class as this callee's own already-documented "can't
 * distinguish pointer vs integer at the codegen level" caveat on
 * `fn_800BC53C`), then allocates a 2nd widget (`fn_800BC6D0`, stored at
 * `ctx->708`) and - if that succeeded - feeds it 2 fields (offsets +0/+4)
 * out of a per-language table (`lbl_80169FF8`, indexed by
 * `GetLanguage() * 8`) via 2 `fn_800BC53C` calls. Finishes the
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
 * `fn_800BC148`/`fn_800BC158`/`fn_800BC53C`/`ReleasePadTriggerPopupRecord`/`ConfigurePadRepeatState`/
 * `MaybeStoreDualSlotValue`/`ClearPadSlotFlags`), so every argument count/
 * type above is a real cross-check against those, not an m2c guess -
 * only `fn_800BC6D0`'s own real arg count needed resolving (0, not m2c's
 * guessed 0-with-unclear-type or either of the project's 2 existing
 * conflicting extern declarations for other call sites at this address).
 *
 * NonMatching, 74 real word diffs after 2 real fixes closed the initial
 * 96-diff first pass: (1) retail re-reads `ctx->704`/`ctx->708` fresh
 * from memory at every use rather than caching them in a register the
 * whole function through - caching them in local C variables cost an
 * extra callee-saved register (a real, confirmed structural gap, not a
 * tie-break); (2) same for the per-language table entry pointer. The
 * remaining gap is retail recomputing `lbl_80169FF8`'s own `@ha`/`@l`
 * address materialization separately for its 2 uses instead of sharing
 * one computation across both - our compiler's own CSE is "smarter than
 * retail" here and merges them even though the source writes the same
 * pointer expression twice; not chased further given diminishing returns.
 * Checked whether this is a wrong optimization LEVEL rather than a fine-
 * grained -O4 tie: a direct A/B/C compile of this file at -O2/-O3/-O4,p
 * shows -O4,p is unambiguously the best match already (26/107 mismatches
 * vs 42/115 for both -O2 and -O3, confirmed via elfutil.py diff_symbol) -
 * so this project's own -O4,p setting is correct, the CSE gap itself is
 * a genuine fine-grained tie within it, not a mis-set optimization level.
 */
s32 UpdateAttractModeDialogPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 language = GetLanguage();

    if (ctx[2] == 0) {
        *(void **) (ctx + 0x704) = fn_800BB0F4(0, 0, 0x1E, 4);
        fn_800BAF1C(*(f32 **) (ctx + 0x704), lbl_8029E9F8, lbl_8029E9FC);
        fn_800BAF28(*(s16 **) (ctx + 0x704), 0x140, 0x140);
        MaybeStoreDualSlotValue(*(void **) (ctx + 0x704), (u32) lbl_8014C830);

        *(void **) (ctx + 0x708) = fn_800BC6D0();

        if (*(void **) (ctx + 0x708) != NULL) {
            fn_800BC53C(NULL, 0, *(s32 *) (lbl_80169FF8 + language * 8 + 4), 8);
            fn_800BC53C(*(void **) (ctx + 0x708), 1, *(s32 *) (lbl_80169FF8 + language * 8), 0);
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
                g_nextGameStateIndex = GAME_STATE_LOADING;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            }
            return 0;
        }
    }

    return -1;
}
