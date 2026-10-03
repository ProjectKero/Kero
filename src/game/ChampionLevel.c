#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/pad.h>
#include "main.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/FadeColors.h"
#include "game/GetLanguage.h"
#include "game/ForwardVoidCallToGetDebugStateFlagByte.h"
#include "game/DismissLevelMessageOnStart.h"
#include "game/StartChampionFade.h"
#include "game/Color4f.h"
#include <game/GameState.h>
#include "game/SwapActivePlayerActor.h"
#include "game/RenderSlotAnim.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/PointAimAt.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/Vec3NormalizeH.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GetLevelDataValue.h"
#include "game/AddPlayerSlotFloatDelta.h"
#include "game/AdvanceThrowResultOutcome.h"
#include "game/CalcProjectileRange.h"
#include "game/fn_80011418.h"
#include "game/RebuildCourseBasis.h"
#include "game/PoolNodeList.h"
#include "game/DolphinRuntimeState.h"
#include "game/AlignedMtx44.h"
#include "game/RotatePoint.h"
#include "game/GetStickWorldDirection.h"
#include "game/AllocSnapshotRingSlot.h"
#include "game/RewindSnapshotRing.h"
#include "game/ActorSnapshot.h"
#include "game/AnimSkeleton.h"
#include "game/QuatMath.h"
#include "game/QuatToMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawDebugHighlightRect.h"
#include "game/DrawModelNodes.h"
#include "game/RenderEngine.h"
#include "game/RenderPipelineState.h"
#include "game/SetChannelMtx.h"
#include "game/TransformPoint.h"
#include "game/DrawCameraTargetBillboard.h"
#include "game/Mtx44Identity.h"
#include "game/TevStageSetters.h"
#include <dolphin/gx.h>
#include "game/MtxRowConcat.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/TransformPoints.h"


#include "game/DrawLevelSlotHighlights.h"
#include "game/fn_80088198.h"
#include "game/FlagParentGroup.h"
#include "game/LevelTransitionParams.h"
#include "game/MTRandomFloat.h"
#include "game/InstallChannel6ScrollMtx.h"
#include "game/TurnSlot7ToRandomHeading.h"
#include "game/ModelAsset.h"
#include "game/SpawnAttachedGimmickModels.h"
#include "game/SpawnSceneModel.h"
#include "game/DvdAssetPaths.h"
#include "game/SaveSlotState.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/AimPlayerAtTarget.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/SpawnLevelPlayer.h"


/* Flags every spawned model gets (the catapult lacks 0x20000000). */
#define SPAWNED_MODEL_FLAGS (0x28020000 | 0x40)

/* The player-record fields this fills, relative to its base at
 * ctx + 0x14 + playerIndex * 0xA0. */
#define REC_KIND(rec)           (*(u8 *) ((rec) + 0x03))
#define REC_CHARACTER(rec)      (*(Actor **) ((rec) + 0x04))
#define REC_FROG(rec)           (*(Actor **) ((rec) + 0x10))
#define REC_CATAPULT(rec)       (*(Actor **) ((rec) + 0x14))
#define REC_FROGS(rec)          ((Actor **) ((rec) + 0x18))
#define REC_STATS(rec)          (*(CharacterStats *) ((rec) + 0x24))
#define REC_PRESET(rec)         (*(PlayerKindPreset *) ((rec) + 0x40))
#include "game/PlayUISound.h"
#include "game/ScaleRecord.h"
#include "game/SetScaleRecordType.h"
#include "game/IsScaleRecordFinished.h"
#include "game/UpdateChampionCompletionPhase.h"
#include "game/CurveKey.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/SetupAimTrailMarker.h"
#include "game/UpdateChampionResultsTransitionPhase.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/CopySceneSlotView.h"
#include "game/ActivateSceneView.h"
#include "game/SetUnlockFlag.h"
#include "game/fn_80008A8C.h"
#include "game/TextLinePair.h"
#include "game/PadTriggerPopup.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/PopupItemListCallback.h"
#include "game/UpdateChampionDialogPhase.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/ResourceSlotTable.h"
#include "game/TextureCacheEntry.h"
#include "game/BuildLookAtMtx44.h"
#include "game/SetActorRotFromMtxColumns.h"
#include "game/UnitAxes.h"
#include "game/MTRandom.h"
#include "game/PickCourseKinds.h"
#include "game/AimLevelPlayerAlongDirection.h"
#include "game/FloatEpsilon.h"
#include "game/MotionSweep.h"
#include "game/fabsf.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"
#include "game/fn_800BD6A8.h"
#include "game/StartArcChaseCamera.h"
#include "game/ApplyChampionAimInput.h"
#include "game/AdvanceChampionTurn.h"
#include "game/AimReactionTable.h"
#include "game/InitPadRumbleChannelTable.h"
#include <math.h>
#include "m2c_macros.h"
#include "game/InvokeMarkerCallbackA.h"
#include "doom/z_zone.h"
#include "game/FireActorMovementEvent.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/StartActorEvent.h"
#include "game/fn_800BCBF8.h"
#include "game/SetActorExtraDataFields0x114And0x7E.h"
#include "game/SetSlotModeFlag.h"
#include "game/fn_8001149C.h"
#include "game/ResolvedCourseHandle.h"
#include "game/IsModelAnimPastMarker.h"
#include "game/RewindActorSnapshot.h"
#include "game/StartRandomLob.h"
#include "game/StartWalkerSweep.h"
#include "game/StartWalkerSweepUnscaled.h"
#include "game/StartSceneViewRebound.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/StartSceneViewReactionShot.h"
#include "game/StartSceneViewFollow.h"
#include "game/SetTargetIdAndFlag.h"


#include "game/fn_8004F678.h" /* real canonical 0-arg signature - see that header's own doc comment */
#include "game/ArcSinPoly.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/GetReflectionAngle.h"
#include "game/UpdateChampionSwingPhase.h"
#include "game/IndexedElementArray.h"
#include "game/sweep/fn_80010130.h"
#include "game/InitAspectRatioStructAndPlaySound.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/UpdateChampionPowerPhase.h"
#include <string.h>
#include "game/StartThrowResultScreen.h"
#include "game/GetSkyDomePosition.h"

/* SetupAimTrailMarker's real 4-arg (marker, refPos, dirVec, height) shape was
 * first independently re-derived at THIS call site (ground-truth disasm
 * showed a live r3 - the marker actor just returned by
 * `ActivateSceneView(scene, 1)` immediately above - as a genuine
 * leading argument), later fully confirmed once SetupAimTrailMarker itself was
 * decompiled (game/SetupAimTrailMarker.c) - that file's own top comment has the
 * complete register-role writeup. game/SetupAimTurnState.c's own sibling
 * call site was missing this same leading argument (an uncorrected
 * first-pass transcription, not a genuine shape difference) and has
 * since been fixed to match. */

#include "game/LevelTransitionParams.h"
#include "game/UpdateChampionAimPhase.h"
#include "game/NopCluster_8000B678.h"
#include "game/SettleYOnGround.h"
#include "game/PickNextUnfinishedPlayer.h"
#include "game/SinCosPoly.h"
#include "game/GetTextureCacheSlot.h"
#include "game/SceneViewHelpers.h"
#include "game/SceneCamera.h"
#include "game/FindProjectileGroundHits.h"
#include "game/RunTypeDispatchTableLoop.h"
#include "game/GetEndingStateByte.h"
#include "game/FloatSplitUtil.h"

#include "game/AccumulateOptionalFloat.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/DrawChampionOverlay.h"
#include "game/UpdateSlotModeIntegrator.h"
#include "game/DrawChampionAimRibbon.h"
#include "game/DrawChampionTrailMarkerDecal.h"
#include "game/UpdateRotatingTexMatrix.h"
#include "game/DrawLevelTickQuad.h"
#include "game/TickChannelApproachValues.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/fn_8006CB7C.h"
#include "game/fn_8006DEA4.h"
#include "game/fn_8006E1CC.h"
#include "game/DrawPlayerParticleItems.h"
#include "game/CallPerEligiblePlayerSlot.h"
#include "game/DrawScrollingNameBannerPair.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/TickChampionSceneFrame.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/DriveRumbleMotor.h"
#include "game/AdvanceRumbleWaveforms.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/ConditionalHeapFree2.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/FreeLevelTextureSets.h"
#include "game/CopyPlayerCustomization.h"
#include "game/ReleasePlayerParticleItems.h"
#include "game/ResetScene.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/StepPadRumbleChannels.h"
#include "game/StopAmbientTrack.h"


/* Real 2-arg call shape confirmed via all 3 of this function's own call
 * sites (a field value + a constant 1 flag) - no other project-wide
 * caller exists yet to cross-check. */
/* Real 4th-GPR-arg call shape - the 2nd arg register genuinely holds a
 * dead/reused value at this call site (g_resolvedCourseHandle's own
 * hazardSoundSlot field, left over from the preceding `StartActorEvent` block
 * above), not a
 * freshly-computed real parameter; passed as 0 here (known non-byte-
 * exact residual). See game/UpdateWobbleSpring.c for this same
 * callee's other established 4-arg call shape. */
#include "game/BindActorEventRecord.h"
#include "game/GameStates_3.h"
#include "game/FastSqrt.h"
#include "game/ChampionLevelState.h"
#include "game/AllocActor.h"
#include "game/CreateFadeTask.h"
#include "game/FinishChampionLevelLoad.h"
#include "game/SetIndirectWord.h"
#include "game/SpawnSparkleNode.h"
#include "game/ClearConfigStateHead.h"
#include "game/InitThrowResultScreen.h"
#include "game/ClearLevelTickBlob.h"
#include "game/MainLoop.h"
#include "game/DvdReadMode.h"
#include "game/WorkerThread.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/AllocScaleRecord.h"
#include "game/SetTaskManagerSlot.h"

/* fn_800A0C2C/fn_800A0BF0 are now IDENTIFIED (game/WorkerThread.c:
 * CreateWorkerThread/ResumeWorkerThread) - real signatures are
 * `void *CreateWorkerThread(s32 arg)` and
 * `s32 ResumeWorkerThread(void *ctx)`, declared via the real shared
 * game/WorkerThread.h header (included above) rather than a local extern.
 * SetDvdReadMode/SetSyncDvdRead are likewise declared via game/game.h
 * (also included above) rather than local externs. */
#include "game/SetScreenFadeOverlayThresholds.h"




/* Register-tiebreak struct-copy helpers (see kero_register_tiebreak_playbook's
 * "field-to-field assignment can compile as interleaved load-store" lever) -
 * not a claim about the real field semantics of the ranges they cover. */
typedef struct { u32 a, b; } WordPair;


typedef struct { u32 a, b, c; } WordTriple;


extern f32 lbl_8016900C[8]; /* per-"unk67 countdown value" volume/pitch-style scale table */


/* writes a camera Mtx44 */
/* Mtx44 affine-invert, game/AxisAngleToMtx44.c */


/* A character's 7 stat words, copied into the player's record. */
typedef struct CharacterStats {
    u32 words[7];
} CharacterStats;



/* Typed views of two tables sweep data still defines as raw words: the frog
 * models by preset (sweep_data_80167448.c) and the stats by character kind
 * (sweep_data_80168768.c). */
extern ModelAsset lbl_80167700[15];


extern CharacterStats lbl_80168BE8[20];





/* EvaluateCurveChannel's real 4-arg call shape confirmed via this function's own
 * single call site below (kind literal 6 matches game/DrawScrollingNameBannerPair.c's
 * own established 4-arg EvaluateCurveChannel(table, kind, out2, param) call, same
 * literal `6` "kind"). */

extern u32 lbl_80164824[3]; /* see game/GameStates_3.c's own declaration */



























/* Real .sdata2 float constants - referenced by name instead of as C float
 * literals so MWCC emits the SAME existing @sda2-relative loads retail
 * uses. Values confirmed via direct retail DOL float read. */

















































/* real body has no args (game/ForwardVoidCallToGetSoundModeByte.c) -
 * this call site's own local extern below (with its own comment) declares
 * the real s32-arg signature it actually forwards; kept function-local
 * rather than mismatching the shared header. */


/* g_actorTable (the .bss render-slot-handle array, 640 s32
 * entries, 0xA00 bytes, the SAME array ActorEventHandlerCluster_*.c/
 * game/ShopMenuGrid.c already established) has a genuine cross-TU type
 * disagreement between this file's 2 real TUs: UpdateLevelState's own real
 * TU views it as `s32[]` (RECONCILED 2026-09-04: direct disasm at its own
 * real call site, 0x8000cba4: `lis r3,g_actorTable@ha; addi
 * r3,r3,g_actorTable@l; lwz r25,0x1c(r3)`, confirms a plain word
 * load at a fixed +0x1C byte offset from the array base, no different from
 * ShopMenuGrid.c's own `g_actorTable[itemId+10]` pattern - since
 * 0x1C/4 = 7, this is just `g_actorTable[7]`'s bit pattern read
 * back as a cached pointer), while SetupLevelStateTurn's own real TU views
 * it as a raw `void *` base with a +0x18/+0x14 byte offset read instead.
 * MWCC hard-errors on a block-scope extern that redeclares a visible
 * file-scope one with a different type, so neither declaration is kept at
 * file scope here - each function below carries its own function-local
 * extern with its own real type. */




/* CONFIRMED via direct DOL byte read (.sdata:0x8029BFF4, 2 big-endian f32
 * words): {255.0, 255.0}. This resolves the earlier "quantized-normal/
 * color pack" ambiguity in favor of COLOR: 255.0 is the standard 0.0-1.0
 * -> 0-255 UNORM8 scale factor for an RGBA color channel (a normal-vector
 * quantization would typically scale by a signed range like 127 or
 * 32767, not an unsigned 255). Matches the surrounding asm block, which
 * multiplies all 4 components of `out4` (itself built from a uniform
 * fade/alpha multiplier applied to a base RGBA color at ctx+0x440) by
 * this same {255.0, 255.0} pair before the quantized byte store. */





/* Per-champion-state "tick" handler dispatched through lbl_80164760+0x14,
 * indexed by the current state byte (g_levelData[0]) - confirmed via the
 * `lwzx`+`mtctr`+`bctrl` sequence and its exact 4-argument shape (ctx, the
 * active player's PadSlot* or NULL, the table pointer ITSELF as a 3rd
 * argument - unusual but matches the raw disasm exactly, not an m2c
 * artifact -, and the shared per-frame dt). Real handler bodies not yet
 * ported (still all-`fn_` placeholders in the table). */
typedef s32 (*LevelSubStateFn)(void *ctx, PadSlot *pad, void *table, f32 dt);

/**
 * @note Address: 0x8000623C
 * @note Size: 0xA0
 *
 * If the level message hasn't been shown yet (`ctx[0x8619]` clear) and
 * START was just pressed, clears the message-pending flag `ctx[0x8618]` and
 * fades g_screenFadeOverlay with Champion mode's fade colors
 * (`lbl_80164850` -> `lbl_80164860`, kind 2, easing type 2).
 *
 * NonMatching: retail leaves the early return through a separate `b`.
 */
void DismissLevelMessageOnStart(void *ctx_, PadSlot *activePad) {

    u8 *ctx = (u8 *) ctx_;

    GetLanguage();

    if ((s32) ctx[0x8619] != 0) {
        return;
    }
    if (activePad->trg & PAD_BUTTON_START) {
        ctx[0x8618] = 0;
        Nop_800CD024(0);
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &lbl_80164850, &lbl_80164860, 0.2f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
    }
}

/**
 * @note Address: 0x800062DC
 * @note Size: 0x84
 *
 * Whether this frame's per-substate dispatch should wait on the level
 * message: returns 0 (run the dispatch) if the active player (`ctx[0xE]`)
 * has no pad slot, if that pad holds the reset combo START+X+B (which also
 * sets g_resetButtonPressed), or if the substate `ctx[0]` is one of the
 * terminal states 5, 7, 8, 9 or 0xA; otherwise returns the message-pending
 * byte `ctx[0x8618]`. game/LevelStateUpdate.c has the same checks inlined
 * rather than calling this.
 *
 * NonMatching: retail forms the player record's address before loading
 * padSlotIndex (ours indexes with lbzx), and tests the terminal states one
 * at a time where MWCC merges 9 and 0xA into a range check.
 */
s32 IsLevelMessageHoldingDispatch(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *player = (PlayerRecord *) (ctx + ctx[0xE] * 0xA0);
    s8 activeSlot = player->padSlotIndex;

    if (activeSlot == -1) {
        return 0;
    }
    if ((pad->held & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B))
            == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
        g_resetButtonPressed = TRUE;
        return 0;
    }
    if (ctx[0] == 9 || ctx[0] == 0xA || ctx[0] == 5 || ctx[0] == 7 || ctx[0] == 8) {
        return 0;
    }
    return ctx[0x8618];
}

/**
 * @note Address: 0x80006360
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Fades `g_screenFadeOverlay` from `lbl_80164850` to `lbl_80164860`
 * (Champion mode's fade colors, same pair game/StrokePlayLevelState.c's
 * own DismissLevelMessageOnStart uses), kind 2, over a duration/
 * depth pair of pooled constants, then sets its easing type to 2. Was
 * previously unclaimed, address-contiguous right before this file's
 * own GetCoursePlanetIndex; no real caller found via static analysis.
 */
void StartChampionFade(void) {
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &lbl_80164850, &lbl_80164860, 0.2f, 0.1f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
}

/**
 * @note Address: 0x800063B4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Reads `g_levelData`'s own byte at +0x85f0. Returns 0 if it's exactly 0x1d,
 * 4 if it's exactly 0x1c, otherwise `(byte - 8) / 4` (signed division). Real
 * field name/purpose unconfirmed.
 *
 * The final `if (byte || g_levelData) goto calc; else goto calc;` is a
 * deliberate semantically-empty tautology (both arms reach the same label)
 * needed to defeat MWCC's branch-fusion peephole and reproduce retail's
 * separate `bge`+`b` instruction pair - do not simplify it.
 */
s32 GetCoursePlanetIndex(void) {
    s32 byte = *((u8 *) g_levelData + 0x85f0);

    if (byte == 0x1d) {
        goto ret0;
    }
    if (byte >= 0x1d) {
        goto calc;
    }
    if (byte >= 0x1c) {
        goto ret4;
    }
    if (byte || g_levelData) {
        goto calc;
    } else {
        goto calc;
    }
ret4:
    return 4;
ret0:
    return 0;
calc:
    return (byte - 8) / 4;
}

/**
 * @note Address: 0x800063F8
 * @note Size: 0x1C
 * @note Match: 80.71% (fuzzy)
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - unusually, retail itself uses indexed `stbx` here (keeping
 * the base pointer and computed byte offset in separate registers
 * through to the store), while every source form tried (combined
 * expression, struct-array subscript per kero_indexed_load_store_plateau's
 * fix) compiles to a plain immediate-offset `stb` instead - the
 * opposite direction of that plateau. Not chased further. No incoming
 * event args - reads the "current player index" byte at
 * g_levelData+0xE, then sets that player record's own +0x92 byte flag
 * (per-player records are 0xA0 bytes each, per game/GameState.h's
 * g_levelData documentation).
 */
void SetCurrentSlotFlag0x92(void) {
    g_levelData->players[g_levelData->activePlayer].field0x92 = 1;
}

/**
 * @note Address: 0x80006414
 * @note Size: 0x1B8
 * @note Match: 100% (fuzzy)
 *
 * Swaps in a new actor object (`newChannel`) for the active player's own
 * actor object (`PlayerRecord.field0x24` - see that field's own comment
 * in include/game/GameState.h), returning the OLD actor that was
 * previously installed there. Despite the parameter names, this is NOT
 * audio playback-channel machinery - `newChannel`/`oldChannel` are
 * plain actor objects; "channel" is just this project's own informally
 * overloaded term for this kind of lightweight linked game-object
 * pointer. Computed via the active player's own `+0x14` working
 * sub-record (`g_levelData + activePlayer*0xA0 + 0x14`; `rec+0x10` ==
 * `PlayerRecord.field0x24`). Copies 12 words (+0x38..+0x64) from the
 * old actor into the new one (carrying over whatever per-actor state
 * lives there), then copies a 10-word preset entry from
 * `lbl_80168990[kind]` (a small, 0x28-byte-stride table of per-"kind"
 * float parameters) into the record's own +0x40..+0x64 fields.
 * `kind == 0xB` is special-cased to preserve the record's own last
 * preset byte (`field0x7B`) instead of resetting it to a fixed `3`.
 * Finally re-targets both actors' own "target" extra-data sub-object
 * (`+0x74`) so the new actor's target inherits the old one's
 * position/flags/scale, and re-parents it via `SwitchAnimChannel`.
 */
void *SwapActivePlayerActor(s32 kind, void *newChannel) {
    /* Retail evaluates this comparison FIRST, before `kind` gets
     * multiplied into a table offset below - the condition-code result
     * stays live in cr0 across the whole function body, letting the
     * register holding `kind` be freed for reuse by the multiply. */
    s32 isKindB = (kind == 0xB);
    u8 *ctx = (u8 *) g_levelData;
    PlayerKindPreset *preset = &lbl_80168990[kind];
    u8 *rec = ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x14;
    void *oldChannel = *(void **) (rec + 0x10);
    u8 *nc = (u8 *) newChannel;
    u8 *oc = (u8 *) oldChannel;

    /* Retail's real field layout here is a repeating {8-byte pair,
     * 4-byte single} x4 group (confirmed via ground-truth disasm: a
     * genuine load-load/store-store block-copy for the pair half, then
     * a separate load-store for the single half) - not 12 independent
     * word copies. WordPair/WordTriple below are register-tiebreak
     * struct-copy helpers (see kero_register_tiebreak_playbook), not a
     * claim about the real field semantics. */
    {
        WordTriple *d = (WordTriple *) (nc + 0x38);
        WordTriple *s = (WordTriple *) (oc + 0x38);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }

    *(void **) (rec + 0x10) = newChannel;

    /* Same block-copy pattern, but a uniform 8-byte (2-word) stride x5
     * here - retail's disasm shows a consistent load-load/store-store
     * pair for every one of the 5 groups, no interleaved singles. */
    {
        WordPair *d = (WordPair *) (rec + 0x40);
        WordPair *s = (WordPair *) preset;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
    }

    /* Retail physically duplicates the store to +0x67 in both arms
     * instead of sharing one store after a ternary/merge point (see
     * kero_branch_duplication_pattern) - real disasm shows lbz+stb in
     * one arm and li+stb in the other, not lbz/li converging on one
     * shared stb. */
    if (isKindB) {
        *(u8 *) (rec + 0x67) = *(u8 *) (rec + 0);
    } else {
        *(u8 *) (rec + 0x67) = 3;
    }

    *(u32 *) (nc + 0x10) &= 0xDFFFFFBF;
    *(u32 *) (oc + 0x10) |= 0x20000040;

    {
        u8 *newTarget = *(u8 **) (nc + 0x74);
        u8 *oldTarget = *(u8 **) (oc + 0x74);

        *(f32 *) (newTarget + 0x18) = *(f32 *) (rec + 0x40);
        if ((ctx[0x85F0] >= 0x18) && (ctx[0x85F0] < 0x1D)) {
            *(f32 *) (newTarget + 0x18) *= 0.5f;
        }

        *(u32 *) (newTarget + 0) = *(u32 *) (oldTarget + 0);
        newTarget[0x7A] = oldTarget[0x7A];
        newTarget[0x7B] = oldTarget[0x7B];
        SwitchAnimChannel(newChannel, *(s32 *) (oldTarget + 0xBC));
        *(f32 *) (newTarget + 0xC4) = *(f32 *) (oldTarget + 0xC4);
    }

    return oldChannel;
}

/**
 * @note Address: 0x800065CC
 * @note Size: 0x284
 * @note Match: 96.94% (fuzzy)
 *
 * Points the active player's aim at `target`: the point is kept as
 * `aimPoint` and the flat unit direction to it from `aimFrom` as `aimDir`,
 * which becomes the facing of the active player's frog; the rest of its basis
 * is rebuilt from that (side = up x facing, up = facing x side). Its aim marker
 * parts are put back in place (the marker too unless the aim target is locked,
 * flag 1). The view then follows: in view status 1 the eye goal is put on the
 * line behind the frog at the eye's current distance and the view is flagged
 * 2; in status 3 the arc-chase eye point is kept on that line likewise, with
 * its height left alone. Other statuses are left as they are.
 *
 * NonMatching: register numbering only. Every saved GPR/FPR comes out in the
 * reverse order of retail's (levelData r28, view r29, rec r30, frog r31).
 */
void PointAimAt(Vec *target) {
    LevelData *lv = g_levelData;
    SceneView *view;
    u8 *rec;
    Actor *frog;

    lv->aimPoint = *target;
    ComputeNormalizedXZDelta(&lv->aimDir, &lv->aimFrom, &lv->aimPoint);
    rec = (u8 *) lv + lv->activePlayer * 0xA0 + 0x14;
    view = g_scene->activeView;
    frog = *(Actor **) (rec + 0x10);
    frog->rot[2] = lv->aimDir;
    CrossVec(&frog->rot[1], &frog->rot[2], &frog->rot[0]);
    NormalizeVec3(&frog->rot[0]);
    CrossVec(&frog->rot[2], &frog->rot[0], &frog->rot[1]);
    NormalizeVec3(&frog->rot[1]);
    if (!(lv->flags & 1)) {
        PlaceAimTurnChildActors(rec, frog, *(Actor **) (rec + 0x14));
    } else {
        PlaceAimTurnChildActors(rec, frog, NULL);
    }
    switch (view->status) {
    case 3: {
        f32 keep = view->unk350.y;
        Vec delta;

        view->unk350.y = frog->pos.y;
        SubVec(&delta, &view->unk350, &frog->pos);
        ScaleAddVec(&view->unk350, &frog->rot[2], -ComputeDistance3D(&delta.x), &frog->pos);
        view->unk350.y = keep;
        break;
    }
    case 1: {
        Vec delta;

        SubVec(&delta, &view->camera.eye, &frog->pos);
        ScaleAddVec(&view->eyeGoal, &frog->rot[2], -ComputeDistance3D(&delta.x), &frog->pos);
        view->eyeGoal.y = view->camera.eye.y;
        view->unk2F1 = view->unk2F1 | 2;
        break;
    }
    }
}

