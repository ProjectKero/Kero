#include <dolphin/types.h>
#include "game/ThrowSpeedScales.h"
#include "game/OpStoreEventStateByte.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/PsVec.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/BuildRotationMatrices.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetupAimTrailMarker.h"
#include "game/SharedConstants.h"
#include "game/UpdateStrokePlayTransitionPhase.h"
#include "game/ActivateSceneView.h"
#include "game/SceneCamera.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/CopySceneSlotView.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/UnitAxes.h"
#include "game/UpdateStrokePlayCameraPhase.h"
#include "game/TextLinePair.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/WidgetRecord.h"
#include "game/AllocWidgetRecord.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/PadTriggerPopup.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetWidgetRecordPivot.h"
#include "game/SetWidgetRecordPosition.h"
#include "game/GetLanguage.h"
#include "game/UpdateStrokePlayDialogPhase.h"
#include "game/LevelTransitionParams.h"
#include "game/MTRandom.h"
#include "game/PickStrokePlayKinds.h"
#include "game/AlignedMtx44.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/FloatEpsilon.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/PlayUISound.h"
#include "game/RotatePoint.h"
#include "game/MotionSweep.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"
#include "game/fn_800BD6A8.h"
#include "game/StartArcChaseCamera.h"
#include "game/ApplyStrokePlayAimInput.h"
#include "game/BuildLookAtMtx44.h"
#include "game/SetActorRotFromMtxColumns.h"
#include "game/TurnPlayerTowardTarget.h"
#include "game/AdvanceStrokePlayTurn.h"

#pragma inline_max_size(10000)
#pragma inline_max_total_size(100000)
#include "doom/z_zone.h"
#include "game/AddPlayerSlotCounterDelta.h"
#include "game/AimReactionTable.h"
#include "game/DispatchStrokePlayAimReaction.h"
#include "game/FireActorMovementEvent.h"
#include "game/GetReflectionAngle.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/IsModelAnimPastMarker.h"
#include "game/IsScaleRecordFinished.h"
#include "game/ResolvedCourseHandle.h"
#include "game/ScaleRecord.h"
#include "game/SetActorExtraDataFields0x114And0x7E.h"
#include "game/SetSlotModeFlag.h"
#include "game/SetTargetIdAndFlag.h"
#include "game/StartActorEvent.h"
#include "game/StartRandomLob.h"
#include "game/StartSceneViewFollow.h"
#include "game/StartSceneViewRebound.h"
#include "game/StartWalkerSweep.h"
#include "game/StartWalkerSweepUnscaled.h"
#include "game/fn_8001149C.h"
#include "game/RewindActorSnapshot.h"
#include "game/fn_8004F678.h"
#include "game/fn_800BCBF8.h"
#include "game/StartSceneViewReactionShot.h"

/* Sets how every part of the active player's frog (rec+4, +8, +0xC) reacts. */
#define SET_FROG_REACTION(rec, kind)                                                   \
    do {                                                                               \
        SetActorReactionKindAndSwitchAnim(*(s32 *) ((rec) + 4), (kind));               \
        if (*(Actor **) ((rec) + 8) != NULL) {                                         \
            SetActorReactionKindAndSwitchAnim(*(s32 *) ((rec) + 8), (kind));           \
        }                                                                              \
        if (*(Actor **) ((rec) + 0xC) != NULL) {                                       \
            SetActorReactionKindAndSwitchAnim(*(s32 *) ((rec) + 0xC), (kind));         \
        }                                                                              \
    } while (0)
#include "game/IndexedElementArray.h"
#include "game/InitAspectRatioStructAndPlaySound.h"
#include "game/MTRandomFloat.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/sweep/fn_80010130.h"
#include "game/UpdateStrokePlayPowerPhase.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/SettleYOnGround.h"
#include "game/StartThrowResultScreen.h"
#include "game/AimTurnHelpers.h"
#include "game/GetSkyDomePosition.h"
#include "game/RenderSlotAnim.h"
#include "game/SetupStrokePlayAimTurnState.h"


#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include <stdlib.h>
#include "game/AdvanceThrowResultOutcome.h"
#include "game/CalcProjectileRange.h"
#include "game/FastSqrt.h"
#include "game/GetTextureCacheSlot.h"
#include "game/OctreeCollision.h"
#include "game/PickNextUnfinishedPlayer.h"
#include "game/SceneViewHelpers.h"
#include "game/SetScaleRecordType.h"
#include "game/SetupStrokePlayTurnState.h"
#include "game/ShapeRecord.h"
#include "game/DrawItemListSetup.h"
#include "game/SinCosPoly.h"
#include "game/SteerActorWithStick.h"
#include "game/FindProjectileGroundHits.h"
#include "game/UpdateSuddenDeathThrowResult.h"
#include "game/AutoAdvanceStrokePlayThrowResult.h"
#include "main.h"
#include "game/ModelAsset.h"
#include "game/SfxBank.h"
#include "game/StateAssetTable.h"
#include "game/MainLoop.h"
#include "game/DvdReadMode.h"
#include "game/ForwardVoidCallToGetDebugStateFlagByte.h"
#include <dolphin/pad.h>
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/AccumulateOptionalFloat.h"
#include "game/FloatSplitUtil.h"
#include "game/DismissLevelMessageOnStart.h"
#include "game/TickChampionSceneFrame.h"
#include "game/TickChannelApproachValues.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/CallPerEligiblePlayerSlot.h"
#include "game/AdvanceRumbleWaveforms.h"
#include "game/DriveRumbleMotor.h"
#include "game/UpdateRotatingTexMatrix.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/DrawPlayerParticleItems.h"
#include "game/DrawLevelSlotHighlights.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/DrawChampionTrailMarkerDecal.h"
#include "game/DrawChampionAimRibbon.h"
#include "game/DrawCameraTargetBillboard.h"
#include "game/DrawChampionOverlay.h"
#include "game/DrawLevelTickQuad.h"
#include "game/fn_8006DEA4.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/fn_8006E1CC.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/StrokePlayHud.h"
#include "game/FadeColors.h"
#include "game/ConditionalHeapFree2.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/ResetScene.h"
#include "game/FreeLevelTextureSets.h"
#include "game/CopyPlayerCustomization.h"
#include "game/ReleasePlayerParticleItems.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/StepPadRumbleChannels.h"
#include "game/StopAmbientTrack.h"
#include "game/game.h"
#include "game/InitObjectPoolNodes.h"
#include "game/AllocActor.h"
#include "game/LoadStateScene.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ResourceSlotTable.h"
#include "game/WorkerThread.h"
#include "game/AllocScaleRecord.h"
#include "game/CreateFadeTask.h"
#include "game/SpawnSceneModel.h"
#include "game/TurnSlot7ToRandomHeading.h"
#include "game/SpawnLevelPlayer.h"
#include "game/LoadLevelTextureSets.h"
#include "game/SpawnSparkleNode.h"
#include "game/ClearConfigStateHead.h"
#include "game/InitThrowResultScreen.h"
#include "game/ClearLevelTickBlob.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/WriteS16RecordFields.h"
#include "game/Color4f.h"
#include "game/UpdateActorEventRecords.h"
#include "game/UpdateSlotModeIntegrator.h"
#include "game/GetActiveWidgetRecordMask.h"
#include "game/NopCluster_8000B678.h"
#include "game/fn_80094AD0.h"





/* stroke play's own copies of the aim constants */












/* Not yet decompiled sibling function living in this same auto blob
 * (0x800907C0, between game/TryClaimFlaggedSlot.c and this file's own
 * address range) - real 4-arg (ctx, actor, buf, dt) call shape confirmed
 * via both of this function's own call sites. */


/* Shared per-throw aim/resolve micro-state byte, see
 * game/StateByte8029C142Cluster.c - independent of `ctx[0]`, the outer
 * per-frame `lbl_8016E4BC`-table dispatch selector read by
 * UpdateLevelStateStrokePlay. */


extern u8 lbl_8029C155;  /* rotating sub-index (0-3) selecting the case 4/10/11/12/13/18 angle/kind variant */



















extern u8 lbl_8029C148; /* a 2nd, unrelated gate byte selecting the g_strokePlayRamp ramp direction below */










/* Attract Mode's own 10-entry per-state dispatch (game/
 * LevelStateUpdateAttractMode.c's `LevelSubStateFnSD`) is a SEPARATE,
 * smaller table (`lbl_8016E77C`) sharing the SAME generic "claim a lily-pad
 * target, aim, resolve the throw's score/combo, show a caption+SFX pair"
 * mini state machine family as THIS table (`lbl_8016E4BC`) - see that
 * file's own top comment for the ground-truth-disasm-confirmed per-slot
 * writeup (slot 8 = `TryClaimFlaggedSlot`/`TryClaimFlaggedSlot2`,
 * slot 7/9 = per-throw score/combo resolve and land-wait, etc). StrokePlay's
 * own update dispatches through THIS table directly (ctx[0] indexes
 * `lbl_8016E4BC[ctx[0]]`, ALWAYS called with the SAME 3-arg
 * `(ctx, activePad, dt)` shape - confirmed via ground-truth disasm across
 * all 3 branches below, including the `GetActiveWidgetRecordMask()!=0` one,
 * which m2c's own raw output mis-renders as a different 4/5-arg call by
 * confusing the table-address computation for an extra argument register)
 * - NOT through its own separate table the way Attract Mode is, and NOT
 * through Champion's own `g_championStateHandlers` table either (game/
 * LevelStateUpdate.c). This is the SAME generic per-throw gameplay tick
 * used broadly across the game's frog-throwing minigame content - real
 * hole/stroke win-condition tracking, if it exists at all, is NOT inside
 * these 10 entries (same conclusion already reached for Attract Mode's own
 * table - see that file's top comment for the full per-slot ground truth). */
typedef s32 (*LevelSubStateFn)(void *ctx, PadSlot *pad, f32 dt);



u8 lbl_8016E4A8[20] = {
    0x08, 0x09, 0x13, 0x0A, 0x0A, 0x0B, 0x0B, 0x0E,
    0x0E, 0x0C, 0x0D, 0x10, 0x10, 0x11, 0x11, 0x0F,
    0x0F, 0x12, 0x16, 0x17,
};

u8 lbl_8016E4BC[40] = {
    0x80, 0x09, 0x2E, 0xF0, 0x80, 0x09, 0x20, 0x00,
    0x80, 0x09, 0x1E, 0x3C, 0x80, 0x09, 0x14, 0x60,
    0x80, 0x09, 0x10, 0x80, 0x80, 0x09, 0x04, 0x20,
    0x80, 0x09, 0x01, 0xFC, 0x80, 0x09, 0x3C, 0x88,
    0x80, 0x09, 0x01, 0xD0, 0x80, 0x08, 0xFE, 0x64,
};

/* u8[4][3]: row/column shape RECOVERED via a fresh full-.text accessor
 * search on top of the existing ResolveRelOffsetEntry finding below -
 * UpdateStrokePlayTransitionPhase materializes this object's address into r4
 * (0x8008ffd8-0x8008ffe0), computes `mulli r5,r0,3` (a real 3-byte ROW
 * stride, from a "row" byte field at struct offset 0x2ce) to get
 * `r4 = base + row*3`, then `lbzx r0,r4,r0` reads the byte at
 * `row_base + col` (col from a second byte field at offset 0x2cf) - 0xC/3
 * = 4 rows exactly. That looked-up byte is then shifted left 2 and used to
 * index yet another table before being forwarded into
 * game/ResolveRelOffsetEntry.c's `ResolveRelOffsetEntry(s32 a, s32 b)` -
 * this project's confirmed real relative-offset-table resolver (see
 * kero_resolvereloffsetentry memory), consistent with the pre-existing
 * finding here. lbl_8016E7A4 later in this file is the SAME code shape
 * (shared cluster, different kind's own row contents). */
u8 lbl_8016E4E4[4][3] = {
    { 0x00, 0x00, 0x01 },
    { 0x02, 0x00, 0x03 },
    { 0x04, 0x05, 0x00 },
    { 0x00, 0x00, 0x00 },
};

u8 lbl_8016E4F0[32] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xFF,
    0xFF, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF,
    0xFA, 0x66, 0x40, 0xFF, 0x80, 0xE6, 0xF5, 0xFF,
    0xF0, 0xF0, 0x80, 0xFF, 0xE8, 0x80, 0xF0, 0xFF,
};

