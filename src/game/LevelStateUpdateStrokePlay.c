#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScaleRecord.h"
#include "game/AccumulateOptionalFloat.h"
#include "game/FloatSplitUtil.h"
#include "game/GetLanguage.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/MaybeTickChannelApproachValues.h"
#include "game/fn_800BB594.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/CallPerEligiblePlayerSlot.h"
#include "game/fn_8013F894.h"
#include "game/DriveRumbleMotor.h"
#include "game/fn_80062460.h"
#include "game/DrawChampionActorManagerFrame.h"
#include "game/DispatchPlayerSubObjectsByKind.h"
#include "game/fn_80007B88.h"
#include "game/fn_8012F588.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/DrawChampionTrailMarkerDecal.h"
#include "game/DrawChampionAimRibbon.h"
#include "game/fn_8000759C.h"
#include "game/fn_8000E3A4.h"
#include "game/DrawLevelTickQuad.h"
#include "game/fn_8006DEA4.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/fn_800BB32C.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/fn_8006E1CC.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/fn_80098FBC.h"
#include "game/fn_80099064.h"
#include "game/SetScreenFadeOverlayThresholds_6arg.h"

extern PadSlot *g_padStatus;
extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array */
extern s32 lbl_8029C068;
extern u8 lbl_8029C140; /* "use the shared per-actor-event tick instead of TickChampionActorManagerFrame" gate byte, see this function's own comment */
extern u8 lbl_8029C148; /* a 2nd, unrelated gate byte selecting the lbl_8029C144 ramp direction below */
extern f32 lbl_8029C144; /* a ramp value, incremented toward 1.0 or decremented toward 0.0 depending on lbl_8029C148 */
extern f32 g_colorQuantizeScale255[2];
extern const f32 kStateFieldC150Zero; /* 0.0f, this mode's own zero constant, see game/LevelStateStrokePlay.c's own extern comment */
extern f32 lbl_8029E8B4; /* 1.0f, this mode's own copy of Champion/Attract-Mode's own 1.0f constant */
extern f32 lbl_8029E8BC; /* per-frame ramp-up step for lbl_8029C144 */
extern f32 lbl_8029E904; /* per-frame ramp-down step for lbl_8029C144 */
extern f32 lbl_8029E934; /* "state 6" countdown cap, matches game/LevelStateUpdate.c's own lbl_8029C90C */
extern f32 lbl_8029E948; /* per-level-timer decrement, matches game/LevelStateUpdate.c's own lbl_8029C9A4 */
extern f32 lbl_8029E9D4; /* fixed per-frame delta-time, matches game/LevelStateUpdate.c's own lbl_8029C9A0 */

extern u8 lbl_8016E4BC[]; /* the SAME shared "per-kind claim/aim/resolve" 10-entry dispatch table game/LevelStateUpdateAttractMode.c's own lbl_8016E77C is a sibling of - see this function's own top comment */

/* Real, shared "should this frame's per-substate dispatch run" helper -
 * confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8000623C_text.s,
 * 0x800062DC, size 0x84). Re-derives the current active player's pad slot
 * from `ctx[0xE]`/`PlayerRecord.padSlotIndex` itself (independent of the
 * caller's own copy): returns 0 (run dispatch) if there is no active
 * player, or if that player's pad holds the reset combo (START|X|B, mask
 * 0x1600 - the SAME combo game/LevelStateUpdate.c's own inlined check uses,
 * setting the SAME `g_resetButtonPressed` global), or if the current
 * substate (`ctx[0]`) is one of the SAME 5 terminal states
 * (5/7/8/9/0xA) game/LevelStateUpdate.c's own `skipDispatch` logic already
 * lists; otherwise returns `ctx[0x8618]` (the "message pending" byte)
 * verbatim. Note: at THIS call site the caller has already branched on
 * `ctx[0x8618]==0`, so the final `return ctx[0x8618]` arm is always 0 here -
 * this helper is written to match its own real, general body regardless
 * (it may be a shared routine with other, not-yet-traced call sites that
 * don't pre-filter on that flag - game/LevelStateUpdate.c's own current
 * decompile inlines equivalent logic rather than calling this address, an
 * open discrepancy not chased further here). Real name/struct-field name
 * (`pad->held`) unconfirmed beyond the mask shape; kept as a raw offset
 * read like the other pad-flag accesses in this file.
 */