/**
 * @note Address: 0x8000684C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * If g_levelData's own `+4` flags word already has bit 0x800 OR bit
 * 0x20 set, returns immediately (already flagged, nothing to do).
 * Otherwise increments a sticky byte counter at g_levelData+0x85F2,
 * and once it reaches 3, sets flags bit 0x20. Reads as an error/retry
 * counter that becomes "sticky" after 3 occurrences.
 */
void IncrementStickyErrorCounter(void) {
    u8 *level = (u8 *) g_levelData;
    u32 flags = *(u32 *) (level + 4);
    s32 count;

    if ((flags & 0x820) != 0) {
        return;
    }

    count = *(u8 *) (level + 0x85F2) + 1;
    *(u8 *) (level + 0x85F2) = count;

    if ((u8) count < 3) {
        return;
    }

    *(u32 *) (level + 4) = *(u32 *) (level + 4) | 0x20;
}

/**
 * @note Address: 0x80006888
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * A getter over the level data for the event scripts: `kind` picks the
 * value (0-19) and `player` is the player index some of them read. The
 * level data holds 0xA0-byte player records from offset 0, with the current
 * player's index at +0xE. Real struct names are unconfirmed - kept as raw
 * offsets. Returns 0 for a kind out of range.
 */
s32 GetLevelDataValue(s32 kind, s32 player) {
    u8 *level = (u8 *) g_levelData;
    PlayerRecord *players = (PlayerRecord *) g_levelData;
    s32 result = 0;

    switch (kind) {
    case 0:
        result = *(u16 *) (level + 0x2CC);
        break;
    case 1:
        result = level[0];
        break;
    case 2:
        result = level[2];
        break;
    case 3:
        result = level[0xF] + 1;
        break;
    case 4:
        result = (s32) players[level[0xE]].field0x18[0];
        break;
    case 17:
        result = (s32) players[level[0xE]].field0x18[1];
        break;
    case 18:
        result = (s32) players[level[0xE]].field0x18[2];
        break;
    case 5:
        result = (s32) players[level[0xE]].field0x24;
        break;
    case 6:
        result = *(u16 *) ((u8 *) players[player].field0x18[0]->extraData + 0x78);
        break;
    case 7:
        result = *(u16 *) ((u8 *) players[level[0xE]].field0x24->extraData + 0x78);
        break;
    case 8:
        result = level[0x85F1];
        break;
    case 9:
        result = level[0x2CE] + 1;
        break;
    case 10:
        result = level[0x2CF] + 1;
        break;
    case 11:
        result = players[level[0xE]].field0x14;
        break;
    case 12:
        result = players[player].field0x16;
        break;
    case 13:
        result = players[player].field0x7C;
        break;
    case 14:
        result = level[0xC];
        break;
    case 15:
        result = level[0xE];
        break;
    case 16:
        result = players[player].padSlotIndex == -1;
        break;
    case 19:
        result = players[player].controlScheme;
        break;
    }
    return result;
}

/**
 * @note Address: 0x800069F4
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * If `index` is outside `[0, 2)`, returns without effect. Otherwise
 * finds the current player's own slot (`g_levelData + playerIdx*0xA0
 * + 0x14`) and adds `delta` to a 2-element float array at slot+0x90,
 * selected by `index`.
 */
void AddPlayerSlotFloatDelta(s32 index, f32 delta) {
    u8 *level = (u8 *) g_levelData;
    s32 mul = *(u8 *) (level + 0xE) * 0xA0;
    u8 *slot = level + mul + 0x14;
    u8 *p;

    if (index >= 2) {
        return;
    }
    if (index < 0) {
        return;
    }

    p = slot + index * 4;
    *(f32 *) (p + 0x90) = *(f32 *) (p + 0x90) + delta;
}

/**
 * @note Address: 0x80006A30
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * If `index` is outside `[0, 3)`, returns without effect. Otherwise
 * finds the current player's own slot (`g_levelData + playerIdx*0xA0
 * + 0x14`) and adds `delta` to a 3-element s16 array at slot+0x98,
 * selected by `index` - but only if the sum wouldn't exceed 65535
 * (silently drops the add otherwise, no clamping).
 */
void AddPlayerSlotCounterDelta(s32 index, s32 delta) {
    u8 *level = (u8 *) g_levelData;
    s32 mul = *(u8 *) (level + 0xE) * 0xA0;
    u8 *slot = level + mul + 0x14;
    u8 *p;
    s32 sum;

    if (index >= 3) {
        return;
    }
    if (index < 0) {
        return;
    }

    p = slot + index * 2;
    sum = *(s16 *) (p + 0x98) + delta;
    if (sum > 0xFFFF) {
        return;
    }
    *(s16 *) (p + 0x98) = (s16) sum;
}

/**
 * @note Address: 0x80006A7C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * If g_levelData's pending-event-id field (+0x29C) equals `id`, clears
 * it to -1 (the "none pending" sentinel) and returns 1; otherwise leaves
 * it alone and returns 0.
 */
s32 CancelPendingLevelEventId(s32 id) {
    if (g_levelData->pendingEvent == id) {
        g_levelData->pendingEvent = -1;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x80006AA4
 * @note Size: 0x498
 * @note Match: 100% (fuzzy)
 *
 * Attract Mode throw-result "advance to outcome `kind`" step - called by
 * fn_80069BE0 (Attract Mode's slot-7 dispatch handler) with the +0x71
 * per-throw outcome code (4-17), or with a small handful of other
 * internal codes (0-3) meaning "cancel"/"rewind the pending swap".
 *
 * If a PREVIOUS outcome swap is still pending (`g_levelData+0x29C >= 0`,
 * i.e. an earlier call installed a value there that hasn't been
 * "confirmed" yet) and `kind` isn't 1/2/3, this finalizes it first: kind
 * 5 restores a saved value, kinds 4/12 recompute a fade-speed value via
 * `CalcProjectileSpeed` scaled by `lbl_8016900C[unk67]` (and again by
 * `1.3f` under a couple of extra conditions), then always resets
 * the pending flag and un/re-links the caption actor's pool node.
 *
 * Kinds 1/2/3 are a 3-level "cancel/rewind" - each decrements the
 * record's own countdown byte (`+0x67`) by 1, 2, or (kind 3) forces it to
 * 3 if it was already >= 4, recomputing the same fade-speed value and
 * forwarding it to the channel's own target via `fn_80011418`.
 *
 * Every other in-range kind (4, 6-17; 5 first restores a saved value,
 * 4/12 first re-scale by `1.3f`) re-links the caption Actor
 * pool node (`g_levelData+0x298`) onto the record's own channel, stores
 * `kind` into `g_levelData+0x29C` (the "pending outcome" flag consumed
 * above), then MIRRORS one of 14 consecutive pre-existing render-slot
 * handles (`g_actorTable[kind + 0x12A]`, i.e. slots 302-315, one per
 * outcome code 4-17) onto the caption actor: copies that slot's own
 * shape index (`+0x14`) so the live caption actor now draws
 * whichever pre-composed per-outcome message/caption shape matches
 * `kind`, then copies that shape's min/max bounds into the caption
 * actor's +0x20..+0x34. This is the real mechanism
 * behind game/LevelStateUpdateAttractMode.c's own caption/texture draw
 * (binding the caption shape's texture) - the ACTUAL text was already
 * composed once (at level-init time, into one of the 14 pre-spawned
 * per-outcome Actors) using this project's normal message/font-atlas
 * pipeline (see game/Message.c); this function only re-points which of
 * those 14 pre-composed captions the live overlay currently mirrors. The
 * bytecode-driven actor-event spawn call that originally populated
 * `g_actorTable[302..315]` with those 14 Actors (and the real message-ID
 * argument each one was composed with) was NOT found in any already-
 * decompiled C source during this investigation - it is very likely
 * embedded in Attract Mode's own actor-event script data (a binary
 * bytecode stream, not a literal array), so the literal caption STRING
 * for each of the 14 codes could not be independently recovered from
 * static analysis alone within this pass.
 *
 * Real struct shapes not independently confirmed - kept as raw offset
 * casts, same convention as game/LevelStateUpdateAttractMode.c's own top
 * comment.
 */
s32 AdvanceThrowResultOutcome(s32 kind) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *rec = ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x14;

    if ((kind != 1) && (kind != 2) && (kind != 3)) {
        s32 pending = *(s32 *) (ctx + 0x29C);
        if (pending >= 0) {
            switch (pending) {
            case 5:
                *(f32 *) (ctx + 0x38C) = *(f32 *) (ctx + 0x804);
                break;
            case 12:
            case 4:
                *(f32 *) (ctx + 0x300) = CalcProjectileSpeed(20.0f * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
                *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
                /* Re-read `*(ctx+0x29C)` fresh here rather than reusing
                 * `pending` - r0 (which holds `pending` across the
                 * switch dispatch above) is caller-saved and doesn't
                 * survive the `CalcProjectileSpeed` call, so keeping this as
                 * the SAME named local forces the compiler to spill it
                 * into an extra callee-saved register (confirmed via
                 * ground-truth disasm: retail reloads via a fresh `lwz`
                 * here instead). */
                if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                    *(f32 *) (ctx + 0x300) *= 1.3f;
                }
                *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
                break;
            }
            *(s32 *) (ctx + 0x29C) = -1;
            /* Retail re-reads `*(ctx+0x298)` fresh at every single use
             * below (confirmed via ground-truth disasm: 3 separate lwz
             * of the same address, not one cached register) rather than
             * caching it in a local - this holds throughout the WHOLE
             * function, which is what lets `kind` stay resident in one
             * register (r29 in retail) the entire time instead of
             * needing a second callee-saved register. */
            *(u32 *) ((u8 *) (*(void **) (ctx + 0x298)) + 0x10) |= 0x20000040;
            UnlinkPoolNode(*(void **) (ctx + 0x298));
            LinkPoolNode(NULL, *(void **) (ctx + 0x298));
        }
    }

    {
        void *channel = *(void **) (rec + 0x10);
        void *target = *(void **) ((u8 *) channel + 0x74);
        if ((*(u16 *) ((u8 *) target + 0x78) == 0xB) && (((u32) (kind - 1) <= 1U) || (kind == 3))) {
            return 1;
        }
    }

    /* No separate range pre-check here - retail's switch generates its
     * own bounds test for the jumptable, and adding a redundant outer
     * `if (kind <= 17)` guard compiles to a genuine DUPLICATE `bgt`
     * (confirmed via ground-truth disasm) that retail doesn't have. */
    switch (kind) {
    case 1:
        /* Retail re-reads `*(rec+0x67)` fresh via `lbz` before every
         * check/decrement instead of caching it in a local (same
         * "don't cache a scalar field" pattern as the `node` fix
         * above) - a cached local here computes the 2nd decrement as
         * `c-2` directly from the pre-decrement value instead of
         * re-reading the just-stored result. */
        if (*(u8 *) (rec + 0x67) != 0) {
            *(u8 *) (rec + 0x67) -= 1;
            if (*(u8 *) (rec + 0x67) != 0) {
                *(u8 *) (rec + 0x67) -= 1;
            }
            *(f32 *) (ctx + 0x300) = CalcProjectileSpeed(20.0f * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
            if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                *(f32 *) (ctx + 0x300) *= 1.3f;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
            {
                void *channel = *(void **) (rec + 0x10);
                fn_80011418(channel, *(void **) ((u8 *) channel + 0x74));
            }
            return 1;
        }
        break;
    case 2:
        if (*(u8 *) (rec + 0x67) != 0) {
            *(u8 *) (rec + 0x67) -= 1;
            if (*(u8 *) (rec + 0x67) != 0) {
                *(u8 *) (rec + 0x67) -= 1;
                if (*(u8 *) (rec + 0x67) != 0) {
                    *(u8 *) (rec + 0x67) -= 1;
                    if (*(u8 *) (rec + 0x67) != 0) {
                        *(u8 *) (rec + 0x67) -= 1;
                    }
                }
            }
            *(f32 *) (ctx + 0x300) = CalcProjectileSpeed(20.0f * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
            if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                *(f32 *) (ctx + 0x300) *= 1.3f;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
            {
                void *channel = *(void **) (rec + 0x10);
                fn_80011418(channel, *(void **) ((u8 *) channel + 0x74));
            }
            return 1;
        }
        break;
    case 3:
        if (*(u8 *) (rec + 0x67) >= 4U) {
            *(u8 *) (rec + 0x67) = 3;
            *(f32 *) (ctx + 0x300) = CalcProjectileSpeed(20.0f * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
            if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                *(f32 *) (ctx + 0x300) *= 1.3f;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
            {
                void *channel = *(void **) (rec + 0x10);
                fn_80011418(channel, *(void **) ((u8 *) channel + 0x74));
            }
            return 1;
        }
        break;
    case 5:
        /* Retail physically places this store OUT OF LINE (right after
         * case 3's own body) and jumps into the shared dispatch body
         * below with an explicit branch, while the case 4/12 scaling
         * code (below) sits immediately adjacent to that shared body
         * and falls into it with no branch at all - so the two must
         * swap physical/source position from a naive top-to-bottom
         * case-value order to reproduce that layout (confirmed via
         * ground-truth disasm: case 5's store is placed after case 3,
         * ending in an unconditional `b`, and case 4/12's scale code
         * falls straight through with no branch). Also a raw `u32`
         * word copy here (not `f32`) - retail compiles this specific
         * direction as `lwz`/`stw`, not `lfs`/`stfs` (the OTHER
         * direction, in the pending-restore switch above, IS a real
         * float load/store as-is). */
        *(u32 *) (ctx + 0x804) = *(u32 *) (ctx + 0x38C);
        goto case4_12;
    case 4:
    case 12:
        *(f32 *) (ctx + 0x300) *= 1.3f;
        *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
        /* fallthrough */
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case4_12:
        if (RebuildCourseBasis(*(void **) (rec + 0x10), *(void **) (ctx + 0x298)) != 0) {
            /* Same "always re-read fresh" pattern as above - retail
             * reloads `*(ctx+0x298)` independently for each of these
             * uses (confirmed: separate `lwz` at every site, even
             * across statements with no intervening call), except the
             * final block below where one load feeds several
             * immediately-following field stores with nothing else in
             * between. */
            UnlinkPoolNode(*(void **) (ctx + 0x298));
            LinkPoolNode(*(void **) (rec + 0x10), *(void **) (ctx + 0x298));
            *(s32 *) (ctx + 0x29C) = kind;
            {
                Actor *slot = g_actorTable[kind + 0x12A];
                *(u16 *) ((u8 *) (*(void **) (ctx + 0x298)) + 0x14) = slot->param2;
            }
            *(u32 *) ((u8 *) (*(void **) (ctx + 0x298)) + 0x10) &= 0xDFFFFFBF;
            {
                void *node = *(void **) (ctx + 0x298);
                u16 idx = *(u16 *) ((u8 *) node + 0x14);
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                *(f32 *) ((u8 *) node + 0x20) = shape->min.x;
                *(f32 *) ((u8 *) node + 0x24) = shape->min.y;
                *(f32 *) ((u8 *) node + 0x28) = shape->min.z;
                *(f32 *) ((u8 *) node + 0x2C) = shape->max.x;
                *(f32 *) ((u8 *) node + 0x30) = shape->max.y;
                *(f32 *) ((u8 *) node + 0x34) = shape->max.z;
            }
            return 1;
        }
        break;
    }
    return 0;
}

/**
 * @note Address: 0x80006F3C
 * @note Size: 0x204
 * @note Match: 100% (fuzzy)
 *
 * The direction the active player's stick points in the world, flat on the
 * ground: takes the player's pad slot (the one that player record's
 * padSlotIndex names, or returns 0 when it has none) and looks at the main
 * stick, then the sub stick. For the first that is tilted it turns the
 * stick vector (x, y, 0), each axis over 74, by the active view's camera
 * axes, zeroes the result's y and normalises it into `out`, returning 1
 * when that has a length. Returns 0 when neither stick is tilted.
 *
 * NonMatching only for the int-to-float bias double (lbl_8029C8E8), which
 * lives in a pool shared with the neighbouring functions.
 */
s32 GetStickWorldDirection(Vec *out) {
    SceneView *view = g_scene->activeView;
    PlayerRecord *player = &((PlayerRecord *) g_levelData)[((u8 *) g_levelData)[0xE]];
    s32 i;
    PadSlot *pad;
    Vec stick;
    AlignedMtx44 basis;
    f32 zero;

    if (player->padSlotIndex == -1) {
        return 0;
    }
    zero = 0.0f;
    i = 0;
    pad = ((PadSlot **) ((u8 *) g_levelData + 0x2BC))[player->padSlotIndex];
    do {
        if (i == 0) {
            stick.x = (f32) pad->prevStickX / 74.0f;
            stick.y = 0.0f;
            stick.z = (f32) pad->prevStickY / 74.0f;
        } else {
            stick.x = (f32) pad->prevSubstickX / 74.0f;
            stick.y = 0.0f;
            stick.z = (f32) pad->prevSubstickY / 74.0f;
        }
        if (ComputeDistance3D(&stick.x) > zero) {
            f32 flat;

            basis.m[0][0] = view->camera.right.x;
            basis.m[0][1] = view->camera.right.y;
            basis.m[0][2] = view->camera.right.z;
            basis.m[0][3] = zero;
            basis.m[1][0] = view->camera.up.x;
            basis.m[1][1] = view->camera.up.y;
            basis.m[1][2] = view->camera.up.z;
            basis.m[1][3] = zero;
            basis.m[2][0] = view->camera.forward.x;
            basis.m[2][1] = view->camera.forward.y;
            basis.m[2][2] = view->camera.forward.z;
            basis.m[2][3] = zero;
            basis.m[3][0] = zero;
            basis.m[3][1] = zero;
            basis.m[3][2] = zero;
            basis.m[3][3] = 1.0f;
            flat = stick.z;
            stick.y = flat;
            stick.z = zero;
            RotatePoint(out, &stick, basis.m);
            out->y = 0.0f;
            if (NormalizeVec3(out) > 1e-07f) {
                return 1;
            }
        }
        i++;
    } while (i < 2);
    return 0;
}

/**
 * @note Address: 0x8000716C
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * A ring-buffer "pop" allocator: `g_levelData`'s own `+0x7B0` array pointer,
 * `+0x800` read cursor, and `+0x801` write cursor together form a 64-slot,
 * 0x40-byte-stride pool. Returns 0 if the array pointer is NULL or the
 * cursors are equal (empty), otherwise returns the slot at the write cursor
 * and advances it (wrapping mod 0x40).
 *
 * The `+0x7B0` array-pointer load is split into its own `static inline`
 * helper, and `g_levelData` is assigned into an otherwise-unused-until-reused
 * local (`result`) right before the `arr != NULL` check - both are
 * permuter-found register-allocator perturbations with no confirmed semantic
 * basis in retail's real source; removing either one individually regresses
 * the match. Purely a codegen artifact, not evidence of retail's real source
 * shape.
 */
static inline u8 *LoadRingBufferArray(void) {
    return *(u8 **) ((u8 *) g_levelData + 0x7B0);
}

u8 *AllocSnapshotRingSlot(void) {
    u8 *result;
    u8 *arr = LoadRingBufferArray();
    result = (u8 *) g_levelData;

    if (arr != NULL) {
        u8 readIdx = *((u8 *) result + 0x800);
        u8 writeIdx = *((u8 *) g_levelData + 0x801);

        if (writeIdx != readIdx) {
            result = arr + writeIdx * 0x40;
            *((u8 *) g_levelData + 0x801) = (writeIdx + 1) & 0x3F;
            return result;
        }
    }
    return 0;
}

/**
 * @note Address: 0x800071AC
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * If the ring buffer's own array pointer (`g_levelData+0x7B0`, same
 * ring buffer as this file's own AllocSnapshotRingSlot) is NULL, returns 0.
 * Otherwise clamps `a` to at most `g_levelData+0x802` (a maximum-
 * distance threshold), computes `readIdx - a` (the ring buffer's own
 * `+0x800` read cursor minus the clamped distance) wrapped into
 * `[0, 0x40)`, and stores that back into the ring buffer's own write
 * cursor (`+0x801`) - effectively rewinding the write cursor to
 * reserve `a` slots behind the read cursor. Always returns 1 on the
 * non-NULL path. Was previously unclaimed, address-contiguous right
 * after AllocSnapshotRingSlot; sole real caller at 0x80011554, itself still
 * fully unclaimed.
 */
s32 RewindSnapshotRing(s32 a) {
    if (LoadRingBufferArray() != NULL) {
        u8 minDist = *((u8 *) g_levelData + 0x802);
        s32 dist = a;

        if (dist > minDist) {
            dist = minDist;
        }

        dist = *((u8 *) g_levelData + 0x800) - dist;
        if (dist < 0) {
            dist += 0x40;
        }
        if (dist >= 0x40) {
            dist -= 0x40;
        }

        *((u8 *) g_levelData + 0x801) = (u8) dist;

        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800071FC
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Puts the actor back as `snapshot` recorded it: the render slot's pose,
 * animation, flags and root motion (posing the skeleton at the restored
 * animation time), the actor's position and its basis rows, which are the
 * columns of the matrix of the recorded quaternion.
 */
void RestoreActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra) {
    AlignedMtx44 m;

    extra->pose = snapshot->pose;
    extra->animIndex = snapshot->animIndex;
    extra->animTime = snapshot->animTime;
    extra->flags = snapshot->flags;
    extra->rootPos = snapshot->rootPos;
    extra->rootDelta = snapshot->rootDelta;
    PoseAnimSkeleton(extra->skeleton, extra->animIndex & 0x7FFF, extra->animTime);
    actor->pos = snapshot->pos;
    QuatToMtx44(m.m, (f32 *) &snapshot->rot);
    actor->rot[0].x = m.m[0][0];
    actor->rot[0].y = m.m[1][0];
    actor->rot[0].z = m.m[2][0];
    actor->rot[1].x = m.m[0][1];
    actor->rot[1].y = m.m[1][1];
    actor->rot[1].z = m.m[2][1];
    actor->rot[2].x = m.m[0][2];
    actor->rot[2].y = m.m[1][2];
    actor->rot[2].z = m.m[2][2];
}

/**
 * @note Address: 0x80007310
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * Records the actor's pose in `snapshot`; RestoreActorSnapshot's inverse. The
 * basis goes through a matrix whose columns are the actor's basis rows.
 */
void SaveActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra) {
    AlignedMtx44 m;

    snapshot->pose = extra->pose;
    snapshot->animIndex = extra->animIndex;
    snapshot->animTime = extra->animTime;
    snapshot->flags = extra->flags;
    snapshot->rootPos = extra->rootPos;
    snapshot->rootDelta = extra->rootDelta;
    snapshot->pos = actor->pos;
    m.m[0][0] = actor->rot[0].x;
    m.m[0][1] = actor->rot[1].x;
    m.m[0][2] = actor->rot[2].x;
    m.m[0][3] = 0.0f;
    m.m[1][0] = actor->rot[0].y;
    m.m[1][1] = actor->rot[1].y;
    m.m[1][2] = actor->rot[2].y;
    m.m[1][3] = 0.0f;
    m.m[2][0] = actor->rot[0].z;
    m.m[2][1] = actor->rot[1].z;
    m.m[2][2] = actor->rot[2].z;
    m.m[2][3] = 0.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    m.m[3][3] = 1.0f;
    Mtx44ToQuat(&snapshot->rot, m.m);
}

/**
 * @note Address: 0x80007420
 * @note Size: 0x144
 * @note Match: 99.44% (fuzzy)
 *
 * Adds the pose of `actor` to the level's snapshot ring buffer
 * (g_levelData+0x7B0, 64 entries, write cursor +0x800, fill count +0x802)
 * when it is the actor the level tracks (+0x294): SaveActorSnapshot's body
 * written into the next entry.
 *
 * NonMatching: register numbering only (the write cursor and the level
 * pointer swap r5/r7/r8).
 */
void PushActorSnapshot(Actor *actor, RenderSlotExtraData *extra) {
    u8 *level = (u8 *) g_levelData;
    ActorSnapshot *ring = *(ActorSnapshot **) (level + 0x7B0);

    if (ring != NULL && *(Actor **) (level + 0x294) == actor) {
        u8 writeIndex = level[0x800];
        Mtx44 m;

        level[0x800] = (writeIndex + 1) & 0x3F;
        ring += writeIndex;
        if (level[0x802] < 0x40) {
            level[0x802]++;
        }
        ring->pose = extra->pose;
        ring->animIndex = extra->animIndex;
        ring->animTime = extra->animTime;
        ring->flags = extra->flags;
        ring->rootPos = extra->rootPos;
        ring->rootDelta = extra->rootDelta;
        ring->pos = actor->pos;
        m[0][0] = actor->rot[0].x;
        m[0][1] = actor->rot[1].x;
        m[0][2] = actor->rot[2].x;
        m[0][3] = 0.0f;
        m[1][0] = actor->rot[0].y;
        m[1][1] = actor->rot[1].y;
        m[1][2] = actor->rot[2].y;
        m[1][3] = 0.0f;
        m[2][0] = actor->rot[0].z;
        m[2][1] = actor->rot[1].z;
        m[2][2] = actor->rot[2].z;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
        Mtx44ToQuat(&ring->rot, m);
    }
}

/**
 * @note Address: 0x80007564
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Records the current player index (g_levelData+0xE) into a byte log
 * at g_levelData+0x10, indexed by a running counter at g_levelData+0xD
 * (which is then incremented). Also sets the current player's own
 * PlayerRecord+0x16 flag byte to 1 (PlayerRecord array base is
 * g_levelData+0 itself, stride 0xA0 - see include/game/GameState.h).
 * Reads as "log this player's turn / mark them as having played".
 */
void RecordPlayerTurn(void) {
    u8 *level = (u8 *) g_levelData;

    level[level[0xD] + 0x10] = level[0xE];
    level[level[0xE] * 0xA0 + 0x16] = 1;
    level[0xD] = level[0xD] + 1;
}

/**
 * @note Address: 0x8000759C
 * @note Size: 0x164
 * @note Match: 100% (TRUE)
 *
 * Draws the camera-target actor (render slot 8) as a small billboard in the
 * corner of the screen once `ctx->0x2F4` has reached 0.1. It places the actor
 * in camera space, highlights its rect in the full viewport, then draws the
 * actor through a 96x96 corner viewport and restores the full one. The
 * champion mode's level draw has the same block inline.
 */
void DrawCameraTargetBillboard(void *ctx_, Scene *scene) {
    u8 *ctx = (u8 *) ctx_;
    Actor *target = g_actorTable[7];

    if (target != NULL && *(f32 *) (ctx + 0x2F4) >= 0.1f) {
        ViewportRect savedViewport;
        AlignedMtx44 cameraMtx;
        AlignedMtx44 invCameraMtx;
        Vec offset;
        ViewportRect billboardViewport;

        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        GetViewportRect(&savedViewport);
        GetChannelMtx(1, cameraMtx.m);
        InverseAffineMtx44(invCameraMtx.m, cameraMtx.m);

        offset.x = 0.0f;
        offset.y = -0.5f;
        offset.z = 8.0f;
        TransformPoint(&offset, &offset, invCameraMtx.m);
        target->pos = offset;

        billboardViewport = savedViewport;
        billboardViewport.x = 524.0f;
        billboardViewport.y = 0.0f;
        billboardViewport.width = 96.0f;
        billboardViewport.height = 96.0f;

        DrawDebugHighlightRect(&savedViewport, scene->activeView, billboardViewport.x, billboardViewport.y,
                               billboardViewport.x + billboardViewport.width, billboardViewport.y + billboardViewport.height,
                               scene->activeView->farZ);
        SetViewportRect(&billboardViewport, 0);
        DrawShapeNodeUnculled(scene->activeView, target, scene->shapeTable, NULL);
        SetViewportRect(&savedViewport, 0);
    }
}

/* shared message/UI GX-render-state-cache blob - see MessageChannelParams.c
 * (SetChannelParams) and kero_message_channel_params memory. */

/**
 * @note Address: 0x80007700
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Builds an identity matrix, overwrites its [2][0] element with a float read
 * from g_levelData+0x860C, and installs it as channel 6's matrix via
 * SetChannelMtx. Sets bit 0x1 of g_renderState's own +0x6EB byte (part of the
 * shared message/UI GX-state blob, field not otherwise documented). Sets
 * texcoord-gen slot 0 to value 0x1E via SetTexCoordGenValue. Always returns
 * 1. Real field names beyond the confirmed offsets are unconfirmed.
 */
s32 InstallChannel6ScrollMtx(void) {
    AlignedMtx44 mtx;

    Mtx44Identity(mtx.m);
    mtx.m[2][0] = *(f32 *) ((u8 *) g_levelData + 0x860C);
    SetChannelMtx(6, mtx.m);

    g_renderState.unk6EB = g_renderState.unk6EB | 1;
    SetTexCoordGenValue(0, 0x1E);

    return 1;
}

/**
 * @note Address: 0x80007774
 * @note Size: 0x414
 * @note Match: 87.48% (fuzzy)
 *
 * Called from `UpdateLevelState`'s draw path as part of the camera-
 * relative UI billboard rect group (`GetViewportRect`/
 * `GetChannelMtx`/`InverseAffineMtx44`/`TransformPoint`/`DrawDebugHighlightRect`/
 * `DrawShapeNodeUnculled`/`SetViewportRect`). `actorObj` is
 * dead - never read in real retail.
 *
 * Builds a camera-relative transform: `GetChannelMtx(2, camMtx)` /
 * `GetChannelMtx(1, viewMtx)` write 2 camera matrices, a fresh identity
 * channel matrix is bound via `SetChannelMtx`, `TransposeMtx44InPlace` post-
 * processes `camMtx`, then both `camMtx` and `viewMtx` are affine-
 * inverted (`InverseAffineMtx44`) - `invCam`'s own 3rd column (row-wise +0x8/
 * +0x18/+0x28/+0x38) is negated first (a Z-axis flip). `ConcatMtx44`
 * concatenates `invCam`/`invView` into the channel matrix.
 *
 * Computes a scale from `rect` (a real `{x, y, w, h}` rect, `e` scaled
 * by `2.0f`) and the rounded texture-space center pixel
 * (`(w|h)*0.5f + x|y`), converts the 4 screen-space rect corners
 * (`a`=left, `b`=top, `c`=right, `d`=bottom) into 4 3D points (constant
 * `z` = `-1e-05f`), transforms them by the channel matrix
 * (`TransformPoints` - its real signature only takes `(mtx, dst, src,
 * count)`; m2c's own guess wrongly kept 6 trailing floats that are just
 * leftover live FPU registers from the preceding computation, the same
 * "extra call argument" m2c bug class already documented elsewhere in
 * this project), sets a fixed alpha-blended/Z-tested/untextured render
 * state, then draws the 4 transformed points as a triangle strip (a
 * quad) with a fixed per-corner color gradient (red/yellow/green/cyan) -
 * a debug or selection-highlight rect, not a normal textured UI element.
 */
void DrawDebugHighlightRect(ViewportRect *rect, void *actorObj, f32 a, f32 b, f32 c, f32 d, f32 e) {
    AlignedMtx44 camMtx;
    AlignedMtx44 viewMtx;
    AlignedMtx44 channelMtx;
    AlignedMtx44 invCam;
    AlignedMtx44 invView;
    f32 points[4][3];
    f32 scaleX, scaleY;
    s32 centerX, centerY;
    f32 left, right, top, bottom;

    GetChannelMtx(2, camMtx.m);
    GetChannelMtx(1, viewMtx.m);
    Mtx44Identity(channelMtx.m);
    SetChannelMtx(0, channelMtx.m);
    TransposeMtx44InPlace(camMtx.m);
    InverseAffineMtx44(invCam.m, camMtx.m);

    invCam.m[0][2] = -invCam.m[0][2];
    invCam.m[1][2] = -invCam.m[1][2];
    invCam.m[2][2] = -invCam.m[2][2];
    invCam.m[3][2] = -invCam.m[3][2];

    InverseAffineMtx44(invView.m, viewMtx.m);
    ConcatMtx44(channelMtx.m, invCam.m, invView.m);

    scaleX = (2.0f * e) / rect->width;
    scaleY = (2.0f * e) / rect->height;
    centerX = (s32) ((rect->width * 0.5f) + rect->x);
    centerY = (s32) ((rect->height * 0.5f) + rect->y);

    left = scaleX * (a - (f32) centerX);
    right = scaleX * (c - (f32) centerX);
    top = scaleY * ((f32) centerY - b);
    bottom = scaleY * ((f32) centerY - d);

    points[0][0] = left;
    points[0][1] = top;
    points[0][2] = -1e-05f;
    points[1][0] = right;
    points[1][1] = top;
    points[1][2] = -1e-05f;
    points[2][0] = left;
    points[2][1] = bottom;
    points[2][2] = -1e-05f;
    points[3][0] = right;
    points[3][1] = bottom;
    points[3][2] = -1e-05f;

    TransformPoints(channelMtx.m, points, points, 4);

    SetRenderOption(RENDER_OPTION_COLOR_ALPHA_UPDATE, 8);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetRenderOption(RENDER_OPTION_CULL_MODE, 0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, 7);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    BindTextTexture(-1);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 4, 0);
    SetVtxAttr(0, 0xB, 1, 1, 5, 0);
    FlushChannelState();

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3f32(points[0][0], points[0][1], points[0][2]);
    GXColor4u8(0xFF, 0, 0, 0xFF);
    GXPosition3f32(points[1][0], points[1][1], points[1][2]);
    GXColor4u8(0xFF, 0xFF, 0, 0xFF);
    GXPosition3f32(points[2][0], points[2][1], points[2][2]);
    GXColor4u8(0, 0xFF, 0, 0xFF);
    GXPosition3f32(points[3][0], points[3][1], points[3][2]);
    GXColor4u8(0, 0xFF, 0xFF, 0xFF);
    GXEnd();

    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, 3);
    SetRenderOption(RENDER_OPTION_COLOR_ALPHA_UPDATE, 0xF);
}

/**
 * @note Address: 0x80007B88
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * `scene` is dead (never read - retail's own body only ever
 * reads `ctx`). For each of `ctx`'s own `+0xc` count slots (0xA0-byte
 * stride, entry = ctx + i*0xA0): skips the slot if `ctx`'s own `+0xe`
 * byte equals `i` (the local player's own slot), if `entry->0x15` is
 * 0, if `entry->0x16` is nonzero, or if `entry->0x24->0x10`'s bit
 * 0x40 is clear; otherwise calls `fn_80088198(ctx, entry->0x24, i)`.
 * Real caller confirmed (game/LevelStateUpdateAttractMode.c,
 * game/StrokePlayLevelState.c) - real signature per the pre-existing
 * header's own confirmed disasm at those call sites.
 */
void DrawLevelSlotHighlights(void *ctx, s32 scene) {
    s32 i;
    u8 *base = (u8 *) ctx;

    for (i = 0; i < base[0xc]; i++) {
        u8 *entry = base + i * 0xa0;

        if (base[0xe] == i) {
            continue;
        }
        if (entry[0x15] == 0) {
            continue;
        }
        if (entry[0x16] != 0) {
            continue;
        }
        {
            u8 *sub = *(void **) (entry + 0x24);
            if ((*(s32 *) (sub + 0x10) & 0x40) == 0) {
                continue;
            }
        }

        fn_80088198(ctx, *(void **) (entry + 0x24), i);
    }
}

/**
 * @note Address: 0x80007C20
 * @note Size: 0x130
 * @note Match: 100.00% (fuzzy)
 *
 * Turns the level's slot-7 render slot to a random heading: a turn about Y
 * of up to half a circle either way (pi * (2 * random - 1)). The third row
 * of that turn is kept in `ctx` (+0x2E8) and the slot gets all three rows as
 * its basis, is flagged (0x20000040), re-checked and given InstallChannel6ScrollMtx as its
 * callback. `ctx`+0x2F4 becomes 1.0 when the level flags say so (bit 0 of
 * the transition flags, or +0x85F1 being 1), otherwise a random 0 to 2.5.
 * `a`, `flags` and `actorObj` are dead.
 */
void TurnSlot7ToRandomHeading(void *ctx, s32 a, s32 flags, void *actorObj) {
    u8 *level = ctx;
    AlignedMtx44 turn;
    Actor *slot;

    RotYToMtx44(turn.m, 3.1415927f * (2.0f * MTRandomFloat() - 1.0f));
    *(f32 *) (level + 0x2E8) = turn.m[2][0];
    *(f32 *) (level + 0x2EC) = turn.m[2][1];
    *(f32 *) (level + 0x2F0) = turn.m[2][2];
    if ((g_levelTransitionParams.flags & 1) || level[0x85F1] == 1) {
        *(f32 *) (level + 0x2F4) = 0.0f;
    } else {
        *(f32 *) (level + 0x2F4) = 2.5f * MTRandomFloat();
    }
    slot = g_actorTable[7];
    if (slot != NULL) {
        slot->flags |= 0x20000000 | 0x40;
        slot->rot[0].x = turn.m[0][0];
        slot->rot[0].y = turn.m[0][1];
        slot->rot[0].z = turn.m[0][2];
        slot->rot[1].x = turn.m[1][0];
        slot->rot[1].y = turn.m[1][1];
        slot->rot[1].z = turn.m[1][2];
        slot->rot[2].x = turn.m[2][0];
        slot->rot[2].y = turn.m[2][1];
        slot->rot[2].z = turn.m[2][2];
        FlagParentGroup(slot);
        slot->callback = (void *) InstallChannel6ScrollMtx;
    }
}

/**
 * @note Address: 0x80007D50
 * @note Size: 0x308
 *
 * Spawns the gimmick model attached to an owner of `kind` (10: g_tanb,
 * 13/14: g_poch, 20: g_tanr in the second slot) at the owner actor's
 * position, then spawns whatever attaches to that one in turn. Returns the
 * first model spawned, or NULL. MWCC inlines the recursion two levels deep.
 */
Actor *SpawnAttachedGimmickModels(GimmickPartOwner *owner, s32 kind) {
    s32 part;
    s32 slot;
    Actor *actor;
    u8 *extra;

    switch (kind) {
    case 13:
    case 14:
        part = 0x16;
        slot = 0;
        break;
    case 10:
        part = 0x14;
        slot = 0;
        break;
    case 20:
        part = 0x15;
        slot = 1;
        break;
    default:
        return NULL;
    }
    actor = owner->parts[slot] = (Actor *) SpawnSceneModel(g_scene, &g_gimmickModels[part].msfPath, g_gimmickModels[part].name);
    if (actor != NULL) {
        actor->pos = owner->actor->pos;
        actor->flags |= owner->actor->flags;
        actor->flags &= ~0x20000;
        actor->subtype = 0xE;
        extra = actor->extraData;
        *(f32 *) (extra + 0x18) = *(f32 *) ((u8 *) owner->actor->extraData + 0x18);
        *(s16 *) (extra + 0x78) = part;
        *(f32 *) (extra + 0x80) = *(f32 *) ((u8 *) owner->actor->extraData + 0x80);
        SpawnAttachedGimmickModels(owner, part);
        return actor;
    }
    return NULL;
}

/* Spawns the save slot's companion frog `preset` (one more than its preset
 * index; 0 = none) into `slot`. */
static inline void SpawnCompanionFrog(Actor **slot, s32 preset) {
    Actor *actor;

    if (preset > 0) {
        actor = SpawnSceneModel(g_scene, &lbl_80167700[preset - 1].msfPath, lbl_80167700[preset - 1].name);
        if (actor != NULL) {
            *slot = actor;
            actor->flags |= SPAWNED_MODEL_FLAGS;
            actor->subtype = 2;
            *(s16 *) ((u8 *) actor->extraData + 0x78) = preset - 1;
            *(f32 *) ((u8 *) actor->extraData + 0x80) = 0.1f;
            lbl_80168990[preset - 1].unk27 = 3;
        }
    }
}

/**
 * @note Address: 0x80008058
 * @note Size: 0x554
 *
 * Sets up player `playerIndex` of a golf level from its transition-params
 * entry: copies the character's stats and the frog preset into the
 * player's record along with the entry's throw codes, pad slot, control
 * scheme and score, and resets the per-hole state. Then spawns the
 * character model (with its attached gimmick parts; kinds 9 and 10 hide
 * some animation channels), the frog, and for character 0 in modes 0, 1
 * and 3 the save slot's two companion frogs, and finally the catapult, all
 * at the level's start position and snapped to the ground.
 *
 * NonMatching: register numbering only.
 */
void SpawnLevelPlayer(void *ctx_, s32 playerIndex, LevelTransitionPlayerRecord *entry) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = ctx + playerIndex * 0xA0 + 0x14;
    Actor *actor;

    REC_KIND(rec) = entry->id;
    REC_STATS(rec) = lbl_80168BE8[entry->id];
    REC_PRESET(rec) = lbl_80168990[entry->field2];
    REC_PRESET(rec).unk27 = 3;
    *(s8 *) (rec + 0x7D) = entry->field8;
    *(s32 *) (rec + 0x68) = entry->score;
    *(u8 *) (rec + 0x84) = entry->fieldA;
    if (*(s8 *) (rec + 0x7D) == -1) {
        g_levelTransitionParams.flags |= 1;
    }
    *(u8 *) (rec + 0x71) = entry->throwOutcomeCode[0];
    *(u8 *) (rec + 0x72) = entry->throwOutcomeCode[1];
    *(u8 *) (rec + 0x73) = entry->throwOutcomeCode[2];
    *(u8 *) (rec + 0x74) = entry->throwOutcomeCode[3];
    *(u8 *) (rec + 0x75) = entry->throwOutcomeCode[4];
    *(u8 *) (rec + 0x76) = 0;
    *(u8 *) (rec + 0x77) = 0;
    *(f32 *) (rec + 0x94) = 0.0f;
    *(f32 *) (rec + 0x90) = 0.0f;
    *(s16 *) (rec + 0x9C) = 0;
    *(s16 *) (rec + 0x9A) = 0;
    *(s16 *) (rec + 0x98) = 0;
    *(s32 *) (rec + 0x88) = -1;
    *(s32 *) (rec + 0x8C) = -1;
    *(u8 *) (rec + 0x7F) = 100;

    if ((REC_CHARACTER(rec) = SpawnSceneModel(g_scene, &g_gimmickModels[entry->id].msfPath, g_gimmickModels[entry->id].name)) != NULL) {
        actor = REC_CHARACTER(rec);
        actor->pos = *(Vec *) (ctx + 0x2D0);
        actor->flags |= SPAWNED_MODEL_FLAGS;
        actor->subtype = 1;
        *(f32 *) ((u8 *) actor->extraData + 0x18) = 20.0f;
        *(s16 *) ((u8 *) actor->extraData + 0x78) = entry->id;
        *(f32 *) ((u8 *) actor->extraData + 0x80) = 0.35f;
        *(s16 *) ((u8 *) actor->extraData + 0xE6) = playerIndex;
        SnapActorToGroundHeight(actor);
        *(Actor **) (rec + 0xC) = NULL;
        *(Actor **) (rec + 0x8) = NULL;
        SpawnAttachedGimmickModels((GimmickPartOwner *) rec, entry->id);
        switch (entry->id) {
        case 9:
            SetAnimChannelNodeFlag(REC_CHARACTER(rec), 6, FALSE);
            break;
        case 10:
            SetAnimChannelNodeFlag(REC_CHARACTER(rec), 6, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0x8), 6, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0xC), 6, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0x8), 5, FALSE);
            SetAnimChannelNodeFlag(*(Actor **) (rec + 0xC), 5, FALSE);
            break;
        }
    }

    if ((REC_FROG(rec) = SpawnSceneModel(g_scene, &lbl_80167700[entry->field2].msfPath, lbl_80167700[entry->field2].name)) != NULL) {
        actor = REC_FROG(rec);
        actor->pos = *(Vec *) (ctx + 0x2D0);
        actor->flags |= SPAWNED_MODEL_FLAGS;
        actor->subtype = 2;
        *(f32 *) ((u8 *) actor->extraData + 0x18) = REC_PRESET(rec).params[0];
        if (ctx[0x85F0] >= 0x18 && ctx[0x85F0] < 0x1D) {
            *(f32 *) ((u8 *) actor->extraData + 0x18) *= 0.5f;
        }
        *(s16 *) ((u8 *) actor->extraData + 0x78) = entry->field2;
        *(f32 *) ((u8 *) actor->extraData + 0x80) = 0.1f;
        SnapActorToGroundHeight(actor);
    }

    REC_FROGS(rec)[0] = NULL;
    REC_FROGS(rec)[1] = NULL;
    REC_FROGS(rec)[2] = NULL;
    if ((ctx[0x85F1] == 0 || ctx[0x85F1] == 1 || ctx[0x85F1] == 3) && entry->id == 0) {
        REC_FROGS(rec)[0] = REC_FROG(rec);
        SpawnCompanionFrog(&REC_FROGS(rec)[1], g_currentSaveSlot->companionPresets[0]);
        SpawnCompanionFrog(&REC_FROGS(rec)[2], g_currentSaveSlot->companionPresets[1]);
    }

    if ((REC_CATAPULT(rec) = SpawnSceneModel(g_scene, &g_catapultMsfPath, lbl_80143670)) != NULL) {
        actor = REC_CATAPULT(rec);
        actor->pos = *(Vec *) (ctx + 0x2D0);
        actor->flags |= 0x08020000 | 0x40;
        actor->subtype = 0xC;
        *(f32 *) ((u8 *) actor->extraData + 0x18) = 0.2f;
        *(s16 *) ((u8 *) actor->extraData + 0x78) = entry->unk9;
        *(f32 *) ((u8 *) actor->extraData + 0x80) = 0.2f;
        SnapActorToGroundHeight(actor);
    }

    AimPlayerAtTarget(ctx, playerIndex);
}