/**
 * @note Address: 0x800943F0
 * @note Size: 0x1CC
 * @note Match: 96.20% (fuzzy)
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `exit` - confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800901FC_text.s,
 * 0x800943F0-0x800945BC). Copies each player's final position/rotation
 * (`+0xA4/+0xA8/+0xAC/+0xAE/+0xB0`, the SAME past-stride fields
 * game/GameState.h's own `PlayerRecord` comment flags) into
 * `g_levelTransitionParams`, tears the level down, and clears
 * `g_levelData` - same teardown sequence (`ForwardToSetDebugFlagByte0x4`,
 * `ConditionalHeapFree2`, `CopyPlayerCustomization`, the 3 conditional frees,
 * `FreeLevelTextureSets`, `StepPadRumbleChannels`, `ReleaseObjectPoolNodes`,
 * `ResetScene`, the ambient-channel-7..4 sweep, `Z_Free`)
 * as Champion's own `ExitLevelState` and Attract Mode's own
 * `ExitLevelStateAttractMode`.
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

    ResetLevelExitState();
    ReleasePlayerParticleItems((u8 *) g_levelData, (s32) g_scene);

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
            s32 k;

            for (k = 0; k < (s32) ctx[0xC]; k++) {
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

    ForwardToSetDebugFlagByte0x4();
    ConditionalHeapFree2(*(ScaleRecord **) (ctx + 0x85F4));
    CopyPlayerCustomization(ctx + 0x808);

    if (*(void **) (ctx + 0x7B0) != NULL) {
        Z_Free(*(void **) (ctx + 0x7B0));
    }
    if (*(void **) (ctx + 0x480) != NULL) {
        FreeIndexedElementArray(*(void **) (ctx + 0x480));
    }
    if (*(void **) (ctx + 0x378) != NULL) {
        FreeIndexedElementArray(*(void **) (ctx + 0x378));
    }

    FreeLevelTextureSets(ctx);

    StepPadRumbleChannels(g_padRumbleChannels);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ReleaseObjectPoolNodes(g_scene, ctx + 0x1164);
    ResetScene(g_scene);

    for (j = 7; j >= 4; j--) {
        StopAmbientTrack(j);
    }

    Z_Free(ctx);
    g_levelData = NULL;
}



extern u8 lbl_8029C141;

/**
 * @note Address: 0x8008FE64
 * @note Size: 0x36C
 *
 * `lbl_8016E4BC[9]`, stroke play's twin of attract mode's
 * UpdateAttractModeTransitionPhase: sets the background tint for the
 * course's planet, aims the camera at the landed throw, waits, then plays
 * the camera curve picked by the course's kind/sub-kind (lbl_8016E4E4)
 * before handing control back. Any player holding a button in 0xF00
 * skips straight to the end.
 *
 * NonMatching: one instruction. The scaled timer multiplies as
 * `timer * const` in ours (`fmuls f31, f1, f0`) and `const * timer` in
 * retail; writing it the other way moves the loads instead.
 */
s32 UpdateStrokePlayTransitionPhase(void *ctx_, f32 dt) {
    void *actor = g_scene->activeView;
    u32 mask = 0;
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    s32 count = lv->playerCount;
    u8 *player = ctx;

    for (; count > 0; count--) {
        s8 slot = *(s8 *) (player + 0x91);
        if (slot != -1) {
            mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->held;
        }
        player += 0xA0;
    }

    switch (lv->phaseFrames) {
    case 0: {
        Vec dir;

        switch (GetCoursePlanetIndex()) {
        case 0:
            g_textClearColor = 0x1D8832FF;
            break;
        case 2:
            g_textClearColor = 0x9F9799FF;
            break;
        case 3:
            g_textClearColor = 0x2F4CB9FF;
            break;
        }
        *(u8 *) ((u8 *) actor + 0x2F0) = 0;
        SubVec(&dir, (Vec *) (ctx + 0x2DC), (Vec *) (ctx + 0x2D0));
        SetupAimTrailMarker(actor, ctx + 0x2D0, &dir, 25.0f);
        ctx[0x778] = 0xA;
        lv->phaseFrames = 1;
        break;
    }

    case 1:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) > 2.0f) {
            void **table = *(void ***) (ctx + 0x85F8);

            if (table != NULL) {
                void *entry = table[lbl_8016E4E4[ctx[0x2CE]][ctx[0x2CF]]];

                *(s32 **) (ctx + 0x85FC) = (s32 *) ResolveRelOffsetEntry(g_scene->eventRecords, (s32) entry);
                lv->phaseFrames = 2;
            } else {
                lv->phaseFrames = 3;
            }
            *(f32 *) (ctx + 0x70C) = 0.0f;
        }
        if (mask & 0xF00) {
            lv->phaseFrames = 4;
        }
        break;

    case 2: {
        s32 *table;
        CurveChannel channel;
        f32 out[6];
        Mtx44 mtx;
        f32 scaledTimer;

        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        scaledTimer = *(f32 *) (ctx + 0x70C) * 30.0f;
        table = *(s32 **) (ctx + 0x85FC);

        /* table: a word count (11 words per key), then the keys */
        channel.keyCount = (u32) (s16) *table / 11;
        channel.keys = (CurveKey *) (table + 1);
        channel.lastFrame = channel.keys[channel.keyCount - 1].frame;

        EvaluateCurveChannel(&channel, 6, out, scaledTimer);

        *(f32 *) ((u8 *) actor + 0x0) = out[0];
        *(f32 *) ((u8 *) actor + 0x4) = out[1];
        *(f32 *) ((u8 *) actor + 0x8) = out[2];

        RotZXYToMtx44(mtx, out[3], out[4], out[5]);

        *(Vec *) ((u8 *) actor + 0xC) = *(Vec *) mtx[0];
        *(Vec *) ((u8 *) actor + 0x18) = *(Vec *) mtx[1];
        *(Vec *) ((u8 *) actor + 0x24) = *(Vec *) mtx[2];

        if ((s32) scaledTimer > channel.lastFrame) {
            *(f32 *) (ctx + 0x70C) = 0.0f;
            lv->phaseFrames = 3;
        }
        if (mask & 0xF00) {
            lv->phaseFrames = 4;
        }
        break;
    }

    case 3:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= 10.0f || (mask & 0xF00)) {
            lv->phaseFrames = 4;
        }
        break;

    case 4:
        ctx[0x778] = 6;
        *(f32 *) (ctx + 0x8604) = 0.0f;
        return 0;
    }

    return -1;
}

/**
 * @note Address: 0x800901D0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * One-shot "claim" helper: if the byte flag at +2 is still 0, sets it to 1,
 * clears the byte at +0xE, and returns 0xA (claimed); otherwise returns -1
 * (already claimed).
 */
s32 TryClaimFlaggedSlot(void *ctx) {
    u8 *slot = (u8 *) ctx;

    if (slot[2] == 0) {
        slot[2] = 1;
        slot[0xE] = 0;
        return 0xA;
    }
    return -1;
}

/**
 * @note Address: 0x800901FC
 * @note Size: 0x224
 *
 * `lbl_8016E4BC[6]`, a stroke play phase that frames the active player with
 * a scene view camera: the same code as attract mode's UpdateAttractModeCameraPhase. State 0
 * claims scene view 1, takes the active player's actors off their parents
 * (SetActorReactionKindAndSwitchAnim on each non-NULL one), points the view
 * at the player from the side of `g_actorTable[6]` and moves on to state 2,
 * picking the phase code at `ctx+0x778` by whether round data byte 0xF has
 * reached byte 0xC. State 1 waits for the player's actor to reach its state
 * 8. States 2 and 3 only run the clock at `ctx+0x77C`. Always returns -1.
 */
s32 UpdateStrokePlayCameraPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    void *scene = g_scene;
    u8 state = lv->phaseFrames;

    switch (state) {
    case 0: {
        SceneView *obj;
        Actor *target;

        lv->flags |= 0x10000000 | 0x800;
        lbl_8029C154 = 1;
        CopySceneSlotView(scene, 1, 0);
        obj = ActivateSceneView(scene, 1);
        target = g_actorTable[6];

        if (target != NULL) {
            u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
            Actor *owner = *(Actor **) (rec + 0x10);
            Actor *partner = *(Actor **) (rec + 0x14);
            Vec delta;

            (*(Actor **) (rec + 4))->flags |= 0x20000000 | 0x40;
            partner->flags |= 0x20000000 | 0x40;
            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 4), 0);
            if (*(Actor **) (rec + 8) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 8), 0);
            }
            if (*(Actor **) (rec + 0xC) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 0xC), 0);
            }

            ComputeNormalizedXZDelta(&delta, &owner->pos, &target->pos);
            ScaleAddVec((Vec *) obj, &delta, 4.0f, &target->pos);
            *(f32 *) ((u8 *) obj + 4) = *(f32 *) ((u8 *) obj + 4) + 1.0f;
            SetupVec3AddPairedSingle(obj, target, 0.0f, 0.5f, 0.0f);
            *(u8 *) ((u8 *) obj + 0x2F0) = 4;
            SetSceneCameraLookAt(&obj->camera, &obj->camera.eye, &obj->lookTarget, &g_unitAxes[1]);
        }

        lv->phaseFrames = 2;
        if (ctx[0xF] >= lv->playerCount) {
            ctx[0x778] = 1;
        } else {
            ctx[0x778] = 2;
        }
        *(f32 *) (ctx + 0x77C) = 0.5f;
        break;
    }
    case 1: {
        Actor *frog = lv->players[lv->activePlayer].field0x24;

        if (((u8 *) frog->extraData)[0x7A] == 8) {
            lv->phaseFrames = state + 1;
            ctx[0x778] = 1;
            *(f32 *) (ctx + 0x77C) = 0.0f;
        }
        break;
    }
    case 2:
    case 3:
        *(f32 *) (ctx + 0x77C) = *(f32 *) (ctx + 0x77C) + dt;
        break;
    case 4:
        break;
    }

    return -1;
}

/**
 * @note Address: 0x80090420
 * @note Size: 0x1A0
 *
 * Stroke play's "Quit?" dialog phase: the same code as attract mode's
 * UpdateAttractModeDialogPhase (game/AttractMode.c) with stroke play's own
 * prompt text and constants, and confirming quit goes to the world hub
 * rather than the front end. On the first call opens the prompt widget
 * and the two-item popup; then, once the popup is answered, tears both
 * down and returns 0 (done), or -1 while it is still open.
 *
 * Retail re-reads `ctx->704`/`ctx->708` at every use; caching them in
 * locals costs an extra callee-saved register.
 */
s32 UpdateStrokePlayDialogPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 language = GetLanguage();

    if (ctx[2] == 0) {
        *(WidgetRecord **) (ctx + 0x704) = AllocWidgetRecord(0, 0, 0x1E, 4);
        SetWidgetRecordPivot(*(WidgetRecord **) (ctx + 0x704), 0.5f, 0.1f);
        SetWidgetRecordPosition(*(WidgetRecord **) (ctx + 0x704), 0x140, 0x140);
        SetWidgetRecordText(*(WidgetRecord **) (ctx + 0x704), lbl_8014C800);

        *(PadTriggerPopupRecord **) (ctx + 0x708) = AllocPadTriggerPopupRecord();

        if (*(PadTriggerPopupRecord **) (ctx + 0x708) != NULL) {
            AddPadTriggerPopupItem(*(PadTriggerPopupRecord **) (ctx + 0x708), 0, lbl_80169FF8[language].line1, 8);
            AddPadTriggerPopupItem(*(PadTriggerPopupRecord **) (ctx + 0x708), 1, lbl_80169FF8[language].line0, 0);
        }

        SetPadTriggerPopupPos(*(PadTriggerPopupRecord **) (ctx + 0x708), 0xC4, 0xCC, 1);
        SetPadTriggerPopupSlidePos(*(PadTriggerPopupRecord **) (ctx + 0x708), -0xC8, 0x14, 1);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);

        (*(PadTriggerPopupRecord **) (ctx + 0x708))->flags |= 5;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    {
        s32 result;

        if (GetPadTriggerPopupResult(*(PadTriggerPopupRecord **) (ctx + 0x708), &result) != 0) {
            ToggleRecordFlagAndTeardown(*(WidgetRecord **) (ctx + 0x704));
            *(WidgetRecord **) (ctx + 0x704) = NULL;
            ReleasePadTriggerPopupRecord(*(PadTriggerPopupRecord **) (ctx + 0x708));
            *(PadTriggerPopupRecord **) (ctx + 0x708) = NULL;
            ClearPadSlotFlags(1);

            if (result == 1) {
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            }
            return 0;
        }
    }

    return -1;
}

/**
 * @note Address: 0x800905C0
 * @note Size: 0x200
 *
 * Stroke play's scene-load callback (passed to LoadStateScene by its level
 * state). The same code as attract mode's PickAttractModeKinds
 * (game/AttractMode.c): picks the kind/sub-kind pair at
 * `g_levelData+0x2CE`/`+0x2CF` from the transition params' mode0/mode1
 * when either is set (filling in the other so the two differ), otherwise
 * two distinct random values 0-2. Then sets flags 0x20000040 on render slot
 * 3 + sub-kind and on every slot 0-2 other than the sub-kind's.
 */
void PickStrokePlayKinds(void) {
    u8 *level = (u8 *) g_levelData;
    s32 i;

    if (g_levelTransitionParams.mode1 >= 0 || g_levelTransitionParams.mode0 >= 0) {
        if (g_levelTransitionParams.mode1 >= 0) {
            level[0x2CF] = g_levelTransitionParams.mode1;
        } else {
            level[0x2CF] = (g_levelTransitionParams.mode0 + 1) % 3;
        }
        if (g_levelTransitionParams.mode0 >= 0) {
            level[0x2CE] = g_levelTransitionParams.mode0;
        } else {
            level[0x2CE] = (g_levelTransitionParams.mode1 + 1) % 3;
        }
        if (level[0x2CF] == level[0x2CE]) {
            level[0x2CE] = (level[0x2CF] + 1) % 3;
        }
    } else {
        level[0x2CE] = MTRandomSmall() % 3;
        do {
            level[0x2CF] = MTRandomSmall() % 3;
        } while (level[0x2CE] == level[0x2CF]);
    }

    (g_actorTable[3 + level[0x2CF]])->flags |= 0x20000000 | 0x40;
    for (i = 0; i < 3; i++) {
        if (level[0x2CF] != i) {
            (g_actorTable[i])->flags |= 0x20000000 | 0x40;
        }
    }
}

