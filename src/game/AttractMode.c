#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CurveKey.h"
#include "game/Scene.h"
#include "game/GameSystem.h"
#include "game/PsVec.h"
#include "game/BuildRotationMatrices.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/SetupAimTrailMarker.h"
#include "game/SharedConstants.h"
#include "game/sweep_data/fn_80094BFC.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/CopySceneSlotView.h"
#include "game/ActivateSceneView.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SceneCamera.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/DolphinRuntimeState.h"
#include "game/UnitAxes.h"
#include "game/TextLinePair.h"
#include "game/GameState.h"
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
#include "game/Actor.h"
#include "game/LevelTransitionParams.h"
#include "game/MTRandom.h"
#include "game/fn_80095334.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/RotatePoint.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/fabsf.h"
#include "game/NewGameSetup.h"
#include "game/AimReactionTable.h"
#include "game/InitPadRumbleChannelTable.h"
#include <math.h>
#include "game/GameHeap.h"
#include "game/SinCosPoly.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PlayUISound.h"
#include "game/fn_800224DC.h"
#include "game/ScaleRecord.h"
#include "game/IsScaleRecordFinished.h"
#include "game/fn_80134D70.h"
#include "game/fn_800BCBF8.h"
#include "game/AddPlayerSlotCounterDelta.h"
#include "game/MaybeSetActorExtraDataFields0x114And0x7E.h"
#include "game/MaybeSetSlotModeFlag.h"
#include "game/fn_8001149C.h"
#include "game/fn_80010B8C.h"
#include "game/fn_800114F4.h"
#include "game/fn_80021FE8.h"
#include "game/fn_8002226C.h"
#include "game/fn_80022368.h"
#include "game/fn_800BCD38.h"
#include "game/ResolvedCourseHandle.h"
#include "game/fn_800BCF70.h"
#include "game/StartSceneViewFollow.h"
#include "game/MaybeSetTargetIdAndFlag.h"
#include "game/fn_8004F678.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/ArcSinPoly.h"
#include "game/MTRandomFloat.h"
#include "game/IndexedElementArray.h"
#include "game/sweep/fn_80010130.h"
#include "game/InitAspectRatioStructAndPlaySound.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/fn_80010C58.h"
#include "game/fn_80095534.h"
#include "game/fn_8006CCF0.h"
#include "game/fn_800BD6A8.h"
#include "game/fn_800BD73C.h"
#include "game/SwitchAnimChannel.h"
#include "game/CalcProjectileRange.h"
#include "game/GetTextureCacheSlot.h"
#include "game/fn_80006AA4.h"
#include "game/fn_800A2114.h"
#include "game/FindNearestNodeAndStoreResult.h"
#include "game/SceneViewHelpers.h"
#include "game/fn_80008FAC.h"
#include "game/fn_80041610.h"
#include "game/RunTypeDispatchTableLoop.h"
#include "game/fn_80010F90.h"
#include "game/RenderPipelineState.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/AccumulateOptionalFloat.h"
#include "game/FloatSplitUtil.h"
#include "game/RenderEngine.h"
#include "game/DrawQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/UpdateSlotModeIntegrator.h"
#include "game/fn_8000759C.h"
#include "game/fn_80007B88.h"
#include "game/fn_8000E3A4.h"
#include "game/UpdateRotatingTexMatrix.h"
#include "game/DrawLevelTickQuad.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/fn_8006DEA4.h"
#include "game/fn_8006E1CC.h"
#include "game/DispatchPlayerSubObjectsByKind.h"
#include "game/CallPerEligiblePlayerSlot.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/TickChampionSceneFrame.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/PadTriggerPopupManager.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/DrawChampionAimRibbon.h"
#include "game/DrawChampionTrailMarkerDecal.h"
#include "game/SinPoly.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/DriveRumbleMotor.h"
#include "game/fn_8013F894.h"
#include "game/TickChannelApproachValues.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/fn_800101E4.h"
#include "game/fn_8006D49C.h"
#include "game/fn_8008A5BC.h"
#include "game/MaybeResetScene.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"
#include "game/fn_8013FC1C.h"
#include "game/StopAmbientTrack.h"
#include "game/ModelAsset.h"
#include "game/SfxBank.h"
#include "game/StateAssetTable.h"
#include "game/MainLoop.h"
#include "game/DvdReadMode.h"
#include "game/game.h"
#include "game/InitObjectPoolNodes.h"
#include "game/AllocActor.h"
#include "game/fn_800AD458.h"
#include "game/SetTaskManagerSlot.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/WorkerThread.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/fn_800CCDE4.h"
#include "game/AllocScaleRecord.h"
#include "game/MaybeCreateFadeTask.h"
#include "game/fn_800063B4.h"
#include "game/fn_800ABFE0.h"
#include "game/fn_80008058.h"
#include "game/fn_80010238.h"
#include "game/fn_80050788.h"
#include "game/fn_80066F10.h"
#include "game/fn_8006D57C.h"
#include "game/fn_8006E3AC.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"
#include <dolphin/os.h>

extern u8 lbl_8016E7A4[4][3];
extern const f32 lbl_8029E9E4;
extern const f32 lbl_8029E9EC;

/**
 * @note Address: 0x80094BFC
 * @note Size: 0x318
 * @note Match: 86.11% (fuzzy)
 *
 * Attract mode's twin of UpdateChampionResultsTransitionPhase: aims the
 * camera at the landed throw, waits, then plays the camera curve picked by
 * the course's kind/sub-kind (lbl_8016E7A4) before handing control back.
 * Any player holding a button in 0xF00 skips straight to the end.
 */
s32 UpdateAttractModeTransitionPhase(void *ctx_, f32 dt) {
    void *actor = g_scene->activeView;
    u32 mask = 0;
    u8 *ctx = (u8 *) ctx_;
    s32 count = ctx[0xC];
    u8 *player = ctx;

    for (; count > 0; count--) {
        s8 slot = *(s8 *) (player + 0x91);
        if (slot != -1) {
            mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->held;
        }
        player += 0xA0;
    }

    switch (ctx[2]) {
    case 0: {
        Vec dir;

        *(u8 *) ((u8 *) actor + 0x2F0) = 0;
        SubVec(&dir, (Vec *) (ctx + 0x2DC), (Vec *) (ctx + 0x2D0));
        SetupAimTrailMarker(actor, ctx + 0x2D0, &dir, 25.0f);
        ctx[0x778] = 0xA;
        ctx[2] = 1;
        break;
    }

    case 1:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) > lbl_8029E9E4) {
            void **table = *(void ***) (ctx + 0x85F8);

            if (table != NULL) {
                void *entry = table[lbl_8016E7A4[ctx[0x2CE]][ctx[0x2CF]]];

                *(s32 **) (ctx + 0x85FC) = (s32 *) ResolveRelOffsetEntry(g_scene->eventRecords, (s32) entry);
                ctx[2] = 2;
            } else {
                ctx[2] = 3;
            }
            *(f32 *) (ctx + 0x70C) = kRoundDataField0x3CZero;
        }
        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;

    case 2: {
        s32 *table = *(s32 **) (ctx + 0x85FC);
        CurveChannel channel;
        f32 out[6];
        Mtx44 mtx;
        f32 scaledTimer;

        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        scaledTimer = 30.0f * *(f32 *) (ctx + 0x70C);

        /* table: a word count (11 words per key), then the keys */
        channel.keys = (CurveKey *) (table + 1);
        channel.keyCount = (u32) (s16) *table / 11;
        channel.lastFrame = channel.keys[channel.keyCount - 1].frame;

        EvaluateCurveChannel(&channel, 6, out, scaledTimer);

        *(f32 *) ((u8 *) actor + 0x0) = out[0];
        *(f32 *) ((u8 *) actor + 0x4) = out[1];
        *(f32 *) ((u8 *) actor + 0x8) = out[2];

        fn_801421E8(mtx, out[3], out[4], out[5]);

        *(u32 *) ((u8 *) actor + 0xC) = *(u32 *) &mtx[0][0];
        *(u32 *) ((u8 *) actor + 0x10) = *(u32 *) &mtx[0][1];
        *(u32 *) ((u8 *) actor + 0x14) = *(u32 *) &mtx[0][2];
        *(u32 *) ((u8 *) actor + 0x18) = *(u32 *) &mtx[1][0];
        *(u32 *) ((u8 *) actor + 0x1C) = *(u32 *) &mtx[1][1];
        *(u32 *) ((u8 *) actor + 0x20) = *(u32 *) &mtx[1][2];
        *(u32 *) ((u8 *) actor + 0x24) = *(u32 *) &mtx[2][0];
        *(u32 *) ((u8 *) actor + 0x28) = *(u32 *) &mtx[2][1];
        *(u32 *) ((u8 *) actor + 0x2C) = *(u32 *) &mtx[2][2];

        if ((s32) scaledTimer > channel.lastFrame) {
            *(f32 *) (ctx + 0x70C) = kRoundDataField0x3CZero;
            ctx[2] = 3;
        }
        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;
    }

    case 3:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029E9EC || (mask & 0xF00)) {
            ctx[2] = 4;
        }
        break;

    case 4:
        ctx[0x778] = 6;
        *(f32 *) (ctx + 0x8604) = kRoundDataField0x3CZero;
        return 0;
    }

    return -1;
}

/**
 * @note Address: 0x80094F14
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-for-byte identical shape (and struct-field offsets) to
 * MaybeTryClaimFlaggedSlot (0x800901D0, see game/TryClaimFlaggedSlot.c), just
 * at a different address, so likely the same source pattern instantiated for
 * a different struct/table rather than a true "sibling" function.
 */
s32 MaybeTryClaimFlaggedSlot2(void *ctx) {
    u8 *slot = (u8 *) ctx;

    if (slot[2] == 0) {
        slot[2] = 1;
        slot[0xE] = 0;
        return 0xA;
    }
    return -1;
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


extern const f32 lbl_8029E9F8;

/**
 * @note Address: 0x80094F40
 * @note Size: 0x254
 * @note Match: 83.75% (fuzzy)
 *
 * `lbl_8016E77C[6]` - Attract Mode's own dispatch-table slot 6, called as
 * `(ctx, pad, dt)` like every sibling entry (only `ctx`/`dt` actually
 * read - `pad` unused, matching this cluster's own dead-2nd-arg shape).
 *
 * Real structure - a small sub-state machine on `ctx->2`:
 *  - State 0 (first entry): sets 2 flag bits on `ctx->4`
 *    (`0x10000000`/`0x800`), grabs a fresh render slot
 *    (`ActivateSceneView(scene, 1)`) and, if a fixed shared target slot
 *    (`g_renderSlotHandleTable[6]`) is populated, releases the active player's own
 *    "held" child actors' render-state bits (`0x20000000`/`0x40` OR'd
 *    onto each non-NULL child at `rec->4`/`8`/`0xC`/`0x10`, same 4-child
 *    pattern this cluster's own claim/aim blocks already use elsewhere)
 *    and un-parents them (`SetActorReactionKindAndSwitchAnim(child, 0)`), computes a normalized
 *    direction from `rec->0x10+0x38` toward the shared target's own
 *    `+0x38` via `ComputeNormalizedXZDelta`, blends that into a new
 *    render object's own `+0/+4/+8/+0xC` fields via a real Gekko paired-
 *    single `ps_madds0` block (hand-transcribed from disasm, m2c can't
 *    decode it), bumps that object's own `+4` field by `1.0f`,
 *    positions it via `SetupVec3AddPairedSingle`, sets its `+0x2F0` state byte to 4,
 *    and links it via `SetSceneCameraLookAt`. Always advances to state 2
 *    afterward (not state 1 - state 1 is reached some other way, not from
 *    this state-0 block), and seeds `ctx->778`/`ctx->77C` (a hole-count
 *    comparison picking 1 or 2, then a fixed reset value).
 *  - State 1: waits for the active player's own actor-link chain
 *    (`(ctx+player*0xA0)->0x24->0x74->0x7A`) to reach a specific value
 *    (8), then advances to state 2 and resets `ctx->778`/`77C`.
 *  - States 2/3 only: accumulates elapsed time into `ctx->77C`. State 4
 *    and anything else (confirmed via disasm - NOT a blanket
 *    switch-default the way m2c's own raw output rendered it, which
 *    would have wrongly applied this same accumulation to state 4 and
 *    beyond) does nothing.
 *
 * Always returns -1 (stay in this dispatch slot) - confirmed via disasm,
 * not an m2c guess.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check: fixed the
 * switch-default logic bug above, `g_renderSlotHandleTable`'s real array-index
 * access (`[6]`, not a struct `+0x18` field - matches this project's
 * already-established 640-entry `s32[]` type for this same global), and
 * hand-transcribed the 1 real paired-single block m2c couldn't decode.
 * `rec`'s own sub-struct shape kept as raw offset casts (real field
 * layout not independently confirmed), matching this cluster's
 * convention.
 *
 * NonMatching, 135 real word diffs (588 bytes vs retail's real 596) -
 * tried un-caching `childC`/`childD` into raw re-dereferences (matching
 * this cluster's own recurring "retail re-reads from memory, don't cache
 * in a local" gotcha, see game/UpdateAttractModeDialogPhase.c's own doc comment) - this
 * broke the function's own `stmw r27` contiguous-register-range prologue
 * shape entirely (4 separate `stw`s instead) and regressed to 612 bytes,
 * reverted. A real, not-fully-chased register-allocation gap on a
 * function this size, not pursued further this pass.
 */
s32 fn_80094F40(void *ctx_, void *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *scene = g_scene;
    u8 state = ctx[2];

    switch (state) {
    case 0: {
        SceneView *obj;
        void *target;

        *(s32 *) (ctx + 4) |= 0x10000000 | 0x800;
        CopySceneSlotView(scene, 1, 0);
        obj = ActivateSceneView(scene, 1);
        target = (void *) g_renderSlotHandleTable[6];

        if (target != NULL) {
            u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
            void *childA = *(void **) (rec + 4);
            void *childB = *(void **) (rec + 0x14);
            void *childC = *(void **) (rec + 8);
            void *childD = *(void **) (rec + 0xC);
            f32 delta[4];

            *(s32 *) ((u8 *) childA + 0x10) |= 0x20000000 | 0x40;
            *(s32 *) ((u8 *) childB + 0x10) |= 0x20000000 | 0x40;
            if (childC != NULL) {
                *(s32 *) ((u8 *) childC + 0x10) |= 0x20000000 | 0x40;
            }
            if (childD != NULL) {
                *(s32 *) ((u8 *) childD + 0x10) |= 0x20000000 | 0x40;
            }

            SetActorReactionKindAndSwitchAnim((s32) childA, 0);
            if (childC != NULL) {
                SetActorReactionKindAndSwitchAnim((s32) childC, 0);
            }
            if (childD != NULL) {
                SetActorReactionKindAndSwitchAnim((s32) childD, 0);
            }

            ComputeNormalizedXZDelta(delta, *(u8 **) (rec + 0x10) + 0x38, (u8 *) target + 0x38);

            /* Real Gekko paired-single blend, hand-transcribed from
             * disasm (m2c cannot decode ps_madds0): blends the just-
             * computed normalized delta (`delta[0..3]`) by `4.0f`
             * against the target's own `+0x38`/`+0x40` float pairs into
             * `obj`'s own `+0/+4/+8/+0xC` fields. */
            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1, ps_k;
                register f32 *pDelta = delta;
                register f32 *pTarget38 = (f32 *) ((u8 *) target + 0x38);
                register f32 *pTarget40 = (f32 *) ((u8 *) target + 0x40);
                register f32 *pObj = (f32 *) obj;
                ps_k = 4.0f;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l      ps_a0, 0(pDelta), 0, 0
                    psq_l      ps_b0, 0(pTarget38), 0, 0
                    psq_l      ps_a1, 8(pDelta), 1, 0
                    psq_l      ps_b1, 0(pTarget40), 1, 0
                    ps_madds0  ps_a0, ps_a0, ps_k, ps_b0
                    ps_madds0  ps_a1, ps_a1, ps_k, ps_b1
                    psq_st     ps_a0, 0(pObj), 0, 0
                    psq_st     ps_a1, 8(pObj), 1, 0
                }
#endif // clang-format on
            }

            *(f32 *) ((u8 *) obj + 4) = *(f32 *) ((u8 *) obj + 4) + 1.0f;
            SetupVec3AddPairedSingle(obj, target, kRoundDataField0x3CZero, lbl_8029E9F8, kRoundDataField0x3CZero);
            *(u8 *) ((u8 *) obj + 0x2F0) = 4;
            SetSceneCameraLookAt(&obj->camera, &obj->camera.eye, &obj->lookTarget, &g_unitAxes[1]);
        }

        ctx[2] = 2;
        ctx[0x778] = (ctx[0xF] >= ctx[0xC]) ? 1 : 2;
        *(f32 *) (ctx + 0x77C) = lbl_8029E9F8;
        break;
    }

    case 1: {
        u8 *player = ctx + (ctx[0xE] * 0xA0);
        void *sub = *(void **) (player + 0x24);
        void *sub2 = *(void **) ((u8 *) sub + 0x74);

        if (*(u8 *) ((u8 *) sub2 + 0x7A) == 8) {
            ctx[2] = (u8) (state + 1);
            ctx[0x778] = 1;
            *(f32 *) (ctx + 0x77C) = kRoundDataField0x3CZero;
        }
        break;
    }

    case 2:
    case 3:
        *(f32 *) (ctx + 0x77C) = *(f32 *) (ctx + 0x77C) + dt;
        break;
    }

    return -1;
}

/* real signature confirmed via game/DrawableQuadSetters.c's own definition */
/* real signature confirmed via game/DrawableQuadSetters.c's own definition */
/* Real ground-truth disasm at this file's own call site shows NO explicit
 * argument setup at all (r3/r4/r5 all untouched before the `bl`) - a
 * genuine 0-arg call here, confirmed matching AllocPadTriggerPopupRecord's
 * own canonical header. */
extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern f32 lbl_8014C830[]; /* real shape unconfirmed - address passed directly as MaybeStoreDualSlotValue's own u32 "value" arg (reinterpreted, not dereferenced) */

/**
 * @note Address: 0x80095194
 * @note Size: 0x1A0
 * @note Match: 100.00% (fuzzy)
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
 */
s32 UpdateAttractModeDialogPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 language = GetLanguage();

    if (ctx[2] == 0) {
        *(void **) (ctx + 0x704) = AllocWidgetRecord(0, 0, 0x1E, 4);
        fn_800BAF1C(*(f32 **) (ctx + 0x704), lbl_8029E9F8, 0.1f);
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

/**
 * @note Address: 0x80095334
 * @note Size: 0x200
 * @note Match: 99.92% (fuzzy)
 *
 * Attract mode's scene-load callback (passed to fn_800AD458 by
 * MaybeInitLevelStateAttractMode). Picks the kind/sub-kind pair at
 * `g_levelData+0x2CE`/`+0x2CF`, the two indices UpdateAttractModeTransitionPhase
 * uses to choose its camera curve: from the transition params' mode0/mode1
 * when either is set (filling in the other so the two differ), otherwise
 * two distinct random values 0-2. Then sets flags 0x20000040 on render slot
 * 3 + sub-kind and on every slot 0-2 other than the sub-kind's.
 *
 * NonMatching, 1/128 real instruction differing (99.92%): materializing
 * `mode1` into its own named local (read once, used for both the outer
 * `||` and the inner `if`) closed the first `lbz` mismatch instruction-
 * for-instruction; the same treatment for `mode0` regressed badly
 * (14->30 mismatches, reverted). The sole remaining diff is an
 * `extsb.` destination register (r0 vs r4) for the outer `mode1 >= 0`
 * test alone - a register-numbering tie-break, not chased further.
 */
void PickAttractModeKinds(void) {
    u8 *level = (u8 *) g_levelData;
    s32 i;
    s8 mode1 = g_levelTransitionParams.mode1;

    if (mode1 >= 0 || (s8) g_levelTransitionParams.mode0 >= 0) {
        if (mode1 >= 0) {
            level[0x2CF] = g_levelTransitionParams.mode1;
        } else {
            level[0x2CF] = ((s8) g_levelTransitionParams.mode0 + 1) % 3;
        }
        if ((s8) g_levelTransitionParams.mode0 >= 0) {
            level[0x2CE] = g_levelTransitionParams.mode0;
        } else {
            level[0x2CE] = ((s8) g_levelTransitionParams.mode1 + 1) % 3;
        }
        if (level[0x2CF] == level[0x2CE]) {
            level[0x2CE] = (level[0x2CF] + 1) % 3;
        }
    } else {
        level[0x2CE] = (s32) MTRandomSmall() % 3;
        do {
            level[0x2CF] = (s32) MTRandomSmall() % 3;
        } while (level[0x2CE] == level[0x2CF]);
    }

    ((Actor *) g_renderSlotHandleTable[3 + level[0x2CF]])->flags |= 0x20000000 | 0x40;
    for (i = 0; i < 3; i++) {
        if (level[0x2CF] != i) {
            ((Actor *) g_renderSlotHandleTable[i])->flags |= 0x20000000 | 0x40;
        }
    }
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


extern void *g_levelData;

extern const f32 lbl_8029E9E4;            /* see game/SetupAimTurnState.c's own extern comment */
extern const f32 lbl_8029EA0C;            /* see game/SetupAimTurnState.c's own extern comment - stick-byte normalize divisor */
extern f32 lbl_8029BFE8; /* real "did this actually change" epsilon, tested via fabsf against 3 separate deltas below */

/**
 * @note Address: 0x80095534
 * @note Size: 0x660
 * @note Match: 77.72% (fuzzy)
 *
 * Real "aim/power refine + throw-direction resolve" delegate for the
 * Attract Mode aim/turn subsystem - called as `(ctx, actor, padEvent, dt)`
 * from `game/SetupAimTurnState.c`'s own tail (`lbl_8016E77C[1]`'s per-frame
 * handler), after that caller's own D-pad tilt-blend has already run.
 *
 * First-time decompile via m2c (build/GKREB2/asm/auto_01_80094F40_text.s)
 * plus ground-truth disasm of every paired-single/`cror`-combined-compare
 * block m2c could not decode - see this file's own inline comments for the
 * real semantics recovered at each spot. `rec`/`sub`'s own sub-struct
 * shapes are kept as raw offset casts (real field layout not independently
 * confirmed), matching this project's convention for this whole cluster
 * (game/SetupAimTurnState.c/game/fn_80092000.c's own identical caveat).
 *
 * Real structure:
 *  1) Computes a magnitude from `padEvent->0xE`/`0xF` (2 signed bytes,
 *     normalized by `lbl_8029EA0C` - the SAME normalize divisor
 *     game/SetupAimTurnState.c's own D-pad tilt code uses) via
 *     `ComputeDistance3D`. If that magnitude is positive, ramps `ctx->388`
 *     (the SAME field game/SetupAimTurnState.c's own first-frame setup resets to
 *     0.0) toward `1.0f`, clamped; then derives a delta from it
 *     against `ctx->300`/`ctx->304` and a 2nd delta (`stickDelta`) from the
 *     same bytes.
 *
 *     CORRECTED 2026-09-10: an earlier pass of this comment characterized
 *     this as a "hold the stick to charge power" mechanic and connected it
 *     to Attract Mode's "unmotivated shots" - the USER, who has actually
 *     played retail Ribbit King, corrected this: real shot power comes
 *     from a bar that moves left-to-right on its own, stopped by a button
 *     press (position at the stop = power; stopping at the far right gives
 *     a special powered-up animation, the far left a weak "tripping"
 *     animation) - NOT from holding an analog stick. That auto-moving-bar/
 *     stop-button mechanic is NOT this function - it's been LOCATED
 *     elsewhere (2026-09-10, confirmed via disasm + raw retail DOL byte
 *     reads): Champion mode's own per-turn state 2 (`UpdateChampionPowerPhase`) arms a
 *     real oscillating meter at `g_levelData+0x468`, ping-ponged every
 *     frame between confirmed bounds 0.0/1.0 by the already-landed
 *     `UpdateSlotModeIntegrator`'s own `case 3`, frozen on a button press by the
 *     already-landed `fn_80010130` - see include/game/GameState.h's own
 *     `GAME_STATE_ATTRACT_MODE` enum comment for the full writeup. This
 *     function (`fn_80095534`) is Attract-Mode-specific and genuinely
 *     unrelated to that real mechanic; `padEvent->0xE`/`0xF` here remain
 *     unconfirmed raw offset casts (not re-guessed as analog-stick bytes),
 *     and `ctx->388`'s own real purpose in THIS function is still open -
 *     flagged honestly rather than re-guessed.
 *  2) 2 more small deltas are derived from `padEvent->4`'s own bit pairs
 *     (0x8/0x4 and 0x1/0x2 - a 2-axis signed-direction bitmask, same idiom
 *     as this cluster's D-pad tilt bytes elsewhere) and folded into
 *     `ctx->30C` (an aim angle, clamped against `-1.4835298f`/
 *     `-0.17453294f`) and `ctx->38C` (a 2nd axis, clamped against a
 *     per-mode cap read from `g_levelData->4`/`g_levelData->29C` - reuses
 *     the SAME "pending level event id" field
 *     `game/AddPlayerSlotFloatDelta.c`'s own `CancelPendingLevelEventId`
 *     already documents, with a special-case cap when that id is 5).
 *  3) If ANY of the 3 deltas above exceeded `lbl_8029BFE8` (tested via
 *     `fabsf`), snapshots the WHOLE `ctx+0x300..0x460` region (0x160
 *     bytes - power/angle/direction/spline state) into a local stack copy,
 *     applies the power/angle deltas to that copy (NOT to `ctx` directly
 *     yet), optionally re-derives the copy's own direction vector
 *     (`+0x24`, i.e. the `ctx->324` equivalent) via `AxisAngleToMtx44`/
 *     `RotatePoint`/`fn_80140E6C` when the rotation delta is non-zero, and
 *     only COMMITS the modified copy back into `ctx` if a speculative
 *     `fn_80040FEC` spline re-evaluation against the copy succeeds - a
 *     real "evaluate speculatively, commit on success" pattern, not a
 *     retail bug (an earlier pass of this investigation mistook the
 *     copy's own later re-reads, at their natural byte offsets within the
 *     0x160-byte block, for reads of uninitialized stack memory before
 *     tracing the snapshot copy's own exact byte range).
 *  4) On a successful commit, if the rotation delta was non-trivial,
 *     rebuilds the active throw-record's own `+0x44`/`+0x50` 3-float
 *     direction vectors via 2 real Gekko paired-single blocks (hand-
 *     transcribed from disasm, m2c cannot decode `ps_merge*`/`ps_msub`/
 *     `ps_muls0`/`ps_neg`) and normalizes each via the already-landed,
 *     TRUE-100%-confirmed `fn_80140E6C` (game/Vec3NormalizeH.c) - NOT the
 *     bogus 4-arg call shape m2c's own raw output guessed (that function's
 *     real, confirmed signature is a single in-place-normalize pointer
 *     arg). Finally re-derives the active camera-preview actor's own
 *     position/orientation via `PlaceAimTurnChildActors` and, depending on its own
 *     `->0x2F0` state byte (2/3/1, matching this cluster's already-
 *     established camera-state values), blends a 3-float delta back into
 *     the actor's own position fields via 2 more hand-transcribed
 *     `ps_madds0` blocks (same idiom as game/fn_80092000.c's own tilt-
 *     blend code, cases kept as raw asm islands rather than re-derived
 *     scalar math given their density).
 *
 * 3 `cror`-combined float comparisons (m2c renders these as `==`/`<`,
 * which is WRONG - ground-truth disasm confirms `cror eq,gt,eq`/
 * `cror eq,lt,eq` combine the `fcmpo` EQ bit with GT/LT to synthesize a
 * `>=`/`<=` test, an idiom this project has hit many times before): the
 * `ctx->300`-vs-`ctx->304` power-clamp block below is real `>=`/`<=`
 * logic, not equality.
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * hand-transcribed paired-single blocks) - real control flow/field
 * offsets/call shapes above are confirmed via m2c + ground-truth disasm
 * cross-check, not guessed; not chased to byte parity given size, matching
 * this cluster's own established "honest first cut" convention.
 */
void fn_80095534(void *ctx_, void *actor, void *padEvent, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 padBits;
    BOOL anyDelta = FALSE;
    f32 angleDelta = kRoundDataField0x3CZero;
    f32 stickDelta = kRoundDataField0x3CZero;
    f32 powerDelta = kRoundDataField0x3CZero;

    M2C_FIELD(actor, u8 *, 0x2F1) = (u8) (M2C_FIELD(actor, u8 *, 0x2F1) & ~0x2);

    padBits = M2C_FIELD(padEvent, s32 *, 4);

    {
        f32 stick[3];
        f32 mag;

        stick[0] = (f32) (s8) M2C_FIELD(padEvent, s8 *, 0xE) / lbl_8029EA0C;
        stick[1] = kRoundDataField0x3CZero;
        stick[2] = (f32) (s8) M2C_FIELD(padEvent, s8 *, 0xF) / lbl_8029EA0C;
        mag = ComputeDistance3D(stick);

        if (mag > kRoundDataField0x3CZero) {
            f32 charge = M2C_FIELD(ctx, f32 *, 0x388);
            f32 power = M2C_FIELD(ctx, f32 *, 0x300);
            f32 maxPower = M2C_FIELD(ctx, f32 *, 0x304);
            f32 scaledCharge;

            if (charge < 1.0f) {
                charge = charge + (lbl_8029E9E4 * (0.25f * mag * dt));
                if (charge > 1.0f) {
                    charge = 1.0f;
                }
                M2C_FIELD(ctx, f32 *, 0x388) = charge;
            }

            scaledCharge = charge * dt;
            powerDelta = (lbl_8029E9E4 * (lbl_8029E9F8 * (scaledCharge * stick[2]))) + power;

            if (powerDelta >= maxPower) {
                if (power <= maxPower) {
                    M2C_FIELD(ctx, f32 *, 0x300) = maxPower;
                    powerDelta = kRoundDataField0x3CZero;
                } else if (powerDelta >= power) {
                    powerDelta = kRoundDataField0x3CZero;
                } else {
                    powerDelta = powerDelta - power;
                }
            } else if (powerDelta < 1.0f) {
                powerDelta = 1.0f - power;
            } else {
                powerDelta = powerDelta - power;
            }

            stickDelta = lbl_8029E9E4 * (3.1415927f * (scaledCharge * stick[0]) * 0.125f);

            if (fabsf(powerDelta) > lbl_8029BFE8 || fabsf(stickDelta) > lbl_8029BFE8) {
                anyDelta = TRUE;
            }
        } else {
            M2C_FIELD(ctx, f32 *, 0x388) = kRoundDataField0x3CZero;
        }
    }

    if (padBits & 0xC) {
        f32 delta = kRoundDataField0x3CZero;

        if (padBits & 8) {
            delta = -((lbl_8029E9E4 * (0.06981317f * dt)) - delta);
        }
        if (padBits & 4) {
            delta += lbl_8029E9E4 * (0.06981317f * dt);
        }
        if (kRoundDataField0x3CZero != delta) {
            f32 newAngle = delta + M2C_FIELD(ctx, f32 *, 0x30C);

            angleDelta = delta;
            if (newAngle < -1.4835298f || newAngle > -0.17453294f) {
                angleDelta = kRoundDataField0x3CZero;
            }
            if (fabsf(angleDelta) > lbl_8029BFE8) {
                anyDelta = TRUE;
            }
        }
    }

    if (padBits & 3) {
        f32 delta = kRoundDataField0x3CZero;

        if (padBits & 1) {
            delta = -((0.2f * dt) - delta);
        }
        if (padBits & 2) {
            delta += 0.2f * dt;
        }
        if (kRoundDataField0x3CZero != delta) {
            PlayerRecord *player = (PlayerRecord *) (ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0));
            f32 cap = player->field0x3C;
            s32 pendingEventId;
            f32 cur = M2C_FIELD(ctx, f32 *, 0x38C);
            f32 next;

            if (M2C_FIELD(g_levelData, s32 *, 4) & 0x08000000) {
                pendingEventId = -1;
            } else {
                pendingEventId = M2C_FIELD(g_levelData, s32 *, 0x29C);
            }
            if (pendingEventId == 5) {
                cap = 1.5f;
            }

            next = cur + delta;
            if (next > cap) {
                next = cap;
            } else if (next < -cap) {
                next = -cap;
            }
            if (next != cur) {
                M2C_FIELD(ctx, f32 *, 0x38C) = next;
                anyDelta = TRUE;
            }
        }
    }

    if (!anyDelta) {
        return;
    }

    {
        /* Real ground-truth: a 0x160-byte snapshot of ctx+0x300..+0x460
         * (power/angle/direction/spline state), modified below, and
         * conditionally committed back once the speculative spline
         * re-evaluation succeeds - see this function's own top comment. */
        u8 snap[0x160];
        Mtx44 mtx;

        memcpy(snap, ctx + 0x300, 0x160);

        *(f32 *) (snap + 0xC) += angleDelta; /* snap->0x30C-equivalent */
        *(f32 *) (snap + 0) += powerDelta;   /* snap->0x300-equivalent */

        if (stickDelta != kRoundDataField0x3CZero) {
            AxisAngleToMtx44(mtx, &g_unitAxes[1].x, stickDelta);
            RotatePoint(snap + 0x24, snap + 0x24, mtx); /* snap->0x324-equivalent */
            fn_80140E6C(snap + 0x24);
        }

        if (fn_80040FEC(snap, snap + 0x54, 1) != 0) {
            memcpy(ctx + 0x300, snap, 0x160);
            fn_8003ED64(ctx + 0x300);

            if (fabsf(stickDelta) > lbl_8029BFE8) {
                s32 playerIndex = M2C_FIELD(ctx, u8 *, 0xE);
                u8 *rec = ctx + playerIndex * 0xA0 + 0x14;
                void *sub = M2C_FIELD(rec, void **, 0x10);
                f32 *dir = (f32 *) (ctx + 0x324);

                M2C_FIELD(sub, f32 *, 0x5C) = dir[0];
                M2C_FIELD(sub, f32 *, 0x60) = dir[1];
                M2C_FIELD(sub, f32 *, 0x64) = dir[2];

                /* Real Gekko paired-single spin-decay basis rebuild, hand-
                 * transcribed from disasm (m2c cannot decode
                 * ps_merge10/ps_muls0/ps_msub/ps_merge11/ps_merge01/
                 * ps_neg): builds a 3-float direction at `sub+0x44` from
                 * `sub`'s own +0x50/+0x58/+0x5C/+0x64 fields, then
                 * normalizes it in place via the already-confirmed
                 * `fn_80140E6C`. */
                {
                    register f32 ps0, ps1, ps2, ps30, ps31;
                    register f32 *p5C = (f32 *) ((u8 *) sub + 0x5C);
                    register f32 *p58 = (f32 *) ((u8 *) sub + 0x58);
                    register f32 *p50 = (f32 *) ((u8 *) sub + 0x50);
                    register f32 *p64 = (f32 *) ((u8 *) sub + 0x64);
                    register f32 *dst44 = (f32 *) ((u8 *) sub + 0x44);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l      ps1, 0(p5C), 0, 0
                        lfs        ps30, 0(p58)
                        psq_l      ps2, 0(p50), 0, 0
                        ps_merge10 ps0, ps1, ps1
                        ps_mul     ps30, ps1, ps30
                        lfs        ps31, 0(p64)
                        ps_muls0   ps1, ps1, ps2
                        ps_msub    ps30, ps2, ps31, ps30
                        ps_msub    ps2, ps2, ps0, ps1
                        ps_merge11 ps1, ps30, ps30
                        ps_merge01 ps2, ps30, ps2
                        psq_st     ps1, 0(dst44), 1, 0
                        ps_neg     ps2, ps2
                        psq_st     ps2, 4(dst44), 0, 0
                    }
#endif // clang-format on
                    fn_80140E6C(dst44);
                }

                /* Same shape, 2nd basis vector at `sub+0x50` built from
                 * `sub`'s own +0x44/+0x4C/+0x5C/+0x64 fields (note this
                 * reads the +0x44 vector THIS block's own sibling above
                 * just wrote and normalized). */
                {
                    register f32 ps0, ps1, ps2, ps28, ps29;
                    register f32 *p44 = (f32 *) ((u8 *) sub + 0x44);
                    register f32 *p64_2 = (f32 *) ((u8 *) sub + 0x64);
                    register f32 *p5C_2 = (f32 *) ((u8 *) sub + 0x5C);
                    register f32 *p4C = (f32 *) ((u8 *) sub + 0x4C);
                    register f32 *dst50 = (f32 *) ((u8 *) sub + 0x50);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l      ps1, 0(p44), 0, 0
                        lfs        ps28, 0(p64_2)
                        psq_l      ps2, 0(p5C_2), 0, 0
                        ps_merge10 ps0, ps1, ps1
                        ps_mul     ps28, ps1, ps28
                        lfs        ps29, 0(p4C)
                        ps_muls0   ps1, ps1, ps2
                        ps_msub    ps28, ps2, ps29, ps28
                        ps_msub    ps2, ps2, ps0, ps1
                        ps_merge11 ps1, ps28, ps28
                        ps_merge01 ps2, ps28, ps2
                        psq_st     ps1, 0(dst50), 1, 0
                        ps_neg     ps2, ps2
                        psq_st     ps2, 4(dst50), 0, 0
                    }
#endif // clang-format on
                    fn_80140E6C(dst50);
                }

                if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                    PlaceAimTurnChildActors(rec, M2C_FIELD(rec, Actor **, 0x10), M2C_FIELD(rec, void **, 0x14));
                } else {
                    PlaceAimTurnChildActors(rec, M2C_FIELD(rec, Actor **, 0x10), NULL);
                }

                switch ((s32) M2C_FIELD(actor, u8 *, 0x2F0)) {
                case 2:
                    break;

                case 3: {
                    /* Real Gekko paired-single position-blend, hand-
                     * transcribed from disasm (ps_sub/ps_madds0): blends
                     * `actor`'s own [0x350,0x354]/[0x358] fields toward
                     * `sub`'s own [0x38,0x3C]/[0x40] by a scale derived
                     * from their current distance apart. `actor->354`
                     * itself is written mid-block then restored to its
                     * pre-block value at the end (confirmed real retail
                     * behavior via disasm, not a transcription slip - the
                     * distance is computed against a MOMENTARY 0x354
                     * value equal to `sub->3C`; the final paired store to
                     * `actor+0x350` also touches +0x354 with the newly
                     * blended value, but a trailing `stfs` then restores
                     * +0x354 back to `saved354` ANYWAY, so the net real
                     * effect leaves +0x354 unchanged from function entry -
                     * confirmed via disasm, not a transcription slip). */
                    f32 saved354 = M2C_FIELD(actor, f32 *, 0x354);
                    f32 delta4[3];
                    f32 mag;

                    M2C_FIELD(actor, f32 *, 0x354) = M2C_FIELD(sub, f32 *, 0x3C);
                    {
                        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                        register f32 *pActor350 = (f32 *) ((u8 *) actor + 0x350);
                        register f32 *pSub38 = (f32 *) ((u8 *) sub + 0x38);
                        register f32 *pActor358 = (f32 *) ((u8 *) actor + 0x358);
                        register f32 *pSub40 = (f32 *) ((u8 *) sub + 0x40);
                        register f32 *pDelta = delta4;
#ifdef __MWERKS__ // clang-format off
                        ASM {
                            psq_l    ps_a0, 0(pActor350), 0, 0
                            psq_l    ps_b0, 0(pSub38), 0, 0
                            psq_l    ps_a1, 0(pActor358), 1, 0
                            psq_l    ps_b1, 0(pSub40), 1, 0
                            ps_sub   ps_a0, ps_a0, ps_b0
                            ps_sub   ps_a1, ps_a1, ps_b1
                            psq_st   ps_a0, 0(pDelta), 0, 0
                            psq_st   ps_a1, 8(pDelta), 1, 0
                        }
#endif // clang-format on
                    }
                    M2C_FIELD(actor, f32 *, 0x354) = saved354;
                    mag = -ComputeDistance3D(delta4);
                    {
                        register f32 ps_a0, ps_a1, ps_b0, ps_b1, ps_k;
                        register f32 *pSub5C = (f32 *) ((u8 *) sub + 0x5C);
                        register f32 *pSub38b = (f32 *) ((u8 *) sub + 0x38);
                        register f32 *pSub64 = (f32 *) ((u8 *) sub + 0x64);
                        register f32 *pSub40b = (f32 *) ((u8 *) sub + 0x40);
                        register f32 *pActor350b = (f32 *) ((u8 *) actor + 0x350);
                        register f32 *pActor358b = (f32 *) ((u8 *) actor + 0x358);
                        ps_k = mag;
#ifdef __MWERKS__ // clang-format off
                        ASM {
                            psq_l      ps_a0, 0(pSub5C), 0, 0
                            psq_l      ps_b0, 0(pSub38b), 0, 0
                            psq_l      ps_a1, 0(pSub64), 1, 0
                            psq_l      ps_b1, 0(pSub40b), 1, 0
                            ps_madds0  ps_a0, ps_a0, ps_k, ps_b0
                            ps_madds0  ps_a1, ps_a1, ps_k, ps_b1
                            psq_st     ps_a0, 0(pActor350b), 0, 0
                            psq_st     ps_a1, 0(pActor358b), 1, 0
                        }
#endif // clang-format on
                    }
                    M2C_FIELD(actor, f32 *, 0x354) = saved354;
                    break;
                }

                case 1: {
                    /* Same shape as case 3, `actor+0/+8` -> `actor+0x328/
                     * 0x330` instead of `+0x350/+0x358`, no 0x354 save/
                     * restore, and `actor->32C` is overwritten with
                     * `actor->4` afterward (clobbering the paired store's
                     * own +0x32C component - confirmed real retail
                     * behavior via disasm, not a transcription slip); also
                     * sets `actor->2F1 |= 2`. */
                    f32 delta4b[3];
                    f32 mag;
                    register f32 ps_a0, ps_a1, ps_b0, ps_b1, ps_k;
                    register f32 *pActor0 = (f32 *) ((u8 *) actor + 0);
                    register f32 *pSub38b = (f32 *) ((u8 *) sub + 0x38);
                    register f32 *pActor8 = (f32 *) ((u8 *) actor + 0x8);
                    register f32 *pSub40b = (f32 *) ((u8 *) sub + 0x40);
                    register f32 *pDeltaB = delta4b;
                    register f32 *pSub5Cb = (f32 *) ((u8 *) sub + 0x5C);
                    register f32 *pSub64b = (f32 *) ((u8 *) sub + 0x64);
                    register f32 *pActor328 = (f32 *) ((u8 *) actor + 0x328);
                    register f32 *pActor330 = (f32 *) ((u8 *) actor + 0x330);

#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l    ps_a0, 0(pActor0), 0, 0
                        psq_l    ps_b0, 0(pSub38b), 0, 0
                        psq_l    ps_a1, 0(pActor8), 1, 0
                        psq_l    ps_b1, 0(pSub40b), 1, 0
                        ps_sub   ps_a0, ps_a0, ps_b0
                        ps_sub   ps_a1, ps_a1, ps_b1
                        psq_st   ps_a0, 0(pDeltaB), 0, 0
                        psq_st   ps_a1, 8(pDeltaB), 1, 0
                    }
#endif // clang-format on
                    mag = -ComputeDistance3D(delta4b);
                    ps_k = mag;
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l      ps_a0, 0(pSub5Cb), 0, 0
                        psq_l      ps_b0, 0(pSub38b), 0, 0
                        psq_l      ps_a1, 0(pSub64b), 1, 0
                        psq_l      ps_b1, 0(pSub40b), 1, 0
                        ps_madds0  ps_a0, ps_a0, ps_k, ps_b0
                        ps_madds0  ps_a1, ps_a1, ps_k, ps_b1
                        psq_st     ps_a0, 0(pActor328), 0, 0
                        psq_st     ps_a1, 0(pActor330), 1, 0
                    }
#endif // clang-format on
                    M2C_FIELD(actor, f32 *, 0x32C) = M2C_FIELD(actor, f32 *, 4);
                    M2C_FIELD(actor, u8 *, 0x2F1) = (u8) (M2C_FIELD(actor, u8 *, 0x2F1) | 2);
                    break;
                }
                }
            }
        }
    }
}