/**
 * @note Address: 0x800085AC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Transitions g_levelData's own leading state byte (+0x0) to `newState`:
 * no-op if `newState` is negative, and no-op if it already equals the
 * current value. On a real change, saves the old value to +0x1 (a
 * "previous sub-state" byte), zeroes +0x2, and resets a per-sub-state
 * float timer at +0x70C to 0.0f, before storing `newState` itself at
 * +0x0. This is a DIFFERENT field than the main game state machine's own
 * g_gameStateIndex/g_nextGameStateIndex/g_prevGameStateIndex (see
 * game/GameState.h) - it lives inside the level-session blob
 * (g_levelData) that game/LevelState.c's InitLevelState allocates and
 * directly seeds with the literal values 8/9 (bypassing this setter for
 * that initial entry, consistent with there being no "previous
 * sub-state"/timer to reset yet). Called (at least) with the literal
 * states 4 and 6 - see game/EnterLevelSubStateThunks.c's
 * OpSetLevelSubState4/OpSetLevelSubState6.
 */
void SetLevelSubState(s32 newState) {
    u8 *ctx = (u8 *) g_levelData;

    if (newState < 0) {
        return;
    }
    if (newState == ctx[0]) {
        return;
    }

    ctx[1] = ctx[0];
    ctx[0] = (u8) newState;
    ctx[2] = 0;
    *(f32 *) (ctx + 0x70C) = 0.0f;
}

/**
 * @note Address: 0x800085E0
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * `LevelSubStateFn table[11]` (game/LevelStateUpdate.c's own `table` at
 * `lbl_80164760+0x14`, indexed directly by `g_levelData[0]`) - reached
 * purely through that data table's indirect `bctrl` dispatch, no direct
 * `bl` caller. Real signature is `LevelSubStateFn`
 * (`s32 (*)(void*, PadSlot*, void*, f32)`, see game/LevelStateUpdate.c);
 * only `ctx` (arg0) and `dt` (arg3, float) are read - `pad`/`table` are
 * dead.
 *
 * Two-phase per-frame body, gated by `ctx+2` (the "phase" scratch byte
 * `SetLevelSubState` zeroes on every sub-state transition):
 *
 * Phase 0 (first frame in this sub-state): records the currently active
 * player (`g_levelData[0xE]`) as the next entry in `g_levelData`'s
 * finisher-order list at `g_levelData+0x10+g_levelData[0xD]`, increments
 * that finisher count (`+0xD`), and marks that player's own
 * `PlayerRecord.field0x16` (the "draw other players" visibility flag -
 * see game/GameState.h) so the per-frame draw loop stops rendering them -
 * a player just finished, taken off the course and logged into finish
 * order. Also writes the literal 4 to `ctx+0x778` (a scratch field
 * game/LevelStateUpdate.c separately reads back against the literal 6
 * while sub-state 6 is active). Rebuilds record-type 4's ~0x88-byte
 * curve/range descriptor into this level's already-allocated "resolved
 * course handle" (`*(ScaleRecord**)(ctx+0x85F4)`, see game/ScaleRecord.h)
 * via `SetScaleRecordType`, resets the sub-state's own `+0x70C` float timer to
 * 0.0f, then advances the phase to 1.
 *
 * Phase 1 (every subsequent frame): accumulates the per-frame delta time
 * (`dt`) into `+0x70C` until it reaches >= 0.5s, then plays UI sound
 * 0x174 and advances the phase again (past 1, so this branch never
 * re-fires).
 *
 * Every frame regardless of phase: calls `IsScaleRecordFinished` on that
 * same resolved-course handle, and once it reports true, ORs
 * `0x10000000` into `ctx+4` and returns 0; otherwise returns -1. The
 * completion signal lives in the `ctx+4` flag bit rather than the return
 * value, which never itself drives a sub-state transition (per
 * `UpdateLevelState`'s own dispatch rules).
 */
s32 UpdateChampionCompletionPhase(void *arg0, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) arg0;

    if (ctx[2] == 0) {
        u8 *ld = (u8 *) g_levelData;

        ld[ld[0xD] + 0x10] = ld[0xE];
        (ld + ld[0xE] * sizeof(PlayerRecord))[0x16] = 1;
        ld[0xD] = ld[0xD] + 1;
        ctx[0x778] = 4;
        SetScaleRecordType(*(ScaleRecord **) (ctx + 0x85F4), 4, 0);
        *(f32 *) (ctx + 0x70C) = 0.0f;
        ctx[2] = ctx[2] + 1;
    } else if (ctx[2] == 1) {
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= 0.5f) {
            PlayUISound(0x174);
            ctx[2] = ctx[2] + 1;
        }
    }

    if (IsScaleRecordFinished(*(ScaleRecord **) (ctx + 0x85F4)) != 0) {
        *(u32 *) (ctx + 4) |= 0x10000000;
        return 0;
    }
    return -1;
}

