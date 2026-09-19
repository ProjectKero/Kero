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
#include "game/TickChannelApproachValues.h"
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
#include "game/DrawActiveWidgetRecords.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/fn_8006E1CC.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/fn_80098FBC.h"
#include "game/fn_80099064.h"
#include "game/SetScreenFadeOverlayThresholds_6arg.h"

#include "game/GameHeap.h"
#include "game/FreeIndexedElementArray.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/MaybeResetActorManager.h"
#include "game/fn_800101E4.h"
#include "game/fn_8006D49C.h"
#include "game/fn_8008A5BC.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_8013FC1C.h"
#include "game/StopAmbientTrack.h"
#include <dolphin/mtx.h>
#include <string.h>
#include "game/game.h"
#include "game/InitObjectPoolNodes.h"
#include "game/AllocActor.h"
#include "game/fn_800AD458.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_80134D70.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/BuildRotationMatrices.h"
#include "game/SetTaskManagerSlot.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/WorkerThread.h"


extern PadSlot *g_padStatus;
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array */
extern s32 lbl_8029C068;
extern u8 lbl_8029C140; /* "use the shared per-actor-event tick instead of TickChampionActorManagerFrame" gate byte, see this function's own comment */
extern u8 lbl_8029C148; /* a 2nd, unrelated gate byte selecting the lbl_8029C144 ramp direction below */
extern f32 lbl_8029C144; /* a ramp value, incremented toward 1.0 or decremented toward 0.0 depending on lbl_8029C148 */
extern f32 g_colorQuantizeScale255[2];
extern const f32 kStateFieldC150Zero; /* 0.0f, this mode's own zero constant (parallels Attract Mode's kRoundDataField0x3CZero) */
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
 * disasm (0x8000623C, size 0xA0). Calls `GetLanguage` (2nd arg dead,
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
 * `lbl_80164760+0xF0`/`+0x100` - Champion mode's OWN fade-color RGBA colors
 * (confirmed via address arithmetic) - i.e. this helper reaches directly
 * into Champion's own globals regardless of which state calls it.
 */
void fn_8000623C(void *ctx_, PadSlot *activePad) {
/* real 6-arg call shape at THIS call site only, see game/SetScreenFadeOverlayThresholds.h's own doc comment for the sibling case */
    extern void Nop_800CD024(s32 a);
    extern ScreenFadeOverlayColor lbl_80164850; /* == lbl_80164760+0xF0, Champion's own fade-color-start RGBA color (real f32 r,g,b,a per game/ScreenFadeOverlay.h) */
    extern ScreenFadeOverlayColor lbl_80164860; /* == lbl_80164760+0x100, fade-color-end RGBA color */
    extern f32 lbl_8029C8C0;
    extern f32 lbl_8029C8C4;

    u8 *ctx = (u8 *) ctx_;

    GetLanguage(0);

    if (ctx[0x8619] == 0 && (activePad->trg & 0x1000)) {
        ctx[0x8618] = 0;
        Nop_800CD024(0);
        SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 2, &lbl_80164850, &lbl_80164860, lbl_8029C8C0, lbl_8029C8C4);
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
 * @note Match: 81.34% (fuzzy)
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
 * countdown at `ctx+0x778`/`ctx+0x8604`, `TickChannelApproachValues`,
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
 * draw, exactly bracketing `DrawActiveWidgetRecords`/the `lbl_8029C144`-gated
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
 * NonMatching, 81.34% fuzzy. `fn_800062DC`/`fn_8000623C` (both
 * decompiled as real, separate functions earlier in this same file)
 * are bracketed with `#pragma dont_inline on`/`reset` (matching this
 * project's existing convention, e.g. dolphin/os/OSCacheInit.c) -
 * without it, `-inline auto` silently auto-inlines both into this
 * function instead of compiling to real `bl` calls the way retail's
 * own build does, merging their entire bodies (and every global/callee
 * THEY reference) into this function's own code instead of 2 clean
 * call instructions. Remaining residual: a 24-byte size difference
 * right at the function's very end, not a missing/wrong call.
 */
void UpdateLevelStateStrokePlay(s32 elapsedFrames) {
    /* MaybeGetLevelStateByte's own real confirmed definition
     * (game/GetLevelStateByte.c) returns u8, not s32 - checked whether to
     * fix this to match, but retail's own compiled bytes AT THIS CALL SITE
     * use a full-word `cmpwi r3, 0` (verified via rawdiff against obj/),
     * not the byte-masking `clrlwi.` a u8-typed comparison would compile
     * to - so the s32 local declaration is the one that's actually
     * correct here, a genuine historical prototype mismatch from separate
     * compilation (same class as this file's own already-documented
     * SetScreenFadeOverlayThresholds/Nop_800CD024 cases), not a bug to fix. */
    extern s32 MaybeGetLevelStateByte(void);
    /* Nop_8000B67C/Nop_8000B678's own real confirmed definitions
     * (game/NopCluster_8000B678.c) are TRUE 100% 4-byte `blr` no-op stubs
     * taking NO arguments - these call sites' own local externs still
     * declare a PadSlot* param because the argument is genuinely passed
     * (and silently ignored) at each real call site below, same
     * established "callee ignores its argument" idiom as GetLanguage
     * elsewhere in this project; kept faithful to the real call-site
     * bytes rather than dropping the (harmless) argument. */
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

            TickChannelApproachValues(ctx + 0x808, lbl_8029E9D4);
            {
                s32 trg0 = (*(PadSlot **) (ctx + 0x2BC))->trg;
                fn_800BB594(trg0, lbl_8029E9D4);
                UpdateActivePadTriggerPopupRecords(trg0, lbl_8029E9D4);
            }
        } else {
            fn_8000623C(ctx, *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC));
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E9D4);
        AccumulateOptionalFloat((f32 *) *(ScaleRecord **) (ctx + 0x85F4), lbl_8029E9D4);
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
    SetTextRenderState();
    fn_8000E3A4(ctx);
    DrawLevelTickQuad();
    fn_8006DEA4();

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);

    if (ctx[0] == 7) {
        DrawAttractModeThrowMarkerBoard(ctx + 0x808);
        SetTextRenderState();
    }

    DrawActiveWidgetRecords();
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

    RestoreRenderState();
    FinishFrameCopy();
}