extern s16 lbl_8029C070; /* see game/LogoState.c's own declaration - "pending state param" */

/**
 * @note Address: 0x80095B94
 * @note Size: 0x68
 * @note Match: 84.42% (fuzzy)
 *
 * `lbl_8016E77C[4]` - Attract Mode's own dispatch-table slot 4, called as
 * `(ctx, pad, dt)` like every sibling entry (see game/LevelStateUpdateAttractMode.c's
 * own typedef comment) though only `ctx` is actually read here.
 *
 * Real behavior: re-invokes `StartNewGameSetup` (the SAME "auto-start a
 * random attract-mode session" entry point `game/TitleScreenState.c`'s own
 * 30-second idle timeout and `game/NewGameSetup.c`'s own top comment
 * document) from INSIDE this already-running state. If it fails (returns
 * 0 - all 4 of its own per-tick stages already ran, nothing left to do),
 * bails all the way back to `GAME_STATE_LOADING` by directly setting the
 * real global transition bits (`g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`,
 * `g_nextGameStateIndex = GAME_STATE_LOADING`, `lbl_8029C070 = 0`) - this
 * is the mechanism that lets the attract-mode demo auto-cycle to another
 * random course preview (or give up and return to the loading/hub screen)
 * entirely on its own, with no player input, confirmed in
 * include/game/GameState.h's own `GAME_STATE_ATTRACT_MODE` enum comment.
 * On success, just sets a flag bit (`ctx->4 |= 0x10000000`) - real meaning
 * of that specific bit not independently confirmed.
 *
 * Always returns 0 (both paths converge on the same `li r3, 0`) -
 * confirmed via ground-truth disasm, not an m2c guess.
 *
 * NonMatching, 10 real word diffs (our compile 96 bytes vs retail's real
 * 104 bytes) - the first 3 stores (`lbl_8029C070`/`g_gameStateFlags`/
 * `g_nextGameStateIndex`, reordered to match retail exactly - RESOLVED
 * a 12-diff relocation-order mismatch this way) now match byte-for-byte;
 * the remaining gap starts exactly at the `if` block's own closing branch
 * and covers the `else` branch + epilogue. Retail keeps what looks like a
 * genuinely redundant 3rd `li r3, 0` at the branch join point even though
 * r3 is already 0 from the `if` block's own stores - tried an early-
 * return-per-branch restructure (no shared join at all), which regressed
 * to 18 diffs / 100 bytes, reverted. Small residual on an otherwise
 * logic-confirmed function, not chased further.
 */
s32 UpdateAttractModeRetryPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;

    if (StartNewGameSetup() == 0) {
        lbl_8029C070 = 0;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_LOADING;
    } else {
        *(s32 *) (ctx + 4) |= 0x10000000;
    }

    return 0;
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kHalfPi;

extern u16 lbl_801647A4[]; /* real array shape unconfirmed - halfword-indexed by anim->0x74->0x78 */

/**
 * @note Address: 0x80095BFC
 * @note Size: 0x944
 * @note Match: 87.92% (fuzzy)
 *
 * `lbl_8016E77C[3]` - Attract Mode's own dispatch-table slot 3, called as
 * `(ctx, pad, dt)` like every sibling entry (`pad` unused, matching
 * game/UpdateAttractModeRetryPhase.c's own dead-2nd-arg shape - real prologue confirms r4
 * is never touched). By far the largest of this table's remaining entries,
 * and structurally different from every other slot: it hosts its OWN
 * internal 31-entry (0-30) jump table (`jumptable_8016E7D0`, already a
 * landed data object in game/sweep_data/sweep_data_8016A5F8.c) dispatching
 * on the CURRENTLY-THROWN target's own animation-state byte
 * (`anim->0x74->0x7A`) - i.e. this is the per-frame "flight/landing
 * reaction" step for whichever actor is being aimed/thrown at, not a
 * generic UI sub-state. Every one of the jump table's 31 real target
 * offsets was independently cross-checked against this file's own
 * `switch` case-label placement (including all 5 cases sharing one target,
 * `0x7F4`, and the 4 cases sharing `0x87C`) before trusting it - a
 * completely clean match, further confirming both the table and this
 * function's own control-flow reconstruction.
 *
 * On first entry for this sub-state (`ctx->2 == 0`): snapshots the active
 * target's own `anim` record fields (0x38-0x64, a position/orientation
 * block) into `ctx->780-0x7AC`, re-arms the aim-trail render actor
 * (`SetupVec3AddPairedSingle`, `actor->0x2F0 = 4`), then picks one of 4 outcome
 * "kinds" (0/2/4/6, each with its own sound-event id 0x12E-0x130) based on
 * whether `ctx->4`'s low bit is set, whether `ctx->468` (the charged power
 * value) is still below a threshold, or whether BOTH `ctx->300 >=
 * ctx->304` (target already resolved) AND `ctx->468` has cleared a 2nd,
 * costume-dependent (`ctx->29C == 8`) threshold - the last 2 comparisons
 * compile as `fcmpo`+`cror eq,gt,eq` real `>=` tests, not the `==`
 * equality m2c's own raw output renders them as (cross-checked directly
 * against disasm, same combined-condition-bits idiom this project has hit
 * before). Each kind forwards a per-child "target lock" state
 * (`fn_8002226C`/`fn_80021FE8`/`fn_80022368`) and looks up a per-kind
 * sound-event id from a small `lbl_801693F4` row table before calling
 * `MaybeSetActorExtraDataFields0x114And0x7E`/`PlaySfxAtPositionB`.
 *
 * Every subsequent call recomputes the target's own on-screen distance
 * (`ComputeDistance3D` against a hand-transcribed paired-single delta of
 * `ctx->2DC/2E0/2E4/2E8` vs `anim->38/3C/40/44`, m2c can't decode
 * `psq_l`/`ps_sub`) into the CURRENT active player's own `+0x80` field,
 * then runs a small state machine gated by bits of `ctx->4`:
 *  - bit 0x20 ("trail sound armed"): plays a one-shot UI sound
 *    (`0x13C`) and a hit-reaction cue (`fn_80134D70`) once, then bails
 *    out to case 4 (`return 4`, ending this dispatch slot) once either a
 *    timer or `IsScaleRecordFinished(ctx->85F4)` reports done.
 *  - bit 0x200 clears itself once the target's own animation state
 *    leaves a specific range (4-6).
 *  - bit 0x80000000 clears once `anim->47D` is 0.
 *  - bit 0x400 gates a "camera shake" ease (`actor->33C`) toward
 *    `ctx->8614` - the threshold check is a real `fabsf(...)` compile
 *    (`ps_abs`, m2c can't decode), not the raw `>` m2c's output shows.
 *
 * The 31-way switch on `anim->74->7A` (the target's own animation-
 * controller state byte) then reacts per-state: case 1 arms the spline-
 * cache buffer and plays a near-miss/hit sound depending on `ctx->4`'s
 * own 0x80/0x100 bits (both `InitRumbleChannelPattern` calls pass a
 * literal `9`/`0` for their 3rd/4th args, not m2c's guessed `NULL`/
 * `ctx->0xF`); all 3 `PlaySfxAtPositionB` calls in this function
 * (this case's 2, plus the earlier kind-dispatch one above) pass a real
 * 3rd argument (20.0f, confirmed via ground-truth disasm at each call
 * site) - see game/InvokeMarkerCallbackA.c for why this is a real,
 * threaded parameter and not dead/garbage despite the callee's own
 * transparent-forwarding body; case 6 (in-flight) blends 2 trail-fade
 * timers, then - if still below a rotation-worthy angle threshold - takes
 * a real 3D dot product of the target's own normalized XZ delta against a
 * direction vector (`ComputeNormalizedXZDelta`+`fn_80140E6C`, a genuine
 * `PS_DOT_FOLD3`-shaped paired-single fold, see include/game/PSMathAsm.h)
 * and, if still below a 2nd threshold, computes an axis via a real 3D
 * cross product (hand-transcribed VERBATIM as inline asm rather than
 * hand-derived into an equivalent C formula, per this project's own
 * established ps_* policy - the `ps_merge10`/`ps_muls0`/`ps_msub`/
 * `ps_merge11`/`ps_merge01`/`ps_neg` swizzle chain was independently
 * decoded by hand to confirm it IS a standard cross product before
 * transcribing, but the C written here is the literal instruction
 * sequence, not the derived formula) before calling
 * `AxisAngleToMtx44`/`RotatePoint` to swing `actor`'s own position around
 * `anim`'s origin. Cases 8/10/20/21/25 share one `StartSceneViewFollow` call;
 * cases 14/15/16/17 share one `fn_800BCD38` call; case 13 ranks the
 * target's spline-cache position (`fn_8001149C`/`fn_800114F4`/
 * `fn_800BCF70` - the REAL 2-arg `fn_8001149C(anim, 0x14)` call, not
 * m2c's spurious 2 extra stack-buffer-construction words it misread as
 * call arguments); case 30 re-arms the 0x02000000 shake-ease bit; cases 0
 * and 4 both `return 4` (end this dispatch slot); every other case
 * (2/3/5/7/9/11/12/18/22/23/26/27/28/29) falls through to the shared
 * `return -1` (stay) tail.
 *
 * Given the size and internal jump-table dispatch, this is very likely
 * the real per-target-"kind" AIM/FLIGHT-REACTION resolve step for this
 * cluster (reacting to the target actor's own animation-driven flight/
 * landing state), not the "unmotivated shots"/power-bar mechanism itself
 * - no auto-moving power-bar timer or button-stop capture was found
 * anywhere in this function, consistent with every other slot in this
 * table (see include/game/GameState.h's own GAME_STATE_ATTRACT_MODE enum
 * comment).
 *
 * `ctx`/`rec`/`anim`/`actor`'s own real struct shapes kept as raw
 * M2C_FIELD offset casts, not independently confirmed - matching this
 * cluster's own established convention. NonMatching first pass - not
 * chased to byte parity given the size of this function, per this
 * project's own established convention for this dispatch-table cluster
 * (see e.g. game/SetupAimTurnState.c/game/SetupBallisticPowerTurnState.c/
 * game/fn_80092000.c's own top comments).
 */
s32 DispatchAttractModeAimReaction(void *arg0, PadSlot *pad, f32 dt) {
    void *scene = g_scene;
    void *actor = ((Scene *) scene)->activeView;
    void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
    void *anim = M2C_FIELD(rec, void **, 0x10);
    void *child1 = M2C_FIELD(rec, void **, 0x4);
    void *childB = M2C_FIELD(rec, void **, 0x14);

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        s32 kind;
        u16 soundEvent;

        M2C_FIELD(arg0, s32 *, 0x780) = (s32) M2C_FIELD(anim, s32 *, 0x38);
        M2C_FIELD(arg0, s32 *, 0x784) = (s32) M2C_FIELD(anim, s32 *, 0x3C);
        M2C_FIELD(arg0, s32 *, 0x788) = (s32) M2C_FIELD(anim, s32 *, 0x40);
        M2C_FIELD(arg0, s32 *, 0x78C) = (s32) M2C_FIELD(anim, s32 *, 0x44);
        M2C_FIELD(arg0, s32 *, 0x790) = (s32) M2C_FIELD(anim, s32 *, 0x48);
        M2C_FIELD(arg0, s32 *, 0x794) = (s32) M2C_FIELD(anim, s32 *, 0x4C);
        M2C_FIELD(arg0, s32 *, 0x798) = (s32) M2C_FIELD(anim, s32 *, 0x50);
        M2C_FIELD(arg0, s32 *, 0x79C) = (s32) M2C_FIELD(anim, s32 *, 0x54);
        M2C_FIELD(arg0, s32 *, 0x7A0) = (s32) M2C_FIELD(anim, s32 *, 0x58);
        /* Real disasm shows a plain lwz/stw here (a raw bitwise word
         * copy), not lfs/stfs, even though 0x5C/0x64 are real f32 fields
         * elsewhere in this file (see the dot-product block below) - an
         * f32-typed M2C_FIELD copy compiles to the wrong (FPU) instruction
         * pair for this specific snapshot operation. */
        M2C_FIELD(arg0, s32 *, 0x7A4) = (s32) M2C_FIELD(anim, s32 *, 0x5C);
        M2C_FIELD(arg0, s32 *, 0x7A8) = (s32) M2C_FIELD(anim, s32 *, 0x60);
        M2C_FIELD(arg0, s32 *, 0x7AC) = (s32) M2C_FIELD(anim, s32 *, 0x64);
        SetupVec3AddPairedSingle(actor, anim, kRoundDataField0x3CZero, 1.0f, kRoundDataField0x3CZero);
        M2C_FIELD(actor, u8 *, 0x2F0) = 4U;

        if (M2C_FIELD(arg0, s32 *, 4) & 1) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 5);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 8), 5);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 0xC), 5);
            }
            kind = 6;
            fn_8002226C(anim, (u8 *) arg0 + 0x300, (u8 *) arg0 + 0x460);
            soundEvent = 0x12E;
        } else if (M2C_FIELD(arg0, f32 *, 0x468) < 0.25f) {
            M2C_FIELD(arg0, s32 *, 4) |= 0x80;
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 4);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 8), 4);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 0xC), 4);
            }
            kind = 4;
            fn_80021FE8(anim, (u8 *) arg0 + 0x300);
            soundEvent = 0x12F;
        } else {
            f32 threshold = 0.98f;
            if ((s32) M2C_FIELD(arg0, s32 *, 0x29C) == 8) {
                threshold = 0.95f;
            }

            /* Real `>=` comparisons - both compile as `fcmpo`+
             * `cror eq,gt,eq`, m2c's own raw output mis-renders this
             * combined-bits idiom as `==`. */
            if ((M2C_FIELD(arg0, f32 *, 0x300) >= M2C_FIELD(arg0, f32 *, 0x304)) &&
                (M2C_FIELD(arg0, f32 *, 0x468) >= threshold)) {
                M2C_FIELD(arg0, f32 *, 0x468) = (f32) 1.0f;
                M2C_FIELD(arg0, s32 *, 4) |= 0x100;
                SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 3);
                if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                    SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 8), 3);
                }
                if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                    SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 0xC), 3);
                }
                kind = 0;
                soundEvent = 0x130;
            } else {
                SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 2);
                if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                    SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 8), 2);
                }
                if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                    SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 0xC), 2);
                }
                kind = 2;
                soundEvent = 0x12E;
            }
            fn_80022368(anim, (u8 *) arg0 + 0x300, (u8 *) arg0 + 0x460);
        }

        {
            s16 *row = lbl_801693F4[M2C_FIELD(rec, u8 *, 3)];
            MaybeSetActorExtraDataFields0x114And0x7E(child1, row[kind], (s8) row[kind + 1]);
        }
        PlaySfxAtPositionB(soundEvent, (u8 *) child1 + 0x38, 20.0f);
        M2C_FIELD(arg0, s32 *, 4) &= 0xFFFFFFE3;
        M2C_FIELD(arg0, s8 *, 0x779) = 0;
        M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
    }

    {
        /* Real Gekko paired-single delta subtract, hand-transcribed from
         * disasm (m2c cannot decode psq_l/ps_sub) - same 4-float delta
         * idiom already established at this cluster's sibling slots
         * (game/SetupAimTurnState.c/game/SetupBallisticPowerTurnState.c/game/fn_80092000.c's own
         * ComputeDistance3D blocks). */
        f32 delta[4];
        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
        register f32 *pA = (f32 *) ((u8 *) arg0 + 0x2DC);
        register f32 *pB = (f32 *) ((u8 *) anim + 0x38);
        register f32 *pDst = delta;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_a0, 0(pA), 0, 0
            psq_l    ps_b0, 0(pB), 0, 0
            psq_l    ps_a1, 8(pA), 1, 0
            psq_l    ps_b1, 8(pB), 1, 0
            ps_sub   ps_a0, ps_a0, ps_b0
            ps_sub   ps_a1, ps_a1, ps_b1
            psq_st   ps_a0, 0(pDst), 0, 0
            psq_st   ps_a1, 8(pDst), 1, 0
        }