/**
 * @note Address: 0x800086E4
 * @note Size: 0x3A8
 * @note Match: 90.66% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 10 - Champion mode's real "round/course
 * results transition" state: a themed background-color fade-in followed
 * by a scripted keyframe move of the current scene's own active
 * actor (`*(g_scene+0xC)`, the same "active actor" field the
 * `ActorEventHandlerCluster_*` op handlers scatter position/rotation
 * into - see game/ActorEventHandlerCluster_80028138.c's own top comment
 * for the same scatter idiom, though this function's own scatter order
 * is row-major, not that file's column-major shape). Called `(ctx, dt)`
 * - no `pad`/`table`, matching this cluster's established convention of
 * writing only the params a given state actually reads (see
 * game/fn_80008A8C.c's own top comment for the same 2-arg pattern off
 * the same 4-arg `LevelSubStateFn`).
 *
 * A per-player pad-event mask (`mask`, OR'd across every connected
 * player's own assigned pad slot - the SAME "OR across all active
 * players' pads" loop already documented in game/AdvanceChampionTurn.c's own
 * top comment, here using `!= -1` for the "no pad assigned" sentinel
 * check instead of that sibling's `>= 0`, confirmed via disasm not a
 * transcription slip) is computed unconditionally up front, then used by
 * every one of the 5 sub-states below as a "skip the rest of this
 * transition, force-advance now" escape hatch.
 *
 * Sub-states (`ctx->2`):
 *  - 0: picks `g_textClearColor` from 4 fixed RGBA constants keyed off
 *    `g_levelData->0x85F0` (the current course index) via the SAME
 *    "0x1D->0, 0x1C->4, else (courseIndex-8)/4" special-case mapping
 *    documented in game/LevelStateAttractMode.c's own top comment for
 *    its sibling `GetCoursePlanetIndex` (a real, separately-named helper there -
 *    here the identical logic is duplicated inline instead of called,
 *    the same per-TU-duplicate class as this cluster's other siblings).
 *    Clears the active actor's own `+0x2F0` flag (the SAME field
 *    game/SetupLevelStateTurn.c sets to 1 when it spawns a fresh aim-preview
 *    actor - cleared here to hide/deactivate it), computes a paired-
 *    single position-delta vector into a stack Vec3 (hand-transcribed
 *    from disasm, m2c can't decode `ps_sub`/`psq_l`), then calls
 *    `SetupAimTrailMarker(marker, refPos, dirVec, height)` (game/SetupAimTrailMarker.c's
 *    own real 4-argument signature, confirmed via that function's own
 *    ground-truth disasm), passing the active actor as `marker`,
 *    `ctx+0x2D0` as `refPos`, the just-computed stack delta as `dirVec`,
 *    and `25.0f` as `height`. UPDATE: this stack delta vector is
 *    NOT dead - a prior pass here mischaracterized it as a "leftover
 *    register, not a real argument" (this cluster's own
 *    `InitPadTriggerPopupRecord`/`BindActorEventRecord` pattern) before `SetupAimTrailMarker` itself
 *    had been decompiled; its real body forwards this exact vector into
 *    `NormalizeVec3Into` as a genuine normalize input, producing a live result
 *    written into the actor's own struct.
 *    Sets `ctx->778 = 0xA` (a "phase" byte shared with SetupLevelStateTurn/
 *    fn_80008A8C's own use of the same field) and advances to state 1.
 *  - 1: accumulates `ctx->70C` by `dt`; once it exceeds `2.0f`,
 *    resolves a per-course keyframe-table entry via
 *    `ResolveRelOffsetEntry` (indexed through a small fixed 12-byte
 *    lookup table, `lbl_80164824`, by 2 as-yet-unnamed `ctx` byte
 *    fields) if `ctx->85F8` is non-NULL, storing the result at
 *    `ctx->85FC` and advancing to state 2; otherwise advances directly
 *    to state 3. Resets the timer either way.
 *  - 2: accumulates the SAME `ctx->70C` timer, scales it by
 *    `30.0f` into a frame, wraps the keyframe table at `ctx->85FC`
 *    (a word count, 11 words per key, then the keys) in a CurveChannel on
 *    the stack and evaluates it with `EvaluateCurveChannel` into a 6-float
 *    position+angle output, writing the position into the active
 *    actor's own `+0x0/0x4/0x8` fields and the angles through
 *    `RotZXYToMtx44` (game/BuildRotationMatrices.h's own established
 *    4-arg signature) into the actor's own `+0xC..+0x2C` 3x3 rotation
 *    submatrix (row-major scatter, skipping each row's own 4th/
 *    translation column - see this file's own top comment). Once the
 *    truncated frame passes the channel's last key frame, resets the
 *    timer and advances to state 3.
 *  - 3: accumulates `ctx->70C` again; once it reaches `10.0f`
 *    advances to state 4. Confirmed via disasm: the real comparison is
 *    `>=` (`cror eq,gt,eq` synthesizing it from `fcmpo`), not `==` as
 *    m2c's own raw output rendered it - the same idiom this project has
 *    hit many times before.
 *  - 4: sets `ctx->778 = 6` and `ctx->8604 = 0.0f` (the SAME field
 *    game/SetupLevelStateTurn.c also clears to 0.0f) and returns 0 (done) -
 *    the only sub-state with its own explicit return; every other
 *    sub-state (and the implicit default for any out-of-range value)
 *    falls to the function's single trailing `return -1`.
 *
 * NonMatching: register numbering differs throughout (ctx/mask/actor get
 * r29-r31 in a different order than retail) and the matrix-scatter tail
 * pairs its loads and stores differently. `ctx`'s per-player/per-course
 * sub-structs are still raw offsets.
 */