/**
 * @note Address: 0x800907C0
 * @note Size: 0x8C0
 *
 * Stroke play's per-frame aim input, called by SetupStrokePlayAimTurnState with the
 * player's pad (or a scripted pad record) and the scene view. The active
 * player's control scheme picks the input: the stick (scheme 0: main stick,
 * or the D-pad bits when bit 0x40 is held; scheme 1: C-stick, or its bits
 * with 0x20; scheme 2: main stick) turns the aim and changes the power,
 * ramping up the longer it's held (ctx+0x388); bits 8/4 lower/raise the
 * pitch within -85 to -10 degrees and bits 1/2 change the curve (ctx+0x38C,
 * capped by the player's limit), each with a click sound when first
 * pressed. If anything changed, the new shot is traced on a copy of the
 * shot setup and kept only if the trace succeeds; a turn also re-aims the
 * player's actor, its aim markers and the camera.
 *
 * The same code as Champion mode's ApplyChampionAimInput with stroke play's own
 * constants.
 *
 * NonMatching: a first cut; the control flow and every call follow
 * retail, the scheduling around the stick reads does not yet.
 */
void ApplyStrokePlayAimInput(void *ctx_, SceneView *view, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    f32 pitchDelta = 0.0f;
    f32 turnDelta = pitchDelta;
    f32 powerDelta = turnDelta;
    BOOL changed = FALSE;
    u32 held = pad->held;
    u32 buttons = held & 0xFF0FFFFF;
    Vec stick;
    f32 tilt;

    view->unk2F1 &= ~2;

    switch (((PlayerRecord *) ctx)[ctx[0xE]].controlScheme) {
    case 0:
        if (buttons & 0x40) {
            if (held & 0x100000) {
                buttons |= 8;
            }
            if (held & 0x200000) {
                buttons |= 4;
            }
            if (held & 0x400000) {
                buttons |= 1;
            }
            if (held & 0x800000) {
                buttons |= 2;
            }
            stick.x = 0.0f;
            stick.y = 0.0f;
            stick.z = 0.0f;
        } else {
            stick.x = (f32) pad->prevStickX / 74.0f;
            stick.y = pitchDelta;
            stick.z = (f32) pad->prevStickY / 74.0f;
        }
        break;
    case 1:
        if (buttons & 0x20) {
            if (held & 0x10000) {
                buttons |= 8;
            }
            if (held & 0x20000) {
                buttons |= 4;
            }
            if (held & 0x40000) {
                buttons |= 1;
            }
            if (held & 0x80000) {
                buttons |= 2;
            }
            stick.x = 0.0f;
            stick.y = 0.0f;
            stick.z = 0.0f;
        } else {
            stick.x = (f32) pad->prevSubstickX / 74.0f;
            stick.y = pitchDelta;
            stick.z = (f32) pad->prevSubstickY / 74.0f;
        }
        break;
    case 2:
        stick.x = (f32) pad->prevStickX / 74.0f;
        stick.y = pitchDelta;
        stick.z = (f32) pad->prevStickY / 74.0f;
        break;
    }

    tilt = ComputeDistance3D(&stick.x);
    if (tilt > 0.0f) {
        MotionSweep *shot = (MotionSweep *) (ctx + 0x300);
        f32 rate;
        f32 power;
        f32 maxPower;

        if (*(f32 *) (ctx + 0x388) < 1.0f) {
            *(f32 *) (ctx + 0x388) = 2.0f * (0.25f * tilt * dt) + *(f32 *) (ctx + 0x388);
            if (*(f32 *) (ctx + 0x388) > 1.0f) {
                *(f32 *) (ctx + 0x388) = 1.0f;
            }
        }
        rate = *(f32 *) (ctx + 0x388) * dt;
        power = shot->speed;
        maxPower = shot->maxSpeed;
        powerDelta = 2.0f * (0.5f * (rate * stick.z)) + power;
        if (powerDelta >= maxPower) {
            if (power <= maxPower) {
                shot->speed = maxPower;
                powerDelta = 0.0f;
            } else if (powerDelta >= power) {
                powerDelta = 0.0f;
            } else {
                powerDelta = powerDelta - power;
            }
        } else if (powerDelta < 1.0f) {
            powerDelta = 1.0f - power;
        } else {
            powerDelta = powerDelta - power;
        }
        turnDelta = 2.0f * (3.1415927f * (rate * stick.x) * 0.125f);
        if (fabsf(powerDelta) > kFloatEpsilon || fabsf(turnDelta) > kFloatEpsilon) {
            changed = TRUE;
        }
    } else {
        *(f32 *) (ctx + 0x388) = 0.0f;
    }

    if (buttons & 0xC) {
        f32 delta = 0.0f;

        if (buttons & 8) {
            delta = -((2.0f * (0.06981317f * dt)) - delta);
        }
        if (buttons & 4) {
            delta += 2.0f * (0.06981317f * dt);
        }
        if (0.0f != delta) {
            f32 pitch;

            pitchDelta = delta;
            pitch = delta + ((MotionSweep *) (ctx + 0x300))->angle;
            if (pitch < -1.4835298f || pitch > -0.17453294f) {
                pitchDelta = 0.0f;
            }
            if (fabsf(pitchDelta) > kFloatEpsilon) {
                changed = TRUE;
            }
        }
        if (buttons & 8) {
            if (!(*(u32 *) (ctx + 8) & 1)) {
                *(u32 *) (ctx + 8) |= 1;
                PlayUISound(0x12B);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~1;
        }
        if (buttons & 4) {
            if (!(*(u32 *) (ctx + 8) & 2)) {
                *(u32 *) (ctx + 8) |= 2;
                PlayUISound(0x12B);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~2;
        }
    } else {
        *(u32 *) (ctx + 8) &= ~3;
    }

    if (buttons & 3) {
        f32 delta = 0.0f;

        if (buttons & 1) {
            delta = -((0.2f * dt) - delta);
        }
        if (buttons & 2) {
            delta += 0.2f * dt;
        }
        if (0.0f != delta) {
            f32 limit = ((PlayerRecord *) ctx)[ctx[0xE]].field0x3C;
            s32 pendingEvent;
            f32 curve;
            f32 newCurve;

            if (g_levelData->flags & 0x08000000) {
                pendingEvent = -1;
            } else {
                pendingEvent = g_levelData->pendingEvent;
            }
            if (pendingEvent == 5) {
                limit = 1.5f;
            }
            curve = *(f32 *) (ctx + 0x38C);
            newCurve = curve + delta;
            if (newCurve > limit) {
                newCurve = limit;
            } else if (newCurve < -limit) {
                newCurve = -limit;
            }
            if (newCurve != curve) {
                *(f32 *) (ctx + 0x38C) = newCurve;
                changed = TRUE;
            }
        }
        if (buttons & 1) {
            if (!(*(u32 *) (ctx + 8) & 4)) {
                *(u32 *) (ctx + 8) |= 4;
                PlayUISound(0x12C);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~4;
        }
        if (buttons & 2) {
            if (!(*(u32 *) (ctx + 8) & 8)) {
                *(u32 *) (ctx + 8) |= 8;
                PlayUISound(0x12C);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~8;
        }
    } else {
        *(u32 *) (ctx + 8) &= ~0xC;
    }

    if (changed) {
        MotionSweep trial = *(MotionSweep *) (ctx + 0x300);
        AlignedMtx44 turn;

        trial.angle += pitchDelta;
        trial.speed += powerDelta;
        if (0.0f != turnDelta) {
            AxisAngleToMtx44(turn.m, &g_unitAxes[1], turnDelta);
            RotatePoint(&trial.anchor, &trial.anchor, turn.m);
            NormalizeVec3(&trial.anchor);
        }
        if (SimulateProjectileLanding(&trial, &trial.landing, 1) != 0) {
            *(MotionSweep *) (ctx + 0x300) = trial;
            CollectSweepHits((MotionSweep *) (ctx + 0x300));
            if (fabsf(turnDelta) > kFloatEpsilon) {
                u8 *rec = ctx + ctx[0xE] * 0xA0 + 0x14;
                Actor *actor = *(Actor **) (rec + 0x10);

                actor->rot[2] = trial.anchor;
                CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);
                CrossVec(&actor->rot[2], &actor->rot[0], &actor->rot[1]);
                NormalizeVec3(&actor->rot[1]);
                if (!(*(u32 *) (ctx + 4) & 1)) {
                    PlaceAimTurnChildActors(rec, actor, *(void **) (rec + 0x14));
                } else {
                    PlaceAimTurnChildActors(rec, actor, NULL);
                }

                /* Keep the camera's point on the aim line: same distance
                 * from the actor, same height. */
                switch (view->status) {
                case 2:
                    break;
                case 3: {
                    f32 height = view->unk350.y;
                    Vec away;
                    f32 dist;

                    view->unk350.y = actor->pos.y;
                    SubVec(&away, &view->unk350, &actor->pos);
                    dist = -ComputeDistance3D(&away.x);
                    ScaleAddVec(&view->unk350, &actor->rot[2], dist, &actor->pos);
                    view->unk350.y = height;
                    break;
                }
                case 1: {
                    Vec away;
                    f32 dist;

                    SubVec(&away, &view->camera.eye, &actor->pos);
                    dist = -ComputeDistance3D(&away.x);
                    ScaleAddVec(&view->eyeGoal, &actor->rot[2], dist, &actor->pos);
                    view->eyeGoal.y = view->camera.eye.y;
                    view->unk2F1 |= 2;
                    break;
                }
                }
            }
            if (view->status == 3) {
                StartArcChaseCamera(view, (MotionSweep *) (ctx + 0x300), 1);
                fn_800BD6A8(view, ctx + 0x300);
            }
        }
    }
}

/**
 * @note Address: 0x80091080
 * @note Size: 0x3E0
 * @note Match: 99.17% (fuzzy)
 *
 * `lbl_8016E4BC[4]`, stroke play's "advance to the next turn" phase: the twin
 * of AdvanceChampionTurn. It advances on any pad press, on the 0x800 flag
 * of `ctx->4`, or once `ctx[2]` has counted past 0x5A frames.
 *
 * On advance it drops the player's pending throw from the outcome list,
 * re-flags the player's actor, clears the pending event, bumps the player's
 * turn counter and, when that reaches 8 with the player idle, appends the
 * player to the finished list at `g_levelData+0x10`. It then turns the
 * player's frog and its attached parts toward the target (the same turn
 * AimPlayerAtTarget makes), resets the throw kind and returns 0.
 *
 * NonMatching: the finished-player flag store compiles to an indexed stbx
 * instead of retail's add + stb, and two registers are numbered differently;
 * the switch-free body is otherwise instruction-identical.
 */
s32 AdvanceStrokePlayTurn(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14; /* the +0x14 sub-record, as in AdvanceChampionTurn */

    if ((pad != NULL && pad->trg != 0) || (*(s32 *) (ctx + 4) & 0x800) || (u8) (ctx[2] = (u8) (ctx[2] + 1)) > 0x5A) {
        s32 count = rec[0x77];

        if (count != 0) {
            if (count == 6) {
                rec[0x76] = 0;
            } else {
                s32 i;
                for (i = count - 1; i < 4; i++) {
                    rec[0x71 + i] = rec[0x72 + i];
                }
                rec[0x75] = 0;
            }
            rec[0x77] = 0;
        }

        *(s32 *) (*(u8 **) (ctx + 0x298) + 0x10) |= 0x20000000 | 0x40;
        *(s32 *) (ctx + 0x29C) = -1;

        {
            if ((u8) (rec[1] = rec[1] + 1) >= 8 && rec[2] == 0) {
                u8 *level = (u8 *) g_levelData;

                level[0x10 + level[0xD]] = level[0xE];
                level[level[0xE] * 0xA0 + 0x16] = 1;
                level[0xD]++;
            }
        }

        TurnPlayerTowardTarget(ctx, ctx[0xE]);

        *(s32 *) (ctx + 4) |= 0x10000000;
        g_strokePlayThrowKind = 0;
        return 0;
    }

    return -1;
}

/**
 * @note Address: 0x80091460
 * @note Size: 0x9DC
 *
 * `lbl_8016E4BC[3]`, stroke play's twin of attract mode's
 * DispatchAttractModeAimReaction: the per-frame reaction to where the
 * thrown frog (`anim`) is. On its first call it saves the frog's position and
 * basis at `ctx+0x780`, picks a reaction kind (a sweep launch, a random lob,
 * or an unscaled sweep, by the throw's flags and power) and sets the frog's
 * parts to it. Every call then measures the distance to the aim target,
 * ends the phase (4) once the result banner has had its time, and reacts to
 * the frog's state (`anim->extraData[0x7A]`, 31 of them) by steering the scene
 * view camera: follow it, rebound after it, rank its position, or swing the
 * view around it.
 */
s32 DispatchStrokePlayAimReaction(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
    Actor *anim = *(Actor **) (rec + 0x10);
    Actor *child1 = *(Actor **) (rec + 4);
    SceneView *actor = g_scene->activeView;
    Actor *childB = *(Actor **) (rec + 0x14);
    AlignedMtx44 rotMtx;
    Vec dir;
    Vec delta;
    Vec pos;
    Vec distDelta;

    if (lv->phaseFrames == 0) {
        s32 soundEvent;
        s32 kind;

        *(Vec *) (ctx + 0x780) = anim->pos;
        *(Vec *) (ctx + 0x78C) = anim->rot[0];
        *(Vec *) (ctx + 0x798) = anim->rot[1];
        *(Vec *) (ctx + 0x7A4) = anim->rot[2];
        ((u16 *) anim->extraData)[0x114 / 2] = 0;
        SetupVec3AddPairedSingle(actor, anim, 0.0f, 1.0f, 0.0f);
        actor->status = 4;

        if (lv->flags & 1) {
            SET_FROG_REACTION(rec, 5);
            kind = 6;
            StartWalkerSweep(anim, (MotionSweep *) (ctx + 0x300), ctx + 0x460);
            soundEvent = 0x12E;
        } else if (*(f32 *) (ctx + 0x468) < 0.25f) {
            lv->flags |= 0x80;
            SET_FROG_REACTION(rec, 4);
            kind = 4;
            StartRandomLob(anim, (MotionSweep *) (ctx + 0x300));
            soundEvent = 0x12F;
        } else {
            f32 threshold = 0.98f;

            if (*(s32 *) (ctx + 0x29C) == 8) {
                threshold = 0.95f;
            }
            if (*(f32 *) (ctx + 0x300) >= *(f32 *) (ctx + 0x304) && *(f32 *) (ctx + 0x468) >= threshold) {
                *(f32 *) (ctx + 0x468) = 1.0f;
                lv->flags |= 0x100;
                SET_FROG_REACTION(rec, 3);
                kind = 0;
                soundEvent = 0x130;
            } else {
                SET_FROG_REACTION(rec, 2);
                kind = 2;
                soundEvent = 0x12E;
            }
            StartWalkerSweepUnscaled(anim, (MotionSweep *) (ctx + 0x300), ctx + 0x460);
        }

        {
            s16 *row = lbl_801693F4[rec[3]];

            SetActorExtraDataFields0x114And0x7E(*(Actor **) (rec + 4), row[kind], row[kind + 1]);
        }
        PlaySfxAtPositionB(soundEvent, &child1->pos, 20.0f);
        lv->flags &= ~0x1C;
        ctx[0x779] = 0;
        lv->phaseFrames = lv->phaseFrames + 1;
    }

    SubVec(&distDelta, (Vec *) (ctx + 0x2DC), &anim->pos);
    lv->players[lv->activePlayer].targetDistance = ComputeDistance3D(&distDelta.x);

    if (lv->flags & 0x20) {
        if (ctx[0x778] != 3) {
            ctx[0x778] = 3;
            *(f32 *) (ctx + 0x8608) = 0.0f;
            PlayUISound(0x13C);
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 9, 0);
            }
        }
        if (((u8 *) anim->extraData)[0x7A] != 6) {
            *(f32 *) (ctx + 0x8608) = *(f32 *) (ctx + 0x8608) + dt;
            if (*(f32 *) (ctx + 0x8608) > 3.0f || IsScaleRecordFinished(*(ScaleRecord **) (ctx + 0x85F4)) != 0) {
                fn_8004F678();
                return 4;
            }
        }
    }

    if (lv->flags & 0x200) {
        switch (((u8 *) anim->extraData)[0x7A]) {
        case 4:
        case 6:
            break;
        case 5:
        default:
            lv->flags &= ~0x200;
            break;
        }
    }

    if ((lv->flags & 0x80000000) && (s32) ctx[0x47D] == 0) {
        lv->flags &= 0x7FFFFFFF;
    }

    if (!(lv->flags & 0x400)) {
        if ((lv->flags & 0x02000000) && ((u8 *) anim->extraData)[0x7A] != 0x1E) {
            f32 diff = *(f32 *) (ctx + 0x8614) - actor->unk33C;

            if (fabsf(diff) > 0.05f) {
                actor->unk33C = 0.125f * diff + actor->unk33C;
            } else {
                lv->flags &= ~0x02000000;
            }
        }

        switch (((u8 *) anim->extraData)[0x7A]) {
        case 1:
            if (IsModelAnimPastMarker(child1) == 1) {
                *(void **) (ctx + 0x7B0) = Z_Malloc(0x1000);
                ctx[0x802] = 0;
                ctx[0x800] = 0;
                *(Actor **) (ctx + 0x294) = anim;
                SetTargetIdAndFlag(childB, 1);
                if (lv->flags & 1) {
                    FireActorMovementEvent(anim, 3);
                    PlaySfxAtPositionB(0x144, &childB->pos, 20.0f);
                    if (*(s8 *) (rec + 0x7D) >= 0) {
                        InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), 7650.0f, 1939.0f, 255.0f, 0.0f);
                    }
                } else {
                    FireActorMovementEvent(anim, 2);
                    PlaySfxAtPositionB(lbl_801647A4[*(u16 *) ((u8 *) anim->extraData + 0x78)], &childB->pos, 20.0f);
                    if (*(s8 *) (rec + 0x7D) >= 0) {
                        if (lv->flags & 0x80) {
                            InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), 7650.0f, 1939.0f, 255.0f, 0.0f);
                        } else if (lv->flags & 0x100) {
                            InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), 7650.0f, 768.0f, 255.0f, 0.0f);
                        } else {
                            InitRumbleChannelPattern(g_padRumbleChannels, *(s8 *) (rec + 0x7D), 7650.0f, 1108.0f, 255.0f, 0.0f);
                        }
                    }
                }
                SetSlotModeFlag(ctx + 0x460, 0);
            }
            break;

        case 6:
            if (actor->status != 1) {
                StartSceneViewFollow(actor, anim, 1);
            } else if (lv->flags & 0x20) {
                if (ctx[0x778] != 3) {
                    ctx[0x778] = 3;
                    AddPlayerSlotCounterDelta(1, 1);
                    PlayUISound(0x13C);
                }
            } else {
                if (!(lv->flags & 0x200)) {
                    lv->flags |= 0x200;
                    *(f32 *) (ctx + 0x8610) = 0.0f;
                } else if (*(f32 *) (ctx + 0x8610) < 1.0f) {
                    *(f32 *) (ctx + 0x8610) = 2.0f * dt + *(f32 *) (ctx + 0x8610);
                    if (*(f32 *) (ctx + 0x8610) > 1.0f) {
                        *(f32 *) (ctx + 0x8610) = 1.0f;
                    }
                }
                if (actor->unk33C > 1.75f) {
                    actor->unk33C = actor->unk33C - 0.1f;
                }
                if (actor->unk334 > -0.7853982f) {
                    actor->unk334 = actor->unk334 - 0.017453292f;
                }

                {
                    f32 dot;

                    dir.x = anim->rot[2].x;
                    dir.y = 0.0f;
                    dir.z = anim->rot[2].z;
                    NormalizeVec3(&dir);
                    if (ComputeNormalizedXZDelta(&delta, &anim->pos, &actor->camera.eye) <= 1e-07f) {
                        AddVec(&actor->camera.eye, &dir, &anim->pos);
                    } else {
                        dot = DotVec(&delta, &dir);
                        if (dot < 0.9848077f) {
                            CrossVec(&delta, &dir, &delta);
                            NormalizeVec3(&delta);
                            dot = GetReflectionAngle(dot);
                            AxisAngleToMtx44(rotMtx.m, &delta, dot * 0.0625f);
                            SubVec(&delta, &actor->camera.eye, &anim->pos);
                            RotatePoint(&delta, &delta, rotMtx.m);
                            AddVec(&actor->camera.eye, &anim->pos, &delta);
                        }
                    }
                }
            }
            break;

        case 19:
        case 24:
            if (actor->status != 0x11) {
                fn_800BCBF8((s32) actor, (s32) anim);
            }
            break;

        case 8:
        case 10:
        case 20:
        case 21:
        case 25:
            if (!(lv->flags & 4)) {
                lv->flags |= 4;
                StartSceneViewFollow(actor, anim, 1);
            }
            break;

        case 13:
            if (!(lv->flags & 0x10)) {
                s32 rank;

                pos = anim->pos;
                lv->flags |= 0x10;
                rank = fn_8001149C(anim, 0x14);
                if (rank > 0) {
                    RewindActorSnapshot(anim, rank);
                    StartSceneViewReactionShot(actor, anim, &pos, -1);
                }
            }
            break;

        case 14:
        case 15:
        case 16:
        case 17:
            if (!(lv->flags & 8)) {
                lv->flags = (lv->flags & ~4) | 8;
                StartSceneViewRebound(actor, anim);
                child1->flags |= 0x20000000 | 0x40;
                childB->flags |= 0x20000000 | 0x40;
                if (*(Actor **) (rec + 8) != NULL) {
                    (*(Actor **) (rec + 8))->flags |= 0x20000000 | 0x40;
                }
                if (*(Actor **) (rec + 0xC) != NULL) {
                    (*(Actor **) (rec + 0xC))->flags |= 0x20000000 | 0x40;
                }
            }
            break;

        case 30:
            if (actor->status != 1) {
                StartSceneViewFollow(actor, anim, 1);
            }
            if (!(lv->flags & 0x02000000)) {
                lv->flags |= 0x02000000;
                *(f32 *) (ctx + 0x8614) = actor->unk33C;
            }
            if (actor->unk33C < 5.0f) {
                actor->unk33C = actor->unk33C + 0.1f;
            }
            break;

        case 0:
        case 4:
            return 4;
        }
    }

    return -1;
}