#endif // clang-format on
        *(f32 *) ((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x80) = ComputeDistance3D(delta);
    }

    if (M2C_FIELD(arg0, s32 *, 4) & 0x20) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x778) != 3) {
            M2C_FIELD(arg0, u8 *, 0x778) = 3U;
            M2C_FIELD(arg0, f32 *, 0x8608) = (f32) kRoundDataField0x3CZero;
            MaybePlayUISound(0x13C);
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                fn_80134D70((s32) g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 9, 0);
            }
        }
        if (((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 6) &&
            (((M2C_FIELD(arg0, f32 *, 0x8608) = (f32) (M2C_FIELD(arg0, f32 *, 0x8608) + dt)), (M2C_FIELD(arg0, f32 *, 0x8608) > 3.0f)) ||
             (IsScaleRecordFinished(M2C_FIELD(arg0, ScaleRecord **, 0x85F4)) != 0))) {
            fn_8004F678();
            return 4;
        }
    }

    if (M2C_FIELD(arg0, s32 *, 4) & 0x200) {
        u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
        if (!((s32) animState < 4 || ((s32) animState >= 5 && (s32) animState < 7))) {
            M2C_FIELD(arg0, s32 *, 4) &= 0xFFFFFDFF;
        }
    }

    {
        s32 flags = M2C_FIELD(arg0, s32 *, 4);
        if ((flags & 0x80000000) && ((s32) M2C_FIELD(anim, s8 *, 0x47D) == 0)) {
            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags & 0x7FFFFFFF);
        }
    }

    {
        s32 flags = M2C_FIELD(arg0, s32 *, 4);
        if (!(flags & 0x400)) {
            if ((flags & 0x02000000) && ((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 0x1E)) {
                f32 prev = M2C_FIELD(actor, f32 *, 0x33C);
                /* Real fabsf() gate - m2c cannot decode `ps_abs`, its raw
                 * output rendered this as a plain (wrong) `>` comparison
                 * missing the absolute value entirely. */
                f32 diff = M2C_FIELD(arg0, f32 *, 0x8614) - prev;
                if (fabsf(diff) > 0.05f) {
                    M2C_FIELD(actor, f32 *, 0x33C) = (f32) ((0.125f * diff) + prev);
                } else {
                    M2C_FIELD(arg0, s32 *, 4) &= 0xFDFFFFFF;
                }
            }

            {
                u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
                if (animState <= 0x1E) {
                    switch (animState) {
                    case 1:
                        if (fn_80010B8C(child1) == 1) {
                            M2C_FIELD(arg0, void **, 0x7B0) = GameHeapAlloc(0x1000U);
                            M2C_FIELD(arg0, u8 *, 0x802) = 0;
                            M2C_FIELD(arg0, u8 *, 0x800) = 0;
                            M2C_FIELD(arg0, void **, 0x294) = anim;
                            MaybeSetTargetIdAndFlag(childB, 1);
                            if (M2C_FIELD(arg0, s32 *, 4) & 1) {
                                fn_800224DC(anim, 3);
                                PlaySfxAtPositionB(0x144U, (u8 *) childB + 0x38, 20.0f);
                                if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                    InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 1939.0f, 255.0f, kRoundDataField0x3CZero);
                                }
                            } else {
                                fn_800224DC(anim, 2);
                                PlaySfxAtPositionB(lbl_801647A4[M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x78)], (u8 *) childB + 0x38, 20.0f);
                                if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                    s32 flags2 = M2C_FIELD(arg0, s32 *, 4);
                                    if (flags2 & 0x80) {
                                        InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 1939.0f, 255.0f, kRoundDataField0x3CZero);
                                    } else if (flags2 & 0x100) {
                                        InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 768.0f, 255.0f, kRoundDataField0x3CZero);
                                    } else {
                                        InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 1108.0f, 255.0f, kRoundDataField0x3CZero);
                                    }
                                }
                            }
                            MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 0);
                        }
                        return -1;

                    case 6:
                        if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                            StartSceneViewFollow(actor, anim, 1);
                        } else {
                            s32 flags3 = M2C_FIELD(arg0, s32 *, 4);
                            if (flags3 & 0x20) {
                                if ((u8) M2C_FIELD(arg0, u8 *, 0x778) != 3) {
                                    M2C_FIELD(arg0, u8 *, 0x778) = 3U;
                                    AddPlayerSlotCounterDelta(1, 1);
                                    MaybePlayUISound(0x13C);
                                }
                            } else {
                                if (!(flags3 & 0x200)) {
                                    M2C_FIELD(arg0, s32 *, 4) = (s32) (flags3 | 0x200);
                                    M2C_FIELD(arg0, f32 *, 0x8610) = (f32) kRoundDataField0x3CZero;
                                } else {
                                    f32 t = M2C_FIELD(arg0, f32 *, 0x8610);
                                    if (t < 1.0f) {
                                        t = (lbl_8029E9E4 * dt) + t;
                                        if (t > 1.0f) {
                                            t = 1.0f;
                                        }
                                        M2C_FIELD(arg0, f32 *, 0x8610) = t;
                                    }
                                }
                                {
                                    f32 trailFade1 = M2C_FIELD(actor, f32 *, 0x33C);
                                    if (trailFade1 > 1.0f) {
                                        M2C_FIELD(actor, f32 *, 0x33C) = (f32) (trailFade1 - 0.1f);
                                    }
                                }
                                {
                                    f32 trailFade2 = M2C_FIELD(actor, f32 *, 0x334);
                                    if (trailFade2 > -0.7853982f) {
                                        M2C_FIELD(actor, f32 *, 0x334) = (f32) (trailFade2 - 0.017453292f);
                                    }
                                }

                                {
                                    /* Real 3D delta/normalize (dot-product
                                     * gate) then, if still within a
                                     * rotation-worthy angle, a real axis-
                                     * angle rotation of `actor` around
                                     * `anim`'s own origin. Hand-transcribed
                                     * from disasm (m2c cannot decode any
                                     * of the ps_* instructions below). */
                                    f32 delta[3];
                                    f32 dir[3];
                                    f32 dot;
                                    register f32 ps_dot, ps_madd, ps_mulXY, ps_single;
                                    register f32 *pDir = dir;
                                    register f32 *pDelta = delta;

                                    ComputeNormalizedXZDelta(delta, (u8 *) anim + 0x38, actor);
                                    dir[0] = M2C_FIELD(anim, f32 *, 0x5C);
                                    dir[1] = kRoundDataField0x3CZero;
                                    dir[2] = M2C_FIELD(anim, f32 *, 0x64);
                                    fn_80140E6C(dir);

                                    /* Real 3D dot product via the shared
                                     * paired-single "horizontal dot-fold"
                                     * idiom (see include/game/PSMathAsm.h)
                                     * - not using the shared macro directly
                                     * since retail interleaves an unrelated
                                     * threshold-constant load between the
                                     * mul and madd here (same documented
                                     * class as that header's other non-
                                     * adjacent call sites). */
#ifdef __MWERKS__ // clang-format off
                                    ASM {
                                        psq_l    ps_mulXY, 0(pDir), 0, 0
                                        psq_l    ps_dot, 0(pDelta), 0, 0
                                        psq_l    ps_madd, 0x8(pDelta), 1, 0
                                        ps_mul   ps_dot, ps_dot, ps_mulXY
                                        psq_l    ps_single, 0x8(pDir), 1, 0
                                        ps_madd  ps_madd, ps_madd, ps_single, ps_dot
                                        ps_sum0  ps_dot, ps_madd, ps_dot, ps_dot
                                    }
#endif // clang-format on
                                    dot = ps_dot;

                                    if (dot < 0.9848077f) {
                                        /* Real 3D cross product `axis =
                                         * cross(delta, dir)`, stored back
                                         * into `delta`, hand-transcribed
                                         * VERBATIM as inline asm rather
                                         * than hand-derived into an
                                         * equivalent C cross-product
                                         * expression - per this project's
                                         * own established ps_* policy
                                         * (independently confirmed by hand
                                         * to be a real cross product before
                                         * transcribing, see this file's own
                                         * top comment). */
                                        register f32 ps_dirXY, ps_dirSwap, ps_deltaXY, ps_deltaZ, ps_dirZ, ps_mA, ps_mB, ps_axisX, ps_axisYZ;
#ifdef __MWERKS__ // clang-format off
                                        ASM {
                                            psq_l      ps_dirXY, 0(pDir), 0, 0
                                            lfs        ps_deltaZ, 0x8(pDelta)
                                            ps_merge10 ps_dirSwap, ps_dirXY, ps_dirXY
                                            psq_l      ps_deltaXY, 0(pDelta), 0, 0
                                            ps_mul     ps_mA, ps_dirXY, ps_deltaZ
                                            lfs        ps_dirZ, 0x8(pDir)
                                            ps_muls0   ps_mB, ps_dirXY, ps_deltaXY
                                            ps_msub    ps_mA, ps_deltaXY, ps_dirZ, ps_mA
                                            ps_msub    ps_axisYZ, ps_deltaXY, ps_dirSwap, ps_mB
                                            ps_merge11 ps_axisX, ps_mA, ps_mA
                                            ps_merge01 ps_axisYZ, ps_mA, ps_axisYZ
                                            psq_st     ps_axisX, 0(pDelta), 1, 0
                                            ps_neg     ps_axisYZ, ps_axisYZ
                                            psq_st     ps_axisYZ, 0x4(pDelta), 0, 0
                                        }
#endif // clang-format on

                                        fn_80140E6C(delta);
                                        {
                                            Mtx44 rotMtx;
                                            AxisAngleToMtx44(rotMtx, delta, (kHalfPi - ArcSinPoly(dot)) * 0.0625f);

                                            {
                                                /* Real Gekko paired-single
                                                 * delta subtract feeding
                                                 * RotatePoint, then a
                                                 * matching add writing the
                                                 * rotated offset back onto
                                                 * `actor`'s own position -
                                                 * same 4-float delta idiom
                                                 * as this file's own
                                                 * ComputeDistance3D block
                                                 * above. */
                                                f32 rotDelta[4];
                                                register f32 ps_c0, ps_c1, ps_d0, ps_d1;
                                                register f32 *pC = (f32 *) actor;
                                                register f32 *pD = (f32 *) ((u8 *) anim + 0x38);
                                                register f32 *pOut = rotDelta;
#ifdef __MWERKS__ // clang-format off
                                                ASM {
                                                    psq_l    ps_c0, 0(pC), 0, 0
                                                    psq_l    ps_d0, 0(pD), 0, 0
                                                    psq_l    ps_c1, 8(pC), 1, 0
                                                    psq_l    ps_d1, 8(pD), 1, 0
                                                    ps_sub   ps_c0, ps_c0, ps_d0
                                                    ps_sub   ps_c1, ps_c1, ps_d1
                                                    psq_st   ps_c0, 0(pOut), 0, 0
                                                    psq_st   ps_c1, 8(pOut), 1, 0
                                                }
#endif // clang-format on
                                                RotatePoint(rotDelta, rotDelta, rotMtx);
                                                {
                                                    register f32 ps_e0, ps_e1, ps_f0, ps_f1;
                                                    register f32 *pE = (f32 *) ((u8 *) anim + 0x38);
                                                    register f32 *pF = rotDelta;
                                                    register f32 *pOut2 = (f32 *) actor;
#ifdef __MWERKS__ // clang-format off
                                                    ASM {
                                                        psq_l    ps_e0, 0(pE), 0, 0
                                                        psq_l    ps_f0, 0(pF), 0, 0
                                                        psq_l    ps_e1, 8(pE), 1, 0
                                                        psq_l    ps_f1, 8(pF), 1, 0
                                                        ps_add   ps_e0, ps_e0, ps_f0
                                                        ps_add   ps_e1, ps_e1, ps_f1
                                                        psq_st   ps_e0, 0(pOut2), 0, 0
                                                        psq_st   ps_e1, 8(pOut2), 1, 0
                                                    }
#endif // clang-format on
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        return -1;

                    case 19:
                    case 24:
                        if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 0x11) {
                            fn_800BCBF8((s32) actor, (s32) anim);
                        }
                        return -1;

                    case 8:
                    case 10:
                    case 20:
                    case 21:
                    case 25: {
                        s32 flags4 = M2C_FIELD(arg0, s32 *, 4);
                        if (!(flags4 & 4)) {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags4 | 4);
                            StartSceneViewFollow(actor, anim, 1);
                        }
                        return -1;
                    }

                    case 13: {
                        s32 flags5 = M2C_FIELD(arg0, s32 *, 4);
                        if (!(flags5 & 0x10)) {
                            f32 pos[3];
                            s32 rank;
                            pos[0] = M2C_FIELD(anim, f32 *, 0x38);
                            pos[1] = M2C_FIELD(anim, f32 *, 0x3C);
                            pos[2] = M2C_FIELD(anim, f32 *, 0x40);
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags5 | 0x10);
                            rank = fn_8001149C(anim, 0x14);
                            if (rank > 0) {
                                fn_800114F4(anim, rank);
                                fn_800BCF70(actor, anim, pos, -1);
                            }
                        }
                        return -1;
                    }

                    case 14:
                    case 15:
                    case 16:
                    case 17: {
                        s32 flags6 = M2C_FIELD(arg0, s32 *, 4);
                        if (!(flags6 & 8)) {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) ((flags6 & 0xFFFFFFFB) | 8);
                            fn_800BCD38(actor, anim);
                        }
                        return -1;
                    }

                    case 30:
                        if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                            StartSceneViewFollow(actor, anim, 1);
                        }
                        {
                            s32 flags7 = M2C_FIELD(arg0, s32 *, 4);
                            if (!(flags7 & 0x02000000)) {
                                M2C_FIELD(arg0, s32 *, 4) = (s32) (flags7 | 0x02000000);
                                M2C_FIELD(arg0, f32 *, 0x8614) = (f32) M2C_FIELD(actor, f32 *, 0x33C);
                            }
                        }
                        {
                            f32 shakeAngle = M2C_FIELD(actor, f32 *, 0x33C);
                            if (shakeAngle < 5.0f) {
                                M2C_FIELD(actor, f32 *, 0x33C) = (f32) (shakeAngle + 0.1f);
                            }
                        }
                        return -1;

                    case 0:
                    case 4:
                        return 4;
                    }
                }
            }
        }
    }

    return -1;
}

/* Real 2-arg (dst, src) signature confirmed via game/InitAspectRatioStructAndPlaySound.c's own
 * definition - m2c's own 3-arg guess at this call site wrongly kept a
 * live-but-dead 3rd register (the per-player record pointer, only
 * actually used for the immediately-preceding `->0x58` field read just
 * above this call, not passed to it). */

extern u8 lbl_8029BD80;    /* tick counter for NewGameSetup's own multi-tick sequence, -1 = idle - see game/NewGameSetup.c's own extern comment */
/* The pre-shuffled course-table indices StartNewGameSetup fills (4 of 6
 * slots used). Read with lhz, so unsigned. */
extern u16 lbl_8029C15C[6];
extern u8 g_levelTable[40 * 0x2C]; /* the SAME 40-entry course table game/NewGameSetup.c reads - see that file's own extern comment */


/**
 * @note Address: 0x80096540
 * @note Size: 0x17C
 * @note Match: 93.16% (fuzzy)
 *
 * `lbl_8016E77C[2]` - Attract Mode's own dispatch-table slot 2, called as
 * `(ctx, pad, dt)` like every sibling entry (`dt` unused here, matching
 * `game/UpdateAttractModeRetryPhase.c`'s own dead-3rd-arg shape). Real structure:
 *
 * On the first call for this sub-state (`ctx->2 == 0`), sets up the same
 * aim-preview render state as game/SetupAimTurnState.c's own first-frame block
 * (`ActivateSceneView`/`OrbitSceneViewCamera`), sets a flag bit on `ctx->4`, frees and
 * clears `ctx->378` if allocated (`FreeIndexedElementArray`), copies
 * the active player's own `+0x58` field into `ctx->470`, forwards
 * `ctx->460`/`ctx->300` to `InitAspectRatioStructAndPlaySound` (the already-landed "aspect-ratio
 * struct init + UI sound" helper, game/InitAspectRatioStructAndPlaySound.c), and seeds
 * `ctx->710` from an oscillator (`MTRandomFloat`) scaled/offset by
 * `0.05f`/`0.93f`.
 *
 * With no active pad (`pad == NULL`, e.g. no player assigned), reads a
 * target time value from `NewGameSetup`'s own per-tick round-data table
 * (`g_levelTable[lbl_8029C15C[lbl_8029BD80]]->+0x28`, only when
 * `lbl_8029BD80` is currently in `[0, 4)` - i.e. a `StartNewGameSetup`
 * multi-tick sequence is actively running; NULL/out-of-range otherwise,
 * in which case `+0x28` is read off a NULL/garbage pointer - matches
 * retail's own real control flow, not a bug introduced here) and advances
 * to sub-state 3 (`fn_80010130`) once `ctx->468` reaches it minus
 * `0.02f`.
 *
 * With a real pad, mirrors the SAME "any of 2 specific event bits"
 * pattern game/fn_80092000.c's own case-3/case-5 slots use: `pad->8 &
 * 0x200` returns 1 immediately; `pad->8 & 0x100` advances to sub-state 3
 * (`fn_80010130`), also snapping `ctx->468` to `1.0f` (1.0f) if
 * `pad->4 & 0x40`.
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots - no paired-single
 * or jump-table content in this function) plus ground-truth disasm
 * cross-check of the 2 call-argument corrections above.
 *
 * NonMatching, 30 real word diffs (380 bytes, same size as retail) -
 * mostly concentrated in the `pad == NULL` block's own 3-way branch merge
 * (`entry = NULL`/`NULL`/the real course-table lookup, all joining at the
 * same `lfs f2, 0x28(r3)` read). Tried splitting the combined `< 0 ||
 * >= 4` condition into 2 separate `if`s to match retail's own 2 distinct
 * branches more literally - regressed to 43 diffs / 388 bytes, reverted.
 * A register/branch-scheduling residual on an otherwise logic-confirmed
 * function, not chased further this pass.
 */
s32 fn_80096540(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;

    if (ctx[2] == 0) {
        OrbitSceneViewCamera(ActivateSceneView(g_scene, 0), (Vec *) (ctx + 0x324), 0);
        *(s32 *) (ctx + 4) = (*(s32 *) (ctx + 4) & 0xBFFFFFFF) | 0x80000000;

        if (*(void **) (ctx + 0x378) != NULL) {
            FreeIndexedElementArray(*(void **) (ctx + 0x378));
            *(void **) (ctx + 0x378) = NULL;
        }

        {
            u8 *player = ctx + (ctx[0xE] * 0xA0);
            *(f32 *) (ctx + 0x470) = *(f32 *) (player + 0x58);
        }

        InitAspectRatioStructAndPlaySound(ctx + 0x460, ctx + 0x300);
        *(f32 *) (ctx + 0x710) = (0.05f * MTRandomFloat()) + 0.93f;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    if (pad == NULL) {
        u8 *entry;

        if ((s8) lbl_8029BD80 < 0 || (s8) lbl_8029BD80 >= 4) {
            entry = NULL;
        } else {
            entry = g_levelTable + lbl_8029C15C[(s8) lbl_8029BD80] * 0x2C;
        }

        {
            f32 target = *(f32 *) (entry + 0x28);

            if (*(f32 *) (ctx + 0x468) > (target - 0.02f)) {
                *(f32 *) (ctx + 0x468) = target;
                fn_80010130((s8 *) (ctx + 0x460));
                return 3;
            }
        }
        return -1;
    }

    if (pad->trg & 0x200) {
        return 1;
    }
    if (pad->trg & 0x100) {
        fn_80010130((s8 *) (ctx + 0x460));
        if (pad->held & 0x40) {
            *(f32 *) (ctx + 0x468) = 1.0f;
        }
        return 3;
    }

    return -1;
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029EA0C;

/**
 * @note Address: 0x800966BC
 * @note Size: 0x828
 * @note Match: 86.77% (fuzzy)
 *
 * Real level-state per-turn setup helper for the same "aim/turn"
 * subsystem as game/SetupLevelStateTurn.c/game/UpdateChampionAimPhase.c (sibling
 * functions, all 3 share this same shape): on the first frame of a new
 * turn (`arg0->2 == 0`), sets up the active-slot targeting reticle
 * (`PlaceAimTurnChildActors`/`MaybeSetTargetIdAndFlag`/`fn_800224DC`) and aim
 * trail render state (`ActivateSceneView`/`SetupVec3AddPairedSingle`/`OrbitSceneViewCamera`),
 * ensures a spline-cache buffer exists (`CreateIndexedElementArray`), and evaluates
 * one spline step (`fn_80040FEC`/`fn_8003ED64`). Then handles the
 * current pad-input event mask (`arg1->8`), an aim-camera state
 * transition (`ActivateSceneView`/`fn_800BD73C`/`fn_800BD6A8`/`SetupAimTrailMarker`),
 * and (when the active camera isn't in "action replay" mode) applies a
 * D-pad-shaped power-tilt adjustment to `var_r30`'s own 4-float array
 * fields (0x0/0x8, tilted toward 0x18/0x20 or 0xC/0x14 by
 * `arg1->0xD`/`arg1->0xC`, hand-transcribed paired-single `ps_madds0`
 * m2c can't decode) before delegating the rest of the turn-power logic
 * to `fn_80095534` (now landed, game/fn_80095534.c - the real "hold the
 * stick to charge power" mechanic, see that file's own top comment).
 * Finishes with a 3D distance recompute
 * (`ComputeDistance3D` against a hand-transcribed delta subtract) and
 * copies the active slot's own spline-cache buffer into up to 2 mirror
 * slots via `fn_80010C58`.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_80094F40_text.s) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode.
 * NonMatching first pass - real struct shapes for `arg0`/`var_r30`/the
 * per-slot player record kept as raw M2C_FIELD offset casts, not
 * independently confirmed; not chased to byte parity given size.
 */
s32 SetupAimTurnState(void *arg0, void *arg1, f32 farg0) {
    void *scene = g_scene;
    void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
    void *varR30;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        void *dst2;

        SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 1);
        if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 8), 1);
        }
        if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 0xC), 1);
        }
        {
            Actor *childA = M2C_FIELD(rec, Actor **, 0x10);
            void *childB = M2C_FIELD(rec, void **, 0x14);
            if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                PlaceAimTurnChildActors(rec, childA, childB);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                MaybeSetTargetIdAndFlag(childB, 0);
                fn_800224DC(childA, 1);
            } else {
                PlaceAimTurnChildActors(rec, childA, NULL);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                fn_800224DC(childA, 1);
                SwitchAnimChannel(childA, 0);
            }
        }
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0xC0000000);
        M2C_FIELD(arg0, f32 *, 0x468) = (f32) kRoundDataField0x3CZero;
        MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 1);
        dst2 = ActivateSceneView(scene, 0);
        SetupVec3AddPairedSingle(dst2, M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), void **, 0x24), kRoundDataField0x3CZero, 1.0f, kRoundDataField0x3CZero);
        OrbitSceneViewCamera(dst2, (Vec *) ((u8 *) arg0 + 0x324), 0);
        CopySceneSlotView(scene, 2, 0);
        if ((u32) M2C_FIELD(arg0, u32 *, 0x378) == 0U) {
            M2C_FIELD(arg0, void **, 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, 1) != 0) {
            fn_8003ED64((u8 *) arg0 + 0x300);
        }
        CopySceneSlotView(scene, 1, 0);
        M2C_FIELD(arg0, f32 *, 0x388) = (f32) kRoundDataField0x3CZero;
        M2C_FIELD(arg0, f32 *, 0x70C) = (f32) kRoundDataField0x3CZero;
        M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
    }

    if (arg1 == NULL) {
        s32 flags;
        M2C_FIELD(arg0, f32 *, 0x70C) = (f32) (M2C_FIELD(arg0, f32 *, 0x70C) + farg0);
        flags = M2C_FIELD(arg0, s32 *, 4);
        if (!(flags & 0x1000) && (M2C_FIELD(arg0, f32 *, 0x70C) > 3.0f)) {
            return 2;
        }
        if ((flags & 0x1000) && (flags & 0x2000)) {
            if (fn_80040FEC((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, 1) != 0) {
                fn_8003ED64((u8 *) arg0 + 0x300);
            }
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFDFFF);
        }
        return -1;
    }

    {
        s32 mask = M2C_FIELD(arg1, s32 *, 8);
        varR30 = ((Scene *) scene)->activeView;

        if (mask & 0x200) {
            MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 0);
            return 0;
        }
        if (mask & 0x800) {
            if (varR30 != (u8 *) scene + 0x410) {
                if (varR30 == (u8 *) scene + 0x70) {
                    CopySceneSlotView(scene, 2, 0);
                    ActivateSceneView(scene, 2);
                    fn_800BD73C((u8 *) arg0 + 0x300, 0);
                }
                varR30 = ActivateSceneView(scene, 1);
                SetupAimTrailMarker(varR30, (u8 *) arg0 + 0x354, (u8 *) arg0 + 0x324, M2C_FIELD(arg0, f32 *, 0x8600));
                M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0x7FFFFFFF);
            } else {
                varR30 = ActivateSceneView(scene, 2);
                fn_800BD73C((u8 *) arg0 + 0x300, 1);
                fn_800BD6A8(varR30, (u8 *) arg0 + 0x300);
            }
            goto block_40;
        }
        if (mask & 0x100) {
            if (varR30 != (u8 *) scene + 0x70) {
                varR30 = ActivateSceneView(scene, 0);
                OrbitSceneViewCamera((SceneView *) varR30, (Vec *) ((u8 *) arg0 + 0x324), 0);
                memcpy((u8 *) scene + 0x7B0, varR30, 0x3A0);
                MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 1);
                M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0x80000000);
                goto block_40;
            }
            return 2;
        }
        if (mask & 0x400) {
            if ((u8) M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), u8 *, 0x8B) > 5U) {
                MaybePlayUISound(0x17C);
            } else {
                fn_8006CCF0((u8 *) arg0 + 0x808);
            }
            return 7;
        }
    }