s32 UpdateChampionResultsTransitionPhase(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 count = ctx[0xC];
    u8 *player = ctx;
    void *actor = g_scene->activeView;
    u32 mask = 0;

    for (; count > 0; count--) {
        s8 slot = *(s8 *) (player + 0x91);
        if (slot != -1) {
            /* BUG FIX: unlike the structurally-identical loop in
             * game/AdvanceChampionTurn.c (which ORs `->trg`, confirmed via that
             * file's own disasm at offset 0x8), retail's disasm HERE reads
             * offset 0x4 (`held`), not 0x8 (`trg`) - confirmed via
             * tools/elfutil.py diff (`lwz r0, 0x4(r3)` vs the sibling's
             * `lwz r0, 0x8(r3)`). A real, function-specific field choice,
             * not a transcription slip. */
            mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->held;
        }
        player += 0xA0;
    }

    switch (ctx[2]) {
    case 0: {
        u8 kind = *(u8 *) ((u8 *) g_levelData + 0x85F0);
        s32 idx;

        switch (kind) {
        case 0x1C:
            idx = 4;
            break;
        case 0x1D:
            idx = 0;
            break;
        default:
            idx = (s32) (kind - 8) / 4;
            break;
        }

        switch (idx) {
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

        /* Real 4th argument to SetupAimTrailMarker below (its own `dirVec`
         * param, r5) - NOT dead: SetupAimTrailMarker forwards this exact stack
         * vector whole into NormalizeVec3Into as a real normalize input,
         * writing a live result into `actor+0x18` that later feeds its
         * own perpendicular-vector computation at `actor+0xc` - see
         * game/SetupAimTrailMarker.c's own top comment for the full ground-truth
         * disasm writeup. (This file's own top comment previously
         * mischaracterized this as a dead "leftover register" value -
         * corrected here once SetupAimTrailMarker itself was decompiled and its
         * real body confirmed the 3rd GPR argument IS read.) Hand-
         * transcribed from disasm, m2c can't decode ps_sub/psq_l. */
        {
            Vec sp10;

            SubVec(&sp10, (Vec *) (ctx + 0x2DC), (Vec *) (ctx + 0x2D0));
            SetupAimTrailMarker(actor, ctx + 0x2D0, &sp10.x, 25.0f);
        }

        ctx[0x778] = 0xA;
        ctx[2] = 1;
        break;
    }

    case 1: {
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;

        if (*(f32 *) (ctx + 0x70C) > 2.0f) {
            void **table = *(void ***) (ctx + 0x85F8);

            if (table != NULL) {
                u8 group = ctx[0x2CE];
                u8 sub = ctx[0x2CF];
                u8 idx = ((u8 *) lbl_80164824)[group * 3 + sub];
                void *entry = table[idx];
                void *mgr44 = g_scene->eventRecords;

                *(s32 **) (ctx + 0x85FC) =
                    ResolveRelOffsetEntry(mgr44, (s32) entry);
                ctx[2] = 2;
            } else {
                ctx[2] = 3;
            }
            *(f32 *) (ctx + 0x70C) = 0.0f;
        }

        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;
    }

    case 2: {
        s32 *table = *(s32 **) (ctx + 0x85FC);
        CurveChannel channel;
        f32 out[6];
        Mtx44 mtx;
        f32 scaledTimer;
        s32 truncated;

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

        RotZXYToMtx44(mtx, out[3], out[4], out[5]);

        /* BUG FIX: retail copies these 9 rotation-submatrix words as raw
         * u32 (lwz/stw), not f32 (lfs/stfs) - confirmed via disasm (no
         * float-pipe instructions at all for this whole block). A pure
         * bit-pattern copy, not floating-point motion. */
        *(Vec *) ((u8 *) actor + 0xC) = *(Vec *) mtx[0];
        *(Vec *) ((u8 *) actor + 0x18) = *(Vec *) mtx[1];
        *(Vec *) ((u8 *) actor + 0x24) = *(Vec *) mtx[2];

        truncated = (s32) scaledTimer;
        if (truncated > channel.lastFrame) {
            *(f32 *) (ctx + 0x70C) = 0.0f;
            ctx[2] = 3;
        }

        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;
    }

    case 3:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= 10.0f || (mask & 0xF00)) {
            ctx[2] = 4;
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
 * @note Address: 0x80008A8C
 * @note Size: 0x1D0
 * @note Match: 100% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 6 - Champion mode's OWN version of
 * game/UpdateAttractModeCameraPhase.c's own Attract Mode sibling (same overall shape: state 0
 * releases the active player's own held-child render flags then seeds
 * `ctx->778`/`77C`; state 1 waits for the active actor's own link- chain to
 * reach a specific value; states 2/3 accumulate elapsed time; state 4+
 * no-op). Called `(ctx, dt)` - no `pad`.
 *
 * The real Champion-mode-only addition: when the hole-count comparison picks
 * the "not yet at the last hole" path (`ctx->778 = 2`) AND the current save
 * slot's own mode byte (`g_levelTransitionParams[0] == 1`) matches, bumps a
 * per-save-slot counter (SaveSlotData.unlock3Progress, capped at 10) and, once
 * it reaches 10, fires a real unlock (`SetUnlockFlag(3)`) - a genuine
 * "do this N times" achievement gate.
 *
 * `rec`'s own sub-struct shape (case 0) and `player`'s own sub-struct shape
 * (case 1) are kept as raw offset casts - real field layout not independently
 * confirmed, matching this cluster's convention.
 *
 * The `playerBase = ctx; playerBase = playerBase + (...)` split (instead of a
 * single-statement `u8 *player = ctx + (...)`) is an artificial
 * register-allocator perturbation with no confirmed basis in retail's real
 * source - found, it forces MWCC to materialize the pointer with a real `add`
 * instead of folding the `+0x24` field offset into an indexed `lwzx` load,
 * matching retail's instruction shape exactly.
 */
s32 fn_80008A8C(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *scene = g_scene;
    u8 *playerBase;

    switch (ctx[2]) {
    case 0:
        *(s32 *) (ctx + 4) |= 0x10000000 | 0x800;
        CopySceneSlotView(scene, 1, 0);
        ActivateSceneView(scene, 1);

        if (*(void **) &g_actorTable[6] != NULL) {
            u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
            void *childA = *(void **) (rec + 4);
            void *childB = *(void **) (rec + 0x14);

            *(s32 *) ((u8 *) childA + 0x10) |= 0x20000000 | 0x40;
            *(s32 *) ((u8 *) childB + 0x10) |= 0x20000000 | 0x40;
            if (*(void **) (rec + 8) != NULL) {
                *(s32 *) (*(u8 **) (rec + 8) + 0x10) |= 0x20000000 | 0x40;
            }
            if (*(void **) (rec + 0xC) != NULL) {
                *(s32 *) (*(u8 **) (rec + 0xC) + 0x10) |= 0x20000000 | 0x40;
            }
        }

        ctx[2] = 2;
        if (ctx[0xF] >= ctx[0xC]) {
            ctx[0x778] = 1;
        } else {
            ctx[0x778] = 2;

            if (g_levelTransitionParams.exitReason == 1) {
                SaveSlotData *save = g_currentSaveSlot;
                if (save->unlock3Progress < 10) {
                    save->unlock3Progress++;
                    if (g_currentSaveSlot->unlock3Progress >= 10) {
                        SetUnlockFlag(3);
                    }
                }
            }
        }
        *(f32 *) (ctx + 0x77C) = 0.5f;
        break;

    case 1:
        playerBase = ctx;
        playerBase = playerBase + (ctx[0xE] * 0xA0);
        {
            u8 *player = playerBase;
            void *sub = *(void **) (player + 0x24);
            void *sub2 = *(void **) ((u8 *) sub + 0x74);

            if (*(u8 *) ((u8 *) sub2 + 0x7A) == 8) {
                f32 tmp;
                ctx[2] = (u8) (ctx[2] + 1);
                tmp = 0.0f;
                ctx[0x778] = 1;
                *(f32 *) (ctx + 0x77C) = tmp;
            }
        }
        break;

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

/**
 * @note Address: 0x80008E08
 * @note Size: 0x1A4
 * @note Match: 98.49% (fuzzy)
 *
 * The callback of the popup kind used by the Champion dialog and the world
 * hub pause menu (InitPadTriggerPopupRecord with kind 0x10). Op 2 (update)
 * does nothing and returns 0. Op 3 (draw) loads resource slot 8's texture if
 * it is not there yet and draws each item as a row: three backdrop pieces
 * (the highlighted set for the cursor's item, the plain one for the rest),
 * 40 units apart, and the item's text in a different color for the
 * highlighted one. Returns 1 for any op but 2.
 *
 * NonMatching: register numbering only (retail keeps the popup in r30 and
 * the loop counter in r31).
 */
s32 PopupItemListCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    s32 i;
    s32 dy;
    s32 textY;

    if (op == 2) {
        return 0;
    }
    if (op == 3) {
        if (!IsResourceSlotLoaded(8)) {
            LoadTextureCacheEntry(GetResourceSlot(8), 1, 0x430);
        }
        SetFontAtlas(0);
        dy = 0;
        textY = 0xD0;
        for (i = 0; i < record->itemCount; i++) {
            BindTextTexture(GetResourceSlotBinding(8));
            ClearVtxDesc(0);
            SetVtxAttr(0, 9, 1, 1, 3, 0);
            SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
            FlushChannelState();
            if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetY(&lbl_801647C4[0], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[1], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[2], 1, dy);
            } else {
                DrawQuadOffsetY(&lbl_801647C4[3], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[4], 1, dy);
                DrawQuadOffsetY(&lbl_801647C4[5], 1, dy);
            }
            DrawTextLineById(0xFE, textY, record->items[i].text, (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
            dy += 0x28;
            textY += 0x28;
        }
    }
    return 1;
}

/**
 * @note Address: 0x80008FAC
 * @note Size: 0x280
 *
 * Turns player `playerIndex` to face the level's target (ctx+0x2DC, at the
 * frog's own height): the frog (field0x24) gets the look-at rotation and
 * the player's targetDistance is updated; the character (field0x18[0])
 * and its two attached parts, when present, get the same rotation and step
 * half a unit along their own x axis.
 */
void AimPlayerAtTarget(void *ctx_, s32 playerIndex) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *players = (PlayerRecord *) ctx;
    Actor *frog = players[playerIndex].field0x24;
    Vec target;
    AlignedMtx44 look;
    Vec toTarget;
    Actor *model;

    target.x = *(f32 *) (ctx + 0x2DC);
    target.y = frog->pos.y;
    target.z = *(f32 *) (ctx + 0x2E4);
    BuildLookAtMtx44(look.m, &frog->pos, &target, &g_unitAxes[1]);
    SetActorRotFromMtxColumns(frog, look.m);
    SubVec(&toTarget, (Vec *) (ctx + 0x2DC), &frog->pos);
    players[playerIndex].targetDistance = ComputeDistance3D(&toTarget.x);

    model = players[playerIndex].field0x18[0];
    SetActorRotFromMtxColumns(model, look.m);
    ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    if ((model = players[playerIndex].field0x18[1]) != NULL) {
        SetActorRotFromMtxColumns(model, look.m);
        ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    }
    if ((model = players[playerIndex].field0x18[2]) != NULL) {
        SetActorRotFromMtxColumns(model, look.m);
        ScaleAddVec(&model->pos, &model->rot[0], -0.5f, &model->pos);
    }
}

/**
 * @note Address: 0x8000922C
 * @note Size: 0x200
 * @note Match: 100% (fuzzy)
 *
 * The scene-load callback of the course level state: the same pick as
 * PickAttractModeKinds (game/AttractMode.c) - the kind and sub-kind at
 * `g_levelData+0x2CE`/`+0x2CF`, from the transition params' mode0/mode1 when
 * either is set (filling in the other so the two differ), otherwise two
 * distinct random values 0-2 - and the same flags (0x20000040) on render slot
 * 3 + sub-kind and on every slot 0-2 other than the sub-kind's.
 */
void PickCourseKinds(void) {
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
 * @note Address: 0x8000942C
 * @note Size: 0x238
 * @note Match: 98.75% (fuzzy)
 *
 * Aims the actor of the level's current player along the direction at ctx+0x24: it becomes its
 * third basis row, the first is that crossed with the second and the second
 * the third crossed with the first (both normalized). Places the aim's child
 * actors (with the player's own value unless flag 1 of the level's flags is
 * set), then, by the scene view's camera mode: 1 puts the eye goal on the
 * aim line as far back from the actor as the eye is now, and marks the view
 * (+0x2F1 bit 2); 2 and 3 do the same to the view's second goal, restoring
 * its Y. Real struct names are unconfirmed.
 *
 * NonMatching: register numbering only (retail uses f29-f31 for the cross
 * product temporaries and the eye distance in a different order).
 */
void AimLevelPlayerAlongDirection(void *level, void *ctx) {
    SceneView *view = g_scene->activeView;
    u8 *player = (u8 *) level + ((u8 *) level)[0xE] * 0xA0 + 0x14;
    Actor *actor = *(Actor **) (player + 0x10);
    Vec deltaEye;
    Vec deltaGoal;
    f32 savedY;
    f32 distance;

    actor->rot[2] = *(Vec *) ((u8 *) ctx + 0x24);
    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
    NormalizeVec3(&actor->rot[0]);
    CrossVec(&actor->rot[2], &actor->rot[0], &actor->rot[1]);
    NormalizeVec3(&actor->rot[1]);
    if (!(*(u32 *) ((u8 *) level + 4) & 1)) {
        PlaceAimTurnChildActors(player, actor, *(void **) (player + 0x14));
    } else {
        PlaceAimTurnChildActors(player, actor, NULL);
    }
    switch (view->status) {
    case 3:
        savedY = view->unk350.y;
        view->unk350.y = actor->pos.y;
        SubVec(&deltaGoal, &view->unk350, &actor->pos);
        distance = -ComputeDistance3D(&deltaGoal.x);
        ScaleAddVec(&view->unk350, &actor->rot[2], distance, &actor->pos);
        view->unk350.y = savedY;
        break;
    case 2:
        break;
    case 1:
        SubVec(&deltaEye, &view->camera.eye, &actor->pos);
        distance = -ComputeDistance3D(&deltaEye.x);
        ScaleAddVec(&view->eyeGoal, &actor->rot[2], distance, &actor->pos);
        view->eyeGoal.y = view->camera.eye.y;
        view->unk2F1 |= 2;
        break;
    }
}

/**
 * @note Address: 0x80009664
 * @note Size: 0x8C0
 *
 * Champion mode's per-frame aim input, called by UpdateChampionAimPhase
 * with the player's pad and the scene view. The active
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
void ApplyChampionAimInput(void *ctx_, SceneView *view, PadSlot *pad, f32 dt) {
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
 * @note Address: 0x80009F24
 * @note Size: 0x1E8
 * @note Match: 94.88% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 4 - Champion mode's per-turn "advance
 * to next turn" gate (called `(ctx, pad)`, no `dt`).
 *
 * Computes a combined pad-event mask: with a real active pad, just its
 * own `trg` field; with no active pad (`pad == NULL`), OR's together the
 * `trg` of EVERY connected player's own assigned pad slot (`player->0x91`
 * as a signed index into `ctx+0x2BC..0x2C8`, skipped when negative/
 * unassigned) - the SAME "OR across all active players' pads" pattern
 * already documented for Champion mode's own main update loop (see
 * game/LevelStateUpdate.c's own top comment).
 *
 * Advances only when that mask is non-zero, OR a flag bit is set on
 * `ctx->4` (`0x800`), OR a per-turn idle counter (`rec->2`) exceeds 0x5A
 * (90) - i.e. real input, a forced-advance flag, or a real timeout, any
 * of which end the current player's own "waiting" period. If none of
 * those hold, stays (-1).
 *
 * On advance: resolves the active player's own throw-outcome "kind" byte
 * (`rec->77`) - kind 6 just clears `rec->76`; any other non-zero kind
 * shift-compacts `rec`'s own `+0x71` byte array by copying `+0x72`'s
 * value down into `+0x71` for every slot from `kind-1` through 3 (retail
 * compiles this small loop as an 8-way-unrolled Duff's device - not hand-
 * reproduced here, kept as a plain loop; real byte-exact match not
 * expected because of this), then clears `rec->75`; either way clears
 * `rec->77`. Always re-flags the active player's own actor
 * (`ctx->298->0x10 |= 0x20000000|0x40`), clears the pending event id
 * (`ctx->29C = -1`), and bumps a per-round turn counter (`rec->1`) -
 * once that counter reaches 8 with `rec->2 == 0` (idle), returns 0xB
 * (round complete); otherwise sets a flag bit on `ctx->4` (`0x10000000`)
 * and returns 0 (advance to the next state).
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots) + full ground-
 * truth disasm cross-check - every field offset/branch condition/call
 * shape above matches exactly; `rec`'s own sub-struct shape kept as raw
 * offset casts (real field layout not independently confirmed), matching
 * this cluster's convention.
 *
 * NonMatching, 90.1% fuzzy match, byte-exact size (488 bytes) - almost
 * all of the real gap is the unrolled shift-compact loop noted above
 * (retail's 8-way Duff's device vs. our plain loop); not chased further
 * given it's a genuine compiler-unrolling artifact, not a logic gap.
 */
s32 AdvanceChampionTurn(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
    s32 mask = 0;

    if (pad == NULL) {
        s32 count = ctx[0xC];
        u8 *player = ctx;

        for (; count > 0; count--) {
            s8 slot = *(s8 *) (player + 0x91);
            if (slot >= 0) {
                mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->trg;
            }
            player += 0xA0;
        }
    } else {
        mask = pad->trg;
    }

    if (mask != 0 || (*(s32 *) (ctx + 4) & 0x800) || (u8) (ctx[2] = (u8) (ctx[2] + 1)) > 0x5A) {
        s32 kind = rec[0x77];

        if (kind != 0) {
            if (kind == 6) {
                rec[0x76] = 0;
            } else {
                s32 i;
                for (i = kind - 1; i < 4; i++) {
                    rec[0x71 + i] = rec[0x72 + i];
                }
                rec[0x75] = 0;
            }
            rec[0x77] = 0;
        }

        {
            void *obj = *(void **) (ctx + 0x298);
            *(s32 *) ((u8 *) obj + 0x10) |= 0x20000000 | 0x40;
        }
        *(s32 *) (ctx + 0x29C) = -1;

        if ((u8) (rec[1] = rec[1] + 1) >= 8 && rec[2] == 0) {
            return 0xB;
        }

        *(s32 *) (ctx + 4) |= 0x10000000;
        return 0;
    }

    return -1;
}

/**
 * @note Address: 0x8000A10C
 * @note Size: 0xA00
 * @note Match: 92.62% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 3 - Champion mode's real "SWING" phase,
 * called through the same `LevelSubStateFn` shape as every sibling slot in
 * this table (`(ctx, pad, table, dt)`, see game/LevelStateUpdate.c's own
 * typedef) - `pad`/`table` are genuinely dead here (never touched by the
 * real prologue), but `dt` IS live (`fmr f28, f1` at function entry,
 * consumed later by the trail-fade-in timer in the `arg0->4 & 0x20` block).
 *
 * CONFIRMS THE OUTCOME-RESOLUTION THEORY: on first entry for this
 * sub-state (`ctx->2 == 0`), after snapshotting the target's own `anim`
 * position/orientation block (`anim->38-64`) into `ctx->780-0x7AC` and
 * re-arming the aim-trail render actor (`SetupVec3AddPairedSingle(actor, anim, 0.0f,
 * 1.0f, 0.0f)`, `actor->2F0 = 4`, plus a new `anim->74->0x114 = 0` reset
 * not present in the sibling slot below), the CAPTURED POWER VALUE
 * (`ctx->468`, the same 0.0-1.0 meter `UpdateChampionPowerPhase`/`UpdateSlotModeIntegrator` arm and
 * drive) is resolved into one of 4 outcome "kinds" via real, confirmed
 * disasm-verified thresholds:
 *  - `ctx->4 & 1` set (a full-power/instant-confirm flag from an earlier
 *    state): kind 6, sound event 0x12E, `StartWalkerSweep`.
 *  - else `ctx->468 < 0.25` (`0.25f`): kind 4, sound event 0x12F,
 *    `StartRandomLob` - THE REAL "TRIPPING/WEAK" OUTCOME the user described.
 *  - else `ctx->300 >= ctx->304` AND `ctx->468 >= 0.98` (`0.98f`,
 *    or `0.95`/`0.95f` when `ctx->29C == 8`, a costume-dependent
 *    variant): kind 0, sound event 0x130, `ctx->468` clamped to `1.0`,
 *    `ctx->4 |= 0x100`, `StartWalkerSweepUnscaled` - THE REAL "POWERED-UP" OUTCOME.
 *  - else (0.25 <= power < threshold, or the `ctx->300`/`ctx->304` gate
 *    fails): kind 2, sound event 0x12E, `StartWalkerSweepUnscaled` - a real "default/
 *    mid-power" outcome distinct from both extremes.
 * Both `>=` comparisons compile as `fcmpo`+`cror eq,gt,eq` (the same
 * combined-condition-bits idiom this project has hit many times before,
 * cross-checked directly against disasm at 0x8000A2E8/0x8000A2F4 - NOT
 * the `==` m2c's own raw output renders them as). Each kind forwards the
 * per-child "target lock" state (`StartWalkerSweep`/`StartRandomLob`/
 * `StartWalkerSweepUnscaled`), looks up a per-kind sound-event id from the SAME
 * `lbl_801693F4` row table `DispatchAttractModeAimReaction` uses, and calls
 * `SetActorExtraDataFields0x114And0x7E`/`PlaySfxAtPositionB`.
 * Every `PlaySfxAtPositionB` call in this function passes a real
 * 3rd argument (100.0f, confirmed via ground-truth disasm at each call
 * site) - see game/InvokeMarkerCallbackA.c for why this is a real,
 * threaded parameter and not dead/garbage despite the callee's own
 * transparent-forwarding body.
 *
 * Every subsequent frame recomputes the target's own on-screen distance
 * (`ComputeDistance3D` against a hand-transcribed paired-single delta of
 * `ctx->2DC/2E0/2E4/2E8` vs `anim->38/3C/40/44` - the SAME idiom and SAME
 * field offsets as game/DispatchAttractModeAimReaction.c's own identical block) into the
 * active player's own `+0x80` field, then runs the SAME per-`ctx->4`-bit
 * state machine as that sibling (trail-sound-armed 0x20 bit incl. a
 * `StartActorEvent` hit-reaction cue and a NEW inline `g_levelData`-relative
 * `+0x9A` u16 hit-counter increment/clamp this slot has that the sibling
 * doesn't - it calls `AddPlayerSlotCounterDelta` there instead, a genuine
 * per-mode difference, not an error; animation-range 0x200 bit; 0x80000000
 * bit; 0x400/shake-ease 0x02000000 bit gated by a real `fabsf()` compile
 * m2c can't decode, `ps_abs`).
 *
 * The 31-way switch on `anim->74->7A` (jump table `jumptable_80164908`,
 * game/GameStates_3.c) is - case-grouping, target
 * offsets, and callees - a byte-for-byte structural TWIN of
 * game/DispatchAttractModeAimReaction.c's own internal switch (same 5-way group at
 * `0x858`/cases 8,10,20,21,25; same 4-way group at `0x8E0`/cases
 * 14-17; same 2-way group at `0x83C`/cases 19,24; same case-1/6/13/30/
 * 0+4 shapes) - strong independent confirmation this per-target-"kind"
 * flight/landing-reaction dispatch is a SHARED mechanism between Champion
 * and Attract Mode's own per-turn clusters, not two coincidentally-similar
 * functions. One real, confirmed structural difference from the sibling:
 * case 6's rotation block gates on a NEW near-zero-delta-magnitude check
 * (`ComputeNormalizedXZDelta`'s own real-but-`void`-declared `f1` side
 * return, captured via a targeted 2-instruction asm island rather than
 * the sibling's always-full dot-product path) - when `actor` is already
 * essentially coincident with `anim`'s own position, this slot snaps
 * `actor` forward along `anim`'s own facing direction instead of
 * attempting a degenerate (near-zero-axis) rotation; case 14-17 also sets
 * an extra `0x20000000|0x40` flag pair on up to 4 related record pointers
 * (`rec->4`/`rec->8`/`rec->C`/`rec->14`'s own `+0x10` field) the sibling's
 * analogous case does not touch - both differences cross-checked directly
 * against ground-truth disasm, not guessed.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_800086E4_text.s, run
 * together with the jump table's own object,
 * build/GKREB2/asm/game/GameStates_3.s, to resolve the
 * `bctr` jump-table cross-object reference) plus full ground-truth disasm
 * cross-check of every M2C_ERROR spot (both `cror` combines, 1 fabsf gate,
 * 3 paired-single delta/ComputeDistance3D-shaped islands, the dot-product
 * fold, the cross-product axis block) and every callee whose real arg
 * count/type disagreed with m2c's own guess, cross-checked against this
 * project's own already-confirmed headers where one existed (10+ real
 * call-argument fixes total). `ctx`/`rec`/`anim`/`actor`'s own real struct
 * shapes kept as raw M2C_FIELD offset casts, not independently confirmed -
 * matching this cluster's own established convention. NonMatching first
 * pass - not chased to byte parity given the size of this function, per
 * this project's own established convention for this dispatch-table
 * cluster.
 */
s32 UpdateChampionSwingPhase(void *ctx_, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *actor = g_scene->activeView;
    void *rec = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
    void *anim = M2C_FIELD(rec, void **, 0x10);
    void *child1 = M2C_FIELD(rec, void **, 0x4);
    void *childB = M2C_FIELD(rec, void **, 0x14);

    if ((u8) M2C_FIELD(ctx, u8 *, 2) == 0) {
        s32 kind;
        u16 soundEvent;

        M2C_FIELD(ctx, Vec *, 0x780) = ((Actor *) anim)->pos;
        M2C_FIELD(ctx, Vec *, 0x78C) = ((Actor *) anim)->rot[0];
        M2C_FIELD(ctx, Vec *, 0x798) = ((Actor *) anim)->rot[1];
        M2C_FIELD(ctx, Vec *, 0x7A4) = ((Actor *) anim)->rot[2];

        /* NOT present in game/DispatchAttractModeAimReaction.c's own analogous block - a
         * real, confirmed extra reset on this slot only. */
        M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x114) = 0;

        SetupVec3AddPairedSingle(actor, anim, 0.0f, 1.0f, 0.0f);
        M2C_FIELD(actor, u8 *, 0x2F0) = 4U;

        if (M2C_FIELD(ctx, s32 *, 4) & 1) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 5);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 8), 5);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 0xC), 5);
            }
            kind = 6;
            StartWalkerSweep((Actor *) anim, (MotionSweep *) (ctx + 0x300), ctx + 0x460);
            soundEvent = 0x12E;
        } else if (M2C_FIELD(ctx, f32 *, 0x468) < 0.25f) {
            /* THE REAL "TRIPPING/WEAK" POWER THRESHOLD: power < 0.25. */
            M2C_FIELD(ctx, s32 *, 4) |= 0x80;
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 4);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 8), 4);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                SetActorReactionKindAndSwitchAnim((s32) M2C_FIELD(rec, u32 *, 0xC), 4);
            }
            kind = 4;
            StartRandomLob((Actor *) anim, (MotionSweep *) (ctx + 0x300));
            soundEvent = 0x12F;
        } else {
            f32 threshold = 0.98f;
            if ((s32) M2C_FIELD(ctx, s32 *, 0x29C) == 8) {
                threshold = 0.95f;
            }

            /* Real `>=` comparisons - both compile as `fcmpo`+
             * `cror eq,gt,eq` (confirmed at 0x8000A2E8/0x8000A2F4), m2c's
             * own raw output mis-renders this combined-bits idiom as
             * `==`. */
            if ((M2C_FIELD(ctx, f32 *, 0x300) >= M2C_FIELD(ctx, f32 *, 0x304)) &&
                (M2C_FIELD(ctx, f32 *, 0x468) >= threshold)) {
                /* THE REAL "POWERED-UP" POWER THRESHOLD: power >= 0.98
                 * (or >= 0.95 for the ctx->29C == 8 costume variant). */
                M2C_FIELD(ctx, f32 *, 0x468) = (f32) 1.0f;
                M2C_FIELD(ctx, s32 *, 4) |= 0x100;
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
            StartWalkerSweepUnscaled((Actor *) anim, (MotionSweep *) (ctx + 0x300), ctx + 0x460);
        }

        {
            s16 *row = lbl_801693F4[M2C_FIELD(rec, u8 *, 3)];
            SetActorExtraDataFields0x114And0x7E(child1, row[kind], row[kind + 1]);
        }
        PlaySfxAtPositionB(soundEvent, (u8 *) child1 + 0x38, 100.0f);
        M2C_FIELD(ctx, s32 *, 4) &= 0xFFFFFFE3;
        M2C_FIELD(ctx, s8 *, 0x779) = 0;
        M2C_FIELD(ctx, u8 *, 2) = (u8) (M2C_FIELD(ctx, u8 *, 2) + 1);
    }

    {
        Vec delta;

        SubVec(&delta, &M2C_FIELD(ctx, Vec *, 0x2DC), &((Actor *) anim)->pos);
        *(f32 *) (ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x80) = ComputeDistance3D(&delta.x);
    }

    if (M2C_FIELD(ctx, s32 *, 4) & 0x20) {
        if ((u8) M2C_FIELD(ctx, u8 *, 0x778) != 3) {
            M2C_FIELD(ctx, u8 *, 0x778) = 3U;
            M2C_FIELD(ctx, f32 *, 0x8608) = (f32) 0.0f;
            PlayUISound(0x13C);
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 9, 0);
            }
        }
        if (((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 6) &&
            (((M2C_FIELD(ctx, f32 *, 0x8608) = (f32) (M2C_FIELD(ctx, f32 *, 0x8608) + dt)), (M2C_FIELD(ctx, f32 *, 0x8608) > 3.0f)) ||
             (IsScaleRecordFinished(M2C_FIELD(ctx, ScaleRecord **, 0x85F4)) != 0))) {
            fn_8004F678();
            return 4;
        }
    }

    if (M2C_FIELD(ctx, s32 *, 4) & 0x200) {
        u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
        if (!((s32) animState < 4 || ((s32) animState >= 5 && (s32) animState < 7))) {
            M2C_FIELD(ctx, s32 *, 4) &= 0xFFFFFDFF;
        }
    }

    {
        s32 flags = M2C_FIELD(ctx, s32 *, 4);
        if ((flags & 0x80000000) && ((s32) M2C_FIELD(anim, s8 *, 0x47D) == 0)) {
            M2C_FIELD(ctx, s32 *, 4) = (s32) (flags & 0x7FFFFFFF);
        }
    }

    {
        s32 flags = M2C_FIELD(ctx, s32 *, 4);
        if (!(flags & 0x400)) {
            if ((flags & 0x02000000) && ((u8) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A) != 0x1E)) {
                f32 prev = M2C_FIELD(actor, f32 *, 0x33C);
                /* Real fabsf() gate - m2c cannot decode `ps_abs`, its raw
                 * output rendered this as a plain (wrong) `>` comparison
                 * missing the absolute value entirely. */
                f32 diff = M2C_FIELD(ctx, f32 *, 0x8614) - prev;
                if (fabsf(diff) > 0.05f) {
                    M2C_FIELD(actor, f32 *, 0x33C) = (f32) ((0.125f * diff) + prev);
                } else {
                    M2C_FIELD(ctx, s32 *, 4) &= 0xFDFFFFFF;
                }
            }

            {
                u8 animState = M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u8 *, 0x7A);
                switch (animState) {
                case 1:
                    if (IsModelAnimPastMarker(child1) == 1) {
                        M2C_FIELD(ctx, void **, 0x7B0) = Z_Malloc(0x1000U);
                        M2C_FIELD(ctx, u8 *, 0x802) = 0;
                        M2C_FIELD(ctx, u8 *, 0x800) = 0;
                        M2C_FIELD(ctx, void **, 0x294) = anim;
                        SetTargetIdAndFlag(childB, 1);
                        if (M2C_FIELD(ctx, s32 *, 4) & 1) {
                            FireActorMovementEvent(anim, 3);
                            PlaySfxAtPositionB(0x144U, (u8 *) childB + 0x38, 100.0f);
                            if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 1939.0f, 255.0f, 0.0f);
                            }
                        } else {
                            FireActorMovementEvent(anim, 2);
                            PlaySfxAtPositionB(lbl_801647A4[M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x78)], (u8 *) childB + 0x38, 100.0f);
                            if ((s8) M2C_FIELD(rec, s8 *, 0x7D) >= 0) {
                                s32 flags2 = M2C_FIELD(ctx, s32 *, 4);
                                if (flags2 & 0x80) {
                                    InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 1939.0f, 255.0f, 0.0f);
                                } else if (flags2 & 0x100) {
                                    InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 768.0f, 255.0f, 0.0f);
                                } else {
                                    InitRumbleChannelPattern(g_padRumbleChannels, (s8) M2C_FIELD(rec, s8 *, 0x7D), 7650.0f, 1108.0f, 255.0f, 0.0f);
                                }
                            }
                        }
                        SetSlotModeFlag(ctx + 0x460, 0);
                    }
                    return -1;

                case 6:
                    if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                        StartSceneViewFollow(actor, anim, 1);
                    } else {
                        s32 flags3 = M2C_FIELD(ctx, s32 *, 4);
                        if (flags3 & 0x20) {
                            if ((u8) M2C_FIELD(ctx, u8 *, 0x778) != 3) {
                                M2C_FIELD(ctx, u8 *, 0x778) = 3U;
                                {
                                    /* Real disasm re-reads `g_levelData`
                                     * fresh from its own global (rather
                                     * than reusing `ctx`, even though
                                     * `ctx == g_levelData` at runtime -
                                     * see game/LevelStateUpdate.c) to
                                     * increment/clamp a per-active-slot
                                     * u16 hit counter at +0x9A. NOT the
                                     * same as game/DispatchAttractModeAimReaction.c's own
                                     * analogous `AddPlayerSlotCounterDelta
                                     * (1, 1)` call - a genuine per-mode
                                     * difference. */
                                    u8 *slot = (u8 *) g_levelData + (M2C_FIELD((void *) g_levelData, u8 *, 0xE) * 0xA0) + 0x14;
                                    s32 hitCount = (s32) M2C_FIELD(slot, s16 *, 0x9A) + 1;
                                    if (hitCount <= 0xFFFF) {
                                        M2C_FIELD(slot, u16 *, 0x9A) = (u16) hitCount;
                                    }
                                }
                                PlayUISound(0x13C);
                            }
                        } else {
                            if (!(flags3 & 0x200)) {
                                M2C_FIELD(ctx, s32 *, 4) = (s32) (flags3 | 0x200);
                                M2C_FIELD(ctx, f32 *, 0x8610) = (f32) 0.0f;
                            } else {
                                f32 t = M2C_FIELD(ctx, f32 *, 0x8610);
                                if (t < 1.0f) {
                                    t = (2.0f * dt) + t;
                                    if (t > 1.0f) {
                                        t = 1.0f;
                                    }
                                    M2C_FIELD(ctx, f32 *, 0x8610) = t;
                                }
                            }
                            {
                                f32 trailFade1 = M2C_FIELD(actor, f32 *, 0x33C);
                                if (trailFade1 > 1.75f) {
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
                                /* Turns `actor` about `anim`'s origin toward `anim`'s facing,
                                * or snaps it one facing-step ahead when it is already at the
                                * origin (a check DispatchAttractModeAimReaction lacks). */
                                Vec delta;
                                Vec dir;

                                dir.x = M2C_FIELD(anim, f32 *, 0x5C);
                                dir.y = 0.0f;
                                dir.z = M2C_FIELD(anim, f32 *, 0x64);
                                NormalizeVec3(&dir);

                                if (ComputeNormalizedXZDelta(&delta, (Vec *) ((u8 *) anim + 0x38), (Vec *) actor) <= 1e-07f) {
                                    AddVec((Vec *) actor, &dir, (Vec *) ((u8 *) anim + 0x38));
                                } else {
                                    f32 dot = DotVec(&delta, &dir);

                                    if (dot < 0.9848077f) {
                                        Mtx44 rotMtx;
                                        Vec offset;

                                        CrossVec(&delta, &dir, &delta);
                                        NormalizeVec3(&delta);
                                        AxisAngleToMtx44(rotMtx, &delta, GetReflectionAngle(dot) * 0.0625f);
                                        SubVec(&offset, (Vec *) actor, (Vec *) ((u8 *) anim + 0x38));
                                        RotatePoint(&offset, &offset, rotMtx);
                                        AddVec((Vec *) actor, (Vec *) ((u8 *) anim + 0x38), &offset);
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
                    s32 flags4 = M2C_FIELD(ctx, s32 *, 4);
                    if (!(flags4 & 4)) {
                        M2C_FIELD(ctx, s32 *, 4) = (s32) (flags4 | 4);
                        StartSceneViewFollow(actor, anim, 1);
                    }
                    return -1;
                }

                case 13: {
                    s32 flags5 = M2C_FIELD(ctx, s32 *, 4);
                    if (!(flags5 & 0x10)) {
                        Vec pos;
                        s32 rank;
                        pos.x = M2C_FIELD(anim, f32 *, 0x38);
                        pos.y = M2C_FIELD(anim, f32 *, 0x3C);
                        pos.z = M2C_FIELD(anim, f32 *, 0x40);
                        M2C_FIELD(ctx, s32 *, 4) = (s32) (flags5 | 0x10);
                        rank = fn_8001149C(anim, 0x14);
                        if (rank > 0) {
                            RewindActorSnapshot(anim, rank);
                            StartSceneViewReactionShot(actor, anim, &pos, -1);
                        }
                    }
                    return -1;
                }

                case 14:
                case 15:
                case 16:
                case 17: {
                    s32 flags6 = M2C_FIELD(ctx, s32 *, 4);
                    if (!(flags6 & 8)) {
                        M2C_FIELD(ctx, s32 *, 4) = (s32) ((flags6 & 0xFFFFFFFB) | 8);
                        StartSceneViewRebound(actor, anim);
                        /* NOT present in game/DispatchAttractModeAimReaction.c's own
                         * analogous case - a real, confirmed extra flag
                         * pair set on up to 4 related record pointers'
                         * own `+0x10` field. */
                        M2C_FIELD(child1, s32 *, 0x10) |= 0x20000000 | 0x40;
                        M2C_FIELD(childB, s32 *, 0x10) |= 0x20000000 | 0x40;
                        if (M2C_FIELD(rec, void **, 8) != NULL) {
                            M2C_FIELD(M2C_FIELD(rec, void **, 8), s32 *, 0x10) |= 0x20000000 | 0x40;
                        }
                        if (M2C_FIELD(rec, void **, 0xC) != NULL) {
                            M2C_FIELD(M2C_FIELD(rec, void **, 0xC), s32 *, 0x10) |= 0x20000000 | 0x40;
                        }
                    }
                    return -1;
                }

                case 30:
                    if ((u8) M2C_FIELD(actor, u8 *, 0x2F0) != 1) {
                        StartSceneViewFollow(actor, anim, 1);
                    }
                    {
                        s32 flags7 = M2C_FIELD(ctx, s32 *, 4);
                        if (!(flags7 & 0x02000000)) {
                            M2C_FIELD(ctx, s32 *, 4) = (s32) (flags7 | 0x02000000);
                            M2C_FIELD(ctx, f32 *, 0x8614) = (f32) M2C_FIELD(actor, f32 *, 0x33C);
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

    return -1;
}

/**
 * @note Address: 0x8000AB0C
 * @note Size: 0x138
 * @note Match: 98.40% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 2 - Champion mode's real "POWER" phase:
 * this is the state that arms the throw-power meter the user described
 * (a bar that auto-moves and is stopped by a button press). Called as
 * `(ctx, pad)` - no `dt` arg, unlike the Attract Mode `lbl_8016E77C`
 * table's own 3-arg `(ctx, pad, dt)` shape.
 *
 * On the first call for this state (`ctx->2 == 0`): same first-frame
 * aim-preview render-state setup this whole aim/turn subsystem shares
 * (`ActivateSceneView`/`OrbitSceneViewCamera`, matching game/UpdateAttractModePowerPhase.c's own
 * identical call shape - `ActivateSceneView`'s own return value is passed
 * straight through as `OrbitSceneViewCamera`'s 1st arg, never stored), sets a flag
 * bit on `ctx->4`, frees/clears `ctx->378` if allocated, copies the
 * active player's own `+0x58` field into `ctx->470`, and - the real "arm
 * the meter" call - `InitAspectRatioStructAndPlaySound(ctx->460, ctx->300)` (the same already-
 * landed helper game/UpdateAttractModePowerPhase.c's own first-frame block also calls;
 * see include/game/GameState.h's own `GAME_STATE_ATTRACT_MODE` enum
 * comment for the full writeup on how this arms the real oscillating
 * meter at `g_levelData+0x468`, driven every frame by the already-landed
 * `UpdateSlotModeIntegrator`'s own `case 3`, independent of this state's own logic).
 *
 * With no active pad (`pad == NULL` - the AI/no-controller auto-stop
 * path): once the live meter value (`ctx->468`) reaches a per-round
 * threshold (`ctx->710`), stops it via `fn_80010130` and advances to
 * state 3. Otherwise stays (-1).
 *
 * With a real pad: remaps 2 raw trigger bits into the same synthesized
 * 0x100/0x200 "confirm"/"cancel" bits this aim/turn subsystem's sibling
 * states already use (only when the active player's own `+0x98` control-
 * scheme byte is 2), then: cancel bit -> back to state 1 (aim); confirm
 * bit -> THE REAL STOP-BUTTON PRESS - freezes the meter via
 * `fn_80010130` (whatever `ctx->468` currently holds becomes the final
 * captured power) and advances to state 3. Otherwise stays (-1).
 *
 * Confirmed via m2c + full ground-truth disasm cross-check: fixed the 1
 * `cror`-combined float comparison m2c rendered as `==` (real disasm
 * confirms `cror eq,gt,eq` synthesizes a `>=` test, the same idiom this
 * project has hit many times before), the 2 call-argument chains m2c's
 * own raw output dropped (both already cross-checked against this
 * project's own established real headers for these callees), and a real
 * "2 early returns share one epilogue instance" structural gap (an early
 * `return -1` inside the `pad == NULL` branch cost 2 extra instructions
 * vs. falling through to the function's own single trailing `return -1`
 * - closed 37 diffs -> 6 this way).
 *
 * NonMatching, 3 real word diffs remaining (byte-exact size, 312 bytes) -
 * retail computes the active player's own `+0x58` field address via a
 * plain constant-offset `lfs f0, 0x58(r5)`, our compile via an indexed
 * `lfsx` off a separately-computed `+0x58` pointer. Tried inlining the
 * pointer arithmetic, a local-variable split, an explicit `u8 *player =
 * ctx + ctx[0xE]*0xA0;` pointer local, and an array-subscript form
 * (`&ctx[ctx[0xE]*0xA0]`) - all compile byte-identical to the current
 * form. A pure instruction-selection tie-break, not chased further.
 */
s32 UpdateChampionPowerPhase(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;

    if (ctx[2] == 0) {
        OrbitSceneViewCamera(ActivateSceneView((void *) g_scene, 0), (Vec *) (ctx + 0x324), 0);
        *(s32 *) (ctx + 4) = (*(s32 *) (ctx + 4) & 0xBFFFFFFF) | 0x80000000;

        if (*(void **) (ctx + 0x378) != NULL) {
            FreeIndexedElementArray(*(void **) (ctx + 0x378));
            *(void **) (ctx + 0x378) = NULL;
        }

        *(f32 *) (ctx + 0x470) = *(f32 *) (ctx + (ctx[0xE] * 0xA0) + 0x58);

        InitAspectRatioStructAndPlaySound(ctx + 0x460, ctx + 0x300);
        ctx[2] = (u8) (ctx[2] + 1);
    }

    if (pad == NULL) {
        if (*(f32 *) (ctx + 0x468) >= *(f32 *) (ctx + 0x710)) {
            fn_80010130((s8 *) (ctx + 0x460));
            return 3;
        }
    } else {
        u32 mask = pad->trg;

        /* Left as a raw offset cast (not `->controlScheme`, see
         * include/game/GameState.h's own PlayerRecord.controlScheme
         * comment): every struct-cast/pointer-local form tried here
         * compiles to extra `addi`+indexed-load instructions retail
         * doesn't have (confirmed via rawdiff - the combined-expression
         * form below is the one that reproduces retail's real single
         * mulli/add/lbz immediate-offset addressing), same class of
         * plateau this function's own +0x58 access is already flagged
         * for above. */
        if (ctx[(ctx[0xE] * 0xA0) + 0x98] == 2) {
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
            return 3;
        }
    }

    return -1;
}

/**
 * @note Address: 0x8000AC44
 * @note Size: 0xA34
 * @note Match: 94.86% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 1 - Champion mode's real "AIM" phase:
 * the state that resets the throw-power meter and lets the active
 * player steer the aim reticle before arming the meter (state 2,
 * `UpdateChampionPowerPhase`, game/UpdateChampionPowerPhase.c) and finally freezing it (state 3,
 * `UpdateChampionSwingPhase`) - see include/game/GameState.h's own
 * `GAME_STATE_ATTRACT_MODE` enum comment for the full cross-state
 * writeup.
 *
 * On the first call for this state (`ctx->2 == 0`): same first-frame
 * targeting-reticle/aim-trail setup this whole aim/turn subsystem
 * shares (`PlaceAimTurnChildActors`/`SetTargetIdAndFlag`/`FireActorMovementEvent`/
 * `SetAnimChannelNodeFlag` - matching game/SetupLevelStateTurn.c's own identical claim/
 * dismiss block, including its `rec->3 == 0xA` extra reticle-kind
 * toggle - and `ActivateSceneView`/`SetupVec3AddPairedSingle`/`OrbitSceneViewCamera` for the aim
 * trail, matching game/SetupAimTurnState.c's own shape), THE REAL "RESET THE
 * METER" WRITE - `ctx->468 = 0.0f` (the same live 0.0-1.0 power-bar
 * position `UpdateSlotModeIntegrator`'s own `case 3` oscillates every frame,
 * independent of this state's own logic) - and fades the meter widget
 * IN via `SetSlotModeFlag(ctx+0x460, 1)` (the same already-landed
 * helper `UpdateChampionPowerPhase`'s own first-frame block also calls, with the
 * same `1` "show" argument).
 *
 * Every frame: a "pause requested" early-out (any pad's `trg` bit
 * 0x1000 while `g_levelTransitionParams[0] != 7` immediately plays UI
 * sound 0x180 and advances to state 5 - not present in any of this
 * cluster's other sibling states, genuinely new to this one), then
 * dispatches on the pad's remapped confirm/cancel/aim-shift mask
 * (0x100/0x200/0x800, with the same control-scheme-2 raw-trigger-bit
 * remap this subsystem's siblings share): 0x200 either releases the
 * reticle back to the "hover" marker (`ctx+0x460` fade-out) and returns
 * to state 0, or (if already hovering) falls into the same "release"
 * block 0x100 uses; 0x800 shifts the aim marker forward one waypoint
 * (`SetupAimTrailMarker`, UI sound 0x185); 0x100 either releases the reticle
 * back to hover (same block as above) or, if already hovering, THE
 * REAL "CONFIRM AIM" PRESS - advances to state 2; 0x400 is the
 * "message pending" check this cluster's siblings all share
 * (`PlayUISound(0x17C)` vs `StartThrowResultScreen`, returning 7).
 *
 * After the mask dispatch: reads the active player's own raw D-pad
 * tilt bytes (control-scheme 1 uses `pad->prevStickX/Y`, else
 * `pad->prevSubstickX/Y` - same convention as game/SetupStrokePlayAimTurnState.c's own
 * `dx`/`dy` selection), releases the reticle back to the "drag" marker
 * if the hover marker was tilted, then either updates a rotation angle
 * (`marker->2F0 == 3`, same `marker->374` clamp idiom as every sibling
 * in this cluster) or blends a candidate aim-position (real Gekko
 * paired-single `ps_madds0` tilt-blend, hand-transcribed from disasm -
 * m2c cannot decode `ps_madds0`/`ps_add`/`ps_sub`) toward the marker's
 * own 0x18/0x20 and 0xC/0x14 waypoint fields, then adds the marker's
 * CURRENT position and - if a real hole/target reference point exists
 * (`GetSkyDomePosition`) - only commits the new position when its distance
 * from that reference point stays under a threshold (`100.0f`);
 * with no reference point, the new position always commits. This
 * distance gate (clamping the steered position against the real
 * target) is genuinely different from game/SetupStrokePlayAimTurnState.c's own
 * analogous tail block (which adds the reference point INTO the
 * accumulator rather than gating a separately-computed current-
 * position candidate against it) - not reconciled with that file,
 * kept as this function's own real confirmed shape.
 *
 * Finishes by delegating to `ApplyChampionAimInput` (this cluster's own "hold to
 * steer" resolve-tail delegate, structural sibling of the already-
 * landed `ApplyAttractAimInput`/`ApplyStrokePlayAimInput`), recomputing the marker's own
 * distance from its resolved-course target (`ComputeDistance3D`,
 * stored to `ctx->484`), and the same claim/dismiss target-lock toggle
 * block (with the `rec->3 == 0xA` extra reticle-kind step) run once
 * more whenever that distance crosses `4.0f`/`2.0f`.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8000AC44_text.s) plus
 * full ground-truth disasm cross-check: fixed 4 call-argument chains
 * m2c's own raw output dropped or undercounted (`SetActorReactionKindAndSwitchAnim`'s real
 * first `s32` argument at all 3 call sites, `SetupVec3AddPairedSingle`'s real
 * leading actor-pointer argument, `fn_80011418`'s real 2nd argument,
 * and `SetupAimTrailMarker`'s real leading marker-pointer argument - the last
 * cross-checked directly against this call site's own register
 * liveness, not copied from a sibling file's own possibly-incomplete
 * guess), and hand-transcribed all 4 real paired-single blocks
 * (2 `ps_madds0` tilt-blend islands, a `ps_add` position-accumulate,
 * a `ps_sub` distance-delta - all sharing the established project
 * idiom of `register f32` locals + a real `asm{}` island, each
 * constant's pointer scoped tightly around its own island per this
 * project's established branch+multi-constant transcription rule).
 * Real struct shapes for `ctx`/the per-slot player record/the marker
 * actor kept as raw offset casts, matching every other sibling in this
 * cluster - not independently confirmed. NonMatching first pass - not
 * chased to byte parity given this function's size.
 */
s32 UpdateChampionAimPhase(void *ctx_, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *scene = g_scene;
    void *rec = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
    SceneView *marker;

    if ((u8) M2C_FIELD(ctx, u8 *, 2) == 0) {
        void *channel = M2C_FIELD(rec, void **, 0x10);
        void *rec2;
        Actor *childA;
        void *childB;

        SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 1);
        if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 8), 1);
        }
        if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 0xC), 1);
        }

        rec2 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
        childA = M2C_FIELD(rec2, Actor **, 0x10);
        childB = M2C_FIELD(rec2, void **, 0x14);

        if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
            PlaceAimTurnChildActors(rec2, childA, childB);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
            SetTargetIdAndFlag(childB, 0);
            FireActorMovementEvent(childA, 1);
            if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 4), 5, TRUE);
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 8), 5, FALSE);
            }
        } else {
            PlaceAimTurnChildActors(rec2, childA, NULL);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
            FireActorMovementEvent(childA, 1);
            SwitchAnimChannel(childA, 0);
            if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 4), 5, FALSE);
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 8), 5, TRUE);
            }
        }

        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0xC0000000);
        M2C_FIELD(ctx, f32 *, 0x468) = (f32) 0.0f;
        SetSlotModeFlag(ctx + 0x460, 1);

        {
            void *aimSlot = ActivateSceneView(scene, 0);
            void *fieldPtr = M2C_FIELD(ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), void **, 0x24);
            SetupVec3AddPairedSingle(aimSlot, fieldPtr, 0.0f, 1.0f, 0.0f);
            OrbitSceneViewCamera(aimSlot, (Vec *) (ctx + 0x324), FALSE);
        }
        CopySceneSlotView(scene, 2, 0);

        if ((u32) M2C_FIELD(ctx, u32 *, 0x378) == 0U) {
            M2C_FIELD(ctx, void **, 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (SimulateProjectileLanding((MotionSweep *) (ctx + 0x300), (Vec *) (ctx + 0x354), 1) != 0) {
            CollectSweepHits((MotionSweep *) (ctx + 0x300));
        }

        fn_80011418(channel, M2C_FIELD(channel, void **, 0x74));
        CopySceneSlotView(scene, 1, 0);

        M2C_FIELD(ctx, f32 *, 0x388) = (f32) 0.0f;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) 0.0f;
        M2C_FIELD(ctx, u8 *, 2) = (u8) (M2C_FIELD(ctx, u8 *, 2) + 1);
    }

    if (pad == NULL) {
        s32 flags;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) (M2C_FIELD(ctx, f32 *, 0x70C) + dt);
        flags = M2C_FIELD(ctx, s32 *, 4);
        if (!(flags & 0x1000) && (M2C_FIELD(ctx, f32 *, 0x70C) > 3.0f)) {
            return 2;
        }
        if ((flags & 0x1000) && (flags & 0x2000)) {
            if (SimulateProjectileLanding((MotionSweep *) (ctx + 0x300), (Vec *) (ctx + 0x354), 1) != 0) {
                CollectSweepHits((MotionSweep *) (ctx + 0x300));
            }
            M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0xFFFFDFFF);
        }
        return -1;
    }

    marker = ((Scene *) scene)->activeView;

    if ((g_levelTransitionParams.exitReason != 7) && (pad->trg & 0x1000)) {
        PlayUISound(0x180);
        return 5;
    }

    {
        u32 mask = pad->trg;
        u8 playerOff = M2C_FIELD(ctx, u8 *, 0xE) * 0xA0;

        if (((PlayerRecord *) (ctx + playerOff))->controlScheme == 2) {
            if (mask & 0x40) {
                mask |= 0x100;
            }
            if (mask & 0x20) {
                mask |= 0x200;
            }
        }

        if (mask & 0x200) {
            if (marker != &((Scene *) scene)->views[1]) {
                SetSlotModeFlag(ctx + 0x460, 0);
                return 0;
            }
            goto reset_marker;
        }
        if (mask & 0x800) {
            if (marker != &((Scene *) scene)->views[1]) {
                if (marker == &((Scene *) scene)->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    StartArcChaseCamera(ActivateSceneView(scene, 2), (MotionSweep *) (ctx + 0x300), 0);
                }
                marker = ActivateSceneView(scene, 1);
                SetupAimTrailMarker(marker, ctx + 0x354, ctx + 0x324, M2C_FIELD(ctx, f32 *, 0x8600));
                PlayUISound(0x185);
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0x7FFFFFFF);
            } else {
                goto reset_marker;
            }
            goto tilt_check;
        }
        if (mask & 0x100) {
            if (marker != &((Scene *) scene)->views[0]) {
            reset_marker : {
                void *newMarker = ActivateSceneView(scene, 0);
                marker = newMarker;
                OrbitSceneViewCamera(newMarker, (Vec *) (ctx + 0x324), FALSE);
                memcpy((u8 *) scene + 0x7B0, marker, 0x3A0);
                SetSlotModeFlag(ctx + 0x460, 1);
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0x80000000);
                goto tilt_check;
            }
            }
            return 2;
        }
        if (mask & 0x400) {
            if ((u8) M2C_FIELD(ctx + playerOff, u8 *, 0x8B) > 5U) {
                PlayUISound(0x17C);
                goto tilt_check;
            }
            StartThrowResultScreen(ctx + 0x808);
            return 7;
        }
    }