/**
 * @note Address: 0x80091E3C
 * @note Size: 0x1C4
 * @note Match: 100% (fuzzy)
 *
 * `lbl_8016E4BC[2]`, stroke play's POWER phase: the same state as
 * UpdateChampionPowerPhase and attract mode's UpdateAttractModePowerPhase. The first call
 * arms the oscillating power meter at `ctx->0x468` (see
 * InitAspectRatioStructAndPlaySound) and picks the random level the
 * steering-less path stops it at.
 *
 * With no pad the meter stops by itself once it passes the level for the
 * current throw kind (`g_strokePlayThrowKind`), which is a little under 1.0 for most
 * kinds, and the phase ends with 3. With a pad it ends with 1 on the cancel
 * bit and with 3 on the confirm bit, which freezes the meter and records its
 * value in `g_strokePlayFrozenPower`; holding the 0x40 button while confirming snaps the
 * meter to the full 1.0 first. Pads whose player uses control scheme 2
 * confirm and cancel with the 0x40 and 0x20 buttons. Throw kind 6 has no
 * meter and leaves the phase running (-1).
 */
s32 UpdateStrokePlayPowerPhase(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *players = (PlayerRecord *) ctx_;

    if (ctx[2] == 0) {
        OrbitSceneViewCamera(ActivateSceneView(g_scene, 0), (Vec *) (ctx + 0x324), 0);
        *(s32 *) (ctx + 4) = (*(s32 *) (ctx + 4) & 0xBFFFFFFF) | 0x80000000;

        if (*(void **) (ctx + 0x378) != NULL) {
            FreeIndexedElementArray(*(void **) (ctx + 0x378));
            *(void **) (ctx + 0x378) = NULL;
        }

        *(f32 *) (ctx + 0x470) = players[ctx[0xE]].preset.params[1];
        InitAspectRatioStructAndPlaySound(ctx + 0x460, ctx + 0x300);
        *(f32 *) (ctx + 0x710) = (0.05f * MTRandomFloat()) + 0.93f;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    if (g_strokePlayThrowKind != 6) {
        if (pad == NULL) {
            f32 target;

            switch (g_strokePlayThrowKind) {
            case 1:
                target = 0.970879f;
                break;
            case 7:
                target = 1.0f;
                break;
            case 21:
                target = 0.9f;
                break;
            case 19:
                target = 1.0f;
                break;
            case 20:
                target = 1.0f;
                break;
            default:
                target = 0.99f;
                break;
            }
            if (*(f32 *) (ctx + 0x468) > (target - 0.02f)) {
                *(f32 *) (ctx + 0x468) = target;
                fn_80010130((s8 *) (ctx + 0x460));
                return 3;
            }
        } else {
            u32 mask = pad->trg;

            if (players[ctx[0xE]].controlScheme == 2) {
                if (mask & 0x40) {
                    mask |= 0x100;
                }
                if (mask & 0x20) {
                    mask |= 0x200;
                }
            }
            if (mask & 0x200) {
                return 1;
            }
            if (mask & 0x100) {
                fn_80010130((s8 *) (ctx + 0x460));
                if (pad->held & 0x40) {
                    *(f32 *) (ctx + 0x468) = 1.0f;
                }
                g_strokePlayFrozenPower = *(f32 *) (ctx + 0x468);
                return 3;
            }
        }
    }

    return -1;
}

/**
 * @note Address: 0x80092000
 * @note Size: 0xEF0
 *
 * `lbl_8016E4BC[1]`, stroke play's aim phase and the twin of attract mode's
 * SetupAimTurnState (game/AttractMode.c). `g_strokePlayThrowKind` is the
 * throw the phase is demonstrating (kinds 4, 10 to 13 and 18 inject fake pad
 * input for the tutorial throws); with none (0) the phase does nothing.
 * The first call poses the frog's parts for aiming, sets up the aim and
 * the scene view (view 0, then a copy in slot 2) and previews the throw.
 * Then, by the kind: 0 with no pad just times out after 3 seconds (2); 1, 6,
 * 7, 19, 20 and 21 time out after 1 second; 14 shows the throw result
 * screen and ends the phase with 7; 17 resets the kind; every other kind and
 * a pad go on to the shared tail. The tail applies the (real or injected) pad
 * to the aim, refreshes the target lock and the frog's parts, and handles
 * the buttons: 0x200 cancels (returning to the aim camera), 0x800 swaps to the
 * overview, 0x100 to the throw view, 0x400 beeps; the stick pans the
 * camera.
 */
s32 SetupStrokePlayAimTurnState(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    Scene *scene = g_scene;
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14; /* live for the whole function (kept in r30 by retail) */
    u8 resolve = 0;

    switch (g_strokePlayThrowKind) {
    case 0:
        return -1;
    }

    if (ctx[2] == 0) {
        SceneView *view;
        Actor *frog;
        Actor *marker;

        SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 4), 1);
        if (*(Actor **) (rec + 8) != NULL) {
            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 8), 1);
        }
        if (*(Actor **) (rec + 0xC) != NULL) {
            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 0xC), 1);
        }
        RefreshAimReticle(ctx);

        lv->flags |= 0xC0000000;
        *(f32 *) (ctx + 0x468) = 0.0f;
        SetSlotModeFlag(ctx + 0x460, 1);
        view = ActivateSceneView(scene, 0);
        SetupVec3AddPairedSingle(view, lv->players[lv->activePlayer].field0x24, 0.0f, 1.0f, 0.0f);
        OrbitSceneViewCamera(view, (Vec *) (ctx + 0x324), 0);
        CopySceneSlotView(scene, 2, 0);
        if (*(void **) (ctx + 0x378) == NULL) {
            *(void **) (ctx + 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (SimulateProjectileLanding((MotionSweep *) (ctx + 0x300), (Vec *) (ctx + 0x354), 1) != 0) {
            CollectSweepHits((MotionSweep *) (ctx + 0x300));
        }
        CopySceneSlotView(scene, 1, 0);
        *(f32 *) (ctx + 0x388) = 0.0f;
        *(f32 *) (ctx + 0x70C) = 0.0f;
        ctx[2] = ctx[2] + 1;
        switch ((s32) g_strokePlayThrowKind) {
        case 9:
        case 2:
            g_strokePlayThrowKind = 0;
            return -1;
        }
    }

    switch (g_strokePlayThrowKind) {
    case 0:
        if (pad == NULL) {
            *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
            if (*(f32 *) (ctx + 0x70C) > 3.0f) {
                return 2;
            }
            return -1;
        }
        goto aimTail;
    case 1:
    case 6:
    case 7:
    case 19:
    case 20:
    case 21:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) > 1.0f) {
            return 2;
        }
        return -1;

    case 14:
        StartThrowResultScreen(ctx + 0x808);
        return 7;

    case 17:
        g_strokePlayThrowKind = 0;
        return -1;

    default:
    aimTail: {
        SceneView *view = scene->activeView;
        PadSlot buf;

        switch (g_strokePlayThrowKind) {
        case 3:
            if (view != &scene->views[1]) {
                if (view == &scene->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    StartArcChaseCamera(ActivateSceneView(scene, 2), (MotionSweep *) (ctx + 0x300), 0);
                }
                view = ActivateSceneView(scene, 1);
                SetupAimTrailMarker(view, ctx + 0x354, ctx + 0x324, *(f32 *) (ctx + 0x8600));
                lv->flags &= 0x7FFFFFFF;
            }
            g_strokePlayThrowKind = 0;
            break;

        case 4:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            if (lv->players[lv->activePlayer].controlScheme == 1) {
                switch (lbl_8029C155) {
                case 0:
                    buf.prevSubstickX = 0x1E;
                    break;
                case 1:
                    buf.prevSubstickY = -0x1E;
                    break;
                case 2:
                    buf.prevSubstickX = -0x28;
                    break;
                case 3:
                    buf.prevSubstickY = 0x28;
                    break;
                default:
                    g_strokePlayThrowKind = 0;
                    break;
                }
            } else {
                switch (lbl_8029C155) {
                case 0:
                    buf.prevStickX = 0x1E;
                    break;
                case 1:
                    buf.prevStickY = -0x1E;
                    break;
                case 2:
                    buf.prevStickX = -0x28;
                    break;
                case 3:
                    buf.prevStickY = 0x28;
                    break;
                default:
                    g_strokePlayThrowKind = 0;
                    break;
                }
            }
            g_strokePlayPhaseTime = g_strokePlayPhaseTime + dt;
            if (g_strokePlayPhaseTime >= 1.3f) {
                g_strokePlayPhaseTime = g_strokePlayPhaseTime - 1.3f;
                lbl_8029C155 += 1;
            }
            break;

        case 5:
            view = ActivateSceneView(scene, 2);
            StartArcChaseCamera(view, (MotionSweep *) (ctx + 0x300), 1);
            fn_800BD6A8(view, ctx + 0x300);
            g_strokePlayThrowKind = 0;
            break;

        case 10:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 8;
            g_strokePlayPhaseTime = g_strokePlayPhaseTime + dt;
            if (g_strokePlayPhaseTime >= 2.5f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime = g_strokePlayPhaseTime - 2.5f;
            }
            break;
        case 11:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 4;
            g_strokePlayPhaseTime = g_strokePlayPhaseTime + dt;
            if (g_strokePlayPhaseTime >= 2.5f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime = g_strokePlayPhaseTime - 2.5f;
            }
            break;
        case 12:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 2;
            g_strokePlayPhaseTime = g_strokePlayPhaseTime + dt;
            if (g_strokePlayPhaseTime >= 2.5f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime = g_strokePlayPhaseTime - 2.5f;
            }
            break;
        case 18:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 2;
            g_strokePlayPhaseTime = g_strokePlayPhaseTime + dt;
            if (g_strokePlayPhaseTime >= 8.0f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime = g_strokePlayPhaseTime - 8.0f;
            }
            break;
        case 13:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 1;
            g_strokePlayPhaseTime = g_strokePlayPhaseTime + dt;
            if (g_strokePlayPhaseTime >= 8.0f) {
                g_strokePlayThrowKind = 0;
                g_strokePlayPhaseTime = g_strokePlayPhaseTime - 8.0f;
            }
            break;
        }

        if (resolve) {
            Vec delta;

            ApplyStrokePlayAimInput(ctx, view, &buf, dt);
            SubVec(&delta, (Vec *) (ctx + 0x354), &lv->players[lv->activePlayer].field0x24->pos);
            *(f32 *) (ctx + 0x484) = ComputeDistance3D(&delta.x);
            UpdateAimTargetLock(ctx, 4.0f, 2.0f);
            SettleAimParts(rec);
        }

        if (pad == NULL) {
            return -1;
        }

        {
            u32 mask = pad->trg;
            u8 scheme = lv->players[lv->activePlayer].controlScheme;
            s32 dx;
            s32 dy;

            if (scheme == 2) {
                if (mask & 0x40) {
                    mask |= 0x100;
                }
                if (mask & 0x20) {
                    mask |= 0x200;
                }
            }
            if (scheme == 1) {
                dx = pad->prevStickX;
                dy = pad->prevStickY;
            } else {
                dx = pad->prevSubstickX;
                dy = pad->prevSubstickY;
            }

            if (mask & 0x200) {
                if (view == &scene->views[1]) {
                    goto backToAim;
                }
            } else if (mask & 0x800) {
                if (view != &scene->views[1]) {
                    if (view == &scene->views[0]) {
                        CopySceneSlotView(scene, 2, 0);
                        StartArcChaseCamera(ActivateSceneView(scene, 2), (MotionSweep *) (ctx + 0x300), 0);
                    }
                    view = ActivateSceneView(scene, 1);
                    SetupAimTrailMarker(view, ctx + 0x354, ctx + 0x324, *(f32 *) (ctx + 0x8600));
                    PlayUISound(0x185);
                    lv->flags &= 0x7FFFFFFF;
                } else {
                    goto backToAim;
                }
            } else if (mask & 0x100) {
                if (view != &scene->views[0]) {
                backToAim:
                    view = ActivateSceneView(scene, 0);
                    OrbitSceneViewCamera(view, (Vec *) (ctx + 0x324), 0);
                    memcpy((u8 *) scene + 0x7B0, view, 0x3A0);
                    SetSlotModeFlag(ctx + 0x460, 1);
                    lv->flags |= 0x80000000;
                    goto buttonsDone;
                }
                return 2;
            } else if (mask & 0x400) {
                PlayUISound(0x17C);
            }
        buttonsDone:

            if (view == &scene->views[0] && (dx != 0 || dy != 0)) {
                memcpy((u8 *) scene + 0x7B0, view, 0x3A0);
                view = ActivateSceneView(scene, 2);
                StartArcChaseCamera(view, (MotionSweep *) (ctx + 0x300), 0);
                fn_800BD6A8(view, ctx + 0x300);
                SetSlotModeFlag(ctx + 0x460, 0);
            }

            if (view->status == 3) {
                if (dy != 0) {
                    view->arcProgress = view->arcProgress + 2.0f * ((f32) dy * dt) / 74.0f;
                    if (view->arcProgress > 1.0f) {
                        view->arcProgress = 1.0f;
                    }
                    if (view->arcProgress < 0.0f) {
                        view->arcProgress = 0.0f;
                    }
                    fn_800BD6A8(view, ctx + 0x300);
                }
            } else {
                Vec vec;
                BOOL anyTilt = FALSE;

                vec.x = 0.0f;
                vec.y = 0.0f;
                vec.z = 0.0f;

                /* Pan the camera along its up and right axes by the stick delta. */
                if (dy != 0) {
                    ScaleAddVec(&vec, &view->camera.up, (2.0f * (176.0f * ((f32) dy * dt))) / 74.0f, &vec);
                    anyTilt = TRUE;
                }
                if (dx != 0) {
                    ScaleAddVec(&vec, &view->camera.right, (2.0f * (176.0f * ((f32) dx * dt))) / 74.0f, &vec);
                    anyTilt = TRUE;
                }
                if (anyTilt) {
                    Vec out2;

                    AddVecInPlace(&vec, &view->camera.eye);
                    if (GetSkyDomePosition(&out2) != 0) {
                        Vec delta2;

                        SubVec(&delta2, &vec, &out2);
                        if (ComputeDistance3D(&delta2.x) < 100.0f) {
                            view->camera.eye = vec;
                        }
                    } else {
                        view->camera.eye = vec;
                    }
                }
            }

            ApplyStrokePlayAimInput(ctx, view, pad, dt);
            {
                Vec delta;

                SubVec(&delta, (Vec *) (ctx + 0x354), &lv->players[lv->activePlayer].field0x24->pos);
                *(f32 *) (ctx + 0x484) = ComputeDistance3D(&delta.x);
            }
            UpdateAimTargetLock(ctx, 4.0f, 2.0f);
            SettleAimParts(rec);
        }
        return -1;
    }
    }

    return -1;
}