/**
 * @note Address: 0x800943F0
 * @note Size: 0x1CC
 * @note Match: 94.42% (fuzzy)
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `exit` - confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800901FC_text.s,
 * 0x800943F0-0x800945BC). Copies each player's final position/rotation
 * (`+0xA4/+0xA8/+0xAC/+0xAE/+0xB0`, the SAME past-stride fields
 * game/GameState.h's own `PlayerRecord` comment flags) into
 * `g_levelTransitionParams`, tears the level down, and clears
 * `g_levelData` - same teardown sequence (`ForwardToMaybeSetDebugFlagByte0x4`,
 * `MaybeConditionalHeapFree2`, `fn_8006D49C`, the 3 conditional frees,
 * `fn_800101E4`, `fn_8013FC1C`, `MaybeReleaseObjectPoolNodes`,
 * `MaybeResetActorManager`, the ambient-channel-7..4 sweep, `GameHeapFree`)
 * as Champion's own `ExitLevelState` and Attract Mode's own
 * `MaybeExitLevelStateAttractMode`.
 *
 * ONE confirmed real structural difference from BOTH of those siblings:
 * this function has NO finisher-list-driven rank copy at all. Champion's
 * own exit (exit-reason-7 aside) and Attract Mode's own exit both first
 * walk a real finisher order (`ctx[0xD]` entries, `ctx[0x10+j]` giving each
 * finisher's own player index) before falling back to the "same address
 * every retry" idiom for any remaining un-finished players. THIS exit skips
 * the finisher-order walk entirely and goes straight to the fallback loop,
 * bounded by the plain player count (`ctx[0xC]`) instead of a finisher
 * count - confirmed via disasm (only ONE loop over player records exists in
 * this function at all, immediately followed by the position/rotation copy
 * loop; no read of `ctx[0xD]` or `ctx[0x10+...]` anywhere). Real-world
 * effect: every player's own rank/score byte+word (`g_levelTransitionParams
 * +0xA8+j`/`+0x98+j*4`) is populated ONLY via the fallback "first
 * `field0x16==0` player found, starting over from player 0 each retry"
 * idiom - i.e. whatever real per-hole win/rank bookkeeping might exist for
 * this mode, it does NOT live in this exit function's own finisher-copy
 * logic (there isn't any here to hold it). This is the same conclusion
 * already reached for Attract Mode's own exit (a pure copy-out, no
 * comparison logic) but even more stripped down - StrokePlay's exit is
 * LESS structured than Attract Mode's, despite StrokePlay's `update` being
 * structurally closer to Champion's own.
 *
 * Also confirmed: no `g_textClearColor` write anywhere in this function
 * (Attract Mode's own exit clears it; Champion's own exit never touches it
 * either - StrokePlay matches Champion here, consistent with StrokePlay's
 * init never setting a course-based background color either, see
 * game/LevelStateStrokePlay.c's own top comment).
 *
 * NonMatching, 94.42% fuzzy (29/119 instruction mismatches, retail is
 * 123 instructions). The fallback rank/time loop's inner search uses a
 * plain `for (remaining = ctx[0xC]; remaining > 0; remaining--)` -
 * what MWCC's -O4 recognizes as a fixed-trip-count loop and compiles to
 * `mtctr`/`bdnz` (matching retail) instead of a manual decrement-and-
 * compare. A shared `base` local (assigned once, reused by both `dst`
 * for the position loop and `rankOut`/`timeOut` for the fallback loop)
 * keeps one register live across both loops, matching retail's real
 * register reuse instead of a redundant 2nd address materialization.
 * Residual is register-number swaps throughout (which of r3/r4/r5/r6
 * holds `count`/`rankOut`/`timeOut`) plus one redundant GPR shadow-copy
 * of `remaining` that MWCC's mtctr conversion doesn't fully eliminate
 * even though the variable is otherwise dead after the loop - tried
 * alternate loop/pointer shapes, none closed it further.
 */