tilt_check : {
    f32 tiltX, tiltY;

    if (((PlayerRecord *) ctx)[M2C_FIELD(ctx, u8 *, 0xE)].controlScheme == 1) {
        tiltX = pad->prevStickX;
        tiltY = pad->prevStickY;
    } else {
        tiltX = pad->prevSubstickX;
        tiltY = pad->prevSubstickY;
    }

    if ((marker == &((Scene *) scene)->views[0]) && ((tiltX != 0.0f) || (tiltY != 0.0f))) {
        memcpy((u8 *) scene + 0x7B0, marker, 0x3A0);
        marker = ActivateSceneView(scene, 2);
        StartArcChaseCamera(marker, (MotionSweep *) (ctx + 0x300), 0);
        fn_800BD6A8(marker, ctx + 0x300);
        SetSlotModeFlag(ctx + 0x460, 0);
    }

    if ((u8) M2C_FIELD(marker, u8 *, 0x2F0) == 3) {
        if (tiltY != 0.0f) {
            M2C_FIELD(marker, f32 *, 0x374) = (f32) (M2C_FIELD(marker, f32 *, 0x374) + ((2.0f * (tiltY * dt)) / 74.0f));
            if (M2C_FIELD(marker, f32 *, 0x374) > 1.0f) {
                M2C_FIELD(marker, f32 *, 0x374) = (f32) 1.0f;
            }
            if (M2C_FIELD(marker, f32 *, 0x374) < 0.0f) {
                M2C_FIELD(marker, f32 *, 0x374) = (f32) 0.0f;
            }
            fn_800BD6A8(marker, ctx + 0x300);
        }
    } else {
        Vec candidate;
        BOOL anyTilt = FALSE;

        candidate.x = 0.0f;
        candidate.y = 0.0f;
        candidate.z = 0.0f;

        /* Pan the camera along its up and right axes by the tilt. */
        if (tiltY != 0.0f) {
            ScaleAddVec(&candidate, &marker->camera.up, (2.0f * (10.0f * (tiltY * dt))) / 74.0f, &candidate);
            anyTilt = TRUE;
        }
        if (tiltX != 0.0f) {
            ScaleAddVec(&candidate, &marker->camera.right, (2.0f * (10.0f * (tiltX * dt))) / 74.0f, &candidate);
            anyTilt = TRUE;
        }

        if (anyTilt) {
            Vec refPoint;

            AddVecInPlace(&candidate, &marker->camera.eye);

            if (GetSkyDomePosition(&refPoint) != 0) {
                Vec delta;

                SubVec(&delta, &candidate, &refPoint);
                if (ComputeDistance3D(&delta.x) < 100.0f) {
                    marker->camera.eye = candidate;
                }
            } else {
                marker->camera.eye = candidate;
            }
        }
    }

    ApplyChampionAimInput(ctx, marker, pad, dt);

    {
        Vec delta;
        Actor *field = M2C_FIELD(ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), Actor **, 0x24);

        SubVec(&delta, &M2C_FIELD(ctx, Vec *, 0x354), &field->pos);
        M2C_FIELD(ctx, f32 *, 0x484) = ComputeDistance3D(&delta.x);
    }

    if (M2C_FIELD(ctx, f32 *, 0x300) > M2C_FIELD(ctx, f32 *, 0x304)) {
        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 2);
    } else {
        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0xFFFFFFFD);
    }

    {
        s32 flags = M2C_FIELD(ctx, s32 *, 4);
        if (flags & 1) {
            if (M2C_FIELD(ctx, f32 *, 0x484) > 4.0f) {
                void *rec3 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
                Actor *childA2;
                void *childB2;
                M2C_FIELD(ctx, s32 *, 4) = (s32) (flags & 0xFFFFFFFE);
                childA2 = M2C_FIELD(rec3, Actor **, 0x10);
                childB2 = M2C_FIELD(rec3, void **, 0x14);
                if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                    PlaceAimTurnChildActors(rec3, childA2, childB2);
                    M2C_FIELD(childB2, s32 *, 0x10) = (s32) (M2C_FIELD(childB2, s32 *, 0x10) & 0xDFFFFFBF);
                    SetTargetIdAndFlag(childB2, 0);
                    FireActorMovementEvent(childA2, 1);
                    if ((u8) M2C_FIELD(rec3, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 4), 5, TRUE);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 8), 5, FALSE);
                    }
                } else {
                    PlaceAimTurnChildActors(rec3, childA2, NULL);
                    M2C_FIELD(childB2, s32 *, 0x10) = (s32) (M2C_FIELD(childB2, s32 *, 0x10) | 0x20000000 | 0x40);
                    FireActorMovementEvent(childA2, 1);
                    SwitchAnimChannel(childA2, 0);
                    if ((u8) M2C_FIELD(rec3, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 4), 5, FALSE);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 8), 5, TRUE);
                    }
                }
            }
        } else if (M2C_FIELD(ctx, f32 *, 0x484) < 2.0f) {
            void *rec4 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
            Actor *childA3;
            void *childB3;
            M2C_FIELD(ctx, s32 *, 4) = (s32) (flags | 1);
            childA3 = M2C_FIELD(rec4, Actor **, 0x10);
            childB3 = M2C_FIELD(rec4, void **, 0x14);
            if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                PlaceAimTurnChildActors(rec4, childA3, childB3);
                M2C_FIELD(childB3, s32 *, 0x10) = (s32) (M2C_FIELD(childB3, s32 *, 0x10) & 0xDFFFFFBF);
                SetTargetIdAndFlag(childB3, 0);
                FireActorMovementEvent(childA3, 1);
                if ((u8) M2C_FIELD(rec4, u8 *, 3) == 0xA) {
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 4), 5, TRUE);
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 8), 5, FALSE);
                }
            } else {
                PlaceAimTurnChildActors(rec4, childA3, NULL);
                M2C_FIELD(childB3, s32 *, 0x10) = (s32) (M2C_FIELD(childB3, s32 *, 0x10) | 0x20000000 | 0x40);
                FireActorMovementEvent(childA3, 1);
                SwitchAnimChannel(childA3, 0);
                if ((u8) M2C_FIELD(rec4, u8 *, 3) == 0xA) {
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 4), 5, FALSE);
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 8), 5, TRUE);
                }
            }
        }
    }

    return -1;
}
}

/**
 * @note Address: 0x8000B678
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * A no-op that takes a pad (UpdateLevelStateStrokePlay passes each player's).
 */
void Nop_8000B678(PadSlot *pad) {
}

/**
 * @note Address: 0x8000B67C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * A second pad no-op, like Nop_8000B678.
 */
void Nop_8000B67C(PadSlot *pad) {
}

/**
 * @note Address: 0x8000B680
 * @note Size: 0x47C
 * @note Match: 100.00% (fuzzy)
 *
 * Champion aim/turn-state child-actor placement helper - ~29 real call
 * sites project-wide, always as `PlaceAimTurnChildActors(rec, childA, childB)` where
 * `rec` is a small per-turn record whose own +0x4/+0x8/+0xC hold up to 3
 * `Actor*` slots (all already confirmed elsewhere in this cluster via
 * `SetActorReactionKindAndSwitchAnim(rec[N], 1)` calls) and +3 a real
 * "kind" byte; `childA` (this function's own `child` param) and
 * `childB` (`arg2`, sometimes NULL) come from `rec`'s own +0x10/+0x14.
 *
 * Mirrors `child`'s own 3x3 rotation matrix into `rec[4]` (the "primary"
 * actor) and, if `childB` is non-NULL, into `childB` too. If `childB` is
 * given, computes 2 candidate world points by offsetting `child`'s own
 * position along `child`'s own rotation row 2 (its local "up"/"forward"
 * axis) by 2 fixed distances (0.334/0.636): the nearer one is written
 * directly into `childB`'s own position, the farther becomes the
 * function's own working "candidate" point. If `childB` is NULL, the
 * candidate is simply `child`'s own position unchanged.
 *
 * From that candidate, offsets AGAIN along `child`'s rotation ROW 0 by
 * -0.6 to get a "near" point (and, only for `rec[3]` kind 7/8, nudges it
 * further along row 2 by +0.2), then calls
 * `SettleYOnGround(primary, &near)` (a ground-height/steppable-node snap
 * utility - see game/FindNearestSteppableNodeY.c's own top comment,
 * which documents that function's real internal helper) to snap `near`
 * in place. If the snapped `near.y` ends up within 0.25 of `child`'s own
 * Y, `near` is used as `primary`'s final position outright. Otherwise, a
 * SECOND candidate ("far") is built the same way using +0.6 instead of
 * -0.6, also snapped via `SettleYOnGround`; whichever of `near`/`far` ends up
 * with a Y closer to `child`'s own Y wins - if `far` wins, an extra
 * "adjusted position" flag (bit 0x01000000) is OR'd into the +0x74
 * extra-data flags word of `rec[4]`, `rec[8]` (if set), and `rec[0xc]`
 * (if set); if `near` wins (either on the first try or after losing the
 * comparison to `near` again), that flag is left untouched - a real,
 * confirmed asymmetry in retail's own control flow, not a guess.
 *
 * Finally, re-fetches `rec[4]` and snaps its own (now-final) position
 * in place via one more `SettleYOnGround(primary, &primary->pos)` call
 * (the same generic "snap my own position" idiom used standalone
 * elsewhere in this project, e.g. game/SetupAimTurnState.c's own
 * `SettleYOnGround(slotBuf, (u8*)slotBuf + 0x38)`), then propagates
 * `primary`'s complete position+rotation (12 words, +0x38..+0x68) to
 * `rec[8]` and `rec[0xc]` if they're set.
 *
 * Retail quirk: in the far candidate's kind 7/8 adjustment, the +0.2 nudge
 * along row 2 is applied to the near position, not the far one.
 */
void PlaceAimTurnChildActors(void *ctx, Actor *child, Actor *childB) {
    u8 *rec = (u8 *) ctx;
    Actor *primary = *(Actor **) (rec + 4);
    Vec cand;
    Vec nearPos;
    Vec farPos;

    primary->rot[0] = child->rot[0];
    primary->rot[1] = child->rot[1];
    primary->rot[2] = child->rot[2];

    if (childB != NULL) {
        childB->rot[0] = child->rot[0];
        childB->rot[1] = child->rot[1];
        childB->rot[2] = child->rot[2];

        ScaleAddVec(&childB->pos, &child->rot[2], 0.334f, &child->pos);
        ScaleAddVec(&cand, &child->rot[2], 0.636f, &child->pos);
    } else {
        cand = child->pos;
    }

    /* Clear the "adjusted position pending" flag on all three actor slots
     * before the near/far height comparison decides whether to set it
     * again. */
    *(u32 *) ((u8 *) primary->extraData) &= ~0x01000000;
    {
        Actor *rec8 = *(Actor **) (rec + 8);
        Actor *rec0xc;

        if (rec8 != NULL) {
            *(u32 *) ((u8 *) rec8->extraData) &= ~0x01000000;
        }
        rec0xc = *(Actor **) (rec + 0xC);
        if (rec0xc != NULL) {
            *(u32 *) ((u8 *) rec0xc->extraData) &= ~0x01000000;
        }
    }

    ScaleAddVec(&nearPos, &child->rot[0], -0.6f, &cand);
    if (rec[3] == 7 || rec[3] == 8) {
        ScaleAddVec(&nearPos, &child->rot[2], 0.2f, &nearPos);
    }
    SettleYOnGround(primary, &nearPos);

    if (fabsf(nearPos.y - child->pos.y) > 0.25) {
        ScaleAddVec(&farPos, &child->rot[0], 0.6f, &cand);
        if (rec[3] == 7 || rec[3] == 8) {
            /* Retail applies this offset to the near position, not the far
             * one (a copy-paste slip in the original). */
            ScaleAddVec(&nearPos, &child->rot[2], 0.2f, &nearPos);
        }
        SettleYOnGround(primary, &farPos);

        if (fabsf(nearPos.y - child->pos.y) > fabsf(farPos.y - child->pos.y)) {
            Actor *rec8;
            Actor *rec0xc;

            primary->pos = farPos;

            *(u32 *) ((u8 *) primary->extraData) |= 0x01000000;
            rec8 = *(Actor **) (rec + 8);
            if (rec8 != NULL) {
                *(u32 *) ((u8 *) rec8->extraData) |= 0x01000000;
            }
            rec0xc = *(Actor **) (rec + 0xC);
            if (rec0xc != NULL) {
                *(u32 *) ((u8 *) rec0xc->extraData) |= 0x01000000;
            }
        } else {
            primary->pos = nearPos;
        }
    } else {
        primary->pos = nearPos;
    }

    primary = *(Actor **) (rec + 4);
    SettleYOnGround(primary, &primary->pos);

    if (*(Actor **) (rec + 8) != NULL) {
        (*(Actor **) (rec + 8))->pos = primary->pos;
        (*(Actor **) (rec + 8))->rot[0] = primary->rot[0];
        (*(Actor **) (rec + 8))->rot[1] = primary->rot[1];
        (*(Actor **) (rec + 8))->rot[2] = primary->rot[2];
    }

    if (*(Actor **) (rec + 0xC) != NULL) {
        (*(Actor **) (rec + 0xC))->pos = primary->pos;
        (*(Actor **) (rec + 0xC))->rot[0] = primary->rot[0];
        (*(Actor **) (rec + 0xC))->rot[1] = primary->rot[1];
        (*(Actor **) (rec + 0xC))->rot[2] = primary->rot[2];
    }
}

/**
 * @note Address: 0x8000BAFC
 * @note Size: 0xA0C
 * @note Match: 89.85% (fuzzy)
 *
 * Real level-state-machine helper - only runs its large body while
 * `arg0->2 == 0` (a "state just changed" gate); the trailing check
 * (`arg1 == NULL || arg0->1 != 1 || arg1->8 & 0x100`) always returns 1.
 * On entry: frees `arg0->0x7B0` if allocated, and if `arg0->0xD ==
 * arg0->0xC` (all "slots"/players finished?) transitions to game state 9
 * and returns early. Otherwise: if `arg0->4` has any of the
 * 0x10400000 bits set (a "round/hole just finished" condition), advances
 * to the next active slot (searching forward from `arg0->0xE + 1`,
 * wrapping via `arg0->0xC`, skipping slots whose own +0x16 byte is 0),
 * updates several per-slot timing/caption fields, and (if the new active
 * slot's own animation state was 6) starts a caption-hide-then-show
 * sequence via `AdvanceThrowResultOutcome`. Then re-flags every OTHER slot's own
 * render-state bits (`0xDFFFFFBF` clear on the active slot's 4 child
 * pointers, `0x20000040` set on every other slot's own 4 child pointers)
 * and, for the newly active slot, sets up a targeting reticle/marker
 * texture (`PlaceAimTurnChildActors`, `SetTargetIdAndFlag`, `FireActorMovementEvent`,
 * `SetAnimChannelNodeFlag`/`SwitchAnimChannel`) and its own aim-preview trail render state
 * (`NormalizeVec3`/`ActivateSceneView`/`fn_800BDA6C`/`SetupVec3AddPairedSingle`/
 * `OrbitSceneViewCamera` - same aim-preview subsystem as game/DrawChampionAimRibbon.c).
 * Finally computes a ballistic "power" value (`arg0->0x300`): base range
 * via `CalcProjectileRange`, refined against the real target distance
 * (`ComputeXZDistance`) using `SinCosPoly` and a 3-iteration
 * high-precision paired-single rsqrt refine (same `kRsqrtNRCoeffs`
 * idiom as game/TickActorCode0C.c) when the unadjusted range overshoots,
 * clamped against a stored max (`arg0->0x304`) unless a "free aim" flag
 * (`arg0->4 & 1`) is set, in which case an alternate power-search loop
 * (`FindProjectileGroundHits`, capped by `arg0->0x37C`) nudges the aim angle down by
 * `0.17453294f` per iteration instead.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8000B680_text.s) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode
 * (`ActivateSceneView`'s dead 2-vector paired-single scale/store, the
 * `ComputeXZDistance` delta-vector subtraction, and the final rsqrt
 * refine). Several already-established headers project-wide had a
 * mismatched arity for this function's own real call sites
 * (`ActivateSceneView`/`CalcProjectileSpeed`/`StartActorEvent`/`SetActorReactionKindAndSwitchAnim`/
 * `SetAnimChannelNodeFlag`) - this file follows the REAL confirmed-shorter/longer
 * signature at each of those, not m2c's own per-call-site guess.
 * `PlaceAimTurnChildActors` (the function physically preceding this one in the same
 * dtk auto blob) is a separate, still-undecompiled function - not
 * touched by this pass. `arg1` is only used for the final always-1
 * return path; real struct shapes for `arg0`/the per-slot player record
 * kept as raw M2C_FIELD offset casts, not independently confirmed.
 * NonMatching first pass - not chased to byte parity given this
 * function's size. See game/UpdateCourseSelectHintSubmenu.c for
 * the `lbl_80262718` extern-type bug this file shares with several
 * siblings (a stray `void *` instead of the real `u8[0x3C0]` array).
 */