#pragma dont_inline on
s32 fn_800062DC(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *player = (PlayerRecord *) (ctx + ctx[0xE] * 0xA0);
    s8 activeSlot = player->padSlotIndex;
    u8 state;

    if (activeSlot == -1) {
        return 0;
    }
    if ((pad->held & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B))
            == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
        extern BOOL g_resetButtonPressed;
        g_resetButtonPressed = TRUE;
        return 0;
    }
    state = ctx[0];
    if (state == 9 || state == 0xA || state == 5 || state == 7 || state == 8) {
        return 0;
    }
    return ctx[0x8618];
}

/* Real, shared "message pending" tail helper - confirmed via ground-truth
 * disasm (0x8000623C, size 0xA0). Calls `MaybeGetLanguage` (2nd arg dead,
 * matching that function's own already-confirmed "ignores its argument"
 * signature - see game/GetLanguage.c), then - if the "message shown" flag
 * (`ctx[0x8619]`) is clear and the active player's own record has bit
 * 0x1000 set in its `+8` word - clears `ctx[0x8618]` and reconfigures the
 * shared screen-fade overlay via a 6-register `SetScreenFadeOverlayThresholds` call
 * (`overlay=g_screenFadeOverlay, kind=2, colorStart=lbl_80164850,
 * colorEnd=lbl_80164860, e=lbl_8029C8C0, f=lbl_8029C8C4` - the SAME
 * `kind`=2 6-arg call shape game/LevelStateUpdate.c's own header comment
 * already documents as a real, separately-compiled prototype mismatch, not
 * reconciled onto the shared 10-arg header) followed by
 * `SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2)`. `lbl_80164850`/`lbl_80164860` are exactly
 * `lbl_80164760+0xF0`/`+0x100` - Champion mode's OWN threshold-pair globals
 * (confirmed via address arithmetic) - i.e. this helper reaches directly
 * into Champion's own globals regardless of which state calls it.
 */
void fn_8000623C(void *ctx_, PadSlot *activePad) {
/* real 6-arg call shape at THIS call site only, see game/SetScreenFadeOverlayThresholds.h's own doc comment for the sibling case */
    extern void Nop_800CD024(s32 a);
    extern u8 lbl_80164850[]; /* == lbl_80164760+0xF0, Champion's own threshold pair, see game/LevelStateUpdate.c */
    extern u8 lbl_80164860[]; /* == lbl_80164760+0x100 */
    extern f32 lbl_8029C8C0;
    extern f32 lbl_8029C8C4;

    u8 *ctx = (u8 *) ctx_;

    MaybeGetLanguage(0);

    if (ctx[0x8619] == 0 && (activePad->trg & 0x1000)) {
        ctx[0x8618] = 0;
        Nop_800CD024(0);
        SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 2, lbl_80164850, lbl_80164860, lbl_8029C8C0, lbl_8029C8C4);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
    }
}
#pragma dont_inline reset

/* Attract Mode's own 10-entry per-state dispatch (game/
 * LevelStateUpdateAttractMode.c's `LevelSubStateFnSD`) is a SEPARATE,
 * smaller table (`lbl_8016E77C`) sharing the SAME generic "claim a lily-pad
 * target, aim, resolve the throw's score/combo, show a caption+SFX pair"
 * mini state machine family as THIS table (`lbl_8016E4BC`) - see that
 * file's own top comment for the ground-truth-disasm-confirmed per-slot
 * writeup (slot 8 = `MaybeTryClaimFlaggedSlot`/`MaybeTryClaimFlaggedSlot2`,
 * slot 7/9 = per-throw score/combo resolve and land-wait, etc). StrokePlay's
 * own update dispatches through THIS table directly (ctx[0] indexes
 * `lbl_8016E4BC[ctx[0]]`, ALWAYS called with the SAME 3-arg
 * `(ctx, activePad, dt)` shape - confirmed via ground-truth disasm across
 * all 3 branches below, including the `MaybeGetLevelStateByte()!=0` one,
 * which m2c's own raw output mis-renders as a different 4/5-arg call by
 * confusing the table-address computation for an extra argument register)
 * - NOT through its own separate table the way Attract Mode is, and NOT
 * through Champion's own `lbl_80164760+0x14` table either (game/
 * LevelStateUpdate.c). This is the SAME generic per-throw gameplay tick
 * used broadly across the game's frog-throwing minigame content - real
 * hole/stroke win-condition tracking, if it exists at all, is NOT inside
 * these 10 entries (same conclusion already reached for Attract Mode's own
 * table - see that file's top comment for the full per-slot ground truth). */