/* Where a scripted throw starts and which way it faces: the tee position,
 * and the facing as (x, z) with the frog's basis built from it. */
static inline void SetStrokePlayScriptedShot(u8 *ctx, Actor *anim, f32 teeX, f32 teeZ, f32 faceX, f32 faceZ, f32 negFaceX) {
    f32 height;

    *(f32 *) (ctx + 0x354) = teeX;
    *(f32 *) (ctx + 0x35C) = teeZ;
    *(f32 *) (ctx + 0x358) = 1.0f;
    FindNearestNodeAndStoreResult(g_scene->field0x1C, ctx + 0x354, &height);
    *(f32 *) (ctx + 0x358) = height;
    *(f32 *) (ctx + 0x30C) = -0.785398f;
    *(f32 *) (ctx + 0x38C) = 0.0f;
    *(f32 *) (ctx + 0x324) = faceX;
    *(f32 *) (ctx + 0x32C) = faceZ;
    anim->rot[0].x = faceZ;
    anim->rot[0].z = negFaceX;
    anim->rot[2].x = faceX;
    anim->rot[2].z = faceZ;
    anim->rot[1].y = 1.0f;
    anim->rot[2].y = 0.0f;
    anim->rot[0].y = 0.0f;
    anim->rot[1].z = 0.0f;
    anim->rot[1].x = 0.0f;
}

/**
 * @note Address: 0x80092EF0
 * @note Size: 0xD98
 *
 * `lbl_8016E4BC[0]`, stroke play's turn setup, twin of attract mode's
 * SetupBallisticPowerTurnState. Does nothing while no throw is pending
 * (`g_strokePlayThrowKind` 0). On its first call it ends the previous turn
 * (restoring the frog's saved pose, counting the turn and picking the next
 * unfinished player), flags the other players' actors as hidden, points the
 * scene view at the active player and works out the launch: scripted tee
 * spots and facings for the throw kinds 1, 2, 9, 19 and 20, then the
 * launch speed by CalcProjectileSpeed, scaled by the player's power level and
 * lowered until the throw reaches the target without hitting the ground.
 * Afterwards, while the active player's pad is live, the pad stick steers
 * the frog.
 *
 * NonMatching: register numbering only. The instruction stream is
 * identical to retail's (it saves the same r19 to r31), but retail keeps the
 * scene in r31, the pad in r30 and the context in r29, and numbers the
 * texture loop's pointers from r19 up; declaration order does not move them.
 */