block_40:
    if ((varR30 == (u8 *) scene + 0x70) && (((s8) M2C_FIELD(arg1, u8 *, 0xC) != 0) || ((s8) M2C_FIELD(arg1, u8 *, 0xD) != 0))) {
        memcpy((u8 *) scene + 0x7B0, varR30, 0x3A0);
        varR30 = ActivateSceneView(scene, 2);
        fn_800BD73C((u8 *) arg0 + 0x300, 0);
        fn_800BD6A8(varR30, (u8 *) arg0 + 0x300);
        MaybeSetSlotModeFlag((u8 *) arg0 + 0x460, 0);
    }

    if ((u8) M2C_FIELD(varR30, u8 *, 0x2F0) == 3) {
        if (((s8) M2C_FIELD(arg1, u8 *, 0xC) != 0) || ((s8) M2C_FIELD(arg1, u8 *, 0xD) != 0)) {
            s8 tilt = M2C_FIELD(arg1, s8 *, 0xD);
            if (tilt != 0) {
                M2C_FIELD(varR30, f32 *, 0x374) = (f32) (M2C_FIELD(varR30, f32 *, 0x374) + ((lbl_8029E9E4 * ((f32) tilt * farg0)) / lbl_8029EA0C));
                if (M2C_FIELD(varR30, f32 *, 0x374) > 1.0f) {
                    M2C_FIELD(varR30, f32 *, 0x374) = (f32) 1.0f;
                }
                if (M2C_FIELD(varR30, f32 *, 0x374) < kRoundDataField0x3CZero) {
                    M2C_FIELD(varR30, f32 *, 0x374) = (f32) kRoundDataField0x3CZero;
                }
                fn_800BD6A8(varR30, (u8 *) arg0 + 0x300);
            }
        }
    } else {
        /* Real Gekko paired-single madds0 tilt-blend, hand-transcribed
         * from disasm (m2c cannot decode ps_madds0) - each block
         * blends varR30's own [0x0,0x4]/[0x8,0xC] float pair toward a
         * different source pair by a scale factor k derived from the
         * signed D-pad tilt byte, dt, and 3 shared constants. Applied
         * in program order (both can run, second reads the first's
         * own output). */
        if ((s8) M2C_FIELD(arg1, u8 *, 0xD) != 0) {
            register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
            register const f32 *pC1 = &lbl_8029E9EC;
            register const f32 *pC2 = &lbl_8029E9E4;
            register const f32 *pC3 = &lbl_8029EA0C;
            register f32 tiltF = (f32) (s8) M2C_FIELD(arg1, s8 *, 0xD);
            register f32 dt = farg0;
            register f32 *p18 = (f32 *) ((u8 *) varR30 + 0x18);
            register f32 *p0 = (f32 *) ((u8 *) varR30 + 0x0);
            register f32 *p20 = (f32 *) ((u8 *) varR30 + 0x20);
            register f32 *p8 = (f32 *) ((u8 *) varR30 + 0x8);
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_c1, 0(pC1)
                lfs      ps_c2, 0(pC2)
                lfs      ps_c3, 0(pC3)
                fmuls    ps_k, tiltF, dt
                fmuls    ps_k, ps_c1, ps_k
                fmuls    ps_k, ps_c2, ps_k
                fdivs    ps_k, ps_k, ps_c3
                psq_l    ps_tmp1, 0(p18), 0, 0
                psq_l    ps_c1, 0(p0), 0, 0
                psq_l    ps_tmp2, 0(p20), 1, 0
                psq_l    ps_c2, 0(p8), 1, 0
                ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                psq_st   ps_tmp1, 0(p0), 0, 0
                psq_st   ps_tmp2, 0(p8), 1, 0
            }
#endif // clang-format on
        }
        if ((s8) M2C_FIELD(arg1, u8 *, 0xC) != 0) {
            register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
            register const f32 *pC1 = &lbl_8029E9EC;
            register const f32 *pC2 = &lbl_8029E9E4;
            register const f32 *pC3 = &lbl_8029EA0C;
            register f32 tiltF = (f32) (s8) M2C_FIELD(arg1, s8 *, 0xC);
            register f32 dt = farg0;
            register f32 *pC = (f32 *) ((u8 *) varR30 + 0xC);
            register f32 *p0 = (f32 *) ((u8 *) varR30 + 0x0);
            register f32 *p14 = (f32 *) ((u8 *) varR30 + 0x14);
            register f32 *p8 = (f32 *) ((u8 *) varR30 + 0x8);
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_c1, 0(pC1)
                lfs      ps_c2, 0(pC2)
                lfs      ps_c3, 0(pC3)
                fmuls    ps_k, tiltF, dt
                fmuls    ps_k, ps_c1, ps_k
                fmuls    ps_k, ps_c2, ps_k
                fdivs    ps_k, ps_k, ps_c3
                psq_l    ps_tmp1, 0(pC), 0, 0
                psq_l    ps_c1, 0(p0), 0, 0
                psq_l    ps_tmp2, 0(p14), 1, 0
                psq_l    ps_c2, 0(p8), 1, 0
                ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                psq_st   ps_tmp1, 0(p0), 0, 0
                psq_st   ps_tmp2, 0(p8), 1, 0
            }
#endif // clang-format on
        }
    }

    fn_80095534(arg0, varR30, arg1, farg0);

    {
        f32 delta[4];
        void *field = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), void **, 0x24);
        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
        register f32 *pA = (f32 *) ((u8 *) arg0 + 0x354);
        register f32 *pB = (f32 *) ((u8 *) field + 0x38);
        register f32 *pDst = delta;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_a0, 0(pA), 0, 0
            psq_l    ps_b0, 0(pB), 0, 0
            psq_l    ps_a1, 8(pA), 1, 0
            psq_l    ps_b1, 8(pB), 1, 0
            ps_sub   ps_a0, ps_a0, ps_b0
            ps_sub   ps_a1, ps_a1, ps_b1
            psq_st   ps_a0, 0(pDst), 0, 0
            psq_st   ps_a1, 8(pDst), 1, 0
        }
#endif // clang-format on
        M2C_FIELD(arg0, f32 *, 0x484) = ComputeDistance3D(delta);
    }

    if (M2C_FIELD(arg0, f32 *, 0x300) > M2C_FIELD(arg0, f32 *, 0x304)) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 2);
    } else {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFFFD);
    }

    {
        s32 flags = M2C_FIELD(arg0, s32 *, 4);
        if (flags & 1) {
            if (M2C_FIELD(arg0, f32 *, 0x484) > 4.0f) {
                void *rec2 = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
                Actor *childA;
                void *childB;
                M2C_FIELD(arg0, s32 *, 4) = (s32) (flags & 0xFFFFFFFE);
                childA = M2C_FIELD(rec2, Actor **, 0x10);
                childB = M2C_FIELD(rec2, void **, 0x14);
                if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                    PlaceAimTurnChildActors(rec2, childA, childB);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                    MaybeSetTargetIdAndFlag(childB, 0);
                    fn_800224DC(childA, 1);
                } else {
                    PlaceAimTurnChildActors(rec2, childA, NULL);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                    fn_800224DC(childA, 1);
                    SwitchAnimChannel(childA, 0);
                }
            }
        } else if (M2C_FIELD(arg0, f32 *, 0x484) < lbl_8029E9E4) {
            void *rec2 = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            Actor *childA;
            void *childB;
            M2C_FIELD(arg0, s32 *, 4) = (s32) (flags | 1);
            childA = M2C_FIELD(rec2, Actor **, 0x10);
            childB = M2C_FIELD(rec2, void **, 0x14);
            if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                PlaceAimTurnChildActors(rec2, childA, childB);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                MaybeSetTargetIdAndFlag(childB, 0);
                fn_800224DC(childA, 1);
            } else {
                PlaceAimTurnChildActors(rec2, childA, NULL);
                M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                fn_800224DC(childA, 1);
                SwitchAnimChannel(childA, 0);
            }
        }
    }

    {
        void *slotBuf = M2C_FIELD(rec, void **, 4);
        fn_80010C58(slotBuf, (u8 *) slotBuf + 0x38);
        {
            void *m1 = M2C_FIELD(rec, void **, 8);
            if (m1 != NULL) {
                memcpy(m1, slotBuf, 0xC);
            }
        }
        {
            void *m2 = M2C_FIELD(rec, void **, 0xC);
            if (m2 != NULL) {
                memcpy(m2, slotBuf, 0xC);
            }
        }
    }
    return -1;
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs;

extern u8 lbl_8016E7B0[]; /* real array shape unconfirmed */
extern u8 g_levelTable[]; /* per-entry 0x2C-byte record table, real shape unconfirmed */
extern u8 lbl_8029BD80; /* signed slot index, -1..3 */

/**
 * @note Address: 0x80096EE4
 * @note Size: 0x8C4
 * @note Match: 76.40% (fuzzy)
 *
 * Level-state per-turn setup helper, sibling of game/SetupLevelStateTurn.c/
 * game/SetupAimTurnState.c (same aim/turn subsystem shape). Differs from
 * those 2 in its opening section: looks up an optional per-slot config
 * record (`var_r24`, from `g_levelTable` indexed via `lbl_8029C15C`
 * remapped by the current `lbl_8029BD80` slot, valid only for slot
 * indices 0-3) and, when present, overrides several of the newly
 * active slot's own position/velocity/max-power fields from it instead
 * of the defaults. Computes the ballistic power value the same way as
 * game/SetupLevelStateTurn.c (`CalcProjectileRange`/`ComputeXZDistance`/
 * `SinCosPoly` plus the same hand-transcribed 3-iteration paired-single
 * rsqrt refine m2c can't decode). Finishes with an extra tail block
 * (not present in the 2 siblings) that clamps `arg1`'s own signed
 * 0xE/0xF stick-tilt bytes to a `-4`-biased magnitude and forwards
 * them to `fn_80010F90`.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_80096EE4_text.s) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode.
 * NonMatching first pass - real struct shapes for `arg0`/the per-slot
 * player record/`var_r24`'s own config record kept as raw M2C_FIELD
 * offset casts, not independently confirmed. See
 * game/MaybeUpdateCourseSelectHintSubmenu.c for the `lbl_80262718`
 * extern-type bug this file shares with several siblings. Not chased
 * further.
 */
s32 SetupBallisticPowerTurnState(void *arg0, void *arg1) {
    void *scene = g_scene;
    void *cfg = NULL;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        void *tmp;

        if ((s8) lbl_8029BD80 >= 0 && (s8) lbl_8029BD80 < 4) {
            cfg = g_levelTable + (lbl_8029C15C[(s8) lbl_8029BD80] * 0x2C);
        }

        tmp = M2C_FIELD(arg0, void **, 0x7B0);
        if (tmp != NULL) {
            GameHeapFree(tmp);
            M2C_FIELD(arg0, void **, 0x7B0) = NULL;
        }

        if (M2C_FIELD(arg0, s32 *, 4) & 0x10400000) {
            fn_800A2114(M2C_FIELD(arg0, ScaleRecord **, 0x85F4), 0, 0);
            M2C_FIELD(arg0, s8 *, 0x778) = 6;
            M2C_FIELD(arg0, f32 *, 0x8604) = (f32) kRoundDataField0x3CZero;
            if (!(M2C_FIELD(arg0, s32 *, 4) & 0x400000)) {
                M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
                if ((u8) M2C_FIELD(arg0, u8 *, 0xC) > 1U) {
                    s32 i = 0;
                    s32 slot = M2C_FIELD(arg0, u8 *, 0xE) + 1;
                    M2C_FIELD(arg0, u8 *, 0x77A) = 0U;
                    for (;;) {
                        u8 count = M2C_FIELD(arg0, u8 *, 0xC);
                        if (i >= (s32) count) {
                            slot = 0;
                            break;
                        }
                        if (slot >= (s32) count) {
                            slot -= count;
                            M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                        }
                        if ((u8) M2C_FIELD((u8 *) arg0 + (slot * 0xA0), u8 *, 0x16) != 0) {
                            break;
                        }
                        i += 1;
                        slot += 1;
                    }
                    M2C_FIELD(arg0, u8 *, 0xE) = (u8) slot;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                    M2C_FIELD(arg0, u8 *, 0xE) = 0U;
                }
            }
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xED9FC11F);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x77A) != 0) {
                if ((u8) M2C_FIELD(arg0, u8 *, 0xD) == 0) {
                    M2C_FIELD(arg0, u16 *, 0x2CC) = 0x3E8U;
                } else {
                    u16 t = M2C_FIELD(arg0, u16 *, 0x2CC);
                    if (t > 0x3E8U) {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = 0x384U;
                    } else {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = (u16) (t - 0x64);
                    }
                    M2C_FIELD(arg0, u8 *, 0x803) = (u8) (M2C_FIELD(arg0, u8 *, 0x803) + 1);
                }
            }
            M2C_FIELD(arg0, s8 *, 0x77B) = 0;
            {
                void *slotRec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
                u8 anim = M2C_FIELD(slotRec, u8 *, 0x80);
                if ((s8) anim > 0) {
                    M2C_FIELD(slotRec, u8 *, 0x80) = 0U;
                    M2C_FIELD(slotRec, s8 *, 0x76) = (s8) anim;
                    M2C_FIELD(slotRec, s8 *, 0x77) = 6;
                    fn_80006AA4(0);
                }
            }
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                fn_80134D70((s32) g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, M2C_FIELD(arg0, u8 *, 0xF));
            }
        }

        {
            void *cur = (u8 *) arg0 + 0x14;
            s32 i = 0;
            M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), s8 *, 0x84) = 3;
            while (i < (s32) M2C_FIELD(arg0, u8 *, 0xC)) {
                s32 mask = (i == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0xDFFFFFBF : (0x20000000 | 0x40);
                s32 apply = (i == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0 : 1;
                void *c1 = M2C_FIELD(cur, void **, 4);
                void *c2 = M2C_FIELD(cur, void **, 8);
                void *c3 = M2C_FIELD(cur, void **, 0xC);
                void *c4 = M2C_FIELD(cur, void **, 0x10);
                void *c5 = M2C_FIELD(cur, void **, 0x14);

                if (apply) {
                    M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) | mask);
                    if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) | mask);
                    if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) | mask);
                    M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) | mask);
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) | mask);
                } else {
                    M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) & mask);
                    if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) & mask);
                    if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) & mask);
                    M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) & mask);
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) & mask);
                }
                i += 1;
                cur = (u8 *) cur + 0xA0;
            }
        }

        {
            void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            void *anim;
            void *newActor;
            f32 velY;

            M2C_FIELD(rec, u8 *, 0) = (u8) M2C_FIELD(rec, u8 *, 1);
            anim = M2C_FIELD(rec, void **, 0x10);
            velY = M2C_FIELD(rec, f32 *, 4);
            M2C_FIELD(M2C_FIELD(anim, void **, 0x74), void **, 0x118) = (u8 *) rec + 0x40;

            {
                u8 slot8 = M2C_FIELD(arg0, u8 *, 0x803);
                if (M2C_FIELD(g_renderSlotHandleTable, void **, 0x18) != NULL) {
                    void *entry = M2C_FIELD(g_renderSlotHandleTable, void **, 0x18);
                    void *base = M2C_FIELD((u8 *) ((Scene *) scene)->shapeTable + (M2C_FIELD(entry, u16 *, 0x14) * 8), void **, 8);
                    s32 slot5 = slot8;
                    void *cursor = (u8 *) base + 0x20;
                    s32 j = 0;
                    u8 *src;

                    if (slot5 > 7) {
                        slot5 = 7;
                    }
                    src = lbl_8016E7B0 + (slot5 * 4);
                    while (j < (s32) M2C_FIELD(base, u16 *, 0xE)) {
                        void *slotTex = GetTextureCacheSlot(g_renderState.texBindingCache, M2C_FIELD(cursor, u16 *, 0xE));
                        j += 1;
                        M2C_FIELD(slotTex, u8 *, 0) = src[0];
                        M2C_FIELD(slotTex, u8 *, 1) = src[1];
                        M2C_FIELD(slotTex, u8 *, 2) = src[2];
                        cursor = (u8 *) cursor + M2C_FIELD(cursor, s32 *, 0x20);
                    }
                }
            }

            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 0);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 8), 0);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 0xC), 0);
            }
            fn_800224DC(anim, 0);
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xBFFFFFFC);

            newActor = ActivateSceneView(scene, 0);
            M2C_FIELD(newActor, s8 *, 0x2F0) = 1;
            fn_800BDA6C(newActor);
            SetupVec3AddPairedSingle(newActor, M2C_FIELD(rec, void **, 4), kRoundDataField0x3CZero, 1.0f, kRoundDataField0x3CZero);
            OrbitSceneViewCamera(newActor, (Vec *) ((u8 *) M2C_FIELD(rec, void **, 4) + 0x5C), 1);

            M2C_FIELD(arg0, s32 *, 0x318) = M2C_FIELD(anim, s32 *, 0x38);
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) M2C_FIELD(anim, f32 *, 0x3C);
            M2C_FIELD(arg0, s32 *, 0x320) = (s32) M2C_FIELD(anim, s32 *, 0x40);

            if (cfg != NULL) {
                f32 adjusted;
                M2C_FIELD(arg0, f32 *, 0x354) = (f32) M2C_FIELD(cfg, f32 *, 0x14);
                M2C_FIELD(arg0, f32 *, 0x35C) = M2C_FIELD(cfg, f32 *, 0x18);
                M2C_FIELD(arg0, f32 *, 0x358) = (f32) kRoundDataField0x3CZero;
                FindNearestNodeAndStoreResult(g_scene->field0x1C, (u8 *) arg0 + 0x354, &adjusted);
                M2C_FIELD(arg0, f32 *, 0x358) = adjusted;
                M2C_FIELD(arg0, f32 *, 0x30C) = (f32) M2C_FIELD(cfg, f32 *, 0x20);
                M2C_FIELD(arg0, f32 *, 0x38C) = (f32) M2C_FIELD(cfg, f32 *, 0x24);
                M2C_FIELD(arg0, f32 *, 0x324) = (f32) M2C_FIELD(cfg, f32 *, 0xC);
                M2C_FIELD(arg0, f32 *, 0x32C) = (f32) M2C_FIELD(cfg, f32 *, 0x10);
                M2C_FIELD(anim, f32 *, 0x44) = (f32) M2C_FIELD(cfg, f32 *, 0x10);
                M2C_FIELD(anim, f32 *, 0x4C) = (f32) -M2C_FIELD(cfg, f32 *, 0xC);
                M2C_FIELD(anim, f32 *, 0x5C) = (f32) M2C_FIELD(cfg, f32 *, 0xC);
                M2C_FIELD(anim, f32 *, 0x64) = (f32) M2C_FIELD(cfg, f32 *, 0x10);
                M2C_FIELD(anim, f32 *, 0x54) = (f32) 1.0f;
                M2C_FIELD(anim, f32 *, 0x60) = (f32) kRoundDataField0x3CZero;
                M2C_FIELD(anim, f32 *, 0x48) = (f32) kRoundDataField0x3CZero;
                M2C_FIELD(anim, f32 *, 0x58) = (f32) kRoundDataField0x3CZero;
                M2C_FIELD(anim, f32 *, 0x50) = (f32) kRoundDataField0x3CZero;
            }

            fn_80140E6C((u8 *) arg0 + 0x324);

            /* Real Gekko paired-single scale of 2 Vec2-shaped fields by
             * a scalar derived from `lbl_8029E9F8 * arg0->0x2F4` - same
             * class as game/SetupLevelStateTurn.c's own ActivateSceneView-adjacent
             * block (dead store, confirmed via disasm no call consumes
             * these values as arguments here either). */
            {
                register f32 ps_scale, ps_a, ps_b;
                register const f32 *pScale = &lbl_8029E9F8;
                register f32 *pF2F4 = (f32 *) ((u8 *) arg0 + 0x2F4);
                register f32 *pPair1 = (f32 *) ((u8 *) arg0 + 0x2E8);
                register f32 *pPair2 = (f32 *) ((u8 *) arg0 + 0x2F0);
                register f32 *pOut1 = (f32 *) ((u8 *) arg0 + 0x330);
                register f32 *pOut2 = (f32 *) ((u8 *) arg0 + 0x338);
#ifdef __MWERKS__ // clang-format off
                ASM {
                    lfs      ps_scale, 0(pScale)
                    lfs      ps_a, 0(pF2F4)
                    fmuls    ps_scale, ps_scale, ps_a
                    psq_l    ps_a, 0(pPair1), 0, 0
                    psq_l    ps_b, 0(pPair2), 1, 0
                    ps_muls0 ps_a, ps_a, ps_scale
                    ps_muls0 ps_b, ps_b, ps_scale
                    psq_st   ps_a, 0(pOut1), 0, 0
                    psq_st   ps_b, 0(pOut2), 1, 0
                }
#endif // clang-format on
            }

            M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), f32 *, 0x18);
            M2C_FIELD(arg0, f32 *, 0x300) = CalcProjectileSpeed(20.0f * velY, M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310));
            M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(arg0, f32 *, 0x300);
            if (cfg != NULL) {
                M2C_FIELD(arg0, f32 *, 0x300) = (f32) M2C_FIELD(cfg, f32 *, 0x1C);
            }
            M2C_FIELD(arg0, f32 *, 0x388) = (f32) kRoundDataField0x3CZero;
            M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(rec, f32 *, 0x4C);

            {
                register f32 dist;
                f32 delta[4];
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) ((u8 *) arg0 + 0x318);
                register f32 *pB = (f32 *) ((u8 *) arg0 + 0x2DC);
                register f32 *pDst = delta;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 1, 0
                    psq_l    ps_b0, 0(pB), 1, 0
                    psq_l    ps_a1, 8(pA), 1, 0
                    psq_l    ps_b1, 8(pB), 1, 0
                    ps_sub   ps_a0, ps_a0, ps_b0
                    ps_sub   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 1, 0
                }