void ExitLevelStateStrokePlay(void) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *base;
    u8 *dst;
    s32 count;
    s32 j;

    fn_80042700();
    fn_8008A5BC((u8 *) g_levelData, (s32) g_actorManager);

    base = (u8 *) &g_levelTransitionParams;
    dst = base;
    for (j = 0; j < (s32) ctx[0xC]; j++) {
        PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);

        *(s32 *) (dst + 0x10) = player->field0x7C;
        *(f32 *) (dst + 0x18) = *(f32 *) ((u8 *) player + 0xA4);
        *(f32 *) (dst + 0x1C) = *(f32 *) ((u8 *) player + 0xA8);
        *(s16 *) (dst + 0x20) = *(s16 *) ((u8 *) player + 0xAC);
        *(s16 *) (dst + 0x22) = *(s16 *) ((u8 *) player + 0xAE);
        *(s16 *) (dst + 0x24) = *(s16 *) ((u8 *) player + 0xB0);

        dst += 0x24;
    }

    /* Fallback rank/score copy - the SAME "same address every retry" idiom
     * Champion's own exit and Attract Mode's own exit both use for
     * un-finished players, but here it is the ONLY copy loop (no preceding
     * finisher-order walk, see this function's own top comment). */
    {
        s32 *timeOut = (s32 *) (base + 0x98);
        u8 *rankOut = base + 0xA8;

        for (count = 0; count < (s32) ctx[0xC]; count++) {
            PlayerRecord *player0 = (PlayerRecord *) ctx;
            s32 remaining;

            for (remaining = ctx[0xC]; remaining > 0; remaining--) {
                if (player0->field0x16 == 0) {
                    rankOut[0] = player0->field0x17;
                    *timeOut = player0->field0x7C;
                    break;
                }
            }

            rankOut += 1;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    }

    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAB) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAA) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA9) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA8) = -1;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA4) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA0) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x9C) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x7C) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x58) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x34) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x10) = 0;

    ForwardToMaybeSetDebugFlagByte0x4();
    MaybeConditionalHeapFree2(*(ScaleRecord **) (ctx + 0x85F4));
    fn_8006D49C(ctx + 0x808);

    if (*(void **) (ctx + 0x7B0) != NULL) {
        GameHeapFree(*(void **) (ctx + 0x7B0));
    }
    if (*(void **) (ctx + 0x480) != NULL) {
        MaybeFreeIndexedElementArray(*(void **) (ctx + 0x480));
    }
    if (*(void **) (ctx + 0x378) != NULL) {
        MaybeFreeIndexedElementArray(*(void **) (ctx + 0x378));
    }

    fn_800101E4(ctx);

    fn_8013FC1C(lbl_8029C068);
    FreeAllWidgetRecords();
    fn_800BC7EC();
    MaybeReleaseObjectPoolNodes(g_actorManager, ctx + 0x1164);
    MaybeResetActorManager(g_actorManager);

    for (j = 7; j >= 4; j--) {
        StopAmbientTrack(j);
    }

    GameHeapFree(ctx);
    g_levelData = NULL;
}

extern s32 g_frameTimeNeedsReset;
extern s8 lbl_8029C142; /* StrokePlay's own per-mode state byte, see game/StateByte8029C142Cluster.c's own getter/setter cluster (reached via g_actorEventOpcodeTable) */
extern void *g_stateAssetTable[]; /* g_stateAssetTable, see game/LevelState.c's own extern comment */
extern void *lbl_80167778[32]; /* StrokePlay's OWN per-kind entity-template record table (alternating record/data-slot pointer pairs, see game/sweep_data/sweep_data_80167448.c) - a DIFFERENT table than lbl_801677F8 below, confirmed via disasm (this function's entity-spawn loop indexes lbl_80167778, its later per-player costume-claim loop indexes lbl_801677F8 - Attract Mode's own init uses lbl_801677F8 for BOTH) */
extern u8 lbl_8016E4A8[0x14]; /* per-player character/costume selection lookup, see game/LevelStateAttractMode.c's own comment */
extern u8 lbl_801677F8[]; /* costume/character record table indexed by lbl_8016E4A8's own result * 8, same table Attract Mode's init uses for its own per-player costume claim */
#include "game/ResolvedCourseHandle.h"
extern f32 kFadeColorBlackOpaqueStrokePlay[4]; /* real RGBA color, StrokePlay's own copy of game/LevelStateAttractMode.c's own kFadeColorBlackOpaqueAttractMode */
extern f32 kFadeColorBlackTransparentStrokePlay[4]; /* real RGBA color, StrokePlay's own copy of game/LevelStateAttractMode.c's own kFadeColorBlackTransparentAttractMode */
extern f32 lbl_8029E8A0; /* initial gauge value, StrokePlay's own copy of Attract Mode's lbl_8029E9E0 */
extern f32 lbl_8029E8B8; /* this mode's own copy of Attract Mode's lbl_8029E9F8 */