s32 SetupStrokePlayTurnState(void *ctx_, PadSlot *pad) {
    Scene *scene = g_scene;
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;

    switch (g_strokePlayThrowKind) {
    case 0:
        return -1;
    }

    if (lv->phaseFrames == 0) {
        if (*(void **) (ctx + 0x7B0) != NULL) {
            Z_Free(*(void **) (ctx + 0x7B0));
            *(void **) (ctx + 0x7B0) = NULL;
        }
        if (lv->finishedCount == lv->playerCount) {
            g_nextGameStateIndex = 9;
            g_gameStateFlags |= 0x1000;
            return -1;
        }

        if (lv->flags & 0x10400000) {
            SetScaleRecordType(*(ScaleRecord **) (ctx + 0x85F4), 0, 0);
            ctx[0x778] = 6;
            *(f32 *) (ctx + 0x8604) = 0.0f;

            if (lv->flags & 0x20) {
                Actor *frog = lv->players[lv->activePlayer].field0x24;

                frog->pos = *(Vec *) (ctx + 0x780);
                frog->rot[0] = *(Vec *) (ctx + 0x78C);
                frog->rot[1] = *(Vec *) (ctx + 0x798);
                frog->rot[2] = *(Vec *) (ctx + 0x7A4);
                TurnPlayerTowardTarget(ctx, lv->activePlayer);
            }

            if (!(lv->flags & 0x400000)) {
                ctx[0xF] = ctx[0xF] + 1;
                lv->activePlayer = PickNextUnfinishedPlayer(ctx);
            }

            lv->flags &= 0xED9FC11F;
            if (ctx[0x77A] != 0) {
                if (lv->finishedCount == 0) {
                    *(u16 *) (ctx + 0x2CC) = 0x3E8;
                } else {
                    if (*(u16 *) (ctx + 0x2CC) > 0x3E8) {
                        *(u16 *) (ctx + 0x2CC) = 0x384;
                    } else {
                        *(u16 *) (ctx + 0x2CC) = *(u16 *) (ctx + 0x2CC) - 0x64;
                    }
                    ctx[0x803] = ctx[0x803] + 1;
                }
            }

            {
                u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
                s8 countdown;

                ctx[0x77B] = 0;
                countdown = rec[0x80];

                if (countdown > 0) {
                    rec[0x80] = 0;
                    rec[0x76] = countdown;
                    rec[0x77] = 6;
                    AdvanceThrowResultOutcome(countdown);
                }
            }
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
            }
        }

        {
            s32 i;
            s32 active;
            u8 *cur = ctx + 0x14;

            ctx[(lv->activePlayer * 0xA0) + 0x84] = 3;
            active = lv->activePlayer;
            for (i = 0; i < lv->playerCount; i++) {
                if (i == active) {
                    (*(Actor **) (cur + 4))->flags &= ~(0x20000000 | 0x40);
                    if (*(Actor **) (cur + 8) != NULL) {
                        (*(Actor **) (cur + 8))->flags &= ~(0x20000000 | 0x40);
                    }
                    if (*(Actor **) (cur + 0xC) != NULL) {
                        (*(Actor **) (cur + 0xC))->flags &= ~(0x20000000 | 0x40);
                    }
                    (*(Actor **) (cur + 0x10))->flags &= ~(0x20000000 | 0x40);
                } else {
                    (*(Actor **) (cur + 4))->flags |= 0x20000000 | 0x40;
                    if (*(Actor **) (cur + 8) != NULL) {
                        (*(Actor **) (cur + 8))->flags |= 0x20000000 | 0x40;
                    }
                    if (*(Actor **) (cur + 0xC) != NULL) {
                        (*(Actor **) (cur + 0xC))->flags |= 0x20000000 | 0x40;
                    }
                    (*(Actor **) (cur + 0x10))->flags |= 0x20000000 | 0x40;
                }
                (*(Actor **) (cur + 0x14))->flags |= 0x20000000 | 0x40;
                cur += 0xA0;
            }
        }

        {
            u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
            Actor *anim;
            Actor *child1;
            SceneView *view;
            s32 slot;

            rec[0] = rec[1];
            anim = *(Actor **) (rec + 0x10);
            child1 = *(Actor **) (rec + 4);
            *(u8 **) ((u8 *) anim->extraData + 0x118) = rec + 0x40;

            slot = ctx[0x803];
            if (g_actorTable[6] != NULL) {
                ShapeRecord *shape = g_scene->shapeTable->entries[g_actorTable[6]->shapeIndex].shape;
                ShapePrimitive *prim = &shape->firstPrimitive;
                s32 j;

                if (slot > 7) {
                    slot = 7;
                }
                for (j = 0; j < shape->primitiveCount; j++) {
                    DrawItemList *texSlot = GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);

                    texSlot->defaultChanColor.rgba.r = lbl_8016E4F0[slot * 4];
                    texSlot->defaultChanColor.rgba.g = lbl_8016E4F0[slot * 4 + 1];
                    texSlot->defaultChanColor.rgba.b = lbl_8016E4F0[slot * 4 + 2];
                    prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
                }
            }

            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 4), 0);
            if (*(Actor **) (rec + 8) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 8), 0);
            }
            if (*(Actor **) (rec + 0xC) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 0xC), 0);
            }
            FireActorMovementEvent(anim, 0);
            lv->flags &= 0xBFFFFFFC;
            view = ActivateSceneView(scene, 0);
            view->status = 1;
            fn_800BDA6C(view);
            SetupVec3AddPairedSingle(view, child1, 0.0f, 1.0f, 0.0f);
            OrbitSceneViewCamera(view, &child1->rot[2], 1);
            *(Vec *) (ctx + 0x318) = anim->pos;

            switch (g_strokePlayThrowKind) {
            case 1:
                SetStrokePlayScriptedShot(ctx, anim, 20.93628f, 14.90487f, 0.882194f, 0.470887f, -0.882194f);
                break;
            case 2:
                SetStrokePlayScriptedShot(ctx, anim, 21.9937f, 16.4121f, 0.851773f, 0.523911f, -0.851773f);
                break;
            case 9:
                SetStrokePlayScriptedShot(ctx, anim, 36.2648f, 22.680637f, 0.995752f, -0.092077f, -0.995752f);
                break;
            case 19:
                SetStrokePlayScriptedShot(ctx, anim, 12.355512f, 19.747566f, 0.382463f, 0.923971f, -0.382463f);
                break;
            case 20:
                SetStrokePlayScriptedShot(ctx, anim, 17.724463f, 11.477806f, 0.941591f, 0.336759f, -0.941591f);
                break;
            }

            *(f32 *) (ctx + 0x324) = anim->rot[2].x;
            *(f32 *) (ctx + 0x328) = 0.0f;
            *(f32 *) (ctx + 0x32C) = anim->rot[2].z;
            NormalizeVec3(ctx + 0x324);
            ScaleVec((Vec *) (ctx + 0x330), (Vec *) (ctx + 0x2E8), 0.5f * *(f32 *) (ctx + 0x2F4));

            *(f32 *) (ctx + 0x310) = *(f32 *) ((u8 *) anim->extraData + 0x18);
            *(f32 *) (ctx + 0x30C) = -0.7853982f;
            *(f32 *) (ctx + 0x300) = CalcProjectileSpeed(20.0f * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) = *(f32 *) (ctx + 0x300) * g_throwSpeedScales[rec[0x67]];
            if (*(s32 *) (ctx + 0x29C) == 0xC) {
                *(f32 *) (ctx + 0x300) = *(f32 *) (ctx + 0x300) * 1.3f;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);

            switch (g_strokePlayThrowKind) {
            case 1:
                *(f32 *) (ctx + 0x300) = 5.358029f;
                break;
            case 2:
                *(f32 *) (ctx + 0x300) = 4.0f;
                break;
            case 9:
                *(f32 *) (ctx + 0x300) = 5.324727f;
                break;
            case 19:
                *(f32 *) (ctx + 0x300) = 4.56843f;
                break;
            case 20:
                *(f32 *) (ctx + 0x300) = 4.495688f;
                break;
            }

            *(f32 *) (ctx + 0x388) = 0.0f;
            *(f32 *) (ctx + 0x314) = *(f32 *) (rec + 0x4C);
            {
                f32 dist;
                Vec delta;
                u8 *teePos;

                SubVec(&delta, (Vec *) (ctx + 0x318), (Vec *) (ctx + 0x2DC));
                dist = ComputeXZDistance(&delta.x);
                if (dist < 2.0f) {
                    lv->flags |= 1;
                } else {
                    lv->flags &= ~1;
                }

                teePos = ctx + 0x354;
                for (;;) {
                    s32 done = 1;

                    if (CalcProjectileRange(*(f32 *) (ctx + 0x300), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310)) > dist) {
                        f32 sinV;
                        f32 cosV;
                        f32 dz;
                        f32 gate;

                        dz = *(f32 *) (ctx + 0x2E0) - *(f32 *) (ctx + 0x31C);
                        SinCosPoly(&sinV, &cosV, -*(f32 *) (ctx + 0x30C));
                        gate = 2.0f * (cosV * (dist * sinV) - cosV * (dz * cosV));
                        if (gate > 0.0f) {
                            f32 quotient = (9.81f * *(f32 *) (ctx + 0x310)) / gate;

                            *(f32 *) (ctx + 0x300) = dist * FastSqrt(quotient);
                            if (!(lv->flags & 1)) {
                                if (*(f32 *) (ctx + 0x300) > *(f32 *) (ctx + 0x304)) {
                                    *(f32 *) (ctx + 0x300) = *(f32 *) (ctx + 0x304);
                                } else if (*(f32 *) (ctx + 0x30C) < -1.4835298f) {
                                    u16 hitStep;

                                    if (*(void **) (ctx + 0x378) == NULL) {
                                        *(void **) (ctx + 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
                                    }
                                    if (FindProjectileGroundHits((MotionSweep *) (ctx + 0x300), teePos, &hitStep) > 0 && hitStep < *(s16 *) (ctx + 0x37C)) {
                                        done = 0;
                                        *(f32 *) (ctx + 0x30C) = *(f32 *) (ctx + 0x30C) - 0.17453294f;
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

            if (*(void **) (ctx + 0x378) != NULL) {
                FreeIndexedElementArray(*(void **) (ctx + 0x378));
                *(void **) (ctx + 0x378) = NULL;
            }
            *(s32 *) (ctx + 0x294) = 0;
            lv->phaseFrames = lv->phaseFrames + 1;
        }
    }

    if (pad == NULL || ctx[1] != 1 || (pad->trg & 0x100)) {
        return 1;
    }

    {
        s32 magX = abs(pad->prevStickX) - 4;
        s32 magY = abs(pad->prevStickY) - 4;

        if (magX > 0 || magY > 0) {
            if (pad->prevStickX < 0) {
                magX = -magX;
            }
            if (pad->prevStickY < 0) {
                magY = -magY;
            }
        } else {
            magX = 0;
            magY = 0;
        }
        SteerActorWithStick(lv->players[lv->activePlayer].field0x18[0], magX, magY, g_scene->activeView);
    }
    return -1;
}

/**
 * @note Address: 0x80093C88
 * @note Size: 0xD8
 * @note Match: 100% (TRUE)
 *
 * `lbl_8016E4BC[7]`, stroke play's throw result phase. With a pad it just
 * runs UpdateSuddenDeathThrowResult. Without one it runs it on a zeroed pad
 * that the throw kind (`g_strokePlayThrowKind`) presses for it: kind 15 presses
 * 0x100 and 16 presses 0x200, both resetting the kind, kind 14 only resets
 * it, and kind 17 resets it and ends the phase with 1 without running the
 * update.
 */
s32 AutoAdvanceStrokePlayThrowResult(void *ctx, PadSlot *pad, f32 dt) {
    PadSlot fakePad;

    if (pad != NULL) {
        UpdateSuddenDeathThrowResult(ctx, pad, dt);
        goto done;
    }

    memset(&fakePad, 0, sizeof(PadSlot));
    switch (g_strokePlayThrowKind) {
    case 14:
        g_strokePlayThrowKind = 0;
        break;
    case 15:
        fakePad.trg = 0x100;
        g_strokePlayThrowKind = 0;
        break;
    case 16:
        fakePad.trg = 0x200;
        g_strokePlayThrowKind = 0;
        break;
    case 17:
        g_strokePlayThrowKind = 0;
        return 1;
    }
    UpdateSuddenDeathThrowResult(ctx, &fakePad, dt);
done:
    return -1;
}

/**
 * @note Address: 0x80093D60
 * @note Size: 0x690
 * @note Match: 83.24% (fuzzy)
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `update` - structurally the
 * CLOSEST match anywhere in the project to Champion mode's own real
 * `UpdateLevelState` (game/LevelStateUpdate.c), not a simplified
 * "bumper screen" clone like Attract Mode's own update:
 *
 * 1) Has the SAME "message pending" branch Champion's own update has
 *    (`ctx[0x8618] == 0` gates the full per-frame dispatch/gameplay tick,
 *    else a lighter `DismissLevelMessageOnStart` tail runs instead) - Attract Mode's own
 *    update has NO such branch at all (see that file's own top comment).
 *
 * 2) The "should dispatch run this frame" decision (Champion's own
 *    inlined reset-combo/terminal-state check) is factored out into a real
 *    shared helper, `IsLevelMessageHoldingDispatch` (game/DismissLevelMessageOnStart.c) -
 *    same reset-combo mask (0x1600), same 5 terminal states (5/7/8/9/0xA).
 *
 * 3) Dispatches through `lbl_8016E4BC`, the SAME generic per-"kind"
 *    claim/aim/resolve table Attract Mode's own separate table is a sibling
 *    of (see the typedef comment above) - ALWAYS the same 3-arg
 *    `(ctx, activePad, dt)` `bctrl` shape (confirmed via disasm across all
 *    3 branches). `activeSlot==-1` passes `NULL` for `activePad`.
 *    `GetActiveWidgetRecordMask()!=0` temporarily zeroes the active pad's own
 *    `held`/`trg` fields for the DURATION of the call only (saved before,
 *    restored immediately after - confirmed via disasm, not a 4th/5th
 *    argument the way m2c's own raw output mis-renders it), suppressing
 *    that one substate handler's view of newly-pressed buttons for this
 *    frame. No universal "any button exits" mechanic anywhere (confirmed:
 *    no `g_nextGameStateIndex`/`g_gameStateFlags` write anywhere in this
 *    function) - unlike Attract Mode, this state does NOT auto-bail to the
 *    loading screen on input.
 *
 * 4) `g_useEventTick`/`lbl_8029C148`/`g_strokePlayRamp` are 3 more of this
 *    state's own byte/float globals (parallel to Attract Mode's own
 *    `g_attractModeTime` accumulator): when `g_useEventTick` is clear,
 *    `TickChampionSceneFrame` ticks the scene normally; when set, the SAME
 *    per-frame tick instead runs through
 *    `UpdateActorEventRecords(g_scene->eventRecords)` (gated on
 *    `g_scene->eventRecords != NULL`, the SAME per-scene
 *    sub-struct `StartActorEvent`/`WriteS16RecordFields` reference elsewhere in this
 *    mode) - a real, confirmed alternate actor-tick path not present in
 *    Attract Mode's or Champion's own update at all. `lbl_8029C148` gates
 *    which direction `g_strokePlayRamp` ramps (toward `1.0f`=1.0 via
 *    `0.1f`, or toward 0 via `0.05f`) - real purpose
 *    unconfirmed (kept as a raw ramp, no guessed semantic name).
 *
 * The live-gameplay tick (per-level timer at `ctx+0x384`, "state 6"
 * countdown at `ctx+0x778`/`ctx+0x8604`, `TickChannelApproachValues`,
 * `UpdateActiveWidgetRecords`/`UpdateActivePadTriggerPopupRecords` fed pad slot 0's own `trg` directly - NOT an
 * OR across every active player like Champion's own equivalent block -,
 * and the shadow-quantization `SplitFloatToInt` call) is otherwise
 * structurally identical to Champion's/Attract Mode's own equivalent block.
 *
 * The draw path is Champion's OWN full draw path, not Attract Mode's
 * reduced one: `DrawChampionSceneFrame`/`DrawPlayerParticleItems`/`DrawLevelSlotHighlights`, the same trail-
 * quantization block (hand-transcribed `ps_mul` asm island, see
 * `kero_ps_math_asm_blocks` memory), `SetRenderOption`
 * (`Z_COMPARE_ENABLE`/`Z_UPDATE_ENABLE` toggled off then back on around the
 * draw, exactly bracketing `DrawActiveWidgetRecords`/the `g_strokePlayRamp`-gated
 * `DrawStrokePlayOverlayPanel` call - NOT present in Champion's own update at this exact
 * position, a real StrokePlay-specific bracket), `DrawCameraTargetBillboard`,
 * `DrawChampionOverlay`, `DrawLevelTickQuad`, `fn_8006DEA4`, and the same
 * `DrawFormattedLevelMessage`/`DrawIndexedLevelBox` pending-message formatting tail gated on
 * `ctx[0x8618]`.
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * still-unnamed `fn_` callees) - real control flow/field offsets/call
 * shapes above are all confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800901FC_text.s), not guessed.
 *
 * NonMatching: a 24-byte size difference right at the function's very
 * end, not a missing/wrong call.
 */
void UpdateLevelStateStrokePlay(s32 elapsedFrames) {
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
            if (IsLevelMessageHoldingDispatch(ctx, activePad, 0.033333335f) == 0) {
                s32 newState;

                if (activeSlot == -1) {
                    newState = table[ctx[0]](ctx, NULL, 0.033333335f);
                } else if (GetActiveWidgetRecordMask() != 0) {
                    /* Temporarily zero the active pad's own held/trg fields
                     * for the duration of this ONE call only (saved before,
                     * restored immediately after) - confirmed via disasm;
                     * still the SAME 3-arg (ctx, activePad, dt) call shape
                     * as the other 2 branches, not a different signature. */
                    u32 savedHeld = activePad->held;
                    u32 savedTrg = activePad->trg;

                    activePad->trg = 0;
                    activePad->held = 0;
                    newState = table[ctx[0]](ctx, activePad, 0.033333335f);

                    activePad->held = savedHeld;
                    activePad->trg = savedTrg;
                } else {
                    newState = table[ctx[0]](ctx, activePad, 0.033333335f);
                }

                if (newState >= 0 && newState != ctx[0]) {
                    ctx[1] = ctx[0];
                    ctx[0] = (u8) newState;
                    *(s8 *) (ctx + 2) = 0;
                    *(f32 *) (ctx + 0x70C) = 0.0f;
                }

                UpdateSlotModeIntegrator(ctx + 0x460, 0.033333335f);

                if (*(u32 *) (ctx + 4) & 0x40000000) {
                    f32 t = *(f32 *) (ctx + 0x384) - 0.02f;
                    *(f32 *) (ctx + 0x384) = t;
                    if (t < 0.0f) {
                        *(f32 *) (ctx + 0x384) = t + 1.0f;
                    }
                }

                if (ctx[0x778] == 6) {
                    *(f32 *) (ctx + 0x8604) = *(f32 *) (ctx + 0x8604) + 0.033333335f;
                    if (*(f32 *) (ctx + 0x8604) >= 5.0f) {
                        ctx[0x778] = 0;
                    }
                }
            }

            Nop_8000B678(*(PadSlot **) (ctx + 0x2BC));
            Nop_8000B678(*(PadSlot **) (ctx + 0x2C0));
            Nop_8000B678(*(PadSlot **) (ctx + 0x2C4));
            Nop_8000B678(*(PadSlot **) (ctx + 0x2C8));

            if (g_useEventTick == 0) {
                TickChampionSceneFrame(g_scene, 0.033333335f);
            } else if (g_scene->eventRecords != NULL) {
                UpdateActorEventRecords(g_scene->eventRecords);
            }

            TickChannelApproachValues(ctx + 0x808, 0.033333335f);
            {
                s32 trg0 = (*(PadSlot **) (ctx + 0x2BC))->trg;
                UpdateActiveWidgetRecords(trg0, 0.033333335f);
                UpdateActivePadTriggerPopupRecords(trg0, 0.033333335f);
            }
        } else {
            DismissLevelMessageOnStart(ctx, *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC));
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
        AccumulateOptionalFloat((f32 *) *(ScaleRecord **) (ctx + 0x85F4), 0.033333335f);
        CallPerEligiblePlayerSlot(ctx, (s32) g_scene);
        AdvanceRumbleWaveforms(g_padRumbleChannels, 0.033333335f);

        if (lbl_8029C148 != 0) {
            f32 t = g_strokePlayRamp + 0.1f;
            g_strokePlayRamp = t;
            if (t > 1.0f) {
                g_strokePlayRamp = 1.0f;
            }
        } else {
            f32 t = g_strokePlayRamp - 0.05f;
            g_strokePlayRamp = t;
            if (t < 0.0f) {
                g_strokePlayRamp = 0.0f;
            }
        }

        {
            s32 intPart;
            f32 shadow = g_scene->elapsedTime * *(f32 *) (ctx + 0x2F4);
            *(f32 *) (ctx + 0x860C) = -SplitFloatToInt(&intPart, shadow);
        }
    }

    DriveRumbleMotor(g_padRumbleChannels, (((g_currentSaveSlot->flags) >> 2) & 1));

    if (ctx[0] >= 1 && ctx[0] < 5) {
        PlayerRecord *player = (PlayerRecord *) (ctx + (s32) ctx[0xE] * 0xA0);
        g_scene->focusNode = player->field0x24;
    } else {
        g_scene->focusNode = NULL;
    }

    UpdateRotatingTexMatrix();
    ResetRenderState();
    DrawChampionSceneFrame(g_scene);
    DrawPlayerParticleItems(ctx, g_scene);
    DrawLevelSlotHighlights(ctx, (s32) g_scene);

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
            if (t < 1.0f) {
                t = t + 0.033333335f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                *(f32 *) (ctx + 0x450) = t;
            }

            if (*(u32 *) (ctx + 4) & 2) {
                *(f32 *) (ctx + 0x440) = 1.0f;
                *(f32 *) (ctx + 0x444) = 0.0f;
                *(f32 *) (ctx + 0x448) = 0.0f;
                *(f32 *) (ctx + 0x44C) = 1.0f;
            } else {
                *(f32 *) (ctx + 0x440) = 0.0f;
                *(f32 *) (ctx + 0x444) = 1.0f;
                *(f32 *) (ctx + 0x448) = 0.0f;
                *(f32 *) (ctx + 0x44C) = 1.0f;
            }
        } else {
            t = *(f32 *) (ctx + 0x450);
            if (t > 0.0f) {
                t = t - 0.033333335f;
                if (t < 0.0f) {
                    t = 0.0f;
                }
                *(f32 *) (ctx + 0x450) = t;
            }
        }

        {
            s32 packed;

            if (*(f32 *) (ctx + 0x450) > 0.0f) {
                f32 in4[4];
                f32 out4[4];

                in4[0] = 1.0f;
                in4[1] = 1.0f;
                in4[2] = 1.0f;
                in4[3] = 1.0f;
                LerpScreenFadeOverlay(out4, in4, (f32 *) (ctx + 0x440), t);

                QuantizeColor4f((u8 *) &packed, out4);
            } else {
                packed = -1;
            }

            DrawChampionTrailMarkerDecal(trail, ctx + 0x318, ctx + 0x354, ctx + 0x360, packed, 1.0f);
        }
        DrawChampionAimRibbon(ctx + 0x300, (*(u32 *) (ctx + 4) >> 1) & 1);
    }

    DrawCameraTargetBillboard(ctx, g_scene);
    SetTextRenderState();
    DrawChampionOverlay(ctx);
    DrawLevelTickQuad();
    fn_8006DEA4();

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);

    if (ctx[0] == 7) {
        DrawAttractModeThrowMarkerBoard(ctx + 0x808);
        SetTextRenderState();
    }

    DrawActiveWidgetRecords();
    DrawStrokePlayPopupRecords();
    if (g_strokePlayRamp > 0.0f) {
        DrawStrokePlayOverlayPanel(g_strokePlayRamp);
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
            DrawIndexedLevelBox((u32) ((v | ~3) - ((u32) (v - 3) >> 1)) >> 31, (s8) ctx[0x861A]);
        }
    }

    RestoreRenderState();
    FinishFrameCopy();
}

 /* per-player character/costume selection lookup, see game/LevelStateAttractMode.c's own comment */