#endif // clang-format on
                dist = ComputeXZDistance(delta);

                if (dist < lbl_8029E9E4) {
                    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 1);
                } else {
                    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFFFE);
                }

                for (;;) {
                    s32 done = 1;
                    if (CalcProjectileRange(M2C_FIELD(arg0, f32 *, 0x300), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310)) > dist) {
                        f32 sp8, spC, dz, gate;

                        SinCosPoly(&sp8, &spC, -M2C_FIELD(arg0, f32 *, 0x30C));
                        dz = M2C_FIELD(arg0, f32 *, 0x2E0) - M2C_FIELD(arg0, f32 *, 0x31C);
                        gate = lbl_8029E9E4 * ((spC * (dist * sp8)) - (spC * (dz * spC)));

                        if (gate > kRoundDataField0x3CZero) {
                            register f32 ps_dz, ps_coef, ps_num, ps_inv, ps_tmp;
                            register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                            register f32 num = (9.81f * M2C_FIELD(arg0, f32 *, 0x310));
                            register f32 divVal = num / gate;
                            register f32 result;
#ifdef __MWERKS__ // clang-format off
                            ASM {
                                psq_l    ps_coef, 0(pNRCoef), 0, 0
                                ps_rsqrte ps_inv, divVal
                                fmuls    ps_tmp, ps_inv, ps_inv
                                ps_muls1 ps_inv, ps_inv, ps_coef
                                fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                fmuls    ps_inv, ps_tmp, ps_inv
                                fmuls    ps_tmp, ps_inv, ps_inv
                                ps_muls1 ps_inv, ps_inv, ps_coef
                                fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                fmuls    ps_inv, ps_tmp, ps_inv
                                fmuls    ps_tmp, ps_inv, ps_inv
                                ps_muls1 ps_inv, ps_inv, ps_coef
                                fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                fmuls    ps_tmp, ps_tmp, ps_inv
                                fmuls    ps_tmp, ps_tmp, divVal
                                fmuls    ps_dz, dist, ps_tmp
                                fmr      result, ps_dz
                            }
#endif // clang-format on
                            M2C_FIELD(arg0, f32 *, 0x300) = result;

                            if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                                if (M2C_FIELD(arg0, f32 *, 0x300) > M2C_FIELD(arg0, f32 *, 0x304)) {
                                    M2C_FIELD(arg0, f32 *, 0x300) = M2C_FIELD(arg0, f32 *, 0x304);
                                } else {
                                    if (M2C_FIELD(arg0, f32 *, 0x30C) < -1.4835298f) {
                                        u16 rank;
                                        if ((u32) M2C_FIELD(arg0, u32 *, 0x378) == 0U) {
                                            M2C_FIELD(arg0, void **, 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
                                        }
                                        if ((fn_80041610((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, &rank) > 0) && ((s32) rank < (s16) M2C_FIELD(arg0, s16 *, 0x37C))) {
                                            done = 0;
                                            M2C_FIELD(arg0, f32 *, 0x30C) = (f32) (M2C_FIELD(arg0, f32 *, 0x30C) - 0.17453294f);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (done) {
                        break;
                    }
                }
            }

            if ((u32) M2C_FIELD(arg0, u32 *, 0x378) != 0U) {
                /* real 1-arg call - was called as FreeIndexedElementArray()
                 * with zero args, silently working only because the field
                 * just tested above was still register-resident (see
                 * kero_header_consolidation extern-cleanup sweep). */
                FreeIndexedElementArray((void *) M2C_FIELD(arg0, u32 *, 0x378));
                M2C_FIELD(arg0, u32 *, 0x378) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0x36C) = (f32) M2C_FIELD(arg0, f32 *, 0x2DC);
            M2C_FIELD(arg0, f32 *, 0x370) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) - 1.0f);
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) M2C_FIELD(arg0, f32 *, 0x2E4);
            M2C_FIELD(arg0, s32 *, 0x294) = 0;
            M2C_FIELD(arg0, s8 *, 0x85F2) = 0;
            RunTypeDispatchTableLoop(newActor, 0x3C, (u8 *) arg0 + 0x10000, M2C_FIELD(arg0, f32 *, 0x2E0));
            M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
        }
    }

    if ((arg1 == NULL) || ((u8) M2C_FIELD(arg0, u8 *, 1) != 1) || (M2C_FIELD(arg1, s32 *, 8) & 0x100)) {
        return 1;
    }

    {
        s8 tiltX = M2C_FIELD(arg1, s8 *, 0xE);
        s8 tiltY = M2C_FIELD(arg1, s8 *, 0xF);
        s32 magX = (tiltX < 0 ? -tiltX : tiltX) - 4;
        s32 magY = (tiltY < 0 ? -tiltY : tiltY) - 4;

        if (!((magX > 0) || (magY > 0))) {
            magX = 0;
            magY = 0;
        } else {
            if (tiltX < 0) {
                magX = -magX;
            }
            if (tiltY < 0) {
                magY = -magY;
            }
        }
        fn_80010F90(M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), void **, 0x18), magX, magY, (s32) g_scene->activeView);
    }
    return -1;
}

extern u8 lbl_8016E77C[0x28]; /* Attract Mode's own 10-entry per-state dispatch table, see typedef comment below */
extern f32 g_colorQuantizeScale255[2];

/* 0x800A4FA8 is the SAME already-landed DrawQuadAtCorners this call site's
 * own m2c translation mis-rendered with a spurious 7th float argument (a
 * live-but-unused f-register left over from the preceding screen-rect
 * math, the same "wrong call argument" class this project has hit before)
 * - confirmed via ground-truth disasm at this exact call site: only r3-r8
 * (6 GPRs) are set up before the `bl`. */

extern f32 lbl_8029C158;   /* running elapsed-time accumulator, fed to SinPoly every elapsed frame */
extern f32 lbl_8029BD84;   /* a 2nd copy of the same value stored into lbl_8029BD88 below - real purpose (2 mirrored globals) unconfirmed */
extern f32 lbl_8029BD88;

extern TexturedRect lbl_8016E76C; /* a real TexturedRect (uv rect), matches DrawQuadAtCorners' own confirmed struct */

/* Attract Mode's own 10-entry per-state substate dispatch table
 * (.data:0x8016E77C, size 0x28 = 10 * 4), keyed by g_levelData[0] exactly
 * like Champion mode's own `lbl_80164760+0x14` table - but a SEPARATE,
 * smaller table, and a SIMPLER call shape: confirmed via ground-truth
 * disasm that every entry is called with just `(ctx, activePad, dt)` (2
 * GPRs + 1 float register, activePad NULL when no pad slot is assigned) -
 * NOT champion's 4-arg `(ctx, activePad, table, dt)` shape.
 *
 * RESOLVED 2026-09-05: ground-truth disasm of all 10 real targets
 * (SetupBallisticPowerTurnState/800966BC/80096540/80095BFC/80095B94/80095194/80094F40/
 * 80069BE0/MaybeTryClaimFlaggedSlot2/80094BFC, defined at .data:0x8016E77C
 * in game/sweep_data/sweep_data_8016A5F8.c - see that file's own comment
 * for the real struct-of-function-pointers initializer) answers the
 * standing "does real hole-by-hole scoring hide here" question: NO. This
 * is the SAME generic per-"kind" claim/aim/resolve mini state machine
 * already independently found elsewhere in this codebase (the
 * `lbl_8016E4BC`/`lbl_8016C458` table family, confirmed shared with
 * Champion mode's own per-item dispatch) - slot 8 (the already-landed
 * `MaybeTryClaimFlaggedSlot2`) is the generic "claim this target" step;
 * slot 7 (real name `MaybeUpdateSuddenDeathThrowResult`, was `fn_80069BE0`,
 * by far the largest entry at 0x1494 bytes - see game/
 * MaybeUpdateSuddenDeathThrowResult.c's own top comment for the full
 * writeup) computes a per-throw outcome/proximity code (4-17, read from
 * the active player's own throw-record array, NOT a character selector)
 * and picks one of only 4 shared SFX ids via 2 identical internal jump
 * tables - real per-throw feedback, not a match-level win check. The
 * actual on-screen CAPTION text is not composed there either: its own
 * `fn_80006AA4` callee just re-points the live caption Actor at one of 14
 * pre-existing, pre-composed per-outcome caption Actors
 * (`g_renderSlotHandleTable[code+0x12A]`) - the literal caption strings could not be
 * recovered from static analysis alone (see fn_80006AA4.c's own comment
 * for the full mechanism and why). Slot 9 (0x80094BFC) waits for the
 * throw to land then picks the next per-kind table via the shared
 * `lbl_8016E7A4` row/col remap; slot 4 (0x80095B94) re-invokes
 * `StartNewGameSetup` and on failure sets the real global transition bits
 * (`g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`, `g_nextGameStateIndex = GAME_STATE_LOADING`)
 * to bail back to the loading screen - the mechanism that lets this
 * "preview" scene auto-cycle to another random course with zero player
 * input, reinforcing the "skippable bumper screen" conclusion in
 * include/game/GameState.h's own enum comment rather than undermining it.
 * No per-player win counter, no "first to N" comparison, and no call into
 * the results/scorecard states was found in any of the 10 entries.
 * UPDATED (stale-claim fix): 7 of the other 8 slots (0/SetupBallisticPowerTurnState,
 * 1/SetupAimTurnState, 2/fn_80096540, 3/DispatchAttractModeAimReaction, 4/UpdateAttractModeRetryPhase,
 * 5/UpdateAttractModeDialogPhase, 6/fn_80094F40) already have real, independently
 * decompiled `.c` files with their own detailed per-function writeups
 * (generic per-"kind" aim/throw-setup mechanics, per this table family's
 * shared shape) - only slot 9 (0x80094BFC) is still a genuinely raw,
 * undecompiled `fn_`-addressed gap. None of those 7 have an independently
 * confirmed semantic ROLE distinguishing them from their siblings (which
 * "kind" each represents), so they're kept `fn_`-addressed rather than
 * guessed - out of scope for the question this investigation was
 * answering, matching this table family's existing documented convention.
 *
 * `AttractSubstate` below names `g_levelData[0]`'s own 0-9 slot index per
 * this project's BootStage precedent (include/game/GameBoot.h): the 4
 * slots with an independently confirmed real role (a real function name,
 * or prose behavior confirmed via ground-truth disasm per this comment
 * above) are named; the other 6 (all real, distinct, decompiled-or-not
 * slots) are UNKNOWN_N rather than guessed, per this project's standing
 * rule against inventing plausible-sounding but unverified names. Storage
 * stays plain `u8` (`g_levelData[0]`'s real memory layout, shared with
 * many other unrelated byte fields in the same huge blob) - this enum is
 * for naming the literal slot values compared, not for retyping the
 * storage itself (see include/game/HubTransition.h's own HubPhase
 * precedent for the same convention). */
typedef enum AttractSubstate {
    ATTRACT_SUBSTATE_UNKNOWN_0 = 0,      /* SetupBallisticPowerTurnState - per-turn aim/throw setup, sibling shape to slot 1/StrokePlay's own lbl_8016E4BC[1] (fn_80092000) */
    ATTRACT_SUBSTATE_UNKNOWN_1 = 1,      /* SetupAimTurnState - per-turn aim/throw setup, delegates power-charge logic to fn_80095534 */
    ATTRACT_SUBSTATE_UNKNOWN_2 = 2,      /* fn_80096540 - real purpose not confirmed beyond its own file's writeup */
    ATTRACT_SUBSTATE_UNKNOWN_3 = 3,      /* DispatchAttractModeAimReaction - real purpose not confirmed beyond its own file's writeup */
    ATTRACT_SUBSTATE_RETRY_COURSE = 4,   /* UpdateAttractModeRetryPhase - CONFIRMED: re-invokes StartNewGameSetup, and on failure sets g_gameStateFlags|=0x1000 / g_nextGameStateIndex=GAME_STATE_LOADING to bail back to the loading screen (the auto-cycle-to-another-course mechanism) */
    ATTRACT_SUBSTATE_UNKNOWN_5 = 5,      /* UpdateAttractModeDialogPhase - allocates/positions 2 UI widgets from a per-language table; real role not confirmed */
    ATTRACT_SUBSTATE_UNKNOWN_6 = 6,      /* fn_80094F40 - a render-slot/child-actor sub-state machine; real role not confirmed */
    ATTRACT_SUBSTATE_THROW_RESULT = 7,   /* MaybeUpdateSuddenDeathThrowResult (was fn_80069BE0) - CONFIRMED: computes a per-throw outcome/proximity code and picks a caption/SFX, per this comment above */
    ATTRACT_SUBSTATE_CLAIM = 8,          /* MaybeTryClaimFlaggedSlot2 - CONFIRMED: the generic "claim this target" step shared with the lbl_8016E4BC/lbl_8016C458 table family */
    ATTRACT_SUBSTATE_ADVANCE_KIND = 9    /* UpdateAttractModeTransitionPhase: waits for the throw to land, then picks the next per-"kind" table via the shared lbl_8016E7A4 row/col remap */
} AttractSubstate;
typedef s32 (*LevelSubStateFnSD)(void *ctx, PadSlot *pad, f32 dt);

/**
 * @note Address: 0x800977A8
 * @note Size: 0x664
 * @note Match: 85.18% (fuzzy)
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `update` - real sibling of
 * game/LevelStateUpdate.c's UpdateLevelState (same `g_levelData`
 * blob, same per-elapsed-frame pad-polling/scene-tick/draw
 * structure), but substantially SIMPLER and structurally different in 3
 * confirmed ways:
 *
 * 1) No "message pending" branch at all (no `g_levelData+0x8618` check
 *    anywhere in this function) - `AccumulateLevelTickAndCStickDelta`/`fn_8006E1CC` run
 *    unconditionally every elapsed frame, and the per-state dispatch
 *    always uses the "full" path Champion mode only takes when no
 *    message is pending.
 *
 * 2) The per-state dispatch goes through Attract Mode's OWN, separate,
 *    smaller table (`lbl_8016E77C`, 10 entries, see the typedef comment
 *    above) with a simpler 3-arg call shape - not champion's
 *    `lbl_80164760+0x14` table.
 *
 * 3) A universal "any button exits" check, run for ALL 4 pad slots (not
 *    just the active player) every single elapsed frame, independent of
 *    the per-state dispatch's own return value: if a pad slot is
 *    assigned (`g_levelData+0x2BC/0x2C0/0x2C4/0x2C8` non-NULL) and that
 *    pad's `trg` (newly-pressed-this-frame buttons) has ANY of bits
 *    0x1F70 set (A|B|X|Y|START|Z|R|L - every real button except the
 *    D-pad and C-stick), this IMMEDIATELY sets
 *    `g_nextGameStateIndex = GAME_STATE_LOADING` (0) and
 *    `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`, queuing an unconditional transition
 *    back to the loading/hub screen - confirmed via ground-truth disasm
 *    (4 copies of the identical `lwz`/`cmplwi`/`beq`/`lwz`/`andi. ,0x1f70`
 *    sequence, one per pad slot). Champion mode has nothing resembling
 *    this: its own "reset" check requires the SPECIFIC combo
 *    START+B+X (mask 0x1600) held by the ACTIVE player only, and even
 *    then just sets a flag (`g_resetButtonPressed`) rather than forcing
 *    an immediate state transition. This is the single strongest piece
 *    of evidence that this state is a skippable Attract Mode demo loop,
 *    not real competitive gameplay - see include/game/GameState.h's own
 *    enum comment and game/HubTransition.c's own top comment for the full
 *    writeup this finding feeds into.
 *
 * The live-gameplay tick (scene ticks, per-level timer, "state 6"
 * countdown, shadow-quantization) is otherwise structurally identical to
 * Champion's own (see game/LevelStateUpdate.c's own top comment for the
 * shared mechanics) - `UpdateActiveWidgetRecords`/`UpdateActivePadTriggerPopupRecords` are called with pad
 * slot 0's own `trg` directly (confirmed via disasm - NOT an OR across
 * all active players' pads like Champion's own equivalent block).
 *
 * The draw path runs unconditionally every call (no state 8/9 loading/
 * movie sub-dispatch like Champion has): the same trail-quantization
 * block (hand-transcribed `ps_mul` asm island, see
 * kero_ps_math_asm_blocks memory) and the SAME `DrawChampionTrailMarkerDecal`/
 * `DrawChampionAimRibbon` calls, but Champion's entire "draw other players"
 * visibility loop and billboard-camera-invert-matrix block are both
 * ABSENT here - replaced by 2 different, Attract-Mode-only calls
 * (`fn_8000759C`/`fn_80007B88`, both real confirmed `(ctx, scene)`
 * shape) and a conditional quad draw (binds a texture via
 * `MaybeEnableBlendingB`/`BindTextTexture` off a render-slot handle read from
 * `g_renderSlotHandleTable[0x256]` - the SAME 640-entry render-slot-handle array
 * Champion's own code and game/ShopMenuGrid.c already use, just a
 * different fixed index than Champion's own `[7]` "camera target" slot -
 * then draws a screen-space quad at corners derived from
 * its 32/128/150/370 constants and the "shake"-style `lbl_8029BD84`/
 * `lbl_8029BD88` pair). Real struct shape of the render-slot's own
 * pointed-to record (the `+0x14`/`+8`/`+0x2E` fields read here) is NOT
 * independently confirmed - kept as raw offset casts rather than a
 * guessed struct, honestly flagged rather than inventing wrong field
 * names.
 *
 * CONFIRMED 2026-09-10: this quad IS the pulsing "DEMO" watermark the user
 * remembers seeing in-game (see include/game/GameState.h's own updated
 * enum comment for the full behavioral writeup). 3 independent lines of
 * evidence: it has NO Champion-mode equivalent; its pulsing half-size
 * below (`shake`) is computed as `1.0f - shakeScale * fabsf(oscillator)`
 * every frame, exactly the `base + constant*abs(sin(timer))` pulse shape
 * the user independently described BEFORE being told this formula; and its
 * fixed screen position, reconstructed from the real retail float
 * constants (150/370 center, 32/128 max pulse half-extents), works out to screen X~22-278 and
 * Y~338-402 (assuming 640x480 - roughly the left 3-43% across, 70-84% down)
 * - the user independently confirmed (before being told these numbers)
 * that the watermark sits "on the left side of the screen near the
 * bottom", an exact match. The bound texture's own pixel content still
 * can't be read from static analysis (DVD asset data), so the literal
 * "DEMO" text itself remains unverified pixel-for-pixel, but the draw
 * mechanism/position/pulse match is conclusive enough to treat this as
 * closed rather than a candidate.
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees) - real control flow/field offsets/call
 * shapes above are all confirmed via m2c + ground-truth disasm
 * cross-check, not guessed.
 *
 * `0.1f`/`0.3f`/`1.0f` are hoisted into local
 * variables (`accumStep`/`shakeScale`/`kOne`) read once at function
 * entry: ground-truth disasm of retail's own prologue shows all 3
 * pre-loaded into callee-saved float registers (f28/f29/f30) before the
 * per-elapsed-frame loop even starts - reading the bare globals lets
 * MWCC decide for itself whether to keep them resident, which it
 * wasn't doing. The 3 constants now appear correctly hoisted into
 * callee-saved float registers on both sides, just under different
 * physical register numbers (f31/f30/f29 here vs f28/f29/f30 in
 * retail) - a remaining register-tiebreak, not a missing hoist.
 * Retail's prologue still saves one more float register than this
 * compile does (real size 1636 vs this compile's 1604 bytes) - a
 * genuine, still-open, small register-count gap.
 */