s32 SetupLevelStateTurn(void *arg0, void *arg1) {
    u16 sp1C;
    f32 sp10[4];
    f32 sp8, spC;
    s32 var_r4, var_r5, var_r6, var_r22, var_r28;
    u8 var_r5_2;
    void *var_r3;
    ShapePrimitive *prim;

    Scene *scene = g_scene;
    u8 *ctx = (u8 *) arg0;
    LevelData *lv = (LevelData *) arg0;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        void *tmp = M2C_FIELD(arg0, void **, 0x7B0);
        if (tmp != NULL) {
            Z_Free(tmp);
            M2C_FIELD(arg0, void **, 0x7B0) = NULL;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0xD) == (u8) M2C_FIELD(arg0, u8 *, 0xC)) {
            g_nextGameStateIndex = 9;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return -1;
        }
        M2C_FIELD(arg0, s32 *, 8) = 0;
        if (M2C_FIELD(arg0, s32 *, 4) & 0x10400000) {
            void *slotRec;

            SetScaleRecordType(M2C_FIELD(arg0, ScaleRecord **, 0x85F4), 0, 0);
            M2C_FIELD(arg0, s8 *, 0x778) = 6;
            M2C_FIELD(arg0, f32 *, 0x8604) = (f32) 0.0f;
            if (M2C_FIELD(arg0, s32 *, 4) & 0x20) {
                Actor *dst = lv->players[lv->activePlayer].field0x24;

                dst->pos = M2C_FIELD(arg0, Vec *, 0x780);
                dst->rot[0] = M2C_FIELD(arg0, Vec *, 0x78C);
                dst->rot[1] = M2C_FIELD(arg0, Vec *, 0x798);
                dst->rot[2] = M2C_FIELD(arg0, Vec *, 0x7A4);
            }
            AimPlayerAtTarget(arg0, M2C_FIELD(arg0, u8 *, 0xE));
            if (!(M2C_FIELD(arg0, s32 *, 4) & 0x400000)) {
                M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
                lv->activePlayer = PickNextUnfinishedPlayer(ctx);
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
            slotRec = ctx + (lv->activePlayer * 0xA0) + 0x14;
            ctx[0x77B] = 0;
            {
                s8 anim = M2C_FIELD(slotRec, u8 *, 0x80);
                if (anim > 0) {
                    M2C_FIELD(slotRec, u8 *, 0x80) = 0U;
                    M2C_FIELD(slotRec, s8 *, 0x76) = anim;
                    M2C_FIELD(slotRec, s8 *, 0x77) = 6;
                    AdvanceThrowResultOutcome(anim);
                }
            }
            if ((u8) M2C_FIELD(slotRec, u8 *, 0x7E) != 0) {
                M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0x200000);
                M2C_FIELD(slotRec, u8 *, 0x7E) = 0U;
            }
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                StartActorEvent(scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, M2C_FIELD(arg0, u8 *, 0xF));
            }
            if (((s8) M2C_FIELD(slotRec, u8 *, 0x7D) == -1) && ((s32) M2C_FIELD(slotRec, s32 *, 0x88) != -1)) {
                BindActorEventRecord(scene->eventRecords, 0, (void *) (s32) M2C_FIELD(arg0, u8 *, 0xE), (void *) (s32) M2C_FIELD(slotRec, u8 *, 3));
            }
            if ((u16) M2C_FIELD(M2C_FIELD(slotRec, void **, 0x10), void **, 0x74) != 0 &&
                (u16) M2C_FIELD(M2C_FIELD(M2C_FIELD(slotRec, void **, 0x10), void **, 0x74), u16 *, 0x78) == 0xC) {
                M2C_FIELD(slotRec, s8 *, 0x67) = 3;
            }
        } else {
            AimPlayerAtTarget(arg0, M2C_FIELD(arg0, u8 *, 0xE));
        }

        var_r3 = (u8 *) arg0 + 0x14;
        var_r4 = 0;
        M2C_FIELD(arg0, f32 *, 0x710) = (f32) ((0.05f * MTRandomFloat()) + 0.93f);
        for (; var_r4 < lv->playerCount; var_r4++) {
            u8 *cur = var_r3;

            if (var_r4 == lv->activePlayer) {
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
            /* The fifth child is flagged for every slot, the current one too. */
            (*(Actor **) (cur + 0x14))->flags |= 0x20000000 | 0x40;
            var_r3 = cur + 0xA0;
        }

        {
            /* Real cross-TU type mismatch (see this file's own top comment
             * on g_actorTable): this function's own retail TU
             * views the global as a raw void* base with a byte offset
             * read, not the s32[] array UpdateLevelState/ExitLevelState
             * use - kept function-local rather than mismatching them. */
            void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            Actor *anim;

            M2C_FIELD(rec, u8 *, 0) = (u8) M2C_FIELD(rec, u8 *, 1);
            anim = M2C_FIELD(rec, Actor **, 0x10);
            if ((u16) M2C_FIELD(anim->extraData, u16 *, 0x78) == 0xB) {
                M2C_FIELD(rec, u8 *, 0x67) = (u8) M2C_FIELD(rec, u8 *, 0);
                M2C_FIELD(rec, u8 *, 0x70) = (u8) M2C_FIELD(rec, u8 *, 0x67);
            } else {
                M2C_FIELD(rec, u8 *, 0x70) = 3U;
            }
            M2C_FIELD(anim->extraData, void **, 0x118) = (u8 *) rec + 0x40;

            var_r5_2 = M2C_FIELD(arg0, u8 *, 0x803);
            if (M2C_FIELD(g_actorTable, void **, 0x18) != NULL) {
                void *entry = M2C_FIELD(g_actorTable, void **, 0x18);
                ShapeRecord *shape = g_scene->shapeTable->entries[((Actor *) entry)->param2].shape;
                s32 slot5 = var_r5_2;

                prim = &shape->firstPrimitive;
                if (slot5 > 7) {
                    slot5 = 7;
                }
                var_r28 = 0;
                {
                    u8 *src = (u8 *) lbl_80164830 + (slot5 * 4);
                    while (var_r28 < (s32) shape->primitiveCount) {
                        void *slotTex = GetTextureCacheSlot(g_renderState.texBindingCache, prim->textureId);
                        var_r28 += 1;
                        M2C_FIELD(slotTex, u8 *, 0) = src[0];
                        M2C_FIELD(slotTex, u8 *, 1) = src[1];
                        M2C_FIELD(slotTex, u8 *, 2) = src[2];
                        prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
                    }
                }
            }

            {
                s32 flags = M2C_FIELD(arg0, s32 *, 4);
                M2C_FIELD(arg0, s32 *, 4) = (s32) (flags & 0xBFFFFFFC);
                SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 1);
                if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                    SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 8), 1);
                }
                if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                    SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 0xC), 1);
                }
            }

            {
                void *rec2 = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
                Actor *childA = M2C_FIELD(rec2, Actor **, 0x10);
                void *childB = M2C_FIELD(rec2, void **, 0x14);

                if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                    PlaceAimTurnChildActors(rec2, childA, childB);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                    SetTargetIdAndFlag(childB, 0);
                    FireActorMovementEvent(childA, 1);
                    if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 4), 5, TRUE);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 8), 5, FALSE);
                    }
                } else {
                    PlaceAimTurnChildActors(rec2, childA, NULL);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                    FireActorMovementEvent(childA, 1);
                    SwitchAnimChannel(childA, 0);
                    if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 4), 5, FALSE);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 8), 5, TRUE);
                    }
                }

                M2C_FIELD(arg0, Vec *, 0x318) = anim->pos;
                M2C_FIELD(arg0, f32 *, 0x324) = anim->rot[2].x;
                M2C_FIELD(arg0, f32 *, 0x328) = 0.0f;
                M2C_FIELD(arg0, f32 *, 0x32C) = anim->rot[2].z;
                NormalizeVec3(&M2C_FIELD(arg0, f32 *, 0x324));

                /* Real Gekko paired-single scale of 2 Vec2-shaped fields
                 * (0x2E8/0x2EC, 0x2F0/0x2F4) by a scalar derived from
                 * `0.5f * arg0->0x2F4`, storing to 0x330/0x338 -
                 * hand-transcribed from disasm (m2c cannot decode
                 * ps_muls0). Confirmed via ActivateSceneView's own real 2-arg
                 * signature (game/ActivateSceneView.h) that neither scaled
                 * value is actually passed as a call argument - this
                 * store is a genuine side effect the caller relies on
                 * elsewhere, not dead code. */
                ScaleVec((Vec *) ((u8 *) arg0 + 0x330), (Vec *) ((u8 *) arg0 + 0x2E8), 0.5f * M2C_FIELD(arg0, f32 *, 0x2F4));
                {
                    void *newActor = ActivateSceneView(scene, 0);
                    M2C_FIELD(newActor, s8 *, 0x2F0) = 1;
                    fn_800BDA6C(newActor);
                    SetupVec3AddPairedSingle(newActor, M2C_FIELD(rec2, void **, 0x10), 0.0f, 1.0f, 0.0f);
                    OrbitSceneViewCamera(newActor, (Vec *) ((u8 *) arg0 + 0x324), TRUE);

                    {
                        void *animLink = anim->extraData;
                        register f32 dist;

                        M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(animLink, f32 *, 0x18);
                        M2C_FIELD(arg0, f32 *, 0x30C) = (f32) -0.7853982f;
                        M2C_FIELD(arg0, f32 *, 0x300) = CalcProjectileSpeed(20.0f * M2C_FIELD(rec2, f32 *, 0x24), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310));
                        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) * lbl_8016900C[M2C_FIELD(rec2, u8 *, 0x67)]);
                        {
                            s32 mode = M2C_FIELD(arg0, s32 *, 0x29C);
                            if ((mode == 0xC) || (mode == 4) || (M2C_FIELD(arg0, s32 *, 4) & 0x200000)) {
                                M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) * 1.3f);
                            }
                        }
                        M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(arg0, f32 *, 0x300);
                        M2C_FIELD(arg0, f32 *, 0x388) = (f32) 0.0f;
                        M2C_FIELD(arg0, f32 *, 0x38C) = (f32) 0.0f;
                        M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(rec2, f32 *, 0x4C);

                        /* Real delta-vector subtraction feeding
                         * ComputeXZDistance (game/ComputeDistanceHelpers.c) -
                         * hand-transcribed paired-single subtract (m2c
                         * cannot decode ps_sub). */
                        sp10[0] = M2C_FIELD(arg0, f32 *, 0x318) - M2C_FIELD(arg0, f32 *, 0x2DC);
                        sp10[1] = M2C_FIELD(arg0, f32 *, 0x31C) - M2C_FIELD(arg0, f32 *, 0x2E0);
                        sp10[2] = M2C_FIELD(arg0, f32 *, 0x320) - M2C_FIELD(arg0, f32 *, 0x2E4);
                        sp10[3] = M2C_FIELD(arg0, f32 *, 0x324) - M2C_FIELD(arg0, f32 *, 0x2E8);
                        dist = ComputeXZDistance(sp10);

                        if (dist < 2.0f) {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 1);
                        } else {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFFFE);
                        }

                        for (;;) {
                            var_r22 = 1;
                            if (CalcProjectileRange(M2C_FIELD(arg0, f32 *, 0x300), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310)) > dist) {
                                f32 dz, cosVal, sinVal, gate;

                                SinCosPoly(&sp8, &spC, -M2C_FIELD(arg0, f32 *, 0x30C));
                                dz = M2C_FIELD(arg0, f32 *, 0x2E0) - M2C_FIELD(arg0, f32 *, 0x31C);
                                cosVal = spC;
                                sinVal = sp8;
                                gate = 2.0f * ((cosVal * (dist * sinVal)) - (cosVal * (dz * cosVal)));

                                if (gate > 0.0f) {
                                    f32 num = (9.81f * M2C_FIELD(arg0, f32 *, 0x310));
                                    f32 dz2 = dist * FastSqrt(num / gate);

                                    M2C_FIELD(arg0, f32 *, 0x300) = dz2;

                                    if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                                        if (M2C_FIELD(arg0, f32 *, 0x300) > M2C_FIELD(arg0, f32 *, 0x304)) {
                                            M2C_FIELD(arg0, f32 *, 0x300) = M2C_FIELD(arg0, f32 *, 0x304);
                                        } else {
                                            if (M2C_FIELD(arg0, f32 *, 0x30C) < -1.4835298f) {
                                                if ((u32) M2C_FIELD(arg0, u32 *, 0x378) == 0U) {
                                                    M2C_FIELD(arg0, void **, 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
                                                }
                                                if ((FindProjectileGroundHits((MotionSweep *) ((u8 *) arg0 + 0x300), (u8 *) arg0 + 0x354, &sp1C) > 0) && ((s32) sp1C < (s16) M2C_FIELD(arg0, s16 *, 0x37C))) {
                                                    var_r22 = 0;
                                                    M2C_FIELD(arg0, f32 *, 0x30C) = (f32) (M2C_FIELD(arg0, f32 *, 0x30C) - 0.17453294f);
                                                }
                                            }
                                            if (var_r22 == 0) {
                                                continue;
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                            if (var_r22 == 0) {
                                continue;
                            }
                            break;
                        }

                        if ((u32) M2C_FIELD(arg0, u32 *, 0x378) != 0U) {
                            /* real 1-arg call - was called as FreeIndexedElementArray()
                             * with zero args, silently working only because the
                             * field just tested above was still register-resident
                             * (see kero_header_consolidation extern-cleanup sweep). */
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
            }
        }
    }

    if ((arg1 == NULL) || ((u8) M2C_FIELD(arg0, u8 *, 1) != 1) || (M2C_FIELD(arg1, s32 *, 8) & 0x100)) {
        return 1;
    }
    return 1;
}

/**
 * @note Address: 0x8000C508
 * @note Size: 0x8A0
 * @note Match: 85.88% (fuzzy)
 *
 * Game state 2 (Champion mode)'s `update` - the update slot's real
 * signature is (s32 elapsedFrames) (see the resolved note in
 * game/GameStates.c). MainLoop's 60Hz dispatch additionally leaves &entry
 * in r4 as an indirect-call pointer-load artifact, which this function
 * never reads (the 30Hz path leaves a different, non-pointer value there,
 * which is why no update function can read r4).
 *
 * For each elapsed frame: refreshes all 4 pad slots into
 * `g_levelData+0x2BC..0x2C8` (slot 0 reuses the frame's already-polled
 * `g_padStatus` on the FIRST iteration only, matching MainLoop's own
 * poll - every subsequent catch-up iteration re-polls via
 * `UpdatePadSystem(0)`); if a "message pending" flag
 * (`g_levelData+0x8618`) is clear, also ticks 2 still-unnamed subsystems
 * (`AccumulateLevelTickAndCStickDelta`/`fn_8006E1CC`, both called with `(0, 1, g_levelData)`).
 *
 * Reads the active player's slot (`g_levelData[g_levelData[0xE]*0xA0+0x91]`,
 * a per-player field not yet added to `PlayerRecord`) and, when no
 * message is pending, checks that player's pad for the reset combo
 * (`held & 0x1600 == 0x1600`, i.e. PAD_BUTTON_START | PAD_BUTTON_X |
 * PAD_BUTTON_B - same mask MainLoop's own reset-button check uses) or an
 * already-terminal state (5/7/8/9/0xA) to decide whether to
 * skip the per-state dispatch this frame. Otherwise dispatches through
 * the `LevelSubStateFn` table above by the current state byte, applies
 * any returned state transition (`ctx[1]=oldState`, `ctx[0]=newState`,
 * `ctx[2]=0`, `ctx[0x70C]=0.0f`), and - for every state except 8/9 - runs
 * the "live gameplay tick": a still-unnamed per-level timer
 * (`ctx+0x384`, decremented by `0.02f` with a `>= 0` floor-then-
 * "add back a tick" idiom when a 0x40000000 flag is set), a "state 6"
 * countdown at `ctx+0x778`/`ctx+0x8604` capped by `2.5f`,
 * `TickChampionSceneFrame`/`TickChannelApproachValues`/`CallPerEligiblePlayerSlot` (scene per-frame
 * ticks), a shadow-length-style computation via
 * `SplitFloatToInt` (real confirmed 2-arg signature - m2c's guessed
 * 3rd argument was a live-but-unused register from the preceding float
 * multiply, not a real parameter, the same "wrong call argument" class
 * this project has hit before) storing `-frac(scene[0]*ctx+0x2F4)`
 * into `ctx+0x860C`, and finally an OR of every active player's pad `trg`
 * bits (falling back to slot 0's own `trg` if every player's slot came up
 * empty) masked down to just bits 8/9 before being passed to the
 * still-unnamed `UpdateActivePadTriggerPopupRecords(flags, dt)`.
 *
 * When a message IS pending (`ctx+0x8618 != 0`), runs a lighter variant
 * of that same flag-OR + `UpdateActivePadTriggerPopupRecords` call, then calls `GetLanguage`
 * (return value unused - matches the identical "dead return, side effect
 * only" pattern documented on `src/game/DiscErrorMessage.c`) and, if the
 * active player's record has bit 0x1000 set in its own `+8` word and the
 * "message shown" flag (`ctx+0x8619`) is clear, clears the pending flag
 * and reconfigures the shared screen-fade overlay (`g_screenFadeOverlay`) via
 * `SetScreenFadeOverlayThresholds`/`SetScreenFadeOverlayEasingType` - the SAME overlay `InitLevelState` sets
 * up and `game/GameBoot.c` also drives.
 *
 * After the elapsed-frame loop: ticks `DriveRumbleMotor` with the sound
 * engine's own "sfx enabled" bit (`g_currentSaveSlot+0x3E` bit 2), sets
 * the scene's `+0x28` field to the active player's own `+0x24`
 * field once the state has advanced past 0 (else 0), and - unless the
 * project-wide frame-update-suspend flag (`g_frameUpdateSuspended`, see
 * game/MainLoop.c's own comment) is set - runs the draw
 * path: `ResetRenderState`, then a 3-way dispatch on the state byte
 * (8 -> `DrawScrollingNameBannerPair`; 9 -> `DrawBoundTextureQuad`; else -> the full
 * per-player draw loop plus an on-screen "trail" quantization block).
 *
 * `DrawScrollingNameBannerPair` itself (investigated 2026-09-05, still raw asm) is a
 * Champion-mode name-banner drawer: it calls GetLanguage() and indexes
 * the real NPC/rival roster table `g_characterNameTable[lang][idx]` (see
 * game/sweep_data/sweep_data_801696EC.c's own comment there for the full
 * roster-content writeup) TWICE per call at 2 different struct-relative
 * indices, feeding each localized name string into a scrolling-text draw
 * call (0x8009a59c) with its own independent float scroll-offset animation
 * - i.e. it draws 2 simultaneous animated name banners (a tournament-bracket
 * "vs" style display). Not ported to C in this pass (~1092 bytes/273
 * instructions of scroll-animation float math plus 2 draw-call sites - a
 * real future decompile target).
 *
 * That "else" draw path's trail block hand-transcribes retail's own
 * undecoded Gekko paired-single math (m2c cannot decode `ps_mul`, see
 * `kero_ps_math_asm_blocks` memory): `LerpScreenFadeOverlay` fills a 4-float output
 * from a constant input (`1.0f` x4) and `ctx+0x440`, then 2
 * `psq_l`/`ps_mul`/`psq_st` pairs multiply that output elementwise by
 * `g_colorQuantizeScale255` (CONFIRMED = {255.0, 255.0}, the standard
 * UNORM8 color-channel scale - see this file's own extern comment) and
 * quantize-store it (GQR2, confirmed via the raw
 * `qr2` operand - the register's own real contents aren't set anywhere
 * in this function, presumably preconfigured elsewhere) into 4 packed
 * bytes read back as one `s32` and passed to `DrawChampionTrailMarkerDecal` (else -1 is
 * passed when `ctx+0x450` isn't past 0). The viewport/camera-billboard
 * glue (`GetViewportRect`/`GetChannelMtx`/`InverseAffineMtx44`/`TransformPoint`/
 * `DrawDebugHighlightRect`/`DrawShapeNodeUnculled`/`SetViewportRect`) is real-call-order
 * confirmed but its exact geometric purpose (a camera-relative UI
 * billboard rect, going by the scene `+0xC`/`+0x4C` fields it
 * reads) is not. Of that group, `InverseAffineMtx44` is now confirmed (via real
 * retail disasm at this exact call site, not just the name) to be the
 * SAME already-landed Mtx44 affine-invert from `game/AxisAngleToMtx44.c`
 * - `GetChannelMtx` writes a camera Mtx44 (not a 6-float rect, see the
 * call site's own comment below), which this inverts before the result
 * feeds `TransformPoint`. `g_actorTable[7]` is read here and reinterpreted
 * as a cached pointer (RECONCILED 2026-09-04: same `s32[]` render-slot-handle
 * array every other real caller treats it as, confirmed via direct disasm
 * at this call site - see the extern's own comment above).
 *
 * Finishes by flushing the shared screen-fade overlay if dirty
 * (`DrawScreenFadeOverlay`), and - if a "result pending" flag (`ctx+0x8618`) is
 * set - formatting the pending message via `DrawFormattedLevelMessage`/`DrawIndexedLevelBox`
 * (both still-unnamed, real argument shapes confirmed via disasm) before
 * `RestoreRenderState`/`FinishFrameCopy` close the frame.
 *
 * NonMatching, verified via `tools/elfutil.py rawdiff` (obj/ retail vs
 * src/ ours): 549 real word-level differences (re-measured 2026-09-05 -
 * the "2248 bytes"/"0xd0 frame" numbers this comment used to cite are
 * stale; current real numbers are below) - essentially the entire body,
 * not a handful of register tie-breaks. Root cause confirmed via direct
 * disasm of both prologues, still real and still unfixed: retail
 * allocates a LARGER stack frame (`stwu r1,-0x110(r1)`, saving only
 * r25-r31) while this compile allocates an even BIGGER one
 * (`stwu r1,-0x120(r1)`, saving MORE registers still, r23-r31) - i.e.
 * this compile pushes MORE live state through callee-saved registers
 * than retail does, needing more stack space for their own save slots
 * despite retail keeping more state resident on the stack across this
 * function's many nested blocks. Tried and confirmed NOT the fix this
 * comment used to suggest: hoisting the viewport-rect block's locals
 * (`savedViewport`/`cameraMtx`/`invCameraMtx`/`cameraOffset`/
 * `billboardViewport`/`actorObj`) from their current block scope to
 * function scope has ZERO effect on the compiled prologue or diff count
 * (549 before and after, byte-identical rebuild) - their live range
 * inside that one already-tight block was already the deciding factor,
 * not their declaration scope. Every real call/global reference is still
 * confirmed present in the correct order (per the relocation-aware diff,
 * re-verified via a target/base relocation-set comparison - every
 * symbol retail references also appears somewhere in this compile's own
 * relocations, and vice versa), so this remains a structural register/
 * stack-allocation gap, not a logic error - a genuine future permuter/
 * structural-rewrite candidate, not a quick win. Several still-unnamed
 * callees remain as `fn_` extern placeholders (see the list above).
 * `PlayerRecord`'s `+0x91`/`+0x15`/`+0x16`/`+0x24` fields used above are
 * now added to that struct in `include/game/GameState.h`.
 *
 * UPDATED 2026-09-19: the `SetScreenFadeOverlayThresholds` call's
 * `colorStart`/`colorEnd` args were raw `lbl_80164760 + 0xF0`/`+ 0x100`
 * byte-pointer casts reaching past that symbol's own declared 0x44-byte
 * bound; those addresses are real separate .data objects
 * (`lbl_80164850`/`lbl_80164860`, each a confirmed `Color4f` -
 * same object game/StrokePlayLevelState.c's own `DismissLevelMessageOnStart` already
 * reaches). Referencing them by their real names closed 13 mismatches
 * (391->378 instruction mismatches via elfutil.py diff).
 */
void UpdateLevelState(s32 elapsedFrames) {
    /* Real cross-TU type mismatch (see this file's own top comment on
     * g_actorTable): this function's own retail TU views the
     * global as s32[], the same array ActorEventHandlerCluster_*.c/
     * game/ShopMenuGrid.c already established - kept function-local rather
     * than mismatching SetupLevelStateTurn's own void* view above. */
    u8 *ctx = (u8 *) g_levelData;
    LevelSubStateFn *table = (LevelSubStateFn *) (lbl_80164760 + 5);
    s32 i;

    for (i = 0; i < elapsedFrames; i++) {
        s8 activeSlot;
        s32 flags;

        if (i > 0) {
            *(PadSlot **) (ctx + 0x2BC) = UpdatePadSystem(0);
        } else {
            *(PadSlot **) (ctx + 0x2BC) = g_padStatus;
        }
        *(PadSlot **) (ctx + 0x2C0) = UpdatePadSystem(1);

        if (ctx[0x8618] == 0) {
            AccumulateLevelTickAndCStickDelta(0, 1, ctx);
            fn_8006E1CC(0, 1, ctx);
        }

        *(PadSlot **) (ctx + 0x2C4) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x2C8) = UpdatePadSystem(3);

        activeSlot = ((PlayerRecord *) ctx)[ctx[0xE]].padSlotIndex;

        if (ctx[0x8618] == 0) {
            BOOL skipDispatch;

            if (activeSlot == -1) {
                skipDispatch = FALSE;
            } else if ((((*(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC))->held)
                        & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B))
                       == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
                skipDispatch = FALSE;
                g_resetButtonPressed = TRUE;
            } else {
                if (ctx[0] == 9 || ctx[0] == 0xA || ctx[0] == 5 || ctx[0] == 7 || ctx[0] == 8) {
                    skipDispatch = TRUE;
                } else {
                    skipDispatch = FALSE;
                }
            }

            if (!skipDispatch) {
                PadSlot *activePad = (activeSlot == -1) ? NULL
                    : *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC);
                s32 newState = table[ctx[0]](ctx, activePad, table, (1.0f / 30.0f));

                if (newState >= 0 && newState != ctx[0]) {
                    ctx[1] = ctx[0];
                    ctx[0] = (u8) newState;
                    *(s8 *) (ctx + 2) = 0;
                    *(f32 *) (ctx + 0x70C) = 0.0f;
                }

                if (ctx[0] != 8 && ctx[0] != 9) {
                    s32 j;

                    UpdateSlotModeIntegrator(ctx + 0x460, (1.0f / 30.0f));

                    if (*(u32 *) (ctx + 4) & 0x40000000) {
                        f32 t = *(f32 *) (ctx + 0x384) - 0.02f;
                        *(f32 *) (ctx + 0x384) = t;
                        if (t < 0.0f) {
                            *(f32 *) (ctx + 0x384) = t + 1.0f;
                        }
                    }

                    if (ctx[0x778] == 6) {
                        *(f32 *) (ctx + 0x8604) = *(f32 *) (ctx + 0x8604) + 0.033333335f;
                        if (*(f32 *) (ctx + 0x8604) >= 2.5f) {
                            ctx[0x778] = 0;
                        }
                    }

                    TickChampionSceneFrame(g_scene, (1.0f / 30.0f));
                    TickChannelApproachValues(ctx + 0x808, (1.0f / 30.0f));
                    CallPerEligiblePlayerSlot(ctx, (s32) g_scene);

                    {
                        s32 intPart;
                        f32 shadow = g_scene->elapsedTime * *(f32 *) (ctx + 0x2F4);
                        *(f32 *) (ctx + 0x860C) = -SplitFloatToInt(&intPart, shadow);
                    }

                    flags = 0;
                    for (j = 0; j < (s32) ctx[0xC]; j++) {
                        PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);
                        s8 slot = player->padSlotIndex;
                        if (slot >= 0) {
                            flags |= *(s32 *) ((u8 *) (*(void **) (ctx + (s32) slot * 4 + 0x2BC)) + 8);
                        }
                    }
                    if (flags == 0) {
                        flags = *(s32 *) ((u8 *) (*(void **) (ctx + 0x2BC)) + 8);
                    }

                    {
                        s32 masked = flags & 0xFFFFF9FF;
                        if (flags & 0x100) {
                            masked |= 0x100;
                        }
                        if (flags & 0x200) {
                            masked |= 0x200;
                        }
                        UpdateActivePadTriggerPopupRecords(masked, (1.0f / 30.0f));
                    }
                }
            }
        } else {
            s32 j;
            void *activeRecord;

            flags = 0;
            for (j = 0; j < (s32) ctx[0xC]; j++) {
                PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);
                s8 slot = player->padSlotIndex;
                if (slot >= 0) {
                    flags |= *(s32 *) ((u8 *) (*(void **) (ctx + (s32) slot * 4 + 0x2BC)) + 8);
                }
            }
            if (flags == 0) {
                flags = *(s32 *) ((u8 *) (*(void **) (ctx + 0x2BC)) + 8);
            }

            {
                s32 masked = flags & 0xFFFFF9FF;
                if (flags & 0x100) {
                    masked |= 0x100;
                }
                if (flags & 0x200) {
                    masked |= 0x200;
                }
                UpdateActivePadTriggerPopupRecords(masked, (1.0f / 30.0f));
            }

            activeRecord = *(void **) (ctx + (s32) activeSlot * 4 + 0x2BC);
            GetLanguage();

            if (ctx[0x8619] == 0 && (*(s32 *) ((u8 *) activeRecord + 8) & 0x1000)) {
                ctx[0x8618] = 0;
                Nop_800CD024(0);
                SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &lbl_80164850, &lbl_80164860,
                    0.2f, 0.1f);
                SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
            }
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        AccumulateOptionalFloat((f32 *) *(ScaleRecord **) (ctx + 0x85F4), (1.0f / 30.0f));
        AdvanceRumbleWaveforms(g_padRumbleChannels, (1.0f / 30.0f));
    }

    DriveRumbleMotor(g_padRumbleChannels, (((g_currentSaveSlot->flags) >> 2) & 1));

    if (ctx[0] >= 1 && ctx[0] < 5) {
        PlayerRecord *player = (PlayerRecord *) (ctx + (s32) ctx[0xE] * 0xA0);
        g_scene->focusNode = player->field0x24;
    } else {
        g_scene->focusNode = NULL;
    }

    UpdateRotatingTexMatrix();

    if (g_frameUpdateSuspended == 0) {
        ResetRenderState();

        if (ctx[0] == 8) {
            SetTextRenderState();
            DrawScrollingNameBannerPair(ctx);
        } else if (ctx[0] == 9) {
            SetTextRenderState();
            DrawBoundTextureQuad(ctx);
        } else {
            PlayerRecord *player;
            s32 j;

            DrawChampionSceneFrame(g_scene);
            DrawPlayerParticleItems(ctx, g_scene);

            player = (PlayerRecord *) ctx;
            for (j = 0; j < (s32) ctx[0xC]; j++) {
                if ((s32) ctx[0xE] != j && player->field0x15 != 0 && player->field0x16 == 0
                        && (*(s32 *) ((u8 *) player->field0x24 + 0x10) & 0x40)) {
                    fn_80088198(ctx, player->field0x24, j);
                }
                player++;
            }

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
                        t = t + (1.0f / 30.0f);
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
                        t = t - (1.0f / 30.0f);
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

            {
                void *cameraTarget = g_actorTable[7];

                if (cameraTarget != NULL && *(f32 *) (ctx + 0x2F4) >= 0.1f) {
                    /* savedViewport/billboardViewport are real 6-float rects
                     * {x, y, width, height, nearZ, farZ} - the same field
                     * order GetViewportRect/SetViewportRect
                     * themselves use (confirmed in game/RenderEngine.c: they
                     * mirror a RenderState's own viewportX/Y/Width/Height/
                     * Near/Far fields 1:1 and pass them straight through to
                     * GXSetViewport in that same order).
                     *
                     * cameraMtx/invCameraMtx are NOT rects, despite an
                     * earlier pass here assuming the whole cluster was
                     * rect-shaped: the real retail `bl` at this exact call
                     * site (confirmed directly against orig/GKREB2's DOL
                     * bytes, independent of any symbol name) targets
                     * 0x8014257C - the SAME address as the already-landed,
                     * byte-identical (TRUE 100%) Mtx44 affine-invert in
                     * game/AxisAngleToMtx44.c. This is genuinely the same
                     * function, not a name collision - that file's "sole
                     * real caller" note was simply incomplete. Two more
                     * facts confirm it: the stack gap between GetChannelMtx's
                     * output buffer and this call's dst buffer is exactly
                     * 0x40 bytes (sizeof(Mtx44), not a 6-float/0x18-byte
                     * rect), and the very next call (TransformPoint, see
                     * that file's own comment - this file's stale 5-arg
                     * extern for the same symbol was never independently
                     * re-verified until now) reads this dst buffer as its
                     * `mtx` argument. So: GetChannelMtx writes some kind of
                     * camera Mtx44 (mode 1, itself still unnamed/unclaimed),
                     * InverseAffineMtx44 inverts it, and TransformPoint uses the
                     * inverse to move cameraOffset into camera space. */
                    ViewportRect savedViewport;      /* full-screen viewport, saved here and restored at the end */
                    Mtx44 cameraMtx;            /* GetChannelMtx's raw output camera matrix */
                    Mtx44 invCameraMtx;         /* cameraMtx after InverseAffineMtx44's affine invert */
                    f32 cameraOffset[3];        /* billboard position offset applied to cameraTarget's +0x38/+0x3C/+0x40 (x/y/z) */
                    ViewportRect billboardViewport;   /* a small corner sub-viewport for the billboard, reusing savedViewport's own near/far */
                    void *actorObj;

                    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
                    GetViewportRect(&savedViewport);
                    GetChannelMtx(1, cameraMtx);
                    InverseAffineMtx44(invCameraMtx, cameraMtx);

                    cameraOffset[0] = 0.0f;
                    cameraOffset[1] = -0.5f;
                    cameraOffset[2] = 8.0f;
                    TransformPoint(cameraOffset, cameraOffset, invCameraMtx);
                    *(f32 *) ((u8 *) cameraTarget + 0x38) = cameraOffset[0];
                    *(f32 *) ((u8 *) cameraTarget + 0x3C) = cameraOffset[1];
                    *(f32 *) ((u8 *) cameraTarget + 0x40) = cameraOffset[2];

                    billboardViewport = savedViewport;
                    billboardViewport.x = 524.0f;
                    billboardViewport.y = 0.0f;
                    billboardViewport.width = 96.0f;
                    billboardViewport.height = 96.0f;

                    actorObj = g_scene->activeView;
                    DrawDebugHighlightRect(&savedViewport, actorObj, billboardViewport.x, billboardViewport.y,
                        billboardViewport.x + billboardViewport.width, billboardViewport.y + billboardViewport.height,
                        *(f32 *) ((u8 *) actorObj + 0x16C));
                    SetViewportRect(&billboardViewport, 0);
                    DrawShapeNodeUnculled(g_scene->activeView, cameraTarget, g_scene->shapeTable, NULL);
                    SetViewportRect(&savedViewport, 0);
                }
            }

            SetTextRenderState();
            DrawChampionOverlay(ctx);
            DrawLevelTickQuad();
            fn_8006DEA4();

            if (ctx[0] == 7) {
                DrawAttractModeThrowMarkerBoard(ctx + 0x808);
            }

            SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
            DrawActiveWidgetRecords();

            if (ctx[0] == 5) {
                DrawActivePadTriggerPopupRecords();
            }
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }

        if (ctx[0x8618] != 0) {
            DrawFormattedLevelMessage(ctx[0x861B], (s8) ctx[0x861A]);

            {
                u8 v = ctx[0x8619];
                DrawIndexedLevelBox((u32) ((v | ~3) - ((u32) (v - 3) >> 1)) >> 31, (s8) ctx[0x861A]);
            }

            if (ctx[0] != 9 && ctx[0] != 8) {
                DrawActivePadTriggerPopupRecords();
            }
        }

        RestoreRenderState();
        FinishFrameCopy();
    }
}