/**
 * @note Address: 0x800945BC
 * @note Size: 0x514
 * @note Match: 83.51% (fuzzy)
 *
 * Game state 0x11 (GAME_STATE_STROKE_PLAY)'s `init` - a near-verbatim
 * sibling of game/LevelStateAttractMode.c's own InitLevelStateAttractMode
 * (itself a sibling of Champion mode's InitLevelState): allocates and
 * zeroes the same 0x86B0-byte `g_levelData` blob, copies the same
 * course/mode byte pair out of `g_levelTransitionParams` (`+0x85F0`=course
 * index, `+0x85F1`=mode byte), streams the course's asset table
 * synchronously via `LoadStateScene` (no DVD-streaming state machine, exactly
 * like Attract Mode's own init - no `LoadDvdAssetEntry`/`SetAsyncDvdRead`/
 * worker-thread creation anywhere in this function either), and performs the
 * same per-player registration / zone-descriptor copy / entity-template
 * spawn / per-player costume-claim sequence.
 *
 * This state is reached as a genuine, DELIBERATE alternative to Champion
 * mode - NOT an accident of course-index arithmetic the way Attract Mode is.
 * `game/LogoState.c`'s own real `UpdateLogoState` switches on
 * `g_pendingPlayMode` (0 = Champion, 1 = Attract Mode, 2 = Stroke Play) to pick
 * `g_nextGameStateIndex`, and `game/ActorEventHandlerCluster_8002A358.c`'s
 * own `fn_8002A3EC` (a real, already-decompiled entry of the
 * `g_actorEventOpcodeTable` 508-entry table) explicitly sets
 * `g_pendingPlayMode = (lbl_8029C156 != 0) ? 2 : 0` - i.e. some real, scripted
 * in-game trigger (an actor-event record, not yet traced to a specific
 * NPC/menu) deliberately chooses between starting a Champion run or a
 * Stroke Play run via a single parameter. This is the strongest evidence in
 * the project that GAME_STATE_STROKE_PLAY is a real, intentionally
 * implemented alternate ruleset, not leftover/misassigned content.
 *
 * 5 confirmed real structural differences from Attract Mode's own init
 * (itself already a documented sibling of Champion's, see that file's own
 * top comment for the shared baseline):
 *
 * 1) A UI-rect setup call with NO parallel anywhere else in the project:
 *    `WriteS16RecordFields(g_scene->0x44, 0, 0xDD, 0x2B, 0x13, 4)` - this is
 *    `WriteS16RecordFields`'s ONLY call site in the entire retail binary (confirmed
 *    via a whole-.text `bl WriteS16RecordFields` search). `WriteS16RecordFields` itself
 *    (0x80134AC8, size 0x20) writes 4 s16 values into a stride-8 record at
 *    `base + index*8 + 0x4EC` - `g_scene->0x44` is the SAME
 *    per-scene sub-struct `StartActorEvent`/`BindActorEventRecord`'s own dispatch
 *    shape already reads elsewhere (see game/FinishHitReaction.c/
 *    game/UpdateWobbleSpring.c), allocated via
 *    game/AllocActorEventRecords.c's own 0x530-byte header + N*0x42C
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
 * 4) No "already-shuffled round-data" special case: Attract Mode's own init
 *    has an extra block (gated on `lbl_8029BD80`) that feeds a pre-shuffled
 *    `NewGameSetup.c` course-table entry into the newly spawned main actor's
 *    height/pitch fields when this level was entered via the "Start a game"
 *    flow. StrokePlay's init has NO such block anywhere - it goes straight
 *    from the per-player registration loop into the entity-spawn loop.
 *
 * 5) Also zeroes a field at `ctx+0x11C` (real semantic unconfirmed, kept as
 *    a raw offset store), alongside the usual `ctx+0x7C` clear at the very
 *    end - Attract Mode's own init has no equivalent `ctx+0x11C` store.
 *    CORRECTED 2026-09-06: this bullet used to also claim
 *    `CreateFadeTask()`/`ctx+0x2A4` was StrokePlay-exclusive - it is
 *    NOT; that was a real bug in game/LevelStateAttractMode.c (a whole
 *    missing call, now fixed there too, see that file's own top comment) -
 *    both states genuinely call it.
 *
 * Also confirmed IDENTICAL to Attract Mode's init: the `StartActorEvent`
 * dispatch call shape (`StartActorEvent(g_scene->0x44,
 * g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx->0xF)`, gated on that same u16 being
 * non-zero - m2c mis-renders this call by dropping the 2nd argument, the
 * SAME known "wrong call argument" class this project has hit before;
 * ground-truth disasm at 0x80094A0C-0x80094A1C confirms all 4 real
 * arguments), the `ResetScene`/`AllocActor(3,0,-1)`/
 * `TurnSlot7ToRandomHeading`/`InitThrowResultScreen`/`SetupVec3AddPairedSingle`/`AllocScaleRecord`/
 * `SetScreenFadeOverlayThresholds` tail sequence, and the shared screen-fade overlay
 * (`g_screenFadeOverlay`) setup. One real ORDERING difference from Attract Mode:
 * `ResetScene(g_scene)` runs AFTER the heap alloc/memset/
 * `ctx[0]=0` here (confirmed via disasm), whereas Attract Mode's own init
 * runs it BEFORE the alloc.
 *
 * Unlike Attract Mode's init, this function never calls `GetCoursePlanetIndex` or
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
 * 1) `LoadStateScene`'s 4th arg (asset-load completion callback) was the WRONG
 *    function - `PickAttractModeKinds` (Attract Mode's own distinct callback,
 *    copy-pasted from that sibling file) instead of the real
 *    `PickStrokePlayKinds` (confirmed via the real relocation at this call site's
 *    own `lis`/`addi` pair).
 * 2) `WriteS16RecordFields`'s call was missing a genuine (if dead-in-the-callee) 7th
 *    argument - ground-truth disasm shows `li r9,0` immediately before the
 *    call even though the 0x20-byte callee body never reads r9; the real
 *    signature takes 7 args.
 * 3) The entity-spawn loop's rotation-matrix setup was calling
 *    `RotYToMtx44` with a bogus m2c-guessed 3-arg signature
 *    (`(spawn, sub, s32)`) and then `memcpy`-ing 8 floats straight out of
 *    the per-entity TEMPLATE record into the spawned object's own rotation
 *    field - reading uninitialized/wrong template bytes instead of a real
 *    computed rotation, a genuine gameplay-visible spawn-orientation bug.
 *    `RotYToMtx44`'s real, project-wide-confirmed signature is `void *
 *    RotYToMtx44(Mtx44 dst, f32 farg0)` (a Y-axis rotation-matrix builder,
 *    see game/BuildRotationMatrices.h) - the real call builds a LOCAL Mtx44
 *    from the per-course carousel angle at `tmpl+0x14`, then copies its 3x3
 *    upper-left submatrix into the object's own `+0x44` field, exactly
 *    matching the already-confirmed sibling spawn loop in
 *    game/WorldHubStateInit.c. `sub` (obj->0x74) is NOT one of
 *    RotYToMtx44's arguments at all - the 2 `sub->` stores right before the
 *    call are unrelated, separate field writes.
 *
 * LevelStateAttractMode.c's own entity-spawn loop has the textually
 * IDENTICAL memcpy-based bug (same wrong RotYToMtx44 signature/call shape)
 * - fix there too, not just here.
 *
 * Remaining gap after these 3 fixes is a real, chased-but-unresolved
 * register-allocation tie-break: retail caches `g_scene` into ONE
 * callee-saved register (r28) for the WHOLE function (reused at
 * ResetScene/LoadStateScene/InitObjectPoolNodes/SpawnSceneModel/
 * the 2 `->0xC` field reads), while re-reading the raw global fresh only at
 * the 2 `->0x44` field reads (WriteS16RecordFields/StartActorEvent's args) - reproduced
 * here via a local `scene` variable read at the same early point in
 * the function (before `Z_Malloc`), used at the same call sites,
 * leaving the 2 `->0x44` reads as raw `g_scene` reads. This closed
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

    u8 *ctx;
    s32 i;
    s32 channel;
    Scene *scene;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    g_strokePlayThrowKind = 0;
    scene = g_scene;

    ctx = (u8 *) Z_Malloc(0x86B0);
    g_levelData = (LevelData *) ctx;
    memset(ctx, 0, 0x86B0);
    ctx[0] = 0;

    ResetScene(scene);
    SetTaskManagerSlot(0, GetResourceSlot(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    WriteS16RecordFields((void *) g_scene->eventRecords, 0, 0xDD, 0x2B, 0x13, 4, 0);

    ctx[0x85F0] = g_levelTransitionParams.courseIndex;
    ctx[0x85F1] = g_levelTransitionParams.exitReason;

    for (channel = 7; channel >= 4; channel--) {
        StopAmbientTrack(channel);
    }

    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[(s32) g_levelTransitionParams.courseIndex], TRUE, PickStrokePlayKinds);
    InitObjectPoolNodes(scene, ctx + 0x1164, 0);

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
        u8 controllerType = g_currentSaveSlot->controllerType;
        g_levelTransitionParams.players[0].fieldA = controllerType;
        g_levelTransitionParams.players[1].fieldA = controllerType;
    }

    ctx[0xC] = 0;
    {
        LevelTransitionPlayerRecord *player = g_levelTransitionParams.players;

        for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
            SpawnLevelPlayer(ctx, i, player);
            player++;
            ctx[0xC] = (u8) (ctx[0xC] + 1);
        }
    }

    /* Course entity spawn loop, the same as Attract Mode's. */
    for (i = 0; i < (s32) g_resolvedCourseHandle.courseCount; i++) {
        u8 *tmpl = (u8 *) &g_resolvedCourseHandle.templates[i];
        u8 kind = tmpl[0];
        void *obj = SpawnSceneModel(scene, &g_courseEntityModels[kind - 1].msfPath, g_courseEntityModels[kind - 1].name);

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
                    g_actorTable[(field2 * 4 & 0x3FFFC) / 4] = obj;
                }
            }

            *(f32 *) ((u8 *) sub + 0x18) = 1.0f;
            *(s16 *) ((u8 *) sub + 0x78) = (s16) tmpl[0];

            /* BUG FIX: this was previously calling RotYToMtx44 with the
             * wrong signature/args (`RotYToMtx44(spawn, sub, *(s32*)(tmpl+
             * 0x14))`, a bogus 3-arg m2c guess) and then memcpy'ing 8 floats
             * straight out of the template record (tmpl+0x18) into obj's own
             * rotation-matrix field - reading uninitialized/wrong template
             * bytes instead of a real rotation matrix. RotYToMtx44's real,
             * confirmed signature is `void *RotYToMtx44(Mtx44 dst, f32
             * farg0)` (see game/BuildRotationMatrices.h) - a Y-axis
             * rotation-matrix builder. Ground-truth disasm confirms `sub` is
             * NOT one of its arguments (the 2 sub-> stores just above are
             * unrelated, separate field writes); the real dst is a LOCAL
             * Mtx44 stack buffer, and farg0 is `tmpl+0x14` read as a float
             * (the per-course carousel angle), matching the confirmed sibling
             * spawn loop in game/WorldHubStateInit.c exactly. The 3x3
             * upper-left submatrix (skipping each row's own 4th column) is
             * then copied into obj's own +0x44 rotation field - real
             * gameplay-visible spawn-rotation bug, not a register tie-break. */
            RotYToMtx44(rotMtx, *(f32 *) (tmpl + 0x14));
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

    LoadLevelTextureSets(ctx);
    SetSyncDvdRead();

    /* Load each player's character voice bank unless it is already loaded. */
    for (i = 0; i < (s32) g_levelTransitionParams.playerCount; i++) {
        u8 pick = lbl_8016E4A8[((u8 *) &g_levelTransitionParams)[4 + i]];
        if (FindAmbientTrackChannel(g_sfxBanks[pick].id) == -1) {
            LoadAndPlayAmbientTrackFromDvd(i + 4, pick);
        }
    }

    /* BUG FIX: was a truncating `ctx[0x2A0] = (u8) ...` byte store - real
     * disasm shows `stw r3, 0x2a0(r27)`, a full 32-bit word store. */
    *(Actor **) (ctx + 0x2A0) = SpawnSparkleNode();
    *(void **) (ctx + 0x2A4) = CreateFadeTask();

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
        TurnSlot7ToRandomHeading(ctx, -1, flags, actorObj);
    }

    *(s16 *) (ctx + 0x2CC) = 0x5DC;
    InitThrowResultScreen(ctx + 0x808);
    *(s32 *) ((u8 *) scene->activeView + 0x2F0) = 1;
    SetupVec3AddPairedSingle(scene->activeView, ctx + 0x18, 0.0f,
        1.0f, 0.0f);
    *(f32 *) (ctx + 0x8600) = 25.0f;
    ClearConfigStateHead(ctx + 0x10000);
    ClearLevelTickBlob();
    *(ScaleRecord **) (ctx + 0x85F4) = AllocScaleRecord();

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
    }

    colorStart.c = kFadeColorBlackOpaqueStrokePlay;
    colorEnd.c = kFadeColorBlackTransparentStrokePlay;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);

    g_screenFadeOverlay.flags |= 1;
    *(s32 *) (ctx + 0x11C) = 0;
    *(s32 *) (ctx + 0x7C) = 0;

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x80094AD0
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * Picks a result code 0 to 3 for the case `kind` (0 to 2, else 0), each
 * falling through to "1 unless g_strokePlayFrozenPower is below 0.25": kind 0 gives 2
 * when g_strokePlayFrozenPower has reached 1.0; kind 1 gives 3 when lbl_8029C154 is
 * set and 2 when the active player's float at +0x80 is below 4.0; kind 2
 * gives 3 when lbl_8029C141 is above 1 and 2 when it is 1.
 */