void MaybeUpdateLevelStateAttractMode(s32 elapsedFrames) {
    u8 *ctx = (u8 *) g_levelData;
    LevelSubStateFnSD *table = (LevelSubStateFnSD *) &lbl_8016E77C;
    s32 i;
    f32 accumStep = 0.1f;
    f32 shakeScale = 0.3f;
    f32 kOne = 1.0f;

    for (i = 0; i < elapsedFrames; i++) {
        s8 activeSlot;

        if (i > 0) {
            *(PadSlot **) (ctx + 0x2BC) = UpdatePadSystem(0);
        } else {
            *(PadSlot **) (ctx + 0x2BC) = g_padStatus;
        }
        *(PadSlot **) (ctx + 0x2C0) = UpdatePadSystem(1);
        AccumulateLevelTickAndCStickDelta(0, 1, ctx);
        fn_8006E1CC(0, 1, ctx);
        *(PadSlot **) (ctx + 0x2C4) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x2C8) = UpdatePadSystem(3);

        activeSlot = ((PlayerRecord *) ctx)[ctx[0xE]].padSlotIndex;

        {
            PadSlot *activePad = (activeSlot == -1) ? NULL
                : *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC);
            s32 newState = table[ctx[0]](ctx, activePad, 0.033333335f);

            if (newState >= 0 && newState != ctx[0]) {
                ctx[1] = ctx[0];
                ctx[0] = (u8) newState;
                *(s8 *) (ctx + 2) = 0;
                *(f32 *) (ctx + 0x70C) = kRoundDataField0x3CZero;
            }
        }

        UpdateSlotModeIntegrator(ctx + 0x460, 0.033333335f);

        if (*(u32 *) (ctx + 4) & 0x40000000) {
            f32 t = *(f32 *) (ctx + 0x384) - 0.02f;
            *(f32 *) (ctx + 0x384) = t;
            if (t < kRoundDataField0x3CZero) {
                *(f32 *) (ctx + 0x384) = t + kOne;
            }
        }

        if (ctx[0x778] == 6) {
            *(f32 *) (ctx + 0x8604) = *(f32 *) (ctx + 0x8604) + 0.033333335f;
            if (*(f32 *) (ctx + 0x8604) >= 5.0f) {
                ctx[0x778] = 0;
            }
        }

        TickChampionSceneFrame(g_scene, 0.033333335f);
        TickChannelApproachValues(ctx + 0x808, 0.033333335f);

        {
            /* Real disasm: BOTH calls read pad slot 0's own `trg` field
             * directly - NOT an OR across every active player's pad like
             * game/LevelStateUpdate.c's own equivalent block. */
            s32 trg0 = (*(PadSlot **) (ctx + 0x2BC))->trg;
            UpdateActiveWidgetRecords(trg0, 0.033333335f);
            UpdateActivePadTriggerPopupRecords(trg0, 0.033333335f);
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
        AccumulateOptionalFloat((f32 *) *(ScaleRecord **) (ctx + 0x85F4), 0.033333335f);
        CallPerEligiblePlayerSlot(ctx, (s32) g_scene);
        fn_8013F894(g_padRumbleChannels, 0.033333335f);

        lbl_8029C158 = lbl_8029C158 + accumStep;

        /* The SinPoly result feeds a real
         * scalar "shake" computation (`kOne - shakeScale *
         * fabsf(result)`) stored into both `lbl_8029BD88`/`lbl_8029BD84` -
         * confirmed via disasm (`ps_abs`/`fnmsubs` on the scalar return,
         * NOT the paired-single quantize-store class this project usually
         * hand-transcribes as an asm island; plain C reproduces it here).
         * This SAME pair directly drives the pulsing quad drawn near the
         * end of this function (CONFIRMED 2026-09-10 to be the "DEMO"
         * watermark - see this file's own top comment) via
         * `dx = 32.0f * lbl_8029BD88;
         * dy = 128.0f * lbl_8029BD84;` - i.e. `shake` here is the
         * literal per-frame pulse scale, `base - constant*abs(sin(timer))`
         * shaped, matching the user's own independently-observed pulse
         * formula. Kept the name "shake" (matches the disasm idiom and an
         * older, still-plausible theory that this same pair also feeds a
         * screen-shake effect elsewhere) rather than renaming to a
         * DEMO-specific name pending texture-content confirmation. */
        {
            f32 result = SinPoly(lbl_8029C158);
            f32 shake = kOne - shakeScale * fabsf(result);
            lbl_8029BD88 = shake;
            lbl_8029BD84 = shake;
        }

        {
            s32 intPart;
            f32 shadow = g_scene->elapsedTime * *(f32 *) (ctx + 0x2F4);
            *(f32 *) (ctx + 0x860C) = -MaybeSplitFloatToInt(&intPart, shadow);
        }

        {
            /* Universal "any button exits to the loading screen" check -
             * see this function's own top comment. Runs for all 4 pad
             * slots every elapsed frame, independent of the dispatch
             * table's own return value above. */
            s32 slotOffsets[4] = { 0x2BC, 0x2C0, 0x2C4, 0x2C8 };
            s32 k;
            for (k = 0; k < 4; k++) {
                PadSlot *pad = *(PadSlot **) (ctx + slotOffsets[k]);
                if (pad != NULL && (pad->trg & 0x1F70)) {
                    g_nextGameStateIndex = GAME_STATE_LOADING;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
            }
        }
    }

    DriveRumbleMotor(g_padRumbleChannels, (((((SaveSlotData *) g_currentSaveSlot)->flags) >> 2) & 1));

    if (ctx[0] >= 1 && ctx[0] < 5) {
        PlayerRecord *player = (PlayerRecord *) (ctx + (s32) ctx[0xE] * 0xA0);
        g_scene->focusNode = player->field0x24;
    } else {
        g_scene->focusNode = NULL;
    }

    UpdateRotatingTexMatrix();
    ResetRenderState();
    DrawChampionSceneFrame(g_scene);
    DispatchPlayerSubObjectsByKind(ctx, (s32) g_scene);
    fn_80007B88(ctx, (s32) g_scene);

    if (*(u32 *) (ctx + 4) & 0x40000000) {
        void *trail = *(void **) (ctx + 0x480);
        f32 t;

        if (trail == NULL) {
            trail = CreateIndexedElementArray(4, 0x200, 0x100);
            *(void **) (ctx + 0x480) = trail;
        } else {
            *(s32 *) ((u8 *) trail + 8) = 0;
        }

        if (*(u32 *) (ctx + 4) & 3) {
            t = *(f32 *) (ctx + 0x450);
            if (t < kOne) {
                t = t + 0.033333335f;
                if (t > kOne) {
                    t = kOne;
                }
                *(f32 *) (ctx + 0x450) = t;
            }

            if (*(u32 *) (ctx + 4) & 2) {
                *(f32 *) (ctx + 0x440) = kOne;
                *(f32 *) (ctx + 0x444) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x448) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x44C) = kOne;
            } else {
                *(f32 *) (ctx + 0x440) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x444) = kOne;
                *(f32 *) (ctx + 0x448) = kRoundDataField0x3CZero;
                *(f32 *) (ctx + 0x44C) = kOne;
            }
        } else {
            t = *(f32 *) (ctx + 0x450);
            if (t > kRoundDataField0x3CZero) {
                t = t - 0.033333335f;
                if (t < kRoundDataField0x3CZero) {
                    t = kRoundDataField0x3CZero;
                }
                *(f32 *) (ctx + 0x450) = t;
            }
        }

        {
            s32 packed;

            if (*(f32 *) (ctx + 0x450) > kRoundDataField0x3CZero) {
                f32 in4[4];
                f32 out4[4];

                in4[0] = kOne;
                in4[1] = kOne;
                in4[2] = kOne;
                in4[3] = kOne;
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

            DrawChampionTrailMarkerDecal(trail, ctx + 0x318, ctx + 0x354, ctx + 0x360, packed, kOne);
        }
        DrawChampionAimRibbon(ctx + 0x300, (*(u32 *) (ctx + 4) >> 1) & 1);
    }

    fn_8000759C(ctx, (s32) g_scene);
    SetTextRenderState();
    fn_8000E3A4(ctx);
    DrawLevelTickQuad();
    fn_8006DEA4();

    if (ctx[0] == ATTRACT_SUBSTATE_THROW_RESULT) {
        DrawAttractModeThrowMarkerBoard(ctx + 0x808);
    }

    {
        /* CONFIRMED (2026-09-10) to be the pulsing "DEMO" watermark - see
         * this function's own top comment for the position/pulse-formula
         * match. `slotRec`'s own real struct isn't confirmed; raw offset
         * casts flagged honestly rather than guessed field names.
         *
         * NOTE the `entry` computation below takes the ADDRESS of
         * g_scene's own shapeTable FIELD (`&...->shapeTable`, i.e.
         * g_scene+0x4C itself), NOT that field's stored pointer
         * VALUE - unlike every other g_scene->shapeTable consumer
         * in the codebase (which all dereference it first). Preserved
         * exactly as originally written (same real address either way
         * this struct-field conversion produces) rather than "fixed" to
         * the dereferenced form, since it's unconfirmed whether this is a
         * genuine retail quirk or a latent pre-existing bug - flagged
         * honestly for a future pass rather than silently changed. */
        void *slotRec = (void *) g_renderSlotHandleTable[0x958 / 4];

        if (slotRec != NULL) {
            u8 *sub = g_scene->shapeTable->entries[((Actor *) slotRec)->param2].shape;
            f32 dx, dy;

            MaybeEnableBlendingB();
            BindTextTexture(*(u16 *) (sub + 0x2E));
            MaybeSetTevPresetB(1);

            dx = 32.0f * lbl_8029BD88;
            dy = 128.0f * lbl_8029BD84;
            DrawQuadAtCorners(&lbl_8016E76C, 1,
                (s32) (150.0f - dy), (s32) (370.0f - dx),
                (s32) (150.0f + dy), (s32) (370.0f + dx));
        }
    }

    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

extern s32 g_textClearColor;

/**
 * @note Address: 0x80097E0C
 * @note Size: 0x20C
 * @note Match: 91.28% (fuzzy)
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `exit` - a near-verbatim
 * sibling of game/LevelStateExit.c's ExitLevelState, confirmed via
 * m2c + disasm cross-check. Copies each player's final position/rotation/
 * customization out of `g_levelData` into `g_levelTransitionParams`
 * (same field offsets Champion's own exit uses), tears the level down,
 * and clears `g_levelData`.
 *
 * 3 confirmed real differences from Champion's own exit:
 *  - No exit-reason-7 special case: always takes the "finisher list, then
 *    fallback loop" copy shape Champion only uses for every OTHER exit
 *    reason (this function never reads `g_levelTransitionParams[0]` at
 *    all).
 *  - No conditional `GameHeapFree` on `g_levelData+0x5F0`: Attract Mode's
 *    own init (game/LevelStateAttractMode.c) never allocates anything at
 *    that offset (it never calls `LoadDvdAssetEntry`/streams a DVD asset
 *    the way Champion's init does - see that file's own top comment), so
 *    there is nothing to free there.
 *  - The final ambient-sound-channel sweep only resets channels 7 down to
 *    4 (inclusive) - Champion's own equivalent sweep goes all the way
 *    down to channel 2. Confirmed via disasm (`do { StopAmbientTrack(i); }
 *    while (i-- >= 4)` shape, not a loop-bound guess).
 *  - Clears `g_textClearColor` to 0 on the way out (the same global this
 *    state's own init sets from a small fixed palette based on the
 *    selected course - see game/LevelStateAttractMode.c's own top
 *    comment) - Champion's own exit never touches this global at all.
 *
 * NonMatching, 91.28% fuzzy. The fallback loop's inner search uses a
 * plain `for (remaining = ctx[0xC]; remaining > 0; remaining--)` -
 * matching game/LevelStateExitStrokePlay.c's own equivalent fix, this
 * is what MWCC's -O4 recognizes as a fixed-trip-count loop and compiles
 * to `mtctr`/`bdnz` (matching retail) instead of a manual decrement-
 * and-compare double-break shape. Real residuals remain: register-
 * number swaps throughout, a redundant `remaining` GPR shadow-copy same
 * as LevelStateExitStrokePlay.c's own unclosed residual, and one
 * genuine unchased structural gap in the finisher-loop's field access -
 * retail computes `player = ctx + finisherIdx*0xA0 + 0x14` then reads
 * `player[3]` (field0x17) and `player[0x68]` (field0x7C) via that
 * shared +0x14 base, suggesting those 2 fields may belong to a real
 * embedded sub-struct at PlayerRecord+0x14 rather than being
 * independent byte offsets - not investigated.
 */
void MaybeExitLevelStateAttractMode(void) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *dst;
    s32 count;
    s32 j;

    fn_80042700();
    fn_8008A5BC((u8 *) g_levelData, (s32) g_scene);

    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAB) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAA) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA9) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA8) = -1;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA4) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA0) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x9C) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98) = 0;

    dst = (u8 *) &g_levelTransitionParams;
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

    {
        u8 *rankOut;
        s32 *timeOut;

        count = 0;
        for (j = 0; j < (s32) ctx[0xD]; j++) {
            u8 finisherPlayerIndex = ctx[0x10 + j];
            PlayerRecord *player = (PlayerRecord *) (ctx + (s32) finisherPlayerIndex * 0xA0);

            ((u8 *) &g_levelTransitionParams)[0xA8 + count] = player->field0x17;
            *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98 + count * 4) = player->field0x7C;
            count += 1;
        }

        rankOut = (u8 *) &g_levelTransitionParams + count;
        timeOut = (s32 *) ((u8 *) &g_levelTransitionParams + count * 4);
        for (; count < (s32) ctx[0xC]; count++) {
            /* Real disasm quirk, kept faithful (same idiom
             * game/LevelStateExit.c's own equivalent loop documents): this
             * inner loop re-reads PlayerRecord[0]'s own +0x16/+0x17/+0x7C
             * on every retry rather than advancing to the next player. */
            PlayerRecord *player0 = (PlayerRecord *) ctx;
            s32 remaining;

            for (remaining = ctx[0xC]; remaining > 0; remaining--) {
                if (player0->field0x16 == 0) {
                    rankOut[0xA8] = player0->field0x17;
                    *(s32 *) ((u8 *) timeOut + 0x98) = player0->field0x7C;
                    break;
                }
            }
            rankOut += 1;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    }

    ForwardToMaybeSetDebugFlagByte0x4();
    MaybeConditionalHeapFree2(*(ScaleRecord **) (ctx + 0x85F4));
    fn_8006D49C(ctx + 0x808);

    if (*(void **) (ctx + 0x7B0) != NULL) {
        GameHeapFree(*(void **) (ctx + 0x7B0));
    }
    if (*(void **) (ctx + 0x480) != NULL) {
        FreeIndexedElementArray(*(void **) (ctx + 0x480));
    }
    if (*(void **) (ctx + 0x378) != NULL) {
        FreeIndexedElementArray(*(void **) (ctx + 0x378));
    }

    fn_800101E4(ctx);

    fn_8013FC1C(g_padRumbleChannels);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    MaybeReleaseObjectPoolNodes(g_scene, ctx + 0x1164);
    MaybeResetScene(g_scene);

    for (j = 7; j >= 4; j--) {
        StopAmbientTrack(j);
    }

    GameHeapFree(ctx);
    g_levelData = NULL;
    g_textClearColor = 0;
}

extern u8 lbl_8016E728[0x14]; /* character -> g_sfxBanks voice bank index */
extern u8 g_levelTable[40 * 0x2C]; /* the SAME 40-entry course table game/NewGameSetup.c reads (stride 0x2C) */
extern u8 lbl_8029BD80; /* NewGameSetup.c's own multi-tick counter, -1 = idle */
extern const f32 lbl_8029E9F8; /* matches game/LevelState.c's own lbl_8029C8C8 */
extern f32 lbl_8029C158; /* running elapsed-time accumulator, see game/LevelStateUpdateAttractMode.c's own use */

/**
 * @note Address: 0x80098018
 * @note Size: 0x5B4
 * @note Match: 82.81% (fuzzy)
 *
 * Game state 0x10 (GAME_STATE_ATTRACT_MODE)'s `init` - a real sibling of
 * game/LevelState.c's InitLevelState: allocates and zeroes the SAME
 * 0x86B0-byte `g_levelData` blob, copies the same course/mode byte pair
 * out of `g_levelTransitionParams` (`+0x85F0`=course index, `+0x85F1`=
 * mode byte), and sets up the same shared screen-fade overlay
 * (`g_screenFadeOverlay`) via `SetScreenFadeOverlayThresholds`.
 *
 * 3 confirmed real structural differences from Champion's own init:
 *
 * 1) NO DVD-asset-streaming state machine at all: unlike Champion's init
 *    (which sets `ctx[0]` to 8 or 9 and calls `LoadDvdAssetEntry`/
 *    `SetAsyncDvdRead` to stream a new course archive off the disc), this
 *    function leaves `ctx[0]` at its zeroed value (state 0) and instead
 *    calls the SAME shared "populate the 3D scene from a template list"
 *    helper (`fn_800AD458`) that game/PicwickState.c/game/ShopState.c's
 *    own UI-screen inits already use - passed the SAME per-course
 *    `g_stateAssetTable` entry (`g_stateAssetTable[courseIndex]`) Champion
 *    mode's own DVD-loading table references, but used directly and
 *    synchronously rather than through an async DVD stream + worker
 *    thread. No `LoadDvdAssetEntry`/`SetAsyncDvdRead`/worker-thread-
 *    creation call anywhere in this function.
 *
 * 2) The selected course's index feeds a small fixed background-color
 *    palette instead of an asset-table lookup: `fn_800063B4` (real
 *    confirmed 0-arg signature - reads `g_levelData+0x85F0` itself, the
 *    SAME "0x1D->0, 0x1C->4, else (courseIndex-8)/4" special-case mapping
 *    Champion's own init already uses for `lbl_80167518` indexing) picks
 *    a `g_textClearColor` value from 4 fixed RGBA constants (0x1D8832FF/
 *    0x9F9799FF/0x2F4CB9FF/0x00000000) - i.e. this state is keyed to the
 *    SAME 40-course pool Champion mode uses (not a separate "arena" course
 *    list), just picking a themed background tint instead of streaming a
 *    whole new asset archive.
 *
 * 3) Per-player voice banks: for each participating player (bounded by
 *    `g_levelTransitionParams[2]`, the same "player count" field Champion's
 *    own init copies), maps the player's character through
 *    `lbl_8016E728[g_levelTransitionParams[finisherIndex+4]]` to a
 *    `g_sfxBanks` entry and loads it via `LoadAndPlayAmbientTrackFromDvd`
 *    unless `fn_800CCDE4` finds it loaded - not present in Champion's own
 *    init at all. CONFIRMED 2026-09-10: in this state's
 *    only real caller chain (`StartNewGameSetup`, see game/NewGameSetup.c's
 *    own top comment), `g_levelTransitionParams[4]` was never set by a real
 *    character-select screen - it holds a randomly-seeded "starting hole"
 *    value reused as a character index instead, explaining the "random-
 *    looking" attract-mode character the user remembers.
 *
 * Also allocates a "main actor" via `AllocActor(3, 0, -1)` and a handful
 * of Attract-Mode-only per-level fields (a 0x5DC-tick countdown at
 * `ctx+0x2CC`, an initial gauge value at `ctx+0x8600` from `25.0f`,
 * 2 environment "zone" descriptor copies from `g_resolvedCourseHandle.zones`
 * into `ctx+0x2D0..0x2E4`) and populates a per-scene entity list from
 * `g_resolvedCourseHandle`'s own `templates` array (bounded by its own
 * `courseCount` field)
 * via the shared `fn_800ABFE0`/`AllocRenderSlotFromKey` render-slot
 * allocator - real field offsets confirmed via m2c + disasm cross-check,
 * but several sub-struct layouts (the entity-template record, the
 * per-entity spawn-parameter block) are NOT independently confirmed and
 * are kept as raw offset casts rather than guessed struct types.
 *
 * Remaining gap: this compile keeps one more callee-saved register than
 * retail (r23-r31 vs r24-r31) and a 0x10-larger stack frame, shifting
 * register choices throughout; moving the `scene` local to the top
 * of the declarations had no effect.
 */