typedef s32 (*LevelSubStateFn)(void *ctx, PadSlot *pad, f32 dt);

/**
 * @note Address: 0x80093D60
 * @note Size: 0x690
 * @note Match: 81.34%
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `update` - structurally the
 * CLOSEST match anywhere in the project to Champion mode's own real
 * `UpdateLevelState` (game/LevelStateUpdate.c), not a simplified
 * "bumper screen" clone like Attract Mode's own update:
 *
 * 1) Has the SAME "message pending" branch Champion's own update has
 *    (`ctx[0x8618] == 0` gates the full per-frame dispatch/gameplay tick,
 *    else a lighter `fn_8000623C` tail runs instead) - Attract Mode's own
 *    update has NO such branch at all (see that file's own top comment).
 *
 * 2) The "should dispatch run this frame" decision (Champion's own
 *    inlined reset-combo/terminal-state check) is factored out into a real
 *    shared helper, `fn_800062DC` (decompiled above, in this same file) -
 *    same reset-combo mask (0x1600), same 5 terminal states (5/7/8/9/0xA).
 *
 * 3) Dispatches through `lbl_8016E4BC`, the SAME generic per-"kind"
 *    claim/aim/resolve table Attract Mode's own separate table is a sibling
 *    of (see the typedef comment above) - ALWAYS the same 3-arg
 *    `(ctx, activePad, dt)` `bctrl` shape (confirmed via disasm across all
 *    3 branches). `activeSlot==-1` passes `NULL` for `activePad`.
 *    `MaybeGetLevelStateByte()!=0` temporarily zeroes the active pad's own
 *    `held`/`trg` fields for the DURATION of the call only (saved before,
 *    restored immediately after - confirmed via disasm, not a 4th/5th
 *    argument the way m2c's own raw output mis-renders it), suppressing
 *    that one substate handler's view of newly-pressed buttons for this
 *    frame. No universal "any button exits" mechanic anywhere (confirmed:
 *    no `g_nextGameStateIndex`/`g_gameStateFlags` write anywhere in this
 *    function) - unlike Attract Mode, this state does NOT auto-bail to the
 *    loading screen on input.
 *
 * 4) `lbl_8029C140`/`lbl_8029C148`/`lbl_8029C144` are 3 more of this
 *    state's own byte/float globals (parallel to Attract Mode's own
 *    `lbl_8029C158` accumulator): when `lbl_8029C140` is clear,
 *    `TickChampionActorManagerFrame` ticks the actor manager normally; when set, the SAME
 *    per-frame tick instead runs through `UpdateActorEventRecords()`
 *    (gated on `g_actorManager->0x44 != 0`, the SAME per-actor-manager
 *    sub-struct `fn_80134D70`/`WriteS16RecordFields` reference elsewhere in this
 *    mode) - a real, confirmed alternate actor-tick path not present in
 *    Attract Mode's or Champion's own update at all. `lbl_8029C148` gates
 *    which direction `lbl_8029C144` ramps (toward `lbl_8029E8B4`=1.0 via
 *    `lbl_8029E8BC`, or toward 0 via `lbl_8029E904`) - real purpose
 *    unconfirmed (kept as a raw ramp, no guessed semantic name).
 *
 * The live-gameplay tick (per-level timer at `ctx+0x384`, "state 6"
 * countdown at `ctx+0x778`/`ctx+0x8604`, `MaybeTickChannelApproachValues`,
 * `fn_800BB594`/`UpdateActivePadTriggerPopupRecords` fed pad slot 0's own `trg` directly - NOT an
 * OR across every active player like Champion's own equivalent block -,
 * and the shadow-quantization `MaybeSplitFloatToInt` call) is otherwise
 * structurally identical to Champion's/Attract Mode's own equivalent block.
 *
 * The draw path is Champion's OWN full draw path, not Attract Mode's
 * reduced one: `DrawChampionActorManagerFrame`/`DispatchPlayerSubObjectsByKind`/`fn_80007B88`, the same trail-
 * quantization block (hand-transcribed `ps_mul` asm island, see
 * `kero_ps_math_asm_blocks` memory), `SetRenderOption`
 * (`Z_COMPARE_ENABLE`/`Z_UPDATE_ENABLE` toggled off then back on around the
 * draw, exactly bracketing `fn_800BB32C`/the `lbl_8029C144`-gated
 * `fn_80098FBC` call - NOT present in Champion's own update at this exact
 * position, a real StrokePlay-specific bracket), `fn_8000759C`,
 * `fn_8000E3A4`, `DrawLevelTickQuad`, `fn_8006DEA4`, and the same
 * `DrawFormattedLevelMessage`/`DrawIndexedLevelBox` pending-message formatting tail gated on
 * `ctx[0x8618]`.
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees, `fn_80099064`/`fn_80098FBC` in particular
 * not independently decompiled) - real control flow/field offsets/call
 * shapes above are all confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800901FC_text.s), not guessed.
 *
 * UPDATED 2026-09-05: found and fixed a real structural bug via a
 * target/base relocation-SET comparison (every distinct symbol retail's
 * disasm references vs every one this compile's own object references,
 * not a positional diff) - `fn_800062DC`/`fn_8000623C` (both decompiled
 * as real, separate functions earlier in this same file) were being
 * silently auto-inlined into this function by `-inline auto` instead of
 * compiling to real `bl` calls the way retail's own build does, merging
 * their entire bodies (and every global/callee THEY reference) into this
 * function's own code instead of 2 clean call instructions. Fixed with
 * `#pragma dont_inline on`/`reset` bracketing both helper definitions
 * (matching this project's existing convention, e.g.
 * dolphin/os/OSCacheInit.c) - raw diff count 414->408 undersells the real
 * effect: the relocation-set comparison went from 10 target-only +
 * 9 base-only mismatched symbols down to a single base-only tail-end
 * artifact (a 24-byte size difference right at the function's very end,
 * not a missing/wrong call), and `fuzzy_match_percent` jumped
 * 68.6% -> 81.4% in the same rebuild.
 */