s32 fn_80094AD0(s32 kind) {
    switch (kind) {
    case 0:
        if (g_strokePlayFrozenPower >= 1.0f) {
            return 2;
        }
        return !(g_strokePlayFrozenPower < 0.25f);
    case 1:
        if (lbl_8029C154 != 0) {
            return 3;
        }
        if (*(f32 *) ((u8 (*)[0xA0]) ((u8 *) g_levelData + 0x80))[*((u8 *) g_levelData + 0xE)] < 4.0f) {
            return 2;
        }
        return !(g_strokePlayFrozenPower < 0.25f);
    case 2:
        if (lbl_8029C141 > 1) {
            return 3;
        }
        if (lbl_8029C141 == 1) {
            return 2;
        }
        return !(g_strokePlayFrozenPower < 0.25f);
    default:
        return 0;
    }
}

/**
 * @note Address: 0x80094BD0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Reads the pending stroke-play throw kind (the value the throw result and
 * the auto-advance switch on); reached from the actor event VM.
 */
s32 GetStrokePlayThrowKind(void) {
    return g_strokePlayThrowKind;
}

/**
 * @note Address: 0x80094BD8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Sets the pending stroke-play throw kind and resets the neighbouring
 * lbl_8029C154/lbl_8029C155 flags and the g_strokePlayPhaseTime timer.
 */
void SetStrokePlayThrowKind(s32 arg0) {

    g_strokePlayThrowKind = arg0;
    lbl_8029C155 = 0;
    lbl_8029C154 = 0;
    g_strokePlayPhaseTime = 0.0f;
}

/**
 * @note Address: 0x80094BF4
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Sets the gate byte that picks the direction of the g_strokePlayRamp ramp in
 * StrokePlayLevelState (unrelated to the throw kind).
 */
void SetStrokePlayRampGate(s32 arg0) {
    lbl_8029C148 = arg0;
}