/**
 * @note Address: 0x8000CDA8
 * @note Size: 0x2A8
 * @note Match: 91.13% (fuzzy)
 *
 * Game state 2 (Champion mode)'s `exit`, called with no live arguments
 * read (matches the sibling `InitLevelState`'s own `void` signature).
 *
 * First saves each player's final placement into the persistent
 * `g_levelTransitionParams` block (see `include/game/GameState.h`'s own
 * comment on that global) via 3 different copy shapes depending on WHY
 * the level ended:
 *  - Unconditionally (before the reason check): a per-player 0x24-byte
 *    record array starting at `g_levelTransitionParams+0`, copying each
 *    `PlayerRecord`'s own `+0x7C` (s32), `+0xA4`/`+0xA8` (f32 x2),
 *    `+0xAC`/`+0xAE`/`+0xB0` (s16 x3), and `+0x85..+0x89` (u8 x5) fields -
 *    real field offsets confirmed via disasm, not yet added to
 *    `PlayerRecord` itself.
 *  - If the exit-reason byte (`g_levelTransitionParams[0]`) is 7: walks
 *    players in slot order, writing each one's `+0x17`/`+0x7C` fields into
 *    a 2nd, smaller per-player array at `g_levelTransitionParams+0xA8`
 *    (u8) / `+0x98` (s32).
 *  - Otherwise: first walks an explicit index list at
 *    `g_levelData+0x10..` (one byte per finisher, indexing into the
 *    `PlayerRecord` array to pull `+3`/`+0x68`), THEN - for any players
 *    NOT covered by that list - an inner `ctr`-bounded loop that re-reads
 *    `g_levelData+0x16`/`+0x17`/`+0x7C` (the SAME address every retry, no
 *    per-player advance inside the inner loop) until it either finds a
 *    match or exhausts the counter - kept exactly as disassembled since
 *    this looks like a genuine retail quirk, not an m2c artifact
 *    (confirmed via direct disasm: the inner loop body never increments
 *    its own base pointer).
 *
 * Then tears the level down: `ForwardToSetDebugFlagByte0x4`, frees the resolved-course
 * handle (`g_levelData+0x85F4`) via `ConditionalHeapFree2` (real
 * confirmed 1-arg signature - `include/... ConditionalHeapFree2.c`),
 * `CopyPlayerCustomization(g_levelData+0x808)`, then conditionally frees 3 more
 * sub-allocations (`+0x7B0`, `+0x480`, `+0x378`) via `Z_Free`/
 * `FreeIndexedElementArray` (only when each pointer is non-NULL -
 * m2c mis-rendered these 3 calls as 0-arg due to the same "wrong call
 * argument" class this project has hit before: the pointer is loaded
 * once for the `cmplwi`/`beq` guard and stays live in r3 across the
 * branch, so it IS the real argument, not a dropped one - confirmed via
 * direct disasm), `FreeLevelTextureSets(g_levelData)`, one more conditional
 * `Z_Free` (`+0x5F0`), `StepPadRumbleChannels(g_padRumbleChannels)`,
 * `FreeAllWidgetRecords`/`ReleaseAllPadTriggerPopupRecords` (the same pair `InitLevelState` calls
 * at entry), `ReleaseObjectPoolNodes(g_scene,
 * g_levelData+0x1164)`, `ResetScene(g_scene)` (also mirrors
 * `InitLevelState`), a `StopAmbientTrack` sweep from channel 7 down to 2
 * (real 1-arg signature confirmed via direct disasm of `StopAmbientTrack`
 * itself - it indexes `g_ambientSoundChannelState` by that argument;
 * see game/StopAmbientTrack.h - game/AmbientSoundChannel_2.c's own verified-
 * matching 0-arg caller gets the real arg "for free" via register reuse
 * instead), and finally frees `g_levelData` itself and clears
 * `g_levelData`/`g_textClearColor`.
 *
 * NonMatching, verified via `tools/elfutil.py rawdiff` (obj/ retail vs
 * src/ ours): 148 real word-level differences out of 168 words (0x2A0
 * bytes compiled vs retail's real 0x2A8) as of 2026-09-03 - one genuine
 * bug found and fixed this pass (the `ReleasePlayerParticleItems` call was reusing the
 * cached `ctx` pointer for its 1st argument instead of re-reading
 * `g_levelData` fresh, the same "don't cache a pointer field" pattern
 * documented elsewhere in this project - fixing it closed the first 0x40
 * bytes to an exact match). The remaining gap starts at the per-player
 * copy loop (a `mr`-vs-direct-reuse register-allocation difference
 * between the loop's `dst`/`player` pointers and the values already live
 * from the preceding `-1`/`0` literal stores) and was not closed further
 * this pass - a real register-scheduling residual, not a logic error
 * (every call/global reference is still present in the same order).
 * `PlayerRecord`'s `+0x15`/`+0x16`/`+0x17`/`+0x24`/`+0x7C`/`+0x85..+0x89`/
 * `+0x91` fields are now added to the shared struct in
 * `include/game/GameState.h` (cross-confirmed against
 * `game/LevelStateUpdate.c`'s own use of several of the same offsets);
 * `+0xA4`/`+0xA8`/`+0xAC`/`+0xAE`/`+0xB0` are deliberately NOT added
 * (they read past the struct's own confirmed 0xA0-byte stride - see the
 * struct's own header comment). Several still-unnamed callees remain as
 * `fn_` extern placeholders.
 */
void ExitLevelState(void) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *dst;
    s32 count;
    s32 j;

    ResetLevelExitState();
    ReleasePlayerParticleItems((u8 *) g_levelData, (s32) g_scene);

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

        /* +0xA4/+0xA8 (f32 x2) and +0xAC/+0xAE/+0xB0 (s16 x3) below are past
         * PlayerRecord's own confirmed 0xA0-byte stride - see the struct's
         * own header comment for why these stay raw offset casts off
         * `player` rather than struct member accesses. */
        *(s32 *) (dst + 0x10) = player->field0x7C;
        *(f32 *) (dst + 0x18) = *(f32 *) ((u8 *) player + 0xA4);
        *(f32 *) (dst + 0x1C) = *(f32 *) ((u8 *) player + 0xA8);
        *(s16 *) (dst + 0x20) = *(s16 *) ((u8 *) player + 0xAC);
        *(s16 *) (dst + 0x22) = *(s16 *) ((u8 *) player + 0xAE);
        *(s16 *) (dst + 0x24) = *(s16 *) ((u8 *) player + 0xB0);
        dst[7] = player->throwOutcomeCode[0];
        dst[8] = player->throwOutcomeCode[1];
        dst[9] = player->throwOutcomeCode[2];
        dst[0xA] = player->throwOutcomeCode[3];
        dst[0xB] = player->throwOutcomeCode[4];

        dst += 0x24;
    }

    if (g_levelTransitionParams.exitReason == 7) {
        u8 *rankOut = (u8 *) &g_levelTransitionParams;
        s32 *timeOut = (s32 *) &g_levelTransitionParams;

        for (j = 0; j < (s32) ctx[0xC]; j++) {
            PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);

            rankOut[0xA8] = player->field0x17;
            rankOut += 1;
            *(s32 *) ((u8 *) timeOut + 0x98) = player->field0x7C;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    } else {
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
            /* Real disasm quirk (kept faithful, not an m2c artifact): this
             * inner loop re-reads PlayerRecord[0]'s own +0x16/+0x17/+0x7C
             * (`ctx` itself, i.e. `(PlayerRecord *) ctx`) on every retry
             * rather than advancing to the next player - see this
             * function's own top comment. */
            PlayerRecord *player0 = (PlayerRecord *) ctx;
            s32 remaining = ctx[0xC];
            if (remaining > 0) {
                for (;;) {
                    if (player0->field0x16 == 0) {
                        rankOut[0xA8] = player0->field0x17;
                        *(s32 *) ((u8 *) timeOut + 0x98) = player0->field0x7C;
                        break;
                    }
                    remaining -= 1;
                    if (remaining == 0) {
                        break;
                    }
                }
            }
            rankOut += 1;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    }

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

    if (*(void **) (ctx + 0x5F0) != NULL) {
        Z_Free(*(void **) (ctx + 0x5F0));
    }

    StepPadRumbleChannels(g_padRumbleChannels);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ReleaseObjectPoolNodes(g_scene, ctx + 0x1164);
    ResetScene(g_scene);

    for (j = 7; j >= 2; j--) {
        StopAmbientTrack(j);
    }

    Z_Free(ctx);
    g_levelData = NULL;
    g_textClearColor = 0;
}

/**
 * @note Address: 0x8000D050
 * @note Size: 0x234
 * @note Match: 100% (fuzzy)
 *
 * The champion level state's setup once its scene has loaded (called by the
 * results banner sequencer when the load thread finishes): builds the
 * sparkle node and the fade task, takes an actor for the level's own use
 * (flags 0x20000060), and turns a random heading into the rotation it
 * stores as the wind direction (ctx+0x2E8) and, when the course has a render
 * slot 7, as that slot's orientation (the slot then runs InstallChannel6ScrollMtx). Wind
 * strength is zero for a fixed course (transition flag 1, or course kind 1)
 * and up to 2.5 otherwise. Then the thrown-result screen is set up,
 * the camera view is made to follow the level's anchor, the hazard sound is
 * bound when the course has one and the rumble channels take the save slot's
 * rumble bit.
 */
void FinishChampionLevelLoad(void *ctx_) {
    u8 *ctx = (u8 *) ctx_;
    Scene *scene = g_scene;
    Mtx44 rotation;
    Actor *slot;

    *(Actor **) (ctx + 0x2A0) = SpawnSparkleNode();
    *(void **) (ctx + 0x2A4) = CreateFadeTask();
    *(Actor **) (ctx + 0x298) = AllocActor(3, 0, -1);
    (*(Actor **) (ctx + 0x298))->flags |= 0x20000000 | 0x60;
    *(s32 *) (ctx + 0x29C) = -1;
    ctx[0xD] = 0;
    ctx[0xE] = 0;
    RotYToMtx44(rotation, 3.1415927f * (2.0f * MTRandomFloat() - 1.0f));
    *(f32 *) (ctx + 0x2E8) = rotation[2][0];
    *(f32 *) (ctx + 0x2EC) = rotation[2][1];
    *(f32 *) (ctx + 0x2F0) = rotation[2][2];
    if ((g_levelTransitionParams.flags & 1) || ctx[0x85F1] == 1) {
        *(f32 *) (ctx + 0x2F4) = 0.0f;
    } else {
        *(f32 *) (ctx + 0x2F4) = 2.5f * MTRandomFloat();
    }

    slot = g_actorTable[7];
    if (slot != NULL) {
        slot->flags |= 0x20000000 | 0x40;
        *(f32 *) ((u8 *) slot + 0x44) = rotation[0][0];
        *(f32 *) ((u8 *) slot + 0x48) = rotation[0][1];
        *(f32 *) ((u8 *) slot + 0x4C) = rotation[0][2];
        *(f32 *) ((u8 *) slot + 0x50) = rotation[1][0];
        *(f32 *) ((u8 *) slot + 0x54) = rotation[1][1];
        *(f32 *) ((u8 *) slot + 0x58) = rotation[1][2];
        *(f32 *) ((u8 *) slot + 0x5C) = rotation[2][0];
        *(f32 *) ((u8 *) slot + 0x60) = rotation[2][1];
        *(f32 *) ((u8 *) slot + 0x64) = rotation[2][2];
        FlagParentGroup(slot);
        *(void **) ((u8 *) slot + 0x78) = (void *) InstallChannel6ScrollMtx;
    }

    *(s16 *) (ctx + 0x2CC) = 0x5DC;
    InitThrowResultScreen(ctx + 0x808);
    ClearConfigStateHead();
    ClearLevelTickBlob();
    *(u8 *) ((u8 *) scene->activeView + 0x2F0) = 1;
    SetupVec3AddPairedSingle(scene->activeView, *(void **) (ctx + 0x18), 0.0f, 1.0f, 0.0f);
    *(f32 *) (ctx + 0x8600) = 25.0f;
    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, ctx[0xF]);
    }
    if (ctx[0x85F1] == 4 || ctx[0x85F1] == 5) {
        *(s32 *) (ctx + 0x11C) = 0;
        *(s32 *) (ctx + 0x7C) = 0;
    }
    *(u32 *) (ctx + 4) |= 0x400000;
    SetIndirectWord(g_padRumbleChannels, (g_currentSaveSlot->flags >> 2) & 1);
}

/* CONFIRMED via direct DOL byte read (.data:0x80167518, 7 consecutive
 * big-endian u32 words): {0x8014395c, 0x8014396c, 0x8014397c, 0x8014398c,
 * 0x8014399c, 0x0, 0x801439ac} - 6 real pointers into the same
 * 0x80143xxx code/data region as kFadeColorBlackOpaque/kFadeColorBlackTransparent's fade colors, plus
 * one NULL slot (index 5). g_stateAssetTable (g_stateAssetTable, read the same
 * way) is ALSO an array of pointers into that same address range - so
 * this is structurally the SAME kind of pointer table as its immediate
 * predecessor, just a smaller 7-entry extension covering the special-case
 * courses (0x1C/0x1D) plus one fallback slot (index 6), not a plain s32
 * value table. Real per-entry MEANING (what each pointer's target struct
 * represents) still isn't independently confirmed - LoadDvdAssetEntry
 * (was fn_800A1044) itself never dereferences the pointer it's given
 * directly; it just forwards it unread to OpenAndReadDvdAudioStream as that function's
 * own `desc` argument (which DOES dereference it, one level down, to
 * build a filename - see game/LoadDvdAssetEntry.c and game/OpenAndReadDvdAudioStream.c),
 * so this table's own per-entry layout still isn't pinned down by this
 * call alone. */

/**
 * @note Address: 0x8000D284
 * @note Size: 0x240
 * @note Match: 100% (fuzzy)
 *
 * Game state 2 (Champion mode)'s `init`: resets per-level state, allocates
 * and zeroes the 0x86B0-byte `g_levelData` blob, copies the course index
 * and exit reason out of `g_levelTransitionParams`, and allocates the
 * course's scale record. `ctx[0]` becomes 8 (stream the selected course's
 * archive) or 9 (load the fallback archive `lbl_80167518[6]`); case 8 maps
 * the course index to a `lbl_80167518` entry (0x1C -> 4, 0x1D -> 0, else
 * (course-8)/4) and falls through to case 9 if that load fails. Course
 * 0x1D is the tutorial ("tutorial%s.db", only entered via
 * OpStartChampionOrStrokePlayPreset); 0x1C's `g_stateAssetTable` slot is
 * NULL. Finishes by starting the worker thread and a fade-in from opaque
 * black on g_screenFadeOverlay.
 */
void InitLevelState(void) {
    u8 *ctx;
    s32 courseIndex;
    s32 tableIndex;
    s32 sp10;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    ResetScene(g_scene);
    SetTaskManagerSlot(0, GetResourceSlot(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    ctx = (u8 *) Z_Malloc(0x86B0);
    g_levelData = (LevelData *) ctx;
    memset(ctx, 0, 0x86B0);

    ctx[0] = 0;
    ctx[0x85F0] = g_levelTransitionParams.courseIndex;
    ctx[0x85F1] = g_levelTransitionParams.exitReason;
    *(ScaleRecord **) (ctx + 0x85F4) = AllocScaleRecord();

    if (ctx[0x85F1] == 1 && *(u8 *) ((u8 *) g_currentSaveSlot + 0x41) == 0) {
        ctx[0] = 8;
    } else {
        ctx[0] = 9;
    }

    SetDvdReadMode(1);

    switch (ctx[0]) {
    case 8:
        /* Real disasm re-reads g_levelData fresh here rather than reusing
         * the local `ctx` - the "don't cache a nested pointer field" tell
         * recurring elsewhere in this project. */
        courseIndex = ((u8 *) g_levelData)[0x85F0];
        switch (courseIndex) {
        case 0x1C:
            tableIndex = 4;
            break;
        case 0x1D:
            tableIndex = 0;
            break;
        default:
            tableIndex = (courseIndex - 8) / 4;
            break;
        }

        *(u32 *) (ctx + 0x5F0) = (u32) LoadDvdAssetEntry(&lbl_80167518[tableIndex], &sp10);
        if (*(u32 *) (ctx + 0x5F0) != 0) {
            break;
        }
        ctx[0] = 9;
        /* fallthrough */
    case 9:
        *(u32 *) (ctx + 0x5F0) = (u32) LoadDvdAssetEntry(&lbl_80167518[6], &sp10);
        break;
    }

    SetSyncDvdRead();
    *(s32 *) (ctx + 0x2B8) = (s32) CreateWorkerThread((s32) ctx);
    ResumeWorkerThread(ctx);

    colorStart.c = kFadeColorBlackOpaque;
    colorEnd.c = kFadeColorBlackTransparent;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);

    g_screenFadeOverlay.flags |= 1;
    g_textClearColor = 0;
    g_frameTimeNeedsReset = 1;
}