void MaybeInitLevelStateAttractMode(void) {
    u8 *ctx;
    s32 i;
    Scene *scene;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    /* Cache g_scene into a local, matching retail's own register
     * allocation: ground-truth disasm shows it read ONCE (into r28) right at
     * function entry and reused across MaybeResetScene/fn_800AD458/
     * InitObjectPoolNodes/fn_800ABFE0/the 2 ->0xC field reads below,
     * while the 2 ->0x44 field reads (fn_80134D70's arg) and the
     * FindNearestNodeAndStoreResult call's own 1st arg re-read the raw global fresh - kept as
     * literal g_scene reads at those 3 sites, same shape as the
     * confirmed sibling fix in game/LevelStateStrokePlay.c. */
    scene = g_scene;

    MaybeResetScene(scene);
    lbl_8029C158 = kRoundDataField0x3CZero;
    MaybeSetTaskManagerSlot(0, fn_800B9B10(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);

    ctx[0] = 0;
    ctx[0x85F0] = g_levelTransitionParams.courseIndex;
    ctx[0x85F1] = g_levelTransitionParams.exitReason;

    SetDvdReadMode(1);
    fn_800AD458(scene, &g_stateAssetTable[(s32) g_levelTransitionParams.courseIndex], TRUE, PickAttractModeKinds);
    InitObjectPoolNodes(scene, ctx + 0x1164, 0);

    {
        /* 2 environment "zone" descriptor copies (3 words each) picked by
         * `ctx+0x2CE`/`ctx+0x2CF` from `g_resolvedCourseHandle.zones` - real
         * per-word meaning not confirmed. */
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

    ctx[0xC] = 0;
    {
        u8 *record = (u8 *) &g_levelTransitionParams;

        for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
            fn_80008058(ctx, i, record + 4);
            record += 0x24;
            ctx[0xC] = (u8) (ctx[0xC] + 1);
        }
    }

    /* Optional "already-shuffled" round-data feed from NewGameSetup.c's
     * own multi-tick "start a new game" sequence - only live when this
     * level was entered via that exact flow. */
    if ((s8) lbl_8029BD80 >= 0 && (s8) lbl_8029BD80 < 4) {
        u8 *entry = g_levelTable + lbl_8029C15C[(s8) lbl_8029BD80] * 0x2C;
        void *actorObj = *(void **) (ctx + 0x24);

        if (actorObj != NULL) {
            f32 heightTarget = *(f32 *) &entry[8];
            f32 adjusted;

            *(f32 *) ((u8 *) actorObj + 0x38) = *(f32 *) &entry[4];
            *(f32 *) ((u8 *) actorObj + 0x40) = heightTarget;
            *(f32 *) ((u8 *) actorObj + 0x3C) = kRoundDataField0x3CZero;
            FindNearestNodeAndStoreResult(g_scene->field0x1C, (u8 *) actorObj + 0x38, &adjusted);
            *(f32 *) ((u8 *) actorObj + 0x3C) = adjusted;
        }
    }

    /* Populate this state's own scene-entity list from
     * g_resolvedCourseHandle's own `templates` array (bounded by its own
     * `courseCount` field) via the shared render-slot allocator - real
     * per-entity template/spawn-record field shapes not independently
     * confirmed, kept as raw offset casts. */
    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++) {
        u8 *tmpl = (u8 *) &g_resolvedCourseHandle.templates[i];
        u8 kind = tmpl[0];
        void *obj = fn_800ABFE0(scene, &g_courseEntityModels[kind - 1].msfPath, g_courseEntityModels[kind - 1].name);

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

            *(f32 *) ((u8 *) sub + 0x18) = 1.0f;
            *(s16 *) ((u8 *) sub + 0x78) = (s16) tmpl[0];

            /* BUG FIX (identical to game/LevelStateStrokePlay.c's own fix):
             * this was previously calling fn_801420F8 with a bogus 3-arg m2c
             * guess (`fn_801420F8(spawn, sub, *(s32*)(tmpl+0x14))`) and then
             * memcpy'ing 8 floats straight out of the template record
             * (tmpl+0x18) into obj's own rotation field - reading
             * uninitialized/wrong template bytes instead of a real rotation
             * matrix. fn_801420F8's real, confirmed signature is `void *
             * fn_801420F8(Mtx44 dst, f32 farg0)` (see
             * game/BuildRotationMatrices.h). The real call builds a LOCAL
             * Mtx44 from the per-course carousel angle at tmpl+0x14, then
             * copies its 3x3 upper-left submatrix into obj's own +0x44
             * field - matches the confirmed sibling spawn loop in
             * game/CourseSelectStateInit.c exactly. `sub` is NOT one of
             * fn_801420F8's arguments - the 2 sub-> stores just above are
             * unrelated, separate field writes. */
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

    /* Load each player's character voice bank unless it is already loaded. */
    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        u8 pick = lbl_8016E728[((u8 *) &g_levelTransitionParams)[4 + i]];
        if (fn_800CCDE4(g_sfxBanks[pick].id) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, pick);
        }
    }

    *(s32 *) (ctx + 0x2A0) = fn_80050788();
    /* fn_80050788's real return type/shape is unconfirmed - kept as a
     * plain call here, matching m2c's own reconstruction; not
     * independently decompiled. */

    /* BUG FIX: this call was previously MISSING entirely - ground-truth
     * disasm confirms retail genuinely calls MaybeCreateFadeTask() here
     * (immediately after ctx+0x2A0, storing into ctx+0x2A4), the exact same
     * fade-out-countdown-task registration game/LevelStateStrokePlay.c's own
     * init already does - contradicts this file's own former top-comment
     * claim that StrokePlay's MaybeCreateFadeTask call was "not present in
     * Attract Mode's init at all". */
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

    *(s32 *) (ctx + 0x2CC) = 0x5DC;
    fn_8006D57C(ctx + 0x808);
    *(s32 *) ((u8 *) scene->activeView + 0x2F0) = 1;
    SetupVec3AddPairedSingle(scene->activeView, ctx + 0x18, kRoundDataField0x3CZero,
        1.0f, kRoundDataField0x3CZero);
    *(f32 *) (ctx + 0x8600) = 25.0f;
    fn_80066F10(ctx + 0x10000);
    fn_8006E3AC();
    *(ScaleRecord **) (ctx + 0x85F4) = AllocScaleRecord();

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        fn_80134D70((s32) g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
    }

    colorStart.c = kFadeColorBlackOpaqueAttractMode;
    colorEnd.c = kFadeColorBlackTransparentAttractMode;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, lbl_8029E9F8);

    g_screenFadeOverlay.flags |= 1;
    *(s32 *) (ctx + 0x7C) = 0;

    switch ((s32) fn_800063B4()) {
    case 0:
        g_textClearColor = 0x1D8832FF;
        break;
    case 2:
        g_textClearColor = 0x9F9799FF;
        break;
    case 3:
        g_textClearColor = 0x2F4CB9FF;
        break;
    default:
        g_textClearColor = 0;
        break;
    }

    g_frameTimeNeedsReset = 1;
}

extern u8 lbl_8029BD80;            /* tick counter for this multi-frame setup, -1 = idle */
extern s16 lbl_8029C070;           /* shared "pending state param" - see LogoState.c */
extern s8 lbl_8029C090;            /* shared "pending state param" - see LogoState.c */

/* Real 40-entry course/level table (0x6E0 / 0x2C == 40 exactly), stride
 * 0x2C bytes/entry. Field layout beyond offsets 0,1,2,4,8 (all confirmed
 * via disasm below) is not determined. */
extern u8 g_levelTable[40 * 0x2C];
/* CONFIRMED via direct DOL byte read (.data:0x8016E73C, 28 bytes): {0,0,0,
 * 0,0,0,0,0,0,0,0, 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16, 0} - i.e.
 * indices 0-10 (11 entries) are all 0, indices 11-26 (16 entries) ramp
 * linearly 1..16, and index 27 is 0 again but unreachable (the only
 * reader here does `% 0x1B` = mod 27, so only indices 0-26 are ever hit).
 * Net effect: startHole comes out 0 with 11/27 (~41%) weight and each of
 * 1..16 with 1/27 weight - a real weighted distribution, not a uniform
 * shuffle or a "day of year" table (matching this file's own note that
 * the "day" name was wrong). */
extern u8 lbl_8016E73C[0x1C];   /* 28-entry byte lookup, indexed by MTRandomSmall() % 27 - not actually day-related, see this file's own comment on the "day"-named locals below (kept for now despite the misleading name) */
/* CONFIRMED via direct DOL byte read (.data:0x8016E758, 20 bytes): {0,1,2,
 * 3,3,4,4,5,5,6,6,7,7,8,8,9,9,10, 0,0} - indices 0-2 map identically
 * (0->0,1->1,2->2), then indices 3-16 pair up 2-to-1 (3,3 -> 3; 5,6 -> 4;
 * ...; 15,16 -> 9), and indices 17-19 (0,0, only 18/19 ever unreachable
 * since startHole tops out at 16) are unused padding. A real monotonic
 * many-to-one mapping from startHole to a smaller 0-9 range - genuinely
 * looks like a "starting checkpoint/section index" grouping (later holes
 * pair up into shared sections) but the exact gameplay concept it
 * represents isn't independently confirmed beyond this shape. */
extern u8 lbl_8016E758[0x14];   /* 20-entry byte lookup, indexed by lbl_8016E73C's result */

/**
 * @note Address: 0x800987B8
 * @note Size: 0xD4
 * @note Match: 96.49% (fuzzy)
 *
 * Real Mersenne Twister rejection-sample shuffle: seeds `lbl_8029BD80` to
 * -1 (idle -> about to run `StartNewGameSetup`'s per-tick sequence)
 * and picks 4 DISTINCT random slots in [0,39] into `lbl_8029C15C`, used one
 * per tick as the random course-table index for `StartNewGameSetup`.
 *
 * CORRECTED 2026-09-10: NOT called from a real "Start a game" confirm - per
 * game/MainMenuState.h/game/TitleScreenState.c's own confirmed writeups,
 * PAD_BUTTON_A on "Start a game"/"Delete a saved game" goes to phase 5
 * (save-slot select), never here. This pair is only ever called from
 * `UpdateTitleScreenState`'s own 30-second idle-timeout attract-mode
 * fallback (or repeatedly via the main menu's PAD_BUTTON_B "quick start"
 * shortcut looping back through that same timeout) - see game/
 * TitleScreenState.c's own top comment and include/game/GameState.h's
 * updated `GAME_STATE_ATTRACT_MODE` enum comment for the full traced
 * chain and the user's own 2026-09-10 confirmation that this is Ribbit
 * King's real attract-mode demo.
 *
 * The real index formula below, `(seed % 5) * 8 + slot` (seed%5 in
 * [0,4], slot in [0,7] via rejection sampling of `MTRandom() & 7`), is
 * CONFIRMED ground truth that the game has EXACTLY 5 worlds of 8 courses
 * each (5*8 = 40, matching `g_levelTable`'s own real 40-entry/0x2C-stride
 * size exactly) - not 4 worlds as the DVD-asset-filename table alone
 * suggests (game/sweep_data/sweep_data_80167448.c's `green/fire/city/
 * space1..4.db` groups). The 5th world is "Planet Frosticle" (an ice/
 * snow planet) - see game/sweep_data/sweep_data_801696EC.c's own
 * `lbl_80169704`/`80169718`/etc. doc comment for the real localized
 * per-world name+description table (5 entries per language, one per
 * world here, not per individual course).
 *
 * CORRECTED 2026-09-10 (ground-truth disasm cross-check, was 384 bytes vs
 * retail's real 212 - a near-2x bloat, not just a cosmetic gap): 3 real
 * bugs fixed. (1) `(seed % 5) * 8` is loop-INVARIANT (`seed` never
 * changes across the 4 rejection-sample iterations) but was written
 * inline inside the loop body, so it got recomputed via the full
 * divide-by-5 reciprocal-multiply sequence on every iteration - hoisted
 * to a `worldOffset` local computed once, matching retail's own `r27`
 * (set once before the loop). (2) the `discard` bit-extraction was a
 * hand-derived (and wrong-shaped) expression splitting `time` into a
 * separate `timeLo`; retail's real disasm (`rotlwi`+`rlwimi`) is a
 * genuine 64-bit rotate of the whole `s64 time` value, masked to 6
 * bits - now written as a literal 64-bit rotate idiom, which MWCC
 * recognizes and compiles back to the same rotrwi/rlwimi pair. (3) the
 * `used[0x28]` zero-init was a hand-written byte loop; retail's real
 * call is `memset(used, 0, 0x28)`.
 *
 * CORRECTED 2026-09-27: the rotate above was still wrong-directioned -
 * retail's own `rotrwi rHi, rHi, 5` + `rlwimi ..., 27, 0, 4` is a
 * rotate RIGHT by 5, not the previously-written rotate LEFT by 0x1B
 * (27) - mathematically a rotate-left-by-59, not the same operation.
 * Fixed to `(time >> 5) | (time << 59)`; raw_bytes_match confirmed the
 * rotate instruction pair now matches exactly (was a genuine, silently
 * wrong runtime-behavior bug, not just a cosmetic gap - this reseeds
 * MTRandom by discarding a `time`-derived count of draws, so the wrong
 * rotate would desync the whole subsequent random sequence from
 * retail). Remaining 13/53-insn residual is a register-naming tie plus
 * one extra `li r0,0x3f`-vs-`andi.` instruction-form choice for the
 * final 6-bit mask - tried a named/volatile mask local, no effect; not
 * chased further this pass. */
void SeedNewGameRandomOrder(void) {
    u16 seed;
    s64 time;
    s32 discard;
    u8 used[0x28];
    s32 i;
    s32 slot;
    s32 worldOffset;

    seed = MTRandom();
    worldOffset = ((u32) seed % 5) * 8;

    time = OSGetTime();
    discard = (s32) (((u64) time >> 5) | ((u64) time << (64 - 5))) & 0x3F;
    for (; discard != 0; discard--) {
        MTRandom();
    }

    lbl_8029BD80 = -1;
    memset(used, 0, 0x28);

    for (i = 0; i < 4; i++) {
        slot = MTRandom() & 7;
        if (used[slot] != 0) {
            i--;
        } else {
            used[slot] = 1;
            lbl_8029C15C[i] = (u16) (worldOffset + slot);
        }
    }
}

/**
 * @note Address: 0x800985CC
 * @note Size: 0x1EC
 * @note Match: 81.29% (fuzzy)
 *
 * Real multi-tick "start a new game" setup, ticked once per frame via
 * `lbl_8029BD80` (see game/HubTransition.c's own comment): the FIRST tick
 * (lbl_8029BD80 going from -1 to 0) picks the first pre-shuffled random
 * course-table entry, fills g_levelTransitionParams (player count HARDCODED
 * to 1, course index, a random "starting hole" derived from `MTRandomSmall`
 * (this file's earlier comment calling it a "day of year" source was
 * wrong - it's just the same shared MT19937 RNG, see game/MTRandom.c)),
 * and transitions to state 1 (the router in
 * game/LogoState.c) via g_nextGameStateIndex/g_gameStateFlags. The next 3
 * ticks instead apply a picked entry's fields into g_levelData's own
 * per-round sub-object (already-loaded level state, not a transition).
 * Returns 0 once all 4 ticks are done (nothing left to do), 1 otherwise.
 *
 * ATTRACT MODE MECHANISM (2026-09-10): this is the exclusive entry point
 * for `GAME_STATE_ATTRACT_MODE` (see include/game/GameState.h's own
 * updated enum comment) - only ever called from `UpdateTitleScreenState`'s
 * 30-second idle timeout or the main menu's PAD_BUTTON_B shortcut, never
 * from a real "Start a game" confirm. 2 of its own field writes below
 * directly explain 2 user-reported attract-mode symptoms that looked
 * mysterious from gameplay alone:
 *   - `g_levelTransitionParams[4] = startHole` is a genuine "starting
 *     hole" field for Champion's own flow, but `MaybeInitLevelStateAttractMode`
 *     (game/LevelStateAttractMode.c) re-reads this SAME byte as a
 *     per-player costume/character lookup index instead (there is no real
 *     character-select step anywhere in this auto-start chain) - so the
 *     "randomized" attract-mode character the user remembers is just this
 *     reused, randomly-seeded starting-hole byte, not a deliberate demo
 *     character picker.
 *   - `g_levelTransitionParams[0x96] = 1` was originally documented (WRONGLY -
 *     see CORRECTED note below) as a byte store. It is actually a plain
 *     `u16` assignment, matching every other site's own convention.
 *
 * CORRECTED 2026-09-10 (ground-truth disasm cross-check of
 * `build/GKREB2/obj/game/NewGameSetup.o`, not a guess): retail's real
 * instruction at this site is `sth r8, 0x96(r7)` with `r8 = 1` - a
 * HALFWORD store, not a byte store. The earlier "distinct flag bit 0x100,
 * plausibly an auto-started/demo marker" theory was flatly wrong - this is
 * the exact same big-endian `u16` flags word every other site (game/
 * CharacterSelectState.c, game/ForwardLevelTransitionFlagBits.c) already
 * treats offset 0x96 as, just written as a plain `= 1` assignment here
 * instead of those sites' own `|=`. Fixed to `g_levelTransitionParams.flags = 1;`
 * Also found and fixed while re-deriving this function from scratch: the
 * "clear g_levelTransitionParams[4..0x94)" step is a real `bl memset`
 * call in retail (`memset(&g_levelTransitionParams[4], 0, 0x90)`), not a
 * hand-written byte loop; and the function's real branch layout checks
 * `tick != 0` FIRST (the per-round `roundData` update is retail's
 * fall-through/primary path, with the one-time `tick == 0` setup placed
 * out-of-line after it) - the opposite order from this function's
 * previous `if (tick == 0) {...} else-shaped` source, which was
 * logically correct but compiled to a structurally different branch
 * layout. */
s32 StartNewGameSetup(void) {

    u8 tick;
    u8 *entry;
    void *roundData;

    if ((s8) lbl_8029BD80 + 1 >= 4) {
        return 0;
    }
    tick = lbl_8029BD80 + 1;
    lbl_8029BD80 = tick;

    if (tick != 0) {
        void *levelData = g_levelData;

        if ((s8) tick >= 0) {
            if ((s8) tick < 4) {
                entry = &g_levelTable[lbl_8029C15C[tick] * 0x2C];
            } else {
                entry = NULL;
            }
        } else {
            entry = NULL;
        }
        if (entry != NULL) {
            roundData = M2C_FIELD(levelData, void **, 0x24);
            if (roundData != NULL) {
                f32 heightTarget;

                M2C_FIELD(roundData, f32 *, 0x38) = *(f32 *) &entry[4];
                heightTarget = *(f32 *) &entry[8];
                M2C_FIELD(roundData, f32 *, 0x40) = heightTarget;
                M2C_FIELD(roundData, f32 *, 0x3C) = kRoundDataField0x3CZero;
                {
                    f32 adjusted;
                    FindNearestNodeAndStoreResult(g_scene->field0x1C, (u8 *) roundData + 0x38, &adjusted);
                    M2C_FIELD(roundData, f32 *, 0x3C) = adjusted;
                }
            }
        }
    } else {
        u8 startHole;
        u8 startHoleIndex;
        u32 randomValue;

        entry = &g_levelTable[lbl_8029C15C[0] * 0x2C];

        g_levelTransitionParams.flags = 1;
        g_levelTransitionParams.mode1 = entry[1];
        g_levelTransitionParams.mode0 = entry[2];
        g_levelTransitionParams.playerCount = 1;
        memset(g_levelTransitionParams.players, 0, sizeof(g_levelTransitionParams.players));

        randomValue = MTRandomSmall();
        startHoleIndex = (u8) (randomValue % 0x1B);
        startHole = lbl_8016E73C[startHoleIndex];

        g_levelTransitionParams.players[0].field8 = -1;
        g_levelTransitionParams.players[0].unk1 = 0;
        g_levelTransitionParams.players[0].unk9 = 0;
        g_levelTransitionParams.players[0].id = startHole;
        g_levelTransitionParams.players[0].field2 = lbl_8016E758[startHole];
        g_levelTransitionParams.players[0].score = 0;
        g_levelTransitionParams.rank[3] = -1;
        g_levelTransitionParams.rank[2] = -1;
        g_levelTransitionParams.rank[1] = -1;
        g_levelTransitionParams.rank[0] = -1;
        g_levelTransitionParams.exitReason = 6;
        lbl_8029C070 = (s16) entry[0];
        g_levelTransitionParams.courseIndex = entry[0];
        lbl_8029C090 = 1;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_LOGO;
    }
    return 1;
}