/**
 * @note Address: 0x800945BC
 * @note Size: 0x514
 * @note Match: 72.45% (fuzzy)
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `init` - a near-verbatim
 * sibling of game/LevelStateAttractMode.c's own MaybeInitLevelStateAttractMode
 * (itself a sibling of Champion mode's InitLevelState): allocates and
 * zeroes the same 0x86B0-byte `g_levelData` blob, copies the same
 * course/mode byte pair out of `g_levelTransitionParams` (`+0x85F0`=course
 * index, `+0x85F1`=mode byte), streams the course's asset table
 * synchronously via `fn_800AD458` (no DVD-streaming state machine, exactly
 * like Attract Mode's own init - no `LoadDvdAssetEntry`/`SetAsyncDvdRead`/
 * worker-thread creation anywhere in this function either), and performs the
 * same per-player registration / zone-descriptor copy / entity-template
 * spawn / per-player costume-claim sequence.
 *
 * This state is reached as a genuine, DELIBERATE alternative to Champion
 * mode - NOT an accident of course-index arithmetic the way Attract Mode is.
 * `game/LogoState.c`'s own real `MaybeUpdateLogoState` switches on
 * `lbl_8029C090` (0 = Champion, 1 = Attract Mode, 2 = Stroke Play) to pick
 * `g_nextGameStateIndex`, and `game/ActorEventHandlerCluster_8002A358.c`'s
 * own `fn_8002A3EC` (a real, already-decompiled entry of the
 * `g_actorEventOpcodeTable` 508-entry table) explicitly sets
 * `lbl_8029C090 = (lbl_8029C156 != 0) ? 2 : 0` - i.e. some real, scripted
 * in-game trigger (an actor-event record, not yet traced to a specific
 * NPC/menu) deliberately chooses between starting a Champion run or a
 * Stroke Play run via a single parameter. This is the strongest evidence in
 * the project that GAME_STATE_STROKE_PLAY is a real, intentionally
 * implemented alternate ruleset, not leftover/misassigned content.
 *
 * 6 confirmed real structural differences from Attract Mode's own init
 * (itself already a documented sibling of Champion's, see that file's own
 * top comment for the shared baseline):
 *
 * 1) A UI-rect setup call with NO parallel anywhere else in the project:
 *    `WriteS16RecordFields(g_actorManager->0x44, 0, 0xDD, 0x2B, 0x13, 4)` - this is
 *    `WriteS16RecordFields`'s ONLY call site in the entire retail binary (confirmed
 *    via a whole-.text `bl WriteS16RecordFields` search). `WriteS16RecordFields` itself
 *    (0x80134AC8, size 0x20) writes 4 s16 values into a stride-8 record at
 *    `base + index*8 + 0x4EC` - `g_actorManager->0x44` is the SAME
 *    per-actor-manager sub-struct `fn_80134D70`/`fn_80134C74`'s own dispatch
 *    shape already reads elsewhere (see game/FinishHitReaction.c/
 *    game/MaybeUpdateWobbleSpring.c), allocated via
 *    game/AllocCounted1068ByteArray.c's own 0x530-byte header + N*0x42C
 *    per-actor records - so this writes into a small fixed slot table
 *    inside that sub-struct's OWN header (index 0 of a `+0x4EC` array,
 *    well before the per-actor records start at `+0x530`). Real semantic
 *    meaning of the 4 values (0xDD, 0x2B, 0x13, 4) is unconfirmed (a
 *    plausible small UI rect/threshold), but the STRUCTURAL fact - a
 *    dedicated one-shot setup call unique to this state - is real.
 *
 * 2) Resets ambient sound channels 7 down to 4 (inclusive) at INIT time
 *    (`do { StopAmbientTrack(i); } while (i-- >= 4)`, i starting at 7) -
 *    confirmed via disasm. Attract Mode (and Champion) only run this exact
 *    sweep at EXIT time (see game/LevelStateExitAttractMode.c's own top
 *    comment) - StrokePlay's init runs it a SECOND time, immediately after
 *    copying the course/mode byte pair, before touching DVD state at all.
 *
 * 3) Propagates `g_currentSaveSlot`'s own +0xC8 controllerType field
 *    (include/game/GameSettings.h/SaveSlotState.h) into TWO
 *    `g_levelTransitionParams` byte fields (`+0xE` and `+0x32`) right after
 *    the zone-descriptor copy - not present in Attract Mode's init at all.
 *
 * 4) The entity-template spawn loop indexes a DIFFERENT table
 *    (`lbl_80167778`, this state's own 32-entry alternating
 *    record/data-slot pointer array) than the LATER per-player
 *    costume-claim loop (`lbl_801677F8`, the SAME table Attract Mode's own
 *    init uses for both purposes) - confirmed via disasm (2 separate
 *    `lis`/`addi` base materializations, 0x80 bytes apart). Every other
 *    field-level access shape inside the spawn loop itself (per-entity
 *    `obj->0x17/0x10/0x18/0x1A/0x74/0x38/0x3C/0x40`, the 8-float
 *    `memcpy`-shaped block from `tmpl+0x18`, `g_renderSlotHandleTable` render-slot
 *    registration) is otherwise byte-identical to Attract Mode's own loop.
 *
 * 5) No "already-shuffled round-data" special case: Attract Mode's own init
 *    has an extra block (gated on `lbl_8029BD80`) that feeds a pre-shuffled
 *    `NewGameSetup.c` course-table entry into the newly spawned main actor's
 *    height/pitch fields when this level was entered via the "Start a game"
 *    flow. StrokePlay's init has NO such block anywhere - it goes straight
 *    from the per-player registration loop into the entity-spawn loop.
 *
 * 6) Also zeroes a field at `ctx+0x11C` (real semantic unconfirmed, kept as
 *    a raw offset store), alongside the usual `ctx+0x7C` clear at the very
 *    end - Attract Mode's own init has no equivalent `ctx+0x11C` store.
 *    CORRECTED 2026-09-06: this bullet used to also claim
 *    `MaybeCreateFadeTask()`/`ctx+0x2A4` was StrokePlay-exclusive - it is
 *    NOT; that was a real bug in game/LevelStateAttractMode.c (a whole
 *    missing call, now fixed there too, see that file's own top comment) -
 *    both states genuinely call it.
 *
 * Also confirmed IDENTICAL to Attract Mode's init: the `fn_80134D70`
 * dispatch call shape (`fn_80134D70(g_actorManager->0x44,
 * g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx->0xF)`, gated on that same u16 being
 * non-zero - m2c mis-renders this call by dropping the 2nd argument, the
 * SAME known "wrong call argument" class this project has hit before;
 * ground-truth disasm at 0x80094A0C-0x80094A1C confirms all 4 real
 * arguments), the `MaybeResetActorManager`/`AllocActor(3,0,-1)`/
 * `fn_80007C20`/`fn_8006D57C`/`SetupVec3AddPairedSingle`/`AllocScaleRecord`/
 * `SetScreenFadeOverlayThresholds` tail sequence, and the shared screen-fade overlay
 * (`g_screenFadeOverlay`) setup. One real ORDERING difference from Attract Mode:
 * `MaybeResetActorManager(g_actorManager)` runs AFTER the heap alloc/memset/
 * `ctx[0]=0` here (confirmed via disasm), whereas Attract Mode's own init
 * runs it BEFORE the alloc.
 *
 * Unlike Attract Mode's init, this function never calls `fn_800063B4` or
 * touches `g_textClearColor` at all - no course-based background-color
 * palette switch anywhere in this function (confirmed: no such call
 * anywhere in the disassembly).
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees) - real control flow/field offsets/call shapes
 * above are all confirmed via m2c + ground-truth disasm cross-check where
 * explicitly noted, not guessed.
 *
 * 3 real bugs found+fixed 2026-09-06 (64.5% -> 72.1% fuzzy), confirmed via
 * ground-truth disasm + relocation cross-check, NOT register tie-breaks:
 * 1) `fn_800AD458`'s 4th arg (asset-load completion callback) was the WRONG
 *    function - `fn_80095334` (Attract Mode's own distinct callback,
 *    copy-pasted from that sibling file) instead of the real
 *    `fn_800905C0` (confirmed via the real relocation at this call site's
 *    own `lis`/`addi` pair).
 * 2) `WriteS16RecordFields`'s call was missing a genuine (if dead-in-the-callee) 7th
 *    argument - ground-truth disasm shows `li r9,0` immediately before the
 *    call even though the 0x20-byte callee body never reads r9; the real
 *    signature takes 7 args.
 * 3) The entity-spawn loop's rotation-matrix setup was calling
 *    `fn_801420F8` with a bogus m2c-guessed 3-arg signature
 *    (`(spawn, sub, s32)`) and then `memcpy`-ing 8 floats straight out of
 *    the per-entity TEMPLATE record into the spawned object's own rotation
 *    field - reading uninitialized/wrong template bytes instead of a real
 *    computed rotation, a genuine gameplay-visible spawn-orientation bug.
 *    `fn_801420F8`'s real, project-wide-confirmed signature is `void *
 *    fn_801420F8(Mtx44 dst, f32 farg0)` (a Y-axis rotation-matrix builder,
 *    see game/BuildRotationMatrices.h) - the real call builds a LOCAL Mtx44
 *    from the per-course carousel angle at `tmpl+0x14`, then copies its 3x3
 *    upper-left submatrix into the object's own `+0x44` field, exactly
 *    matching the already-confirmed sibling spawn loop in
 *    game/CourseSelectStateInit.c. `sub` (obj->0x74) is NOT one of
 *    fn_801420F8's arguments at all - the 2 `sub->` stores right before the
 *    call are unrelated, separate field writes.
 *
 * LevelStateAttractMode.c's own entity-spawn loop has the textually
 * IDENTICAL memcpy-based bug (same wrong fn_801420F8 signature/call shape)
 * - fix there too, not just here.
 *
 * Remaining gap after these 3 fixes is a real, chased-but-unresolved
 * register-allocation tie-break: retail caches `g_actorManager` into ONE
 * callee-saved register (r28) for the WHOLE function (reused at
 * MaybeResetActorManager/fn_800AD458/InitObjectPoolNodes/fn_800ABFE0/
 * the 2 `->0xC` field reads), while re-reading the raw global fresh only at
 * the 2 `->0x44` field reads (WriteS16RecordFields/fn_80134D70's args) - reproduced
 * here via a local `actorManager` variable read at the same early point in
 * the function (before `GameHeapAlloc`), used at the same call sites,
 * leaving the 2 `->0x44` reads as raw `g_actorManager` reads. This closed
 * the large majority of the gap, but our compile still uses 1 more
 * callee-saved register than retail (r23-r31 vs r24-r31) and a bigger stack
 * frame (0xe0 vs 0x90) - tried a bounded permuter run (~3500 iterations,
 * `-j 8 --best-only --stop-on-zero`), base score was anomalously high
 * (11240, not the "tens" a clean single-function base.c should show - this
 * function calls ~25 different `fn_` externs, several still-unlanded,
 * matching this project's own documented "heavy extern-to-unlanded-function
 * use inflates the score" caveat) and it plateaued without reaching 0 -
 * not chased further this session, a good candidate for a future longer run
 * or a structural lever (see kero_register_tiebreak_playbook).
 */