void UpdateLevelStateStrokePlay(s32 elapsedFrames) {
    extern s32 MaybeGetLevelStateByte(void);
    extern void Nop_8000B67C(PadSlot *pad);
    extern void Nop_8000B678(PadSlot *pad);

    u8 *ctx = (u8 *) g_levelData;
    LevelSubStateFn *table = (LevelSubStateFn *) lbl_8016E4BC;
    s32 i;

    for (i = 0; i < elapsedFrames; i++) {
        s8 activeSlot;
        PadSlot *activePad;

        if (i > 0) {
            g_padStatus = UpdatePadSystem(0);
        }
        *(PadSlot **) (ctx + 0x2BC) = g_padStatus;
        *(PadSlot **) (ctx + 0x2C0) = UpdatePadSystem(1);
        AccumulateLevelTickAndCStickDelta(0, 1, ctx);
        fn_8006E1CC(0, 1, ctx);
        Nop_8000B67C(*(PadSlot **) (ctx + 0x2BC));
        Nop_8000B67C(*(PadSlot **) (ctx + 0x2C0));
        *(PadSlot **) (ctx + 0x2C4) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x2C8) = UpdatePadSystem(3);
        Nop_8000B67C(*(PadSlot **) (ctx + 0x2C4));
        Nop_8000B67C(*(PadSlot **) (ctx + 0x2C8));

        activeSlot = ((PlayerRecord *) ctx)[ctx[0xE]].padSlotIndex;
        activePad = (activeSlot == -1) ? NULL : *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC);

        if (ctx[0x8618] == 0) {
            if (fn_800062DC(ctx, activePad, lbl_8029E9D4) == 0) {
                s32 newState;

                if (activeSlot == -1) {
                    newState = table[ctx[0]](ctx, NULL, lbl_8029E9D4);
                } else if (MaybeGetLevelStateByte() != 0) {
                    /* Temporarily zero the active pad's own held/trg fields
                     * for the duration of this ONE call only (saved before,
                     * restored immediately after) - confirmed via disasm;
                     * still the SAME 3-arg (ctx, activePad, dt) call shape
                     * as the other 2 branches, not a different signature. */
                    u32 savedHeld = activePad->held;
                    u32 savedTrg = activePad->trg;

                    activePad->trg = 0;
                    activePad->held = 0;
                    newState = table[ctx[0]](ctx, activePad, lbl_8029E9D4);

                    activePad->held = savedHeld;
                    activePad->trg = savedTrg;
                } else {
                    newState = table[ctx[0]](ctx, activePad, lbl_8029E9D4);
                }

                if (newState >= 0 && newState != ctx[0]) {
                    ctx[1] = ctx[0];
                    ctx[0] = (u8) newState;
                    *(s8 *) (ctx + 2) = 0;
                    *(f32 *) (ctx + 0x70C) = kStateFieldC150Zero;
                }

                UpdateSlotModeIntegrator(ctx + 0x460, lbl_8029E9D4);

                if (*(u32 *) (ctx + 4) & 0x40000000) {
                    f32 t = *(f32 *) (ctx + 0x384) - lbl_8029E948;
                    *(f32 *) (ctx + 0x384) = t;
                    if (t < kStateFieldC150Zero) {
                        *(f32 *) (ctx + 0x384) = t + lbl_8029E8B4;
                    }
                }

                if (ctx[0x778] == 6) {
                    *(f32 *) (ctx + 0x8604) = *(f32 *) (ctx + 0x8604) + lbl_8029E9D4;
                    if (*(f32 *) (ctx + 0x8604) >= lbl_8029E934) {
                        ctx[0x778] = 0;
                    }
                }
            }

            Nop_8000B678(*(PadSlot **) (ctx + 0x2BC));
            Nop_8000B678(*(PadSlot **) (ctx + 0x2C0));
            Nop_8000B678(*(PadSlot **) (ctx + 0x2C4));
            Nop_8000B678(*(PadSlot **) (ctx + 0x2C8));

            if (lbl_8029C140 == 0) {
                TickChampionActorManagerFrame((s32) g_actorManager, lbl_8029E9D4);
            } else if (g_actorManager->eventRecords != NULL) {
                UpdateActorEventRecords();
            }

            MaybeTickChannelApproachValues(ctx + 0x808, lbl_8029E9D4);
            {
                s32 trg0 = (*(PadSlot **) (ctx + 0x2BC))->trg;
                fn_800BB594(trg0, lbl_8029E9D4);
                UpdateActivePadTriggerPopupRecords(trg0, lbl_8029E9D4);
            }
        } else {
            fn_8000623C(ctx, *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC));
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E9D4);
        MaybeAccumulateOptionalFloat((f32 *) *(ScaleRecord **) (ctx + 0x85F4), lbl_8029E9D4);
        CallPerEligiblePlayerSlot(ctx, (s32) g_actorManager);
        fn_8013F894((void *) lbl_8029C068, lbl_8029E9D4);

        if (lbl_8029C148 != 0) {
            f32 t = lbl_8029C144 + lbl_8029E8BC;
            lbl_8029C144 = t;
            if (t > lbl_8029E8B4) {
                lbl_8029C144 = lbl_8029E8B4;
            }
        } else {
            f32 t = lbl_8029C144 - lbl_8029E904;
            lbl_8029C144 = t;
            if (t < kStateFieldC150Zero) {
                lbl_8029C144 = kStateFieldC150Zero;
            }
        }

        {
            s32 intPart;
            f32 shadow = g_actorManager->field0x00 * *(f32 *) (ctx + 0x2F4);
            *(f32 *) (ctx + 0x860C) = -MaybeSplitFloatToInt(&intPart, shadow);
        }
    }

    DriveRumbleMotor((void *) lbl_8029C068, (((((SaveSlotData *) g_currentSaveSlot)->flags) >> 2) & 1));

    if (ctx[0] >= 1 && ctx[0] < 5) {
        PlayerRecord *player = (PlayerRecord *) (ctx + (s32) ctx[0xE] * 0xA0);
        g_actorManager->field0x28 = (s32) player->field0x24;
    } else {
        g_actorManager->field0x28 = 0;
    }

    fn_80062460();
    MaybeResetTextWindows();
    DrawChampionActorManagerFrame((s32) g_actorManager);
    DispatchPlayerSubObjectsByKind(ctx, (s32) g_actorManager);
    fn_80007B88(ctx, (s32) g_actorManager);

    if (*(u32 *) (ctx + 4) & 0x40000000) {
        void *trail = *(void **) (ctx + 0x480);
        f32 t;

        if (trail == NULL) {
            trail = fn_8012F588(4, 0x200, 0x100);
            *(void **) (ctx + 0x480) = trail;
        } else {
            *(s32 *) ((u8 *) trail + 8) = 0;
        }

        if (*(u32 *) (ctx + 4) & 3) {
            t = *(f32 *) (ctx + 0x450);
            if (t < lbl_8029E8B4) {
                t = t + lbl_8029E9D4;
                if (t > lbl_8029E8B4) {
                    t = lbl_8029E8B4;
                }
                *(f32 *) (ctx + 0x450) = t;
            }

            if (*(u32 *) (ctx + 4) & 2) {
                *(f32 *) (ctx + 0x440) = lbl_8029E8B4;
                *(f32 *) (ctx + 0x444) = kStateFieldC150Zero;
                *(f32 *) (ctx + 0x448) = kStateFieldC150Zero;
                *(f32 *) (ctx + 0x44C) = lbl_8029E8B4;
            } else {
                *(f32 *) (ctx + 0x440) = kStateFieldC150Zero;
                *(f32 *) (ctx + 0x444) = lbl_8029E8B4;
                *(f32 *) (ctx + 0x448) = kStateFieldC150Zero;
                *(f32 *) (ctx + 0x44C) = lbl_8029E8B4;
            }
        } else {
            t = *(f32 *) (ctx + 0x450);
            if (t > kStateFieldC150Zero) {
                t = t - lbl_8029E9D4;
                if (t < kStateFieldC150Zero) {
                    t = kStateFieldC150Zero;
                }
                *(f32 *) (ctx + 0x450) = t;
            }
        }

        {
            s32 packed;

            if (*(f32 *) (ctx + 0x450) > kStateFieldC150Zero) {
                f32 in4[4];
                f32 out4[4];

                in4[0] = lbl_8029E8B4;
                in4[1] = lbl_8029E8B4;
                in4[2] = lbl_8029E8B4;
                in4[3] = lbl_8029E8B4;
                LerpScreenFadeOverlay(out4, in4, (f32 *) (ctx + 0x440), t);

                {
                    register f32 ps0, ps1, ps2;
                    register f32 *outVec = out4;
                    register f32 *scale = g_colorQuantizeScale255;
                    register u8 *dst = (u8 *) &packed;
                    asm {
                        psq_l ps2, 0(outVec), 0, 0
                        psq_l ps0, 0(scale), 0, 0
                        psq_l ps1, 8(outVec), 0, 0
                        ps_mul ps2, ps2, ps0
                        ps_mul ps1, ps1, ps0
                        psq_st ps2, 0(dst), 0, 2
                        psq_st ps1, 2(dst), 0, 2
                    }
                }
            } else {
                packed = -1;
            }

            DrawChampionTrailMarkerDecal(trail, ctx + 0x318, ctx + 0x354, ctx + 0x360, packed, lbl_8029E8B4);
        }
        DrawChampionAimRibbon(ctx + 0x300, (*(u32 *) (ctx + 4) >> 1) & 1);
    }

    fn_8000759C(ctx, (s32) g_actorManager);
    MaybeSetTextRenderState();
    fn_8000E3A4(ctx);
    DrawLevelTickQuad();
    fn_8006DEA4();

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);

    if (ctx[0] == 7) {
        DrawAttractModeThrowMarkerBoard(ctx + 0x808);
        MaybeSetTextRenderState();
    }

    fn_800BB32C();
    fn_80099064();
    if (lbl_8029C144 > kStateFieldC150Zero) {
        fn_80098FBC();
    }

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }

    if (ctx[0x8618] != 0) {
        DrawFormattedLevelMessage(ctx[0x861B], (s8) ctx[0x861A]);
        {
            u8 v = ctx[0x8619];
            DrawIndexedLevelBox((u32) ((v | ~3) - ((u32) (v - 3) >> 1)) >> 31, (s8) ctx[0x861A], v);
        }
    }

    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();
}