void InitLevelStateStrokePlay(void) {
/* real 0-arg signature, game/ConditionalHeapFree2.c */
/* real 0-arg signature, game/CreateFadeTask.c */
/* still-unclaimed callback target, passed by address only - confirmed via ground-truth disasm reloc at +0xe2/+0xee, NOT fn_80095334 (that's Attract Mode's own distinct callback, confirmed separately) */
#include "game/fn_800CCDE4.h"
#include "game/AllocScaleRecord.h"
#include "game/MaybeCreateFadeTask.h"
#include "game/fn_800ABFE0.h"
#include "game/fn_80007C20.h"
#include "game/fn_80008058.h"
#include "game/fn_80010238.h"
#include "game/fn_80050788.h"
#include "game/fn_80066F10.h"
#include "game/fn_8006D57C.h"
#include "game/fn_8006E3AC.h"
#include "game/fn_800905C0.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/WriteS16RecordFields.h"
/* real signature, game/fn_800ABFE0.c (no shared header) */

    u8 *ctx;
    s32 i;
    s32 channel;
    ActorManager *actorManager;
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));

    lbl_8029C142 = 0;
    actorManager = g_actorManager;

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);
    ctx[0] = 0;

    MaybeResetActorManager(actorManager);
    MaybeSetTaskManagerSlot(0, (void *) fn_800B9B10(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    fn_800BC7EC();

    WriteS16RecordFields((void *) g_actorManager->eventRecords, 0, 0xDD, 0x2B, 0x13, 4, 0);

    ctx[0x85F0] = g_levelTransitionParams.courseIndex;
    ctx[0x85F1] = g_levelTransitionParams.exitReason;

    for (channel = 7; channel >= 4; channel--) {
        StopAmbientTrack(channel);
    }

    SetDvdReadMode(1);
    fn_800AD458(actorManager, &g_stateAssetTable[(s32) g_levelTransitionParams.courseIndex], 1, (s32) fn_800905C0);
    InitObjectPoolNodes(actorManager, ctx + 0x1164, 0);

    {
        /* 2 environment "zone" descriptor copies (3 words each) picked by
         * `ctx+0x2CE`/`ctx+0x2CF` from `g_resolvedCourseHandle.zones` -
         * byte-identical shape to Attract Mode's own init. */
        u8 *table = (u8 *) g_resolvedCourseHandle.zones;
        s32 *zoneA = (s32 *) (table + ctx[0x2CE] * 0xC);
        s32 *zoneB = (s32 *) (table + ctx[0x2CF] * 0xC);

        *(s32 *) (ctx + 0x2D0) = zoneA[0];
        *(s32 *) (ctx + 0x2D4) = zoneA[1];
        *(s32 *) (ctx + 0x2D8) = zoneA[2];
        *(s32 *) (ctx + 0x2DC) = zoneB[0];
        *(s32 *) (ctx + 0x2E0) = zoneB[1];
        *(s32 *) (ctx + 0x2E4) = zoneB[2];
    }

    {
        u8 controllerType = ((SaveSlotData *) g_currentSaveSlot)->controllerType;
        g_levelTransitionParams.players[0].fieldA = controllerType;
        g_levelTransitionParams.players[1].fieldA = controllerType;
    }

    ctx[0xC] = 0;
    {
        u8 *record = (u8 *) &g_levelTransitionParams;

        for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
            fn_80008058(ctx, i, record + 4);
            record += 0x24;
            ctx[0xC] = (u8) (ctx[0xC] + 1);
        }
    }

    /* Entity-template spawn loop - indexes THIS state's own lbl_80167778
     * table (not lbl_801677F8, see this function's own top comment). Every
     * per-entity field shape below is otherwise identical to Attract Mode's
     * own equivalent loop. */
    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++) {
        u8 *tmpl = (u8 *) &g_resolvedCourseHandle.templates[i];
        u8 kind = tmpl[0];
        void *obj = fn_800ABFE0(actorManager, (u8 *) lbl_80167778 + (kind - 1) * 8,
            (void *) *(s32 *) ((u8 *) lbl_80167778 + kind * 8 - 4));

        if (obj != NULL) {
            void *sub = *(void **) ((u8 *) obj + 0x74);
            s32 flags;
            u16 field2 = *(u16 *) (tmpl + 2);
            Mtx44 rotMtx;

            *(u8 *) ((u8 *) obj + 0x17) = tmpl[1];
            flags = *(s32 *) ((u8 *) obj + 0x10) | *(s32 *) (tmpl + 4);
            *(s32 *) ((u8 *) obj + 0x10) = flags;
            *(u16 *) ((u8 *) obj + 0x18) = *(u16 *) (tmpl + 6);
            if ((s16) *(u16 *) ((u8 *) obj + 0x18) >= 0) {
                *(s32 *) ((u8 *) obj + 0x10) |= 0x800000;
            }
            if (field2 != 0) {
                u16 v = *(u16 *) ((u8 *) obj + 0x1A);
                *(u16 *) ((u8 *) obj + 0x1A) = (u16) ((v & ~0xFFC0) | ((field2 << 6) & 0xFFC0));
                if (field2 <= 0x280) {
                    g_renderSlotHandleTable[(field2 * 4 & 0x3FFFC) / 4] = (s32) obj;
                }
            }

            *(f32 *) ((u8 *) sub + 0x18) = lbl_8029E8B4;
            *(s16 *) ((u8 *) sub + 0x78) = (s16) tmpl[0];

            /* BUG FIX: this was previously calling fn_801420F8 with the
             * wrong signature/args (`fn_801420F8(spawn, sub, *(s32*)(tmpl+
             * 0x14))`, a bogus 3-arg m2c guess) and then memcpy'ing 8 floats
             * straight out of the template record (tmpl+0x18) into obj's own
             * rotation-matrix field - reading uninitialized/wrong template
             * bytes instead of a real rotation matrix. fn_801420F8's real,
             * confirmed signature is `void *fn_801420F8(Mtx44 dst, f32
             * farg0)` (see game/BuildRotationMatrices.h) - a Y-axis
             * rotation-matrix builder. Ground-truth disasm confirms `sub` is
             * NOT one of its arguments (the 2 sub-> stores just above are
             * unrelated, separate field writes); the real dst is a LOCAL
             * Mtx44 stack buffer, and farg0 is `tmpl+0x14` read as a float
             * (the per-course carousel angle), matching the confirmed sibling
             * spawn loop in game/CourseSelectStateInit.c exactly. The 3x3
             * upper-left submatrix (skipping each row's own 4th column) is
             * then copied into obj's own +0x44 rotation field - real
             * gameplay-visible spawn-rotation bug, not a register tie-break. */
            fn_801420F8(rotMtx, *(f32 *) (tmpl + 0x14));
            *(f32 *) ((u8 *) obj + 0x44) = rotMtx[0][0];
            *(f32 *) ((u8 *) obj + 0x48) = rotMtx[0][1];
            *(f32 *) ((u8 *) obj + 0x4C) = rotMtx[0][2];
            *(f32 *) ((u8 *) obj + 0x50) = rotMtx[1][0];
            *(f32 *) ((u8 *) obj + 0x54) = rotMtx[1][1];
            *(f32 *) ((u8 *) obj + 0x58) = rotMtx[1][2];
            *(f32 *) ((u8 *) obj + 0x5C) = rotMtx[2][0];
            *(f32 *) ((u8 *) obj + 0x60) = rotMtx[2][1];
            *(f32 *) ((u8 *) obj + 0x64) = rotMtx[2][2];

            *(f32 *) ((u8 *) obj + 0x38) = *(f32 *) (tmpl + 8);
            *(f32 *) ((u8 *) obj + 0x3C) = *(f32 *) (tmpl + 0xC);
            *(f32 *) ((u8 *) obj + 0x40) = *(f32 *) (tmpl + 0x10);

            SnapActorToGroundHeight(obj);

            {
                s32 slotIndex = *(s32 *) (ctx + 0x714);
                *(void **) (ctx + 0x718 + slotIndex * 4) = obj;
                *(s32 *) (ctx + 0x714) = slotIndex + 1;
            }
        }
    }

    fn_80010238(ctx);
    SetSyncDvdRead();

    /* Per-player character/costume claim - back to lbl_801677F8, the SAME
     * table Attract Mode's own init uses (see this function's own top
     * comment). */
    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        u8 pick = lbl_8016E4A8[((u8 *) &g_levelTransitionParams)[4 + i]];
        if (fn_800CCDE4(*(s32 *) (lbl_801677F8 + pick * 8)) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, pick);
        }
    }

    /* BUG FIX: was a truncating `ctx[0x2A0] = (u8) ...` byte store - real
     * disasm shows `stw r3, 0x2a0(r27)`, a full 32-bit word store. */
    *(s32 *) (ctx + 0x2A0) = fn_80050788();
    *(void **) (ctx + 0x2A4) = MaybeCreateFadeTask();

    {
        void *actorObj;
        s32 flags;

        actorObj = AllocActor(3, 0, -1);
        *(void **) (ctx + 0x298) = actorObj;
        flags = *(s32 *) ((u8 *) actorObj + 0x10) | 0x20000000 | 0x40;
        *(s32 *) ((u8 *) actorObj + 0x10) = flags;
        *(s32 *) (ctx + 0x29C) = -1;
        ctx[0xD] = 0;
        ctx[0xE] = 0;
        fn_80007C20(ctx, -1, flags, actorObj);
    }

    *(s16 *) (ctx + 0x2CC) = 0x5DC;
    fn_8006D57C(ctx + 0x808);
    *(s32 *) ((u8 *) actorManager->primaryWidget + 0x2F0) = 1;
    SetupVec3AddPairedSingle(actorManager->primaryWidget, ctx + 0x18, kStateFieldC150Zero,
        lbl_8029E8B4, kStateFieldC150Zero);
    *(f32 *) (ctx + 0x8600) = lbl_8029E8A0;
    fn_80066F10(ctx + 0x10000);
    fn_8006E3AC();
    *(ScaleRecord **) (ctx + 0x85F4) = AllocScaleRecord();

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
    }

    colorStart[0] = (s32) kFadeColorBlackOpaqueStrokePlay[0];
    colorStart[1] = (s32) kFadeColorBlackOpaqueStrokePlay[1];
    colorStart[2] = (s32) kFadeColorBlackOpaqueStrokePlay[2];
    colorStart[3] = (s32) kFadeColorBlackOpaqueStrokePlay[3];
    colorEnd[0] = (s32) kFadeColorBlackTransparentStrokePlay[0];
    colorEnd[1] = (s32) kFadeColorBlackTransparentStrokePlay[1];
    colorEnd[2] = (s32) kFadeColorBlackTransparentStrokePlay[2];
    colorEnd[3] = (s32) kFadeColorBlackTransparentStrokePlay[3];
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
        (s32) kFadeColorBlackTransparentStrokePlay[2], (s32) kFadeColorBlackTransparentStrokePlay[1], (s32) kFadeColorBlackTransparentStrokePlay[0], colorEnd,
        lbl_8029E8B4, lbl_8029E8B8);

    g_screenFadeOverlay.flags |= 1;
    *(s32 *) (ctx + 0x11C) = 0;
    *(s32 *) (ctx + 0x7C) = 0;

    g_frameTimeNeedsReset = 1;
}
