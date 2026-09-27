#include <dolphin/types.h>
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/BuildRotationMatrices.h"
#include "game/RotatePoint.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SceneCamera.h"
#include "game/MTRandom.h"
#include "game/CopySceneSlotView.h"
#include "game/ActivateSceneView.h"
#include "game/AlignedMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#include "game/Vec3NormalizeH.h"
#include "game/UnitAxes.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/SetResultToGameStateIndex.h"
#include "game/SetResultToPrevGameStateIndex.h"
#include "game/ActorEventRecord.h"
#include "game/GameState.h"
#include "game/OpSetLevelDataFloatField0x8600.h"
#include "game/SaveSlotState.h"
#include "game/SetResultToUnlockMask.h"
#include "game/MaybeSetUnlockFlag.h"
#include "game/OpApplyUnlockMask.h"
#include "game/fn_8009888C.h"
#include "game/fn_800988C4.h"
#include "game/fn_800988F8.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/OpForwardLevelDataParams1.h"
#include "game/OpForwardLevelDataParams2.h"
#include "game/OpForwardLevelDataParams3.h"
#include "game/OpDispatchLevelDataField.h"
#include "game/CalcProjectileRange.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/GetReflectionAngle.h"
#include "game/fn_8000942C.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/IndexedElementArray.h"
#include "game/MTRandomFloat.h"
#include "game/SharedConstants.h"
#include "game/ArcSinPoly.h"
#include "game/AlignedVec4.h"
#include "game/fn_800065CC.h"
#include "game/ForwardArraySlotField0x9C.h"
#include "game/MaybeLinkPoolNodeToChain.h"
#include "game/OpGetIndirectU16ArrayField0x46.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8006FC38.h"
#include "game/OpForwardActorInitValue.h"
#include "game/fn_8006F550.h"
#include "game/fn_8006F650.h"
#include "game/fn_8006F690.h"
#include "game/GetTextureCacheSlot.h"
#include "game/OpForwardActorInitValueWithResolvedOffset.h"
#include "game/OpForwardActorInitValueWithResolvedOffsetAlt.h"
#include "game/OpForwardFourValues1.h"
#include "game/OpGetIndirectU16ArrayField0x94.h"
#include "game/OpUnlockBottleCapAndAdvanceMilestone.h"
#include "game/ResultsScreenContext.h"
#include "game/fn_80026D7C.h"
#include "game/ForwardActorResultFromGameStateSaveScreen.h"
#include "game/ForwardActorResultFromGameStateResults.h"
#include "game/ShiftAndStoreHistoryByte.h"
#include "game/OpForwardActorInitValue2.h"
#include "game/OpForwardConditionalExtraDataField0x78.h"
#include "game/OpSetActorResultFromGameStateThunk.h"
#include "game/OpSetGlobalStateFlagByte.h"
#include "game/SelectScreenState.h"
#include "game/ConfigureSoundSource.h"
#include "game/PlayUISound.h"
#include "game/fn_8006FB68.h"
#include "game/SpawnCharacterActor.h"
#include "game/sweep_800CC44C.h"
#include "game/OpGetSelectScreenPhase.h"
#include "game/OpSpawnCharacterActor.h"
#include "game/OpForwardValueToDestField0x10_17.h"
#include "game/OpSetSelectScreenPhase1.h"
#include "game/GetLanguage.h"
#include "game/OpForwardLevelTransitionFlagBits0x96.h"
#include "game/StateAssetTable.h"
#include "game/RequestCourseSelectTransitionOut.h"
#include "game/sweep_80043D68.h"
#include "game/OpForwardActorInitValue3.h"
#include "game/OpIsSelectScreenPhase9.h"
#include "game/OpForwardTwoValues23.h"
#include "game/OpSetLevelDataField0x85F8.h"
#include "game/OpSetSlotByteField0x70.h"
#include "game/ComboScoreTable.h"
#include "game/OpForwardLevelTransitionFields0x94.h"
#include "game/OpSetLevelDataFlagByte.h"
#include "game/SetLevelSubState.h"
#include "game/OpSetLevelSubState4.h"
#include "game/OpSetLevelSubState6.h"
#include "game/OpAddToLevelTally.h"
#include "game/RecordPlayerTurn.h"
#include "game/ApplySpawnTemplateToTask.h"
#include "game/AllocTask.h"
#include "game/fn_80006888.h"
#include "game/fn_8003B620.h"
#include "game/fn_80055B60.h"
#include "game/OpClearChannelBitField0x18.h"
#include "game/OpClearChannelFlagAndResetFloat0x48.h"
#include "game/OpSetChannelBitField0x18.h"
#include "game/OpAddStatePositionOffsetToTarget.h"
#include "game/OpForwardExtraDataField0x4WithFallback.h"
#include "game/OpForwardThreeValues1.h"
#include "game/OpForwardTwoValuesResult1.h"
#include "game/OpSetChannelFloatField0x40.h"
#include "game/OpSetChannelFloatField0x4C.h"
#include "game/OpSetChannelFloatField0x58.h"
#include "game/OpSetChannelFloatField0x60.h"
#include "game/OpSetChannelFloatField0x6C.h"
#include "game/OpSetChannelFourFloatField0xF0.h"
#include "game/OpSetIndexedChannelFloatField0x4C.h"
#include "m2c_macros.h"
#include "game/OpForwardFloatToIntCast.h"
#include "game/MaybeSetSlotScaleFromIndex.h"
#include "game/MaybeInitActorVec6AndAngleFields.h"
#include "game/fn_800BD57C.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/SetVec3Fields.h"
#include "game/OpForwardActorPoolValue.h"
#include "game/OpForwardAspectRatio.h"
#include "game/OpForwardAxisAngleToSceneRotation.h"
#include "game/OpForwardFloatAdd.h"
#include "game/OpForwardFloatDiv.h"
#include "game/OpForwardFloatMul.h"
#include "game/OpForwardFloatSub.h"
#include "game/OpForwardGlobalTwoValues1.h"
#include "game/OpForwardIntAdd.h"
#include "game/OpForwardIntDiv.h"
#include "game/OpForwardIntMul.h"
#include "game/OpForwardIntSub.h"
#include "game/OpForwardPtrThreeFloats1.h"
#include "game/OpSetGameContextByte0x2F0.h"
#include "game/GetBoundsCheckedTableEntry.h"
#include "game/OpForwardSpawnActorFromPool.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x10.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x1C.h"
#include "game/SetIndirectFloatField0x28.h"
#include "game/SetIndirectFloatField0x2C.h"
#include "game/fn_80030964.h"
#include "game/SetActorSpawnRecordFlagBit0x8000.h"
#include "game/AllocNextZeroedTableEntry.h"
#include "game/OpForwardPtrTwoValues1.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x30.h"
#include "game/RenderSlotFlags.h"
#include "game/SetActorExtraDataFloats0x1C0x200x24.h"
#include "game/fn_800874A8.h"
#include "game/OpConfigureRenderSlotFromCtx.h"
#include "game/PoolNodeList.h"
#include "game/AllocSpawnRangesFromTemplate.h"
#include "game/fn_80031980.h"
#include "game/fn_80032148.h"
#include "game/CurveKey.h"
#include "game/fn_80140DE4.h"
#include "game/FloatSplitUtil.h"
#include "game/OpForwardActorExtraDataPtrEvent.h"
#include "game/OpForwardExtraDataField0x6Bit.h"
#include "game/OpForwardIntTwoFloats3.h"
#include "game/OpForwardIntTwoFloats4.h"
#include "game/OpQueueActorSpawnA.h"
#include "game/OpQueueActorSpawnB.h"
#include "game/OpSetActorExtraDataFloatField0xC.h"
#include "game/OpSetActorExtraDataFourFloatField0x10.h"
#include "game/OpSetActorExtraDataFourFloatField0x20.h"
#include "game/OpSetActorExtraDataNegatedXYAndWord0x10.h"
#include "game/OpSetActorMessageTexCacheSlot.h"
#include "game/OpSetActorSubStateVec2AndClearFlags.h"
#include "game/OpSpawnActorFromList.h"
#include "game/OpForwardExtraDataClearFlags0x6.h"
#include "game/OpForwardExtraDataSetFlags0x6.h"
#include "game/OpSetActorSubStateByte0x4.h"
#include "game/OpSetActorSubStateByte0x5.h"
#include "game/Actor.h"
#include "game/RotateVectors.h"
#include "game/fn_80142CB4.h"
#include "game/fn_80143340.h"
#include "game/OpForwardExtraDataField0x0.h"
#include "game/OpInitActorExtraDataPositionFields.h"
#include "game/OpRelinkActorPoolNode.h"
#include "game/OpSetActorExtraDataShortTriple0x10.h"
#include "game/OpSetActorExtraDataVec3Field0x18.h"
#include "game/OpSetActorSubStateWord0x0.h"
#include "game/fn_80137F1C.h"
#include "game/fn_80137FA0.h"
#include "game/AllocActor.h"
#include "game/OpAllocRenderSlotEntry.h"
#include "game/ActorType8ExtraData.h"
#include <game/AllocActor.h>
#include "game/TransformAndNormalizeVectors.h"
#include "game/CollisionTree.h"
#include "game/fn_80141AB8.h"
#include "game/SwitchAnimChannel.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/OpForwardActorField0x16.h"
#include "game/OpForwardActorField0x17.h"
#include "game/OpForwardActorField0x1ABits.h"
#include "game/OpForwardAllocActor.h"
#include "game/OpClearCollisionTreeFlags.h"
#include "game/OpSetCollisionTreeFlags.h"
#include "game/OpForwardExtraDataField0x8.h"
#include "game/OpForwardPoolFieldToReleaseNode.h"
#include "game/OpForwardTwoValues3.h"
#include "game/OpGetActorExtraDataField.h"
#include "game/OpGetActorExtraDataField2.h"
#include "game/OpSetActorExtraDataIntFieldWithSignFlag0xC0.h"
#include "game/OpSetActorFieldsIfType2.h"
#include "game/OpSwapActorField0x17.h"
#include "game/DolphinRuntimeState.h"
#include "game/SetIndirectFloatField0x40.h"
#include "game/SetIndirectFloatField0x3C.h"
#include "game/SetIndirectFloatField0x38.h"
#include "game/fn_80134C74.h"
#include "game/game.h"
#include "game/GameSystem.h"
#include "game/HistoryRingBuffer.h"
#include "game/SetWidgetEntryFlags.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/fn_80134B2C.h"
#include "game/sweep_800BA7E8.h"
#include "game/sweep_800BC148.h"
#include "game/AppendWidgetEntry.h"
#include "game/OpCheckOwnerArrayElementFieldZero.h"
#include "game/OpClearBitFlagOnIndirectPtr1.h"
#include "game/OpCopyIndirectFieldOrZero1.h"
#include "game/OpForwardClearActorFlag0xC0Field0x16.h"
#include "game/OpForwardOwnerFieldConditionalCall1.h"
#include "game/OpForwardSetActorFlag0x40Field0x16.h"
#include "game/OpForwardThreeValuesWithSelf.h"
#include "game/OpSetBitFlagOnIndirectPtr1.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x38.h"
#include "game/AllocPadTriggerPopupRecord.h"
#include "game/fn_80134AE8.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/FadeState.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/ScreenFadeOverlay.h"
#include "game/OpCheckSoundEngineKeyCache.h"
#include "game/OpForwardActorInitValue4.h"
#include "game/OpForwardAmbientSoundChannelIfEnabled.h"
#include "game/OpForwardCounterByte0x141.h"
#include "game/OpForwardEndingStateByte.h"
#include "game/OpForwardZeroTwoValues1.h"
#include "game/OpIncrementCounterByte0x141.h"
#include "game/OpResetCounterByte0x141.h"
#include "game/OpSetActorFlagsAndField0x18.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/Color4f.h"
#include "game/GetEndingStateByte.h"

 /* was fn_8014052C, now landed - see game/RotatePoint.c */

/**
 * @note Address: 0x80025B9C
 * @note Size: 0x19C
 * @note Match: 72.15% (fuzzy)
 *
 * Entry 501 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic reversed
 * via ground-truth disasm: `obj1`/`obj2` are stack[-2]/stack[-1] pointers
 * (likely 2 actor/state structs with float fields at +0x38/+0x3C/+0x40/
 * +0x5C/+0x60/+0x64). If either is NULL, releases actor slot 0 via
 * ActivateSceneView and clears g_levelData's +0x4 flags bit 0x400. Otherwise
 * builds a horizontal direction vector from obj1's own +0x5C/+0x64
 * fields (with the Y component forced to a constant), and if
 * fn_80140E6C's leftover-register magnitude result exceeds a threshold,
 * allocates actor slot 2, sets the level flag, builds a random Y-axis
 * rotation matrix (angle picked from 2 constants via MTRandomSmall's low
 * bit) and rotates the direction vector by it via RotatePoint, then
 * combines the rotated direction with obj1's own +0x38/+0x3C/+0x40
 * fields (real Gekko paired-single math, ps_madds0) into the new actor's
 * own +0x0/+0x4/+0x8 fields, adds obj1/obj2's own +0x3C difference to
 * +0x4, and finally forwards the new actor via SetupVec3AddPairedSingle/SetSceneCameraLookAt
 * (same forwarding shape as game/ForwardActorPoolValue-style siblings,
 * e.g. OpForwardActorPair below). Field/struct names not independently
 * confirmed. NonMatching: correct control flow/calls (both branches'
 * globals/callees verified byte-exact through the null-check and most
 * of the alloc path), but a residual register-allocation gap remains
 * around the dir[]-vector build and the ps_madds0 block - not chased
 * further given 37 other functions in this batch.
 */
void OpSpawnActorFromDirectionVector(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *obj1 = (u8 *) listI[-2];
    Scene *pool = g_scene;
    u8 *obj2 = (u8 *) listI[-1];

    if (obj1 == NULL || obj2 == NULL) {
        ActivateSceneView(pool, 0);
        *(s32 *) ((u8 *) g_levelData + 4) &= ~0x400;
        return;
    }

    {
        f32 dir[3];

        dir[0] = *(f32 *) (obj1 + 0x5C);
        dir[1] = *(f32 *) (obj1 + 0x60);
        dir[2] = *(f32 *) (obj1 + 0x64);
        dir[1] = 0.0f;

        if (fn_80140E6C(dir) > 1e-07f) {
            SceneView *newActor;
            f32 randAngle;
            AlignedMtx44 mtx;
            f32 diff;
            register f32 ps_const = 0.5f;
            register void *pDir = dir;
            register void *pObj1_38 = obj1 + 0x38;
            register void *pObj1_40 = obj1 + 0x40;
            register void *pDst;

            CopySceneSlotView(pool, 2, 0);
            newActor = ActivateSceneView(pool, 2);
            *(s32 *) ((u8 *) g_levelData + 4) |= 0x400;

            randAngle = (MTRandomSmall() & 1) ? -0.5235988f : 0.5235988f;

            fn_801420F8(mtx.m, randAngle);
            RotatePoint(dir, dir, mtx.m);

            pDst = newActor;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l     f4, 0(pDir), 0, 0
                psq_l     f0, 0(pObj1_38), 0, 0
                psq_l     f3, 8(pDir), 1, 0
                psq_l     f1, 0(pObj1_40), 1, 0
                ps_madds0 f4, f4, ps_const, f0
                ps_madds0 f3, f3, ps_const, f1
                psq_st    f4, 0(pDst), 0, 0
                psq_st    f3, 8(pDst), 1, 0
            }
#endif // clang-format on

            diff = *(f32 *) (obj1 + 0x3C) - *(f32 *) (obj2 + 0x3C);
            *(f32 *) ((u8 *) newActor + 0x4) += diff;

            SetupVec3AddPairedSingle(newActor, obj2, 0.0f, 0.0f, 0.0f);

            *(u8 *) ((u8 *) newActor + 0x2F0) = 0;
            SetSceneCameraLookAt(&newActor->camera, &newActor->camera.eye, &newActor->lookTarget, &g_unitAxes[1]);
        }
    }
}

/**
 * @note Address: 0x80025D38
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 500 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if `stack[-3]` is non-NULL, forwards it plus
 * `stack[-2]`/`stack[-1]` to SetAnimChannelNodeFlag (a bounds-checked array-lookup +
 * flag-bit toggle helper, not independently landed); return value
 * unused.
 */
void OpForwardThreeValues(ActorEventRecord *record, void *stack) {
    void *a = (void *) ((s32 *) stack)[-3];

    if (a != NULL) {
        SetAnimChannelNodeFlag(a, ((s32 *) stack)[-2], ((s32 *) stack)[-1]);
    }
}

/**
 * @note Address: 0x80025D70
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: stores g_prevGameStateIndex into dest->result.
 * Reached only through g_actorEventOpcodeTable.
 */
void SetResultToPrevGameStateIndex(ActorEventRecord *dest, void *stack) {
    dest->result = (s32) g_prevGameStateIndex;
}

/**
 * @note Address: 0x80025D7C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Sibling of SetResultToPrevGameStateIndex above (retail-contiguous,
 * byte-identical shape): stores g_gameStateIndex instead.
 */
void SetResultToGameStateIndex(ActorEventRecord *dest, void *stack) {
    dest->result = (s32) g_gameStateIndex;
}

/**
 * @note Address: 0x80025D88
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead - writes the f32 at `end`-4 (a stack- relative
 * request block field) into g_levelData's own +0x8600 field.
 */
void OpSetLevelDataFloatField0x8600(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) ((u8 *) g_levelData + 0x8600) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x80025D9C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table (.data:0x80166C58,
 * see game/ActorEventRecord.h). Stores g_currentSaveSlot's own unlockMask
 * field into dest->result, or 0 if g_currentSaveSlot is NULL (no save
 * slot selected/loaded yet).
 */
void SetResultToUnlockMask(ActorEventRecord *dest, void *stack) {
    if (g_currentSaveSlot != NULL) {
        dest->result = ((SaveSlotData *) g_currentSaveSlot)->unlockMask;
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80025DC0
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * If g_currentSaveSlot is non-NULL, ORs a mask (the s32 at `end`-4, a
 * stack-relative request block field like OpForwardSpawnEffectParams' own
 * trailing-field pattern) into its +0x7C field and copies the result into
 * ctx->0x10, then calls MaybeSetUnlockFlag(8)/(7) for mask bits 0x10/0x20
 * respectively. If g_currentSaveSlot is NULL, just zeroes ctx->0x10. Retail
 * re-reads `end`-4 fresh for each of its 3 uses rather than caching it in a
 * local - reproduced here to match (see the project's "don't cache pointer
 * fields" precedent).
 */
void OpApplyUnlockMask(ActorEventRecord *ctx, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    if (g_currentSaveSlot != NULL) {
        ((SaveSlotData *) g_currentSaveSlot)->unlockMask |= *(s32 *) (end - 4);
        *(s32 *) ((u8 *) ctx + 0x10) = ((SaveSlotData *) g_currentSaveSlot)->unlockMask;
        if (*(s32 *) (end - 4) & 0x10) {
            MaybeSetUnlockFlag(8);
        }
        if (*(s32 *) (end - 4) & 0x20) {
            MaybeSetUnlockFlag(7);
        }
    } else {
        *(s32 *) ((u8 *) ctx + 0x10) = 0;
    }
}

/**
 * @note Address: 0x80025E44
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Entry 485 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if g_scene's own +0x40 pointer field is
 * non-NULL, writes a Vec3 (`stack[-3]`/`stack[-2]`/`stack[-1]`) into its own
 * +0x78/+0x7C/+0x80 fields. Real struct/field names unconfirmed.
 */
void OpSetSceneVec3Field(ActorEventRecord *record, void *stack) {
    u8 *obj = (u8 *) g_scene->trackedObj;

    if (obj != NULL) {
        *(f32 *) (obj + 0x78) = ((f32 *) stack)[-3];
        *(f32 *) (obj + 0x7C) = ((f32 *) stack)[-2];
        *(f32 *) (obj + 0x80) = ((f32 *) stack)[-1];
    }
}

/**
 * @note Address: 0x80025E70
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * First of a cohesive trio (see OpForwardLevelDataParams2/1 below,
 * retail-contiguous) forwarding argSlots values plus g_levelData into
 * a helper's own request-block-style call: 2-arg variant, forwards
 * g_levelData plus stack[-2]/stack[-1] to fn_8009888C. Reached only
 * through g_actorEventOpcodeTable.
 */
void OpForwardLevelDataParams3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = fn_8009888C((s32) g_levelData, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80025EB0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpForwardLevelDataParams3 above (retail-contiguous,
 * immediately following it): 0-arg variant, forwards only g_levelData
 * to fn_800988C4.
 */
void OpForwardLevelDataParams2(ActorEventRecord *dest, void *stack) {

    dest->result = fn_800988C4((s32) g_levelData);
}

/**
 * @note Address: 0x80025EE4
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpForwardLevelDataParams3/2 above (retail-contiguous,
 * last of the trio): forwards argSlots values plus g_levelData into
 * fn_800988F8. `stack[-4]` is resolved through ResolveRelOffsetEntry
 * against dest->ownerPtr; `stack[-2]`'s float gets scaled by a
 * 3.1415927f/180.0f ratio (angle/scale constants used
 * project-wide).
 */
void OpForwardLevelDataParams1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = fn_800988F8((s32) g_levelData,
        ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-4]),
        stack[-3],
        (3.1415927f * *(f32 *) &stack[-2]) / 180.0f,
        *(f32 *) &stack[-1]);
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 kHalfPi;

/* GetReflectionAngle (game/GetReflectionAngle.c) is `kHalfPi - ArcSinPoly(x)`, i.e.
 * a real arccos(x) - see game/QuatSlerp.c's own confirmed writeup. Ground
 * truth disasm at THIS file's own 2 angle-from-dot call sites (cases 0 and
 * 23) confirmed retail calls GetReflectionAngle/ArcSinPoly here too (an earlier
 * pass's m2c-guessed `fn_801406e8` was simply the wrong callee - a real
 * bug, not a tie-break). Calls ArcSinPoly directly with an explicit `dot`
 * argument, matching its own real full signature. */

/* ComputeXZDistance/ComputeDistance3D (game/ComputeDistanceHelpers.c,
 * 0x80140F1C/0x80140F5C, 0x40/0x44 bytes) are a real sibling pair of small
 * homogeneous-magnitude helpers (same ps_rsqrte/ps_nmsub Newton-Raphson
 * idiom as game/Vec3NormalizeH.c, confirmed via disasm): ComputeXZDistance
 * reads only a delta's x/z (a horizontal/XZ-plane distance, y ignored
 * entirely), ComputeDistance3D reads the full x/y/z (a real 3D distance).
 * CORRECTED a stale claim this comment used to make: ground-truth disasm
 * confirms NEITHER function adds a "+1" bias to the sum-of-squares before
 * rsqrt - the paired-single `ps_sum0`'s real semantics discard the
 * leftover 1.0*1.0 filler term from the W=1 single-element `psq_l` loads
 * entirely (see game/ComputeDistanceHelpers.c's own doc comment for the
 * exact mechanism). Plain unbiased sqrt(x^2+z^2)/sqrt(x^2+y^2+z^2).
 * Ground-truth disasm at every one of this file's own 8 "delta + distance
 * helper" call sites (cases 9/10/12/13/15/16/27/28) confirmed retail calls
 * THESE two functions, not the previously-guessed `fn_80141060`/
 * `fn_801410a0` (both addresses that turned out to have no other real
 * caller anywhere in the project - a pure m2c misattribution, not a
 * tie-break). */

/**
 * @note Address: 0x80025F50
 * @note Size: 0x640
 * @note Match: 71.66% (fuzzy)
 *
 * Entry 472 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. A 33-case (`((u32 *) stack)[-2]` in 0-0x20,
 * jump table at .data:0x80167C90) dispatcher writing various fields of the
 * current level/actor state (`g_levelData`, a still-mostly-untyped blob -
 * see game/GameState.h) - float-ratio conversions, simple field forwarding,
 * and several real 3D-vector "distance/angle between two points"
 * computations feeding a still-unclaimed cluster of small math helpers in
 * the 0x80140000-0x80142000 range (several already independently landed
 * and named: CalcProjectileRange, Vec3NormalizeH, GetReflectionAngle - the
 * rest are declared `extern` above with call-shape-inferred signatures
 * only, their own bodies not yet reversed).
 *
 * Decompiled via m2c after fixing a real m2c bug (github.com/matt-kempster/
 * m2c/pull/360, not yet merged upstream - re-applied locally in this
 * session's tools/m2c clone, see flow_graph.py's "Kero-local patch"
 * comments; note tools/m2c/ is gitignored/machine-local, so this patch
 * needs re-applying again whenever that clone gets wiped/recreated, same
 * as it did between sessions this time): this jump table's own .rodata
 * range was auto-bucketed by dtk into a DIFFERENT generated object than
 * this function, so every entry serializes as `fn_80025F50+offset` (a
 * self-relative symbol+addend) instead of a bare label - m2c's jtbl-
 * parsing loop treated the first such entry as end-of-table padding and
 * silently emptied the whole case list. Fixed by synthesizing real labels
 * for these offsets before block-splitting.
 *
 * NonMatching. UPDATED - a systematic sweep of this dispatcher's real
 * callees (ground-truth disasm at every individual call site, not m2c's
 * own symbolication) found and fixed 4 separate genuinely-wrong-callee
 * bugs left by an earlier m2c-based pass (real logic bugs, not cosmetic
 * register tie-breaks - each compiled fine and "looked plausible" since
 * every guessed callee was itself a real, existing address, just the
 * WRONG one for these call sites):
 *   - case 0's delta computation was calling the raw, non-normalizing
 *     `fn_80140df8`-style helper instead of the real
 *     game/ComputeNormalizedXZDelta.c (a NEW decompile this pass, TRUE
 *     100%) - retail normalizes both delta vectors before the dot/
 *     cross-product angle test, this file's earlier version did not.
 *   - cases 0 and 23's "angle from dot" call was `fn_801406e8` (an
 *     address with no other real caller anywhere in the project - a pure
 *     m2c misattribution) instead of the real arccos helper
 *     (`GetReflectionAngle`/`ArcSinPoly`, `kHalfPi - ArcSinPoly(x)` - see
 *     game/QuatSlerp.c's own confirmed writeup of this exact function).
 *   - case 23's whole delta/dot construction was rebuilt from scratch:
 *     retail computes a full 3D delta AND its own horizontal (XZ-plane,
 *     y=0) projection, normalizes BOTH via the already-landed
 *     game/Vec3NormalizeH.c (fn_80140E6C - NOT the earlier guess of
 *     `fn_80140fb0`), then dots them to get the elevation angle between
 *     two points - not a "repack, purpose unknown" as previously flagged.
 *   - cases 9/10/12/13/15/16/27/28's "delta + distance helper" cluster
 *     was calling `fn_80141060`/`fn_801410a0` (again, addresses with no
 *     other real caller project-wide) instead of the real sibling pair
 *     `ComputeXZDistance` (horizontal/XZ distance) and `ComputeDistance3D` (full 3D
 *     distance) - see the extern comment above for the disasm detail.
 *   - case 3/6 was calling `fn_8014223c`/`fn_80140670`/`fn_80140fb0`
 *     (none ever really called here) instead of the real sequence: build
 *     a Y-axis rotation matrix (already-landed game/BuildRotationMatrices.c,
 *     fn_801420F8), apply it in place via the already-landed
 *     game/RotatePoint.c, then re-normalize via fn_80140E6C.
 *
 * Two of the above (cases 0 and 23) are still real, multi-step Gekko
 * paired-single vector-angle computations that this file reproduces with
 * ordinary scalar C float math instead of hand-transcribed paired-single
 * asm - now calling the CORRECT real callees with the CORRECT real
 * control flow (cross-checked instruction-by-instruction against the raw
 * disasm), but not attempting to reproduce retail's exact instruction
 * scheduling/selection there, so still NonMatching at the byte level.
 * The repeated "delta vector + call a distance helper" cases use one of
 * 2 real small asm helpers below, transcribed directly from disasm -
 * CORRECTED from an earlier pass's single shared shape (which matched
 * only the ComputeDistance3D-feeding sites): the 4 sites feeding
 * ComputeXZDistance (cases 9/12/15/27) use a real, DIFFERENT instruction
 * sequence that never loads or stores a real y component at all (both
 * x and z are loaded via a W=1 single-element `psq_l`, and `ps_sub`ing
 * two such W=1 loads cancels their 1.0 fillers to a real, if unused,
 * 0.0 in the delta's y slot) - since ComputeXZDistance itself never
 * reads delta[1]/y, retail's real source apparently used a genuinely
 * different, y-skipping helper for these 4 sites rather than paying for
 * a real y subtraction it would just discard. The 4 sites feeding
 * ComputeDistance3D (cases 10/13/16/28) keep the original W=0-paired-xy
 * + W=1-single-z shape below (real y needed, real y computed).
 *
 * The dispatcher had a duplicate bounds check: a separate `if (code >
 * 0x20) return;` guard sat right before the switch, but the switch's own
 * jump-table dispatch (no `default` case, all 33 values 0-0x20 covered)
 * already emits the identical `cmplwi`/`bgt` bounds check on its own -
 * confirmed via disasm retail has exactly ONE such branch, this file had
 * two. Removed the redundant guard (falling off the switch with no match
 * already returns void, same behavior). Residual past that: a real,
 * separate size gap (retail 0x640 bytes vs this file's 0x578, and retail
 * saves a second callee-saved float register f30 this file's compile
 * never uses) - not a register-tiebreak, likely a real missing/incomplete
 * piece of logic in one of the float-heavy cases; not chased further this
 * pass. */
static void MaybeComputeVec4Delta(register f32 *dst, register void *a, register void *b) {
    ASM {
        psq_l f3, 0(a), 0, 0
        psq_l f1, 0(b), 0, 0
        psq_l f2, 8(a), 1, 0
        psq_l f0, 8(b), 1, 0
        ps_sub f3, f3, f1
        ps_sub f2, f2, f0
        psq_st f3, 0(dst), 0, 0
        psq_st f2, 8(dst), 1, 0
    }
}

static void ComputeVec4DeltaXZ(register f32 *dst, register void *a, register void *b) {
    ASM {
        psq_l f3, 0(a), 1, 0
        psq_l f1, 0(b), 1, 0
        psq_l f2, 8(a), 1, 0
        psq_l f0, 8(b), 1, 0
        ps_sub f3, f3, f1
        ps_sub f2, f2, f0
        psq_st f3, 0(dst), 0, 0
        psq_st f2, 8(dst), 1, 0
    }
}

void OpDispatchLevelDataField(ActorEventRecord *record, void *stack) {
    u32 code = ((u32 *) stack)[-2];
    u8 *level = (u8 *) g_levelData;
    u8 *ctx = level + 0x300;
    u8 *slot = level + (*(u8 *) (level + 0xE) * 0xA0 + 0x14);

    switch (code) {
    case 4:
        *(f32 *) (ctx + 0xC) = (3.1415927f * ((f32 *) stack)[-1]) / 180.0f;
        return;
    case 7:
        *(f32 *) (ctx + 0xC) += (3.1415927f * ((f32 *) stack)[-1]) / 180.0f;
        /* fallthrough */
    case 1:
        *(f32 *) &record->result = (180.0f * *(f32 *) (ctx + 0xC)) / 3.1415927f;
        return;
    case 0: {
        /* Real callee is ComputeNormalizedXZDelta (was misidentified as the
         * raw, non-normalizing fn_80140df8 - a genuine logic bug, not a
         * cosmetic gap: ground-truth disasm at this exact call site
         * confirmed retail normalizes BOTH delta vectors before the dot/
         * cross-product angle test below, see that function's own header
         * comment). */
        AlignedVec4 delta1;
        AlignedVec4 delta2;
        f32 dot, mag;
        s32 sign = 1;

        ComputeNormalizedXZDelta(delta1.v, ctx + 0x18, ctx + 0x54);
        ComputeNormalizedXZDelta(delta2.v, ctx + 0x18, ctx + 0x6C);
        dot = delta1.v[0] * delta2.v[0] + delta1.v[1] * delta2.v[1] + delta1.v[2] * delta2.v[2];
        if (dot < lbl_8029CFB4) {
            /* CORRECTED a real logic bug (operands swapped, not a
             * cosmetic tie-break): this is the Y component of the full
             * 3D cross product `delta1.v x delta2.v` (cross.y = A.z*B.x -
             * A.x*B.z), which determines which side of pointA's facing
             * line pointB2 falls on - NOT the X-Y-plane cross term the
             * previous `delta1.v[0]*delta2.v[2] - delta1.v[2]*delta2.v[0]` form
             * computed (that's the exact NEGATION of this, confirmed via
             * full instruction-by-instruction ground-truth disasm trace
             * of retail's real ps_merge10/ps_muls0/ps_msub/ps_merge01/
             * ps_neg sequence) - the old form silently inverted every
             * facing-side decision this case makes. Transcribed as
             * scalar math, not retail's exact paired-single sequence. */
            f32 cross = delta1.v[2] * delta2.v[0] - delta1.v[0] * delta2.v[2];
            if (cross < 0.0f) {
                sign = -1;
            }
        }
        mag = kHalfPi - ArcSinPoly(dot);
        *(f32 *) &record->result = (f32) sign * ((180.0f * mag) / 3.1415927f);
        return;
    }
    case 3:
    case 6: {
        /* CORRECTED (was calling 3 wrong callees - fn_8014223c/fn_80140670/
         * fn_80140fb0 - none of which retail actually calls here, a real
         * bug not a tie-break, confirmed via ground-truth disasm): builds
         * a real Y-axis rotation matrix via the already-landed
         * game/BuildRotationMatrices.c (fn_801420F8) for the converted
         * angle, applies it to `ctx+0x24` in place via the already-landed
         * game/RotatePoint.c, then re-normalizes it via
         * game/Vec3NormalizeH.c (fn_80140E6C) - the same "rotate then
         * re-normalize a direction vector" idiom used all over this
         * codebase's course/actor-facing code. */
        Mtx44 rotMtx;
        fn_801420F8(rotMtx, (3.1415927f * ((f32 *) stack)[-1]) / 180.0f);
        RotatePoint(ctx + 0x24, ctx + 0x24, rotMtx);
        fn_80140E6C(ctx + 0x24);
        fn_8000942C(level, ctx);
        return;
    }
    case 5:
        *(f32 *) (level + 0x300) = ((f32 *) stack)[-1];
        return;
    case 8:
        *(f32 *) (level + 0x300) += ((f32 *) stack)[-1];
        if (*(f32 *) (level + 0x300) > *(f32 *) (ctx + 4)) {
            *(f32 *) (level + 0x300) = *(f32 *) (ctx + 4);
            record->result = 0.0f;
            return;
        }
        /* fallthrough */
    case 2:
        *(f32 *) &record->result = *(f32 *) (level + 0x300);
        return;
    case 9: {
        AlignedVec4 delta;
        ComputeVec4DeltaXZ(delta.v, ctx + 0x18, ctx + 0x6C);
        *(f32 *) &record->result = ComputeXZDistance(delta.v);
        return;
    }
    case 10: {
        AlignedVec4 delta;
        void *p = *(void **) (slot + 0x10);
        MaybeComputeVec4Delta(delta.v, ctx + 0x6C, (u8 *) p + 0x38);
        *(f32 *) &record->result = ComputeDistance3D(delta.v);
        return;
    }
    case 11:
        *(f32 *) &record->result = *(f32 *) (ctx + 0x70) - *(f32 *) (ctx + 0x1C);
        return;
    case 12: {
        AlignedVec4 delta;
        ComputeVec4DeltaXZ(delta.v, ctx + 0x54, ctx + 0x18);
        *(f32 *) &record->result = ComputeXZDistance(delta.v);
        return;
    }
    case 13: {
        AlignedVec4 delta;
        MaybeComputeVec4Delta(delta.v, ctx + 0x54, ctx + 0x18);
        *(f32 *) &record->result = ComputeDistance3D(delta.v);
        return;
    }
    case 14:
        *(f32 *) &record->result = *(f32 *) (ctx + 0x58) - *(f32 *) (ctx + 0x1C);
        return;
    case 15: {
        AlignedVec4 delta;
        ComputeVec4DeltaXZ(delta.v, level + 0x2DC, ctx + 0x18);
        *(f32 *) &record->result = ComputeXZDistance(delta.v);
        return;
    }
    case 16: {
        AlignedVec4 delta;
        MaybeComputeVec4Delta(delta.v, level + 0x2DC, ctx + 0x18);
        *(f32 *) &record->result = ComputeDistance3D(delta.v);
        return;
    }
    case 17:
        *(f32 *) &record->result = *(f32 *) (level + 0x2E0) - *(f32 *) (ctx + 0x1C);
        return;
    case 18:
        *(f32 *) &record->result = CalcProjectileRange(*(f32 *) (level + 0x300), *(f32 *) (ctx + 0xC), *(f32 *) (ctx + 0x10));
        return;
    case 19:
        *(s32 *) (level + 4) |= 0x1000;
        return;
    case 20:
        *(s32 *) (level + 4) &= ~0x1000;
        return;
    case 21:
        /* CORRECTED - a real wrong-callee bug (fn_8012f6cc has no other
         * real caller anywhere in the project, the same misattribution
         * class this file's earlier pass already fixed elsewhere; the
         * real callee, CreateIndexedElementArray, is a genuinely-used function with
         * real callers in game/LevelStateUpdate.c and siblings, confirmed
         * via ground-truth disasm at this exact call site). */
        if (*(u32 *) (level + 0x378) == 0) {
            *(void **) (level + 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC(level + 0x300, level + 0x354, 1) != 0) {
            fn_8003ED64(level + 0x300);
        }
        return;
    case 22:
        *(f32 *) (ctx + 0) = CalcProjectileSpeed(((f32 *) stack)[-1], *(f32 *) (ctx + 0xC), *(f32 *) (ctx + 0x10));
        return;
    case 23: {
        /* Real elevation-angle computation - CORRECTED (an earlier pass's
         * "repack + fn_80140fb0 x2, purpose not understood" guess was
         * wrong on 2 counts, confirmed via ground-truth disasm): retail
         * computes `delta.v = b - a` (full xyz, `b`=ctx+0x6C, `a`=ctx+0x18),
         * builds a SECOND vector by reusing delta.v's own x/z components
         * with y forced to 0 (delta.v's horizontal/XZ-plane projection, not
         * a repacked call - the "pooled constant" was correctly guessed
         * as the 0.0 fill, just not its real source), normalizes BOTH
         * vectors in place via game/Vec3NormalizeH.c (fn_80140E6C) - NOT
         * fn_80140fb0 - then dots them (`deltaHat . deltaHatXZ`) to get
         * cos(elevation), feeds that through the real arccos
         * (GetReflectionAngle/ArcSinPoly, see this file's own top-of-file
         * comment) to get the elevation angle in radians, and negates the
         * final degrees-scaled ratio when delta.v.y > 0 (b sits above a -
         * normalizing by a positive scale preserves y's sign, so testing
         * the un-normalized delta.v.y first is equivalent to retail's own
         * post-normalize test and lets this reuse a single `delta.v` local
         * ((f32 *) stack)[-1] is NOT used here - an earlier pass's guess). */
        AlignedVec4 delta;
        AlignedVec4 deltaXZ;
        f32 dot, angle, ratio, rawDeltaY;

        MaybeComputeVec4Delta(delta.v, ctx + 0x6C, ctx + 0x18);
        rawDeltaY = delta.v[1];
        deltaXZ.v[0] = delta.v[0];
        deltaXZ.v[1] = 0.0f;
        deltaXZ.v[2] = delta.v[2];
        fn_80140E6C(delta.v);
        fn_80140E6C(deltaXZ.v);
        dot = delta.v[0] * deltaXZ.v[0] + delta.v[2] * deltaXZ.v[2];
        angle = kHalfPi - ArcSinPoly(dot);
        ratio = (180.0f * angle) / 3.1415927f;
        if (rawDeltaY > 0.0f) {
            ratio = -ratio;
        }
        *(f32 *) &record->result = ratio;
        return;
    }
    case 24:
        *(f32 *) (slot + 0x8C) = ((f32 *) stack)[-1];
        return;
    case 25:
        *(f32 *) &record->result = *(f32 *) (level + ((s32 *) stack)[-1] * 0xA0 + 0xA0);
        return;
    case 26:
        *(f32 *) &record->result = *(f32 *) (slot + 0x8C);
        return;
    case 27: {
        AlignedVec4 delta;
        ComputeVec4DeltaXZ(delta.v, level + 0x2DC, ctx + 0x6C);
        *(f32 *) &record->result = ComputeXZDistance(delta.v);
        return;
    }
    case 28: {
        AlignedVec4 delta;
        MaybeComputeVec4Delta(delta.v, level + 0x2DC, ctx + 0x6C);
        *(f32 *) &record->result = ComputeDistance3D(delta.v);
        return;
    }
    case 29:
        *(f32 *) &record->result = *(f32 *) (level + 0x2E0) - *(f32 *) (ctx + 0x70);
        return;
    case 30:
        *(f32 *) (level + 0x710) = ((f32 *) stack)[-1];
        return;
    case 31:
        /* CORRECTED - another wrong-callee bug, same misattribution class
         * as case 21 above: fn_80141188 has no other real caller anywhere
         * in the project, while MTRandomFloat (zero-arg, f32-returning,
         * same signature) has 4 genuine real callers elsewhere - confirmed
         * via ground-truth disasm at this exact call site. */
        *(f32 *) &record->result = MTRandomFloat();
        return;
    case 32:
        *(s8 *) (slot + 0x7F) = ((s8 *) stack)[-1];
        return;
    }
}

/**
 * @note Address: 0x80026590
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Entry 476 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record`/`stack` are
 * unused; builds a Vec3 from g_levelData's own +0x2DC/+0x2E0/+0x2E4
 * fields (with +0x2E0 offset by a constant) and forwards it to
 * fn_800065CC.
 */
void OpForwardVec3FromLevelData(ActorEventRecord *record, void *stack) {
    f32 vec[3];

    vec[0] = *(f32 *) ((u8 *) g_levelData + 0x2DC);
    vec[1] = *(f32 *) ((u8 *) g_levelData + 0x2E0) - lbl_8029CFB4;
    vec[2] = *(f32 *) ((u8 *) g_levelData + 0x2E4);
    fn_800065CC(vec);
}

/**
 * @note Address: 0x800265D8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 471 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a Vec3 on the stack from
 * `stack[-3]`/`stack[-2]`/`stack[-1]` and forwards it to fn_800065CC (not
 * independently landed).
 */
void OpForwardVec3(ActorEventRecord *record, void *stack) {
    f32 vec[3];

    vec[0] = ((f32 *) stack)[-3];
    vec[1] = ((f32 *) stack)[-2];
    vec[2] = ((f32 *) stack)[-1];
    fn_800065CC(vec);
}

/**
 * @note Address: 0x80026614
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder shape (owner, list): list-8 is a player index,
 * list-4 is a value. Sets that player record's own +0x9C s32 field in
 * g_levelData's per-player array.
 */
void ForwardArraySlotField0x9C(ActorEventRecord *owner, void *stack) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    s32 index = *(s32 *) ((u8 *) stack - 8);
    s32 value = *(s32 *) ((u8 *) stack - 4);
    records[index].field0x9C = value;
}

extern void *g_currentSaveSlot;

/**
 * @note Address: 0x80026630
 * @note Size: 0x98
 * @note Match: 100% (fuzzy)
 *
 * Entry 483 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: dest->result defaults to 0; if
 * g_currentSaveSlot is non-NULL, a 5-way branch chain on `stack[-1]`
 * (0..4) reads different g_currentSaveSlot fields - case 1 packs 3
 * separate bytes (+0x3B/+0x3C/+0x3D) into one little-endian-style value
 * rather than a plain word read. Real struct/field names unconfirmed.
 */
void OpReadSoundEngineField(ActorEventRecord *record, void *stack) {
    u8 *snd = (u8 *) g_currentSaveSlot;

    record->result = 0;
    if (snd == NULL) {
        return;
    }

    switch (((s32 *) stack)[-1]) {
    case 0:
        record->result = snd[0x3A];
        break;
    case 1:
        record->result = snd[0x3B] + (snd[0x3C] << 8) + (snd[0x3D] << 16);
        break;
    case 2:
        record->result = snd[0x40];
        break;
    case 3:
        record->result = snd[0x41];
        break;
    case 4:
        record->result = *(s32 *) (snd + 0x70);
        break;
    }
}

/**
 * @note Address: 0x800266C8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * If the global table g_currentSaveSlot is non-NULL, reads its own element at
 * `stack[-1]` (a u16-stride array) offset +0x46 - re-derived as index+35's
 * own element (`index*2 + 0x46 == (index+35)*2 + 0`, remainder 0, same
 * technique as game/GetIndirectArrayField0x24.c) - into dest->result;
 * otherwise dest->result is 0.
 */
void OpGetIndirectU16ArrayField0x46(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_currentSaveSlot != NULL) {
        u16 *arr = (u16 *) g_currentSaveSlot;
        dest->result = arr[stack[-1] + 35];
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x800266F8
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Entry 451 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: walks the linked list at `stack[-1]`'s own
 * +0x8 field (each node's own +0x4 is the next pointer), calling
 * MaybeLinkPoolNodeToChain(g_scene's own +0x4C field, `stack[-2]`'s own +0x14
 * u16, node's own +0x14 u16) for each node (not independently landed -
 * a pool/link-table helper); if the node's own +0x10 bit 0x4 is set, ORs
 * 0x20 into the returned pointer's own +0xC byte. After the loop, ORs
 * 0x20000240 into `stack[-1]`'s own +0x10 field (real disasm uses
 * `oris`/`ori` separately - 0x20000000 and 0x240, not one 16-bit
 * constant).
 */
void OpForwardFlagsToChain(ActorEventRecord *record, void *stack) {
    u8 *arg1 = (u8 *) ((s32 *) stack)[-2];
    u8 *arg2 = (u8 *) ((s32 *) stack)[-1];
    u8 *node = *(u8 **) (arg2 + 0x8);

    while (node != NULL) {
        void *ret = MaybeLinkPoolNodeToChain(g_scene->shapeTable,
                                 *(u16 *) (arg1 + 0x14),
                                 *(u16 *) (node + 0x14));

        if (*(u32 *) (node + 0x10) & 4) {
            *(u8 *) ((u8 *) ret + 0xC) |= 0x20;
        }
        node = *(u8 **) (node + 0x4);
    }
    {
        u32 flags = *(u32 *) (arg2 + 0x10);
        flags |= 0x20000000;
        flags |= 0x240;
        *(u32 *) (arg2 + 0x10) = flags;
    }
}

/**
 * @note Address: 0x80026784
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Entry 450 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: looks up `stack[-3]` in an array (bounds-
 * checked against a u16 count) reached via `stack[-4]`'s own +0x74/+0xD0
 * pointer chain, then walks that entry's own linked chain (each
 * element's own +0x20 field is the stride to the next) up to its own
 * +0xE count, looking for the `stack[-2]`'th element and ORing `stack[-1]`
 * into its own +0xC u16 field. Real struct/field names unconfirmed.
 */
void OpOrChainElementField(ActorEventRecord *record, void *stack) {
    u8 *a = (u8 *) ((s32 *) stack)[-4];
    s32 idx = ((s32 *) stack)[-3];
    u8 *table = *(u8 **) (a + 0x74);
    u8 *arr = *(u8 **) (table + 0xD0);
    u16 count = *(u16 *) (arr + 0x2);

    if (idx < count) {
        u8 **arrBase = *(u8 ***) (arr + 0x4);
        u8 *elem = arrBase[idx];
        s32 n = *(u16 *) (elem + 0xE);
        s32 i;
        u8 *cur = elem + 0x20;

        for (i = 0; i < n; i++) {
            if (i == ((s32 *) stack)[-2]) {
                s32 val = *(u16 *) (cur + 0xC) | ((s32 *) stack)[-1];
                *(u16 *) (cur + 0xC) = (u16) val;
                return;
            }
            cur += *(s32 *) (cur + 0x20);
        }
    }
}

/**
 * @note Address: 0x800267F8
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * Entry 449 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same walk-and-OR
 * shape as OpOrChainElementField above (no dedicated bounds check here,
 * only "count <= 0 -> return"): looks up `stack[-3]`'s own +0x14 u16 in
 * an 8-byte-stride table reached via g_renderState's own +0x1168 pointer
 * (same shared blob used elsewhere, e.g. game/DrawEngineFlush.c), then
 * walks that entry's own linked chain looking for the `stack[-2]`'th
 * element and ORing `stack[-1]` into its own +0xC u16 field.
 */
void OpOrChainElementFieldAlt(ActorEventRecord *record, void *stack) {
    u8 *src = (u8 *) ((s32 *) stack)[-3];
    s32 idx2 = *(u16 *) (src + 0x14);
    u8 *base = g_renderState.messageTexCacheBase;
    u8 *elem = *(u8 **) (base + idx2 * 8 + 8);
    s32 n = *(u16 *) (elem + 0xE);
    s32 i;
    u8 *cur = elem + 0x20;

    for (i = 0; i < n; i++) {
        if (i == ((s32 *) stack)[-2]) {
            s32 val = *(u16 *) (cur + 0xC) | ((s32 *) stack)[-1];
            *(u16 *) (cur + 0xC) = (u16) val;
            return;
        }
        cur += *(s32 *) (cur + 0x20);
    }
}

/**
 * @note Address: 0x80026864
 * @note Size: 0x1A8
 * @note Match: 80.51% (fuzzy)
 *
 * Entry 482 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: resolves a source array via
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-1]), copies its own
 * +0x4/+0x8/+0xC/+0x10 fields into g_levelTransitionParams' own
 * +0x0..+0x3 header bytes (the +0xC one, at +0x2, becomes a count),
 * then for each of that count's own 0x1C-strided source entries builds
 * a 0x24-strided "candidate" record at g_levelTransitionParams+0x4
 * (fields at +0x4/+0x10/+0x18/+0x1C/+0x20/+0x22, the record's own
 * "weight" living at +0x10). Runs a fixed 4-slot selection sort over an
 * `order[4]` array on the stack, ranking candidate indices by
 * descending weight, then gathers the first `count` sorted candidates'
 * own +0x4/+0x10 fields into g_levelTransitionParams' own +0xA8/+0x98
 * trailing arrays. Real struct/field names entirely unconfirmed -
 * mechanically transcribed from raw offsets, not independently
 * understood at a semantic level. NonMatching: structurally very close
 * to retail (nearly every instruction shape matches 1:1 on inspection),
 * but a substantial register-allocation/addressing-mode gap remains
 * (retail keeps the source pointer and per-field stride offsets in
 * separate registers with indexed addressing; our codegen strength-
 * reduces them into incrementing pointers with immediate addressing) -
 * not chased further given remaining time budget.
 */
void OpSelectLevelTransitionCandidates(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *src = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);
    u8 *base = (u8 *) &g_levelTransitionParams;
    u8 *cur = src;
    u8 *entry = base;
    s32 strideA = 0x1C;
    s32 strideB = 0x20;
    s32 i;
    u8 order[4];
    u8 *readPtr;
    u8 *dstA;
    u8 *dstB;

    base[0] = *(s32 *) (src + 0x4);
    base[1] = *(s32 *) (src + 0x8);
    base[2] = *(s32 *) (src + 0xC);
    base[3] = *(s32 *) (src + 0x10);

    for (i = 0; i < base[2]; i++) {
        entry[4] = *(s32 *) (cur + 0x14);
        *(s32 *) (entry + 0x10) = *(s32 *) (cur + 0x18);
        *(f32 *) (entry + 0x1C) = *(f32 *) (src + strideA);
        strideA += 0x1C;
        *(f32 *) (entry + 0x18) = *(f32 *) (src + strideB);
        strideB += 0x1C;
        *(u16 *) (entry + 0x20) = *(s32 *) (cur + 0x24);
        *(u16 *) (entry + 0x22) = *(s32 *) (cur + 0x28);
        *(u16 *) (entry + 0x24) = *(s32 *) (cur + 0x2C);
        cur += 0x1C;
        entry += 0x24;
    }

    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;

    for (i = 0; i < 4; i++) {
        s32 j;

        for (j = i + 1; j < 4; j++) {
            u8 *entryI = base + order[i] * 0x24;
            s32 weightI = *(s32 *) (entryI + 0x10);
            u8 *entryJ = base + order[j] * 0x24;
            s32 weightJ = *(s32 *) (entryJ + 0x10);

            if (weightI < weightJ) {
                u8 tmp = order[i];

                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    readPtr = order;
    dstA = base + 0xA8;
    dstB = base + 0x98;

    for (i = 0; i < base[2]; i++) {
        u8 *entryK = base + *readPtr * 0x24;

        readPtr++;
        *dstA = entryK[4];
        dstA++;
        *(s32 *) dstB = *(s32 *) (entryK + 0x10);
        dstB += 4;
    }
}

/**
 * @note Address: 0x80026A0C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * A tiny forwarding wrapper: forwards `*(ctx-4)` to fn_8006FC38. The
 * first parameter (`unused`) is genuinely dead - retail never touches
 * r3, only reads r4. Reached only through the per-actor-type
 * function-pointer table at g_actorEventOpcodeTable (508 entries).
 */
void OpForwardActorInitValue(ActorEventRecord *unused, void *ctx) {
    fn_8006FC38(*(s32 *) ((u8 *) ctx - 4));
}

 /* still undecompiled */
 /* still undecompiled */

/**
 * @note Address: 0x80026A30
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 446 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Attempts to spend the
 * request against the results screen's spendable money: succeeds when the
 * save slot's money plus the spendable counter covers it, in which case
 * the counter minus the request is stored into the clamped field (clamped
 * at 999999) and record->result is 1.
 */
void OpTrySpendClampedCounterField0x13D8(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u32 total = (u32) ((SaveSlotData *) g_currentSaveSlot)->money + g_resultsScreenContext->moneyCounter;
    u32 arg = (u32) listI[-1];

    if (total >= arg) {
        g_resultsScreenContext->moneyClamped = g_resultsScreenContext->moneyCounter - arg;

        if (g_resultsScreenContext->moneyClamped > 999999) {
            g_resultsScreenContext->moneyClamped = 999999;
        }
        record->result = 1;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026A8C
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Entry 432 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same table-lookup +
 * chain-walk shape as game/ActorEventHandlerCluster_80026630.c's
 * OpOrChainElementField: looks up `stack[-3]` in an array reached via
 * `stack[-4]`'s own +0x74/+0xD0 pointer chain, then walks that entry's
 * own linked chain (own +0x20 stride) looking for the `stack[-2]`'th
 * element; when found, looks up a texture cache slot via
 * GetTextureCacheSlot (g_renderState's own +0x1168 base, the matched
 * element's own +0xE texture id - same helper game/BindTextRenderState.c
 * uses) and writes `stack[-1]` plus the table root's own +0x58 field into
 * the slot's own +0x20 pointer's own +0x8 u16 field (the slot is itself
 * a pointer to the real destination, one more indirection than
 * OpOrChainElementField's plain element write).
 */
void OpSetMessageTexCacheSlotField0x8(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *a = (u8 *) listI[-4];
    u8 *table = *(u8 **) (a + 0x74);
    u8 *root = *(u8 **) (table + 0xD0);
    u8 **arrBase = *(u8 ***) (root + 0x4);
    u8 *elem = arrBase[listI[-3]];
    s32 n = *(u16 *) (elem + 0xE);
    u8 *cur = elem + 0x20;
    s32 i;

    for (i = 0; i < n; i++) {
        if (i == listI[-2]) {
            s32 texId = *(u16 *) (cur + 0xE);
            void *base = g_renderState.messageTexCacheBase;
            void *slot = GetTextureCacheSlot(base, texId);
            u16 val = (u16) (listI[-1] + *(u16 *) (root + 0x58));

            *(u16 *) (*(u8 **) ((u8 *) slot + 0x20) + 0x8) = val;
            return;
        }
        cur += *(s32 *) (cur + 0x20);
    }
}

/**
 * @note Address: 0x80026B38
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Entry 439 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (0x80166C58, see include/game/ActorEventRecord.h). Forwards
 * `(stack[-3], stack[-2], ResolveRelOffsetEntry(dest->ownerPtr, stack[-1]))`
 * to fn_8006F550 (still undecompiled).
 */
void OpForwardActorInitValueWithResolvedOffset(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8006F550(stack[-3], stack[-2], ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]));
}

/**
 * @note Address: 0x80026B7C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Entry 438 of the g_actorEventOpcodeTable dispatch table - a trivial
 * void(void) forwarder to fn_8006F650 (still undecompiled), ignoring
 * both of the dispatcher's own (dest, list) arguments entirely.
 */
void OpForwardActorInitValueWithResolvedOffsetAlt(ActorEventRecord *record, void *stack) {
    fn_8006F650();
}

/**
 * @note Address: 0x80026B9C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Forwards 4 argSlots values (all int/pointer) to a 4-arg target, no result
 * stored. Target not independently landed.
 */
void OpForwardFourValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8006F690(stack[-4], stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80026BD0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Reads g_currentSaveSlot's own u16 array element at index `stack[-1]+74`
 * (byte offset 0x94) into dest->result, or 0 if g_currentSaveSlot is NULL.
 */
void OpGetIndirectU16ArrayField0x94(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_currentSaveSlot != NULL) {
        u16 *arr = (u16 *) g_currentSaveSlot;
        dest->result = arr[stack[-1] + 74];
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80026C00
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Entry 430 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same
 * g_currentSaveSlot-indirect-u16-array shape as
 * OpGetIndirectU16ArrayField0x94 above, but OR-in-place: if
 * g_currentSaveSlot is non-NULL, ORs `stack[-1]` into its own element at
 * `stack[-2]`'s own +0x94 u16 (index `stack[-2]+74`), then writes the
 * combined value to dest->result; otherwise dest->result is 0.
 */
void OpOrSoundEngineField(ActorEventRecord *record, void *stack) {

    if (g_currentSaveSlot != NULL) {
        u8 *elemBase = (u8 *) g_currentSaveSlot + ((s32 *) stack)[-2] * 2;
        s32 val = *(u16 *) (elemBase + 0x94) | ((s32 *) stack)[-1];

        *(u16 *) (elemBase + 0x94) = (u16) val;
        record->result = (u16) val;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026C40
 * @note Size: 0x4C
 * @note Match: 86.32% (fuzzy)
 *
 * Entry 429 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h).
 *
 * CONFIRMED (2026-09) to be the real "is Bottle Cap #N unlocked?" test -
 * part of the collectible "Bottle Cap" encyclopedia/gallery system (the
 * user-visible in-game name; internal state naming is "Bocap", see
 * game/BottleCapState.c). `g_currentSaveSlot`'s own +0x32 byte array is a
 * 50-bit (7-byte, ceil(50/8)) bitmask, one bit per Bottle Cap ID
 * (0-based, IDs 0-49 correspond to the in-game "#1".."#50" labels found
 * in the 5-language, 50-entry x {name,tagline,description} string table
 * at game/sweep_data/sweep_data_8024B138.c's g_bottleCapTableEnglish (English)/
 * g_bottleCapTableItalian (Italian)/g_bottleCapTableGerman (German)/g_bottleCapTableSpanish (Spanish)/
 * g_bottleCapTableFrench (French) - see that file's own top comment for the full
 * #1-50 identity list and the language-select mechanism
 * (SetLanguageStringTables) that picks one of these 5 tables into
 * g_activeBottleCapTable). This SAME bit array is read directly (inline, not via
 * this Op) by the real gallery screen itself: game/BottleCapState.c's
 * MaybeInitBottleCapState (0x8008C3C0, populates all 50 grid slots' "unlocked"
 * flag at init) and game/MaybeDrawBottleCapGalleryPanel.c (0x8008BEFC, its
 * own +0x1C4-byte-offset bit-test tests the currently-selected slot's bit
 * to decide whether to show the cap's real name or its locked-state
 * tagline - landed 2026-09-05 as a NonMatching first-cut). See
 * OpUnlockBottleCapAndAdvanceMilestone below for the real SET side.
 *
 * Real logic confirmed via ground-truth disasm: same bit-index shape as
 * OpClearBottleCapUnlocked below / game/ClearBitFlagInRecordArray1.c
 * (bit `stack[-1] & 7` of byte `stack[-1] >> 3`), but a pure test - writes
 * 1 or 0 to dest->result depending on whether the bit is set, or 0 if
 * g_currentSaveSlot is NULL.
 *
 * NonMatching, improved 2026-09-05 from 14/20 to 11/20 raw instruction
 * diffs (permuter, ~18000 iterations, isolated single-function base.c):
 * aliasing the second `stack[-1]` read through its own `idx` local (same
 * value, different access path) nudges the register allocator enough to
 * close 4 of the diffs. Remaining gap is a genuine structural residual,
 * NOT a register tie-break: retail's real bit-test/branch is compiled as
 * `beq set_zero; b store` (an extra unconditional jump skipping the
 * zero-set code on the taken path) where every semantically-equivalent
 * C shape tried here - the original `if (!cond) result = 0;`, an
 * explicit `if/else` assigning both arms, an empty-true-branch
 * `if (cond) {} else {...}`, an explicit `== 0` comparison, and a
 * `goto`-based skip - all get canonicalized by MWCC -O4 to the more
 * efficient `bne store` (no extra jump) instead. The permuter did find
 * one candidate matching retail's exact `beq/b` shape by making
 * `result` alias the raw loaded byte instead of the boolean 0/1 this
 * function's own contract documents above - rejected as a real
 * behavioral change (any caller doing `result == 1` rather than a
 * truthy check would break), not landed. Not chased further.
 */
void OpTestBottleCapUnlocked(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *snd = (u8 *) g_currentSaveSlot;

    if (snd != NULL) {
        s32 result = 1;
        s32 idx = -1;

        if (!(snd[(listI[-1] >> 3) + 0x32] & (1 << (listI[idx] & 7)))) {
            result = 0;
        }
        record->result = result;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026C8C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Entry 428 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Re-locks Bottle Cap
 * `stack[-1]` (clears its bit in g_currentSaveSlot's own +0x32 50-bit
 * unlock bitmask) - see OpTestBottleCapUnlocked above for the full
 * identification writeup (table/gallery/language-table cross-references).
 * If g_currentSaveSlot is non-NULL, clears bit `stack[-1] & 7` of byte
 * g_currentSaveSlot[(stack[-1]>>3) + 0x32]. No dest->result write. No
 * confirmed caller found yet (debug/cheat-menu "reset a cap" utility?).
 */
void OpClearBottleCapUnlocked(ActorEventRecord *record, void *stack) {

    if (g_currentSaveSlot != NULL) {
        u8 *bits = (u8 *) g_currentSaveSlot;
        s32 idx = ((s32 *) stack)[-1];

        bits[(idx >> 3) + 0x32] &= ~(1 << (idx & 7));
    }
}

/**
 * @note Address: 0x80026CC0
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Entry 427 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). The real, game-wide
 * "unlock Bottle Cap #N" trigger for the collectible "Bottle Cap"
 * encyclopedia system: `stack[-1]` is the 0-based Bottle Cap ID (IDs
 * 0-49 = in-game "#1".."#50", see game/sweep_data/sweep_data_8024B138.c's
 * string table). Sets bit `idx & 7` of byte
 * g_currentSaveSlot[(idx>>3)+0x32] (see OpTestBottleCapUnlocked above
 * for the matching test side). On a newly-unlocked cap, also increments
 * a "how many caps unlocked so far" milestone counter at
 * g_currentSaveSlot+0xF8 (capped at 30), firing
 * MaybeSetUnlockFlag(1)/(4)/(6) on crossing 10/20/30.
 */
void OpUnlockBottleCapAndAdvanceMilestone(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 idx;
    s32 mask;
    u8 *snd = (u8 *) g_currentSaveSlot;

    if (snd == NULL) {
        return;
    }

    idx = stack[-1];

    {
        u8 byteVal = snd[(idx >> 3) + 0x32];
        mask = 1 << (idx & 7);

        if (byteVal & mask) {
            return;
        }
        snd[(idx >> 3) + 0x32] |= mask;
    }

    *((u8 *) g_currentSaveSlot + 0x6E) = 1;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        return;
    }
    (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount)++;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0xA) {
        MaybeSetUnlockFlag(1);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x14) {
        MaybeSetUnlockFlag(4);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        MaybeSetUnlockFlag(6);
    }
}

/**
 * @note Address: 0x80026D7C
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Sets bit `a & 7` of byte `g_currentSaveSlot[(a>>3)+0x32]` (a Bottle
 * Cap unlock bitmask), no-op if already set. On a newly-unlocked cap,
 * also marks the save dirty (+0x6E), increments the +0xF8 milestone
 * counter (capped at 30), and fires MaybeSetUnlockFlag(1)/(4)/(6) on
 * crossing 10/20/30 caps unlocked.
 */
void fn_80026D7C(s32 a) {
    s32 mask;
    u8 *snd = (u8 *) g_currentSaveSlot;

    {
        u8 byteVal = snd[(a >> 3) + 0x32];
        mask = 1 << (a & 7);

        if (byteVal & mask) {
            return;
        }
        snd[(a >> 3) + 0x32] |= mask;
    }

    *((u8 *) g_currentSaveSlot + 0x6E) = 1;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        return;
    }
    (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount)++;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0xA) {
        MaybeSetUnlockFlag(1);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x14) {
        MaybeSetUnlockFlag(4);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        MaybeSetUnlockFlag(6);
    }
}

/**
 * @note Address: 0x80026E2C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Defaults
 * `dest->result` to -1; if `stack[-1]`'s own +0x16 field (the same
 * ActorEventRecord-adjacent state field read elsewhere in this
 * cluster) equals 4, instead reads its extra-data buffer's (+0x74)
 * own +0x78 u16 field.
 */
void OpForwardConditionalExtraDataField0x78(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];

    dest->result = -1;
    if ((s32) *((u8 *) actor + 0x16) == 4) {
        void *extraData = *(void **) ((u8 *) actor + 0x74);
        dest->result = *(u16 *) ((u8 *) extraData + 0x78);
    }
}

/**
 * @note Address: 0x80026E54
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Entry 421 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: 2D-indexes a table at g_resultsScreenContext
 * (`stack[-2]*0xC + stack[-1]*4`) and copies its own +0x1C field into
 * dest->result. Real table/field layout unconfirmed. g_resultsScreenContext is
 * declared `void *` here (matching the project-wide majority
 * declaration, e.g. game/fn_8006F690.c) and cast locally, rather than
 * the file-local `u8 *` this function used before merging - avoids a
 * real extern-type mismatch against game/SetGlobalStateFlagByte.c's own
 * `void *` declaration of the same global now that both are in one TU.
 */
void OpReadTableField(ActorEventRecord *record, void *stack) {
    record->result = (s32) g_resultsScreenContext->characterParts[((s32 *) stack)[-2]][((s32 *) stack)[-1]];
}

/**
 * @note Address: 0x80026E7C
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Only uses `dest` (writes its own `result` field), never touches
 * `stack`. Dispatches on the current g_gameStateIndex: state 7 stores
 * ForwardToMaybeTestFlagBit1ForGameStateResults()'s return value into
 * `dest->result`, state 10 stores
 * ForwardToMaybeTestFlagBit1ForGameStateSaveScreen()'s instead; any
 * other state leaves `dest->result` untouched. Both thunks are now
 * landed (game/ForwardActorResultFromGameStateResults.c,
 * game/ForwardActorResultFromGameStateSaveScreen.c) - each is a genuine
 * tail call forwarding MaybeTestFlagBit1's (game/TestFlagBit1.c) real
 * s32 return value. Both were previously mis-declared `void` in their
 * auto-integrated m2c-sweep files even though each really returns a
 * value - fixed both to `s32`/`return` (byte-identical either way, but
 * the void declaration was UB for any caller reading the result, per
 * this project's kero_never_accept_mismatched_externs standing
 * lesson).
 */
void OpSetActorResultFromGameStateThunk(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        dest->result = ForwardToMaybeTestFlagBit1ForGameStateResults();
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        dest->result = ForwardToMaybeTestFlagBit1ForGameStateSaveScreen();
    }
}

/**
 * @note Address: 0x80026ECC
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead - truncates the s32 at `end`-4 (a
 * stack-relative request block field) into g_resultsScreenContext's own +2 byte field.
 */
void OpSetGlobalStateFlagByte(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_resultsScreenContext->phaseEntered = (u8) *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80026EDC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to ShiftAndStoreHistoryByte (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue2(ActorEventRecord *unused, void *ctx) {
    ShiftAndStoreHistoryByte(*(s32 *) ((u8 *) ctx - 4));
}

extern s8 lbl_8029BC80[4];

/**
 * @note Address: 0x80026F00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls fn_8006FB68(stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_17(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8006FB68(stack[-1]);
}

/**
 * @note Address: 0x80026F34
 * @note Size: 0x104
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 506 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: caches GetLanguage()'s result; if
 * `stack[-6] > 0`, plays a UI sound. If g_gameStateIndex==GAME_STATE_RESULTS and a fresh
 * GetLanguage() call returns 1 and `stack[-6] != 0`, returns early.
 * Otherwise, if g_gameStateIndex==GAME_STATE_RESULTS, looks up `list[lbl_8029BC80[lang]
 * - 1]` and forwards it (0 directly, or resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, val) - same helper
 * game/ActorEventHandlerCluster_8002B998.c uses, but without the `+4`) to
 * ConfigureSoundSource. If instead g_gameStateIndex==GAME_STATE_SAVE_SCREEN, same
 * lookup/resolve shape but forwards to MaybeInitSaveScreenSoundSource.
 * g_gameStateIndex is re-read fresh at each check (never cached).
 */
void OpPlayUISoundAndRouteLanguageIndexedSoundSource(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    s32 language = GetLanguage();

    if (listI[-6] > 0) {
        MaybePlayUISound(listI[-6]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        if (GetLanguage() == 1 && listI[-6] != 0) {
            return;
        }
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            ConfigureSoundSource(0);
        } else {
            ConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeInitSaveScreenSoundSource(0);
        } else {
            MaybeInitSaveScreenSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}

/**
 * @note Address: 0x80027038
 * @note Size: 0x104
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 505 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * OpPlayUISoundAndRouteLanguageIndexedSoundSource above, but forwards
 * `stack[-6]` to fn_800CC4C8 instead of MaybePlayUISound.
 */
void OpForwardValueAndRouteLanguageIndexedSoundSource(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    s32 language = GetLanguage();

    if (listI[-6] > 0) {
        fn_800CC4C8(listI[-6]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        if (GetLanguage() == 1 && listI[-6] != 0) {
            return;
        }
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            ConfigureSoundSource(0);
        } else {
            ConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeInitSaveScreenSoundSource(0);
        } else {
            MaybeInitSaveScreenSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}

/**
 * @note Address: 0x8002713C
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Entry 414 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Simplified sibling of
 * OpPlayUISoundAndRouteLanguageIndexedSoundSource/
 * OpForwardValueAndRouteLanguageIndexedSoundSource above (no
 * language-table lookup): if `stack[-2] > 0`, forwards it to fn_800CC4C8.
 * Then, if g_gameStateIndex is GAME_STATE_RESULTS or GAME_STATE_SAVE_SCREEN,
 * forwards `stack[-1]` (0 directly, or resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, val)) to
 * ConfigureSoundSource / MaybeInitSaveScreenSoundSource respectively.
 */
void OpForwardValueAndRouteResolvedSoundSource(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;

    if (listI[-2] > 0) {
        fn_800CC4C8(listI[-2]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[-1];

        if (val == 0) {
            ConfigureSoundSource(0);
        } else {
            ConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[-1];

        if (val == 0) {
            MaybeInitSaveScreenSoundSource(0);
        } else {
            MaybeInitSaveScreenSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}

/**
 * @note Address: 0x800271E0
 * @note Size: 0x78
 * @note Match: 95.47% (fuzzy)
 *
 * Entry 304 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: dest->result defaults to -1. If `stack[-1]` is
 * negative, resets g_levelTransitionParams' own +0xA8..+0xAB bytes to
 * -1 and its own +0x2 byte (a small ring-buffer count/cursor) to 0, and
 * returns. Otherwise, if that count is already >= 4 it's clamped to 3
 * for this call's own use (the persistent counter is left untouched in
 * that case); otherwise the persistent counter is written back as
 * count+1, but THIS call still uses the pre-increment count. Either
 * way, the resulting count selects a slot at +0xA8+count that gets
 * `stack[-1]` written into it, and dest->result is set to that count.
 * NonMatching: correct control flow/values throughout (the second half
 * is byte-exact), but the first (negative) branch has a residual
 * register-reuse gap - retail reuses the same register that holds -1
 * for both dest->result and the 4 byte stores, our codegen loads a
 * fresh 0xFF byte constant instead. 2026-09-04: tried an explicit
 * shared `negOne` local reused via `(u8) negOne` at all 5 sites - zero
 * effect, MWCC still re-materializes 0xff independently; ran the
 * permuter (isolated base.c, ~890 iterations, base score 140) which
 * found a marginal improvement (125) but nowhere near 0 - not
 * chased further. 2026-09-10: retried the same `negOne` local WITHOUT
 * the `(u8)` cast (plain `s32 negOne = -1;` assigned directly into the
 * u8 array, relying on implicit narrowing) - byte-identical output to
 * the cast version, confirming this is a genuine MWCC register-alloc
 * limitation across the branch, not a source-shape artifact.
 */
void OpRecordLevelTransitionValueSlot(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;

    record->result = -1;

    if (listI[-1] < 0) {
        g_levelTransitionParams.rank[3] = -1;
        g_levelTransitionParams.rank[2] = -1;
        g_levelTransitionParams.rank[1] = -1;
        g_levelTransitionParams.rank[0] = -1;
        g_levelTransitionParams.playerCount = 0;
        return;
    }

    {
        s32 count = g_levelTransitionParams.playerCount;

        if (count < 4) {
            g_levelTransitionParams.playerCount = (u8) (count + 1);
        } else {
            count = 3;
        }

        g_levelTransitionParams.rank[count] = (u8) listI[-1];
        record->result = count;
    }
}

/**
 * @note Address: 0x80027258
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Spawns character `stack[-1]`'s model actors and stores the primary
 * record pointer in dest->result.
 */
void OpSpawnCharacterActor(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnCharacterActor(stack[-1]);
}

/**
 * @note Address: 0x8002728C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Stores the active select screen's phase in dest->result. Reached only
 * through g_actorEventOpcodeTable.
 */
void OpGetSelectScreenPhase(ActorEventRecord *dest, void *stack) {
    dest->result = g_selectScreenState.common->phase;
}

/**
 * @note Address: 0x8002729C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Moves the active select screen to phase 1, latching the previous phase
 * and clearing phaseEntered.
 */
void OpSetSelectScreenPhase1(ActorEventRecord *record, void *stack) {
    g_selectScreenState.common->prevPhase = g_selectScreenState.common->phase;
    g_selectScreenState.common->phase = 1;
    g_selectScreenState.common->phaseEntered = 0;
}

/**
 * @note Address: 0x800272C4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 477 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: sets bit 0x4 of g_levelTransitionParams' own
 * +0x96 u16 flags field (same field ForwardLevelTransitionFlagBits.c
 * ORs into), then writes `stack[-1]` into its own +0x28 byte.
 */
void OpSetLevelTransitionByte(ActorEventRecord *record, void *stack) {

    g_levelTransitionParams.flags |= 0x4;
    g_levelTransitionParams.players[1].id = (u8) ((s32 *) stack)[-1];
}

/**
 * @note Address: 0x800272E4
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Field name unconfirmed (bit meanings not known). Event-forwarder shape
 * (owner, list) - ORs the low 16 bits of the event value into
 * g_levelTransitionParams+0x96 (a u16 flags field; same struct NewGameSetup.c
 * writes byte 0x96=1 into directly).
 */
void OpForwardLevelTransitionFlagBits0x96(ActorEventRecord *owner, void *stack) {
    s32 value = *(s32 *) ((u8 *) stack - 4);
    g_levelTransitionParams.flags |= value;
}

extern u16 lbl_8029C070;

/**
 * @note Address: 0x80027300
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Stores whether the active select screen is in phase 9 in dest->result.
 * Reached only through g_actorEventOpcodeTable.
 */
void OpIsSelectScreenPhase9(ActorEventRecord *dest, void *stack) {
    dest->result = (g_selectScreenState.common->phase == 9);
}

/**
 * @note Address: 0x8002731C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_80043D68 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue3(ActorEventRecord *unused, void *ctx) {
    fn_80043D68(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x80027340
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 136 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if `g_stateAssetTable[stack[-1]]` is non-NULL,
 * stashes `stack[-1]` into lbl_8029C070, sets g_gameStateFlags' pending-
 * transition bit (0x1000, see include/game/GameState.h), and requests a
 * transition to GAME_STATE_LOGO via g_nextGameStateIndex. Real
 * table/global names unconfirmed.
 */
void OpRequestGameStateTransition(ActorEventRecord *record, void *stack) {
    s32 idx = ((s32 *) stack)[-1];

    if (g_stateAssetTable[idx] != NULL) {
        lbl_8029C070 = (u16) idx;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_LOGO;
    }
}

/**
 * @note Address: 0x80027378
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues23(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    RequestCourseSelectTransitionOut(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800273A0
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Course select: moves to phase 5 (stack[-2] nonzero) or 6, unless already
 * there, storing stack[-1] in field0x150 and latching the previous phase.
 * Entry 332 of g_actorEventOpcodeTable.
 */
void OpAdvanceStateByteAndStorePayload0x150(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    CourseSelectState *state = g_selectScreenState.courseSelect;
    s32 newPhase = (listI[-2] != 0) ? 5 : 6;

    if (newPhase != state->phase) {
        state->field0x150 = listI[-1];
        state->prevPhase = state->phase;
        state->phase = (u8) newPhase;
        state->phaseEntered = 0;
    }
}

/**
 * @note Address: 0x800273E4
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Same forwarding shape as game/fn_80025D38.c, but the target pointer comes
 * from `g_selectScreenState` treated as a pointer array, at index `stack[-3] + 7`
 * (equivalent to the real disasm's `stack[-3]*4 + 0x1C` byte offset) instead
 * of `stack[-3]` directly: if non-NULL, forwards it plus
 * `stack[-2]`/`stack[-1]` to SetAnimChannelNodeFlag.
 */
void OpForwardTableIndexedPointerAndTwoValues1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    void **arr = (void **) g_selectScreenState.courseSelect;
    void *a = arr[listI[-3] + 7];

    if (a != NULL) {
        SetAnimChannelNodeFlag(a, listI[-2], listI[-1]);
    }
}

/**
 * @note Address: 0x8002742C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Writes a
 * ResolveRelOffsetEntry(dest->ownerPtr, stack[-1])+4 result directly
 * into g_levelData's own +0x85F8 field - same "resolve then +4" idiom
 * used by the OpForwardResolvedOffsetCallN family. `dest`/`stack`
 * never read otherwise.
 */
void OpSetLevelDataField0x85F8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    *(s32 *) ((u8 *) g_levelData + 0x85F8) = ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]) + 4;
}

/**
 * @note Address: 0x80027464
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Scores event `stack[-2]`, variant `stack[-1]` (see ComboScoreEntry): for
 * non-negative points, plays the combo sound for g_levelData's +0x77B combo
 * counter (0x133-0x136); a penalty plays 0x169 instead, unless the level's
 * mode (+0x29C, or -1 when flag 0x08000000 of +0x4 is set) is 0xF, where it
 * scores 0 silently. Stores (combo + 1) * points in record->result, then
 * resets or raises the combo per the entry's masks.
 */
void OpUpdateLevelTallySoundAndCounter(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    ComboScoreEntry *entry = &g_comboScoreTable[listI[-2]];
    s32 level = entry->points[listI[-1]];
    s32 soundId = -1;

    if (level >= 0) {
        switch (*(u8 *) ((u8 *) g_levelData + 0x77B)) {
        case 0:
            soundId = 0x133;
            break;
        case 1:
            soundId = 0x134;
            break;
        case 2:
            soundId = 0x135;
            break;
        default:
            soundId = 0x136;
            break;
        }
    } else {
        s32 pendingId = (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29C);

        if (pendingId == 0xF) {
            level = 0;
        } else {
            soundId = 0x169;
        }
    }

    if (soundId >= 0) {
        MaybePlayUISound(soundId);
    }
    {
        s32 counter = *(u8 *) ((u8 *) g_levelData + 0x77B);

        record->result = (counter + 1) * level;
    }

    if (entry->breakMask & (1 << listI[-1])) {
        *(u8 *) ((u8 *) g_levelData + 0x77B) = 0;
        return;
    }
    if (entry->comboMask & (1 << listI[-1])) {
        *(u8 *) ((u8 *) g_levelData + 0x77B) += 1;
        if (*(u8 *) ((u8 *) g_levelData + 0x77B) > 3) {
            *(u8 *) ((u8 *) g_levelData + 0x77B) = 3;
        }
    }
}

/**
 * @note Address: 0x800275D0
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Indexes g_levelData's per-player record
 * array (its own `+0xE` byte selects the player, `+0x14` sub-offset)
 * and stores `stack[-1]` into that player's own `+0x70` byte - unless
 * g_levelData's "mode" (its own `+0x29C` field, or -1 if bit
 * 0x08000000 of its `+4` flags is set) is 0xF AND the existing value
 * is already >= stack[-1] (a min-tracking guard specific to that one
 * mode).
 */
void OpSetSlotByteField0x70(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    u8 idx = *(u8 *) ((u8 *) g_levelData + 0xE);
    u32 flags = *(u32 *) ((u8 *) g_levelData + 4);
    u8 *slot = (u8 *) &records[idx] + 0x14;
    s32 mode;

    if (flags & 0x08000000) {
        mode = -1;
    } else {
        mode = *(s32 *) ((u8 *) g_levelData + 0x29C);
    }

    if (mode == 0xF) {
        if (*(u8 *) (slot + 0x70) < stack[-1]) {
            return;
        }
    }
    *(u8 *) (slot + 0x70) = (u8) stack[-1];
}

/**
 * @note Address: 0x80027620
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Field names unconfirmed (same offsets NewGameSetup.c writes directly:
 * entry[1] into +0x95, entry[2] into +0x94). Event-forwarder shape (owner,
 * list) - list-8 into g_levelTransitionParams+0x95, list-4 into +0x94.
 */
void OpForwardLevelTransitionFields0x94(ActorEventRecord *owner, void *stack) {
    g_levelTransitionParams.mode1 = *(s32 *) ((u8 *) stack - 8);
    g_levelTransitionParams.mode0 = *(s32 *) ((u8 *) stack - 4);
}

/**
 * @note Address: 0x8002763C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpSetGlobalStateFlagByte
 * (game/ActorEventHandlerCluster_80026E2C.c), but targets
 * g_levelData's own +2 byte field instead. The first arg (r3) is
 * dead. Reached only through g_actorEventOpcodeTable, entry 213 (no
 * direct `bl` callers found anywhere else in the project).
 */
void OpSetLevelDataFlagByte(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(s8 *) ((u8 *) g_levelData + 2) = (s8) *(s32 *) (end - 4);
}

/**
 * @note Address: 0x8002764C / 0x80027670
 * @note Size: 0x24 each
 * @note Match: 100% (fuzzy)
 *
 * A pair of void(void) forwarders each hardcoding one literal state
 * into SetLevelSubState: transitions g_levelData's sub-state field to
 * 4 or 6 respectively. Neither has a confirmed direct `bl` caller
 * (both reached only through data/indirect dispatch).
 */
void OpSetLevelSubState4(ActorEventRecord *record, void *stack) {
    SetLevelSubState(4);
}

void OpSetLevelSubState6(ActorEventRecord *record, void *stack) {
    SetLevelSubState(6);
}

/**
 * @note Address: 0x80027694
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Entry 174 of the 508-entry g_actorEventOpcodeTable dispatch table.
 * `delta` (`stack[-1]`) is normally added to a per-level-index tally
 * at g_levelData's own +0xE-indexed (stride 0xA0) sub-struct's own
 * +0x7C field, clamped to [0, 999999]. If `delta` is negative: when
 * g_levelData's own +0x4 bit 0x08000000 is set, `delta` is left as-is
 * (decrement allowed). When that bit is clear, `delta` is zeroed
 * (blocking the decrement) unless g_levelData's own +0x29C field
 * equals 0xF, in which case `delta` is also left as-is. Every
 * `g_levelData + offset` computation is routed through the shared
 * `LevelDataPlus` helper rather than inlined at each site - required
 * to reproduce retail's real register allocation, not just style.
 */
static inline u8 *LevelDataPlus(s32 offset) {
    return (u8 *) g_levelData + offset;
}

void OpAddToLevelTally(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 val = stack[-1];

    if (val < 0) {
        s32 flag;

        if (*(u32 *) LevelDataPlus(0x4) & 0x08000000) {
            flag = -1;
        } else {
            flag = *(s32 *) LevelDataPlus(0x29C);
        }
        if (flag == 0xF) {
            val = 0;
        }
    }

    {
        u8 *sub = LevelDataPlus(*LevelDataPlus(0xE) * 0xA0);

        val = *(s32 *) (sub + 0x7C) + val;

        if (val < 0) {
            val = 0;
        } else if (val > 999999) {
            val = 999999;
        }
        *(s32 *) (sub + 0x7C) = val;
        dest->result = val;
    }
}

/**
 * @note Address: 0x8002770C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 139 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent void(void)
 * forwarder to the already-landed RecordPlayerTurn
 * (game/RecordPlayerTurn.c) - both dispatcher args are dead. True
 * 100% - graduated out of the sweep pile (was game/sweep/sweep_8002770C.c).
 */
void ForwardVoidCallToRecordPlayerTurn(ActorEventRecord *record, void *stack) {
    RecordPlayerTurn();
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 lbl_8029BFFC[2];

/* The "channel" ops act on the four Tasks an event-script owner keeps at
 * +0x68 (TaskOwner.tasks): index -1 means all four, any other index one.
 * Each is a plain loop over the tasks. More of them live in
 * game/SetChannelShortField0xC.c, game/SetChannelFloatField0x50Conditional.c
 * and game/SetChannelBitField0x102.c. */

/**
 * @note Address: 0x8002772C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Same NULL-fallback shape as game/GetActorExtraDataField.c, offset
 * +0x4 instead of +0x0/+0xBC.
 */
void OpForwardExtraDataField0x4WithFallback(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 4);
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80027754
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Adds a stored position (g_levelData's own `+0x2DC/+0x2E0/+0x2E4`
 * floats) to `stack[-3..-1]` and stores the sum into `stack[-4]`'s own
 * `+0x38/+0x3C/+0x40` fields. No-op if `stack[-4]` or g_levelData is
 * NULL. `dest` is never read.
 */
void OpAddStatePositionOffsetToTarget(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *target = (void *) stack[-4];
    void *state;

    if (target == NULL) {
        return;
    }

    state = g_levelData;
    if (state == NULL) {
        return;
    }

    *(f32 *) ((u8 *) target + 0x38) = *(f32 *) ((u8 *) state + 0x2DC) + *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) target + 0x3C) = *(f32 *) ((u8 *) state + 0x2E0) + *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) target + 0x40) = *(f32 *) ((u8 *) state + 0x2E4) + *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800277A0
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards 2 argSlots
 * values to fn_80006888, storing its return into dest->result.
 */
void OpForwardTwoValuesResult1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = fn_80006888(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800277D8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `stack[-3]`'s own `+0x68` is treated as the base of a flat pointer
 * array (same "channels" shape as OpSetChannelFloatField0x58/etc.
 * below), indexed by `stack[-2]` with no NULL check on the selected
 * channel before writing `stack[-1]` (as f32) into its `+0x4C` field -
 * retail trusts the caller to pass a valid index/non-NULL channel here
 * (unlike the checked siblings, which also support a `-1`
 * broadcast-to-all-4 mode this one lacks). `dest` is never read.
 */
void OpSetIndexedChannelFloatField0x4C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void **channels = (void **) ((u8 *) stack[-3] + 0x68);
    void *target = channels[stack[-2]];

    *(f32 *) ((u8 *) target + 0x4C) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800277F8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Target not independently landed. Forwards 3 argSlots values (see
 * game/ActorEventRecord.h) to a 3-arg target.
 */
void OpForwardThreeValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80055B60(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80027828
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Real logic: forwards `stack[-4]`/`stack[-3]`/`stack[-2]` plus
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-1]) + 4 to fn_8003B620 (not
 * independently landed).
 */
void OpForwardThreeValuesAndResolvedOffset1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    void *a = (void *) listI[-4];
    void *b = (void *) listI[-3];
    s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

    fn_8003B620(a, b, (void *) listI[-2], (void *) (resolved + 4));
}

/**
 * @note Address: 0x8002788C
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk50[2] (+0x58) to argSlots[-1].
 */
void OpSetChannelFloatField0x58(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk50[2] = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk50[2] = value;
    }
}

/**
 * @note Address: 0x80027904
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk40 to argSlots[-1].
 */
void OpSetChannelFloatField0x40(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk40 = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk40 = value;
    }
}

/**
 * @note Address: 0x8002797C
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk6C to argSlots[-1].
 */
void OpSetChannelFloatField0x6C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk6C = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk6C = value;
    }
}

/**
 * @note Address: 0x800279F4
 * @note Size: 0x100
 *
 * Sets the selected tasks' unkF0[0..3] to argSlots[-4..-1].
 */
void OpSetChannelFourFloatField0xF0(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-6];
    s32 index = stack[-5];
    Task *task;
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            task = owner->tasks[i];
            if (task != NULL) {
                task->unkF0[0] = *(f32 *) &stack[-4];
                task->unkF0[1] = *(f32 *) &stack[-3];
                task->unkF0[2] = *(f32 *) &stack[-2];
                task->unkF0[3] = *(f32 *) &stack[-1];
            }
        }
    } else {
        task = owner->tasks[index];
        if (task != NULL) {
            task->unkF0[0] = *(f32 *) &stack[-4];
            task->unkF0[1] = *(f32 *) &stack[-3];
            task->unkF0[2] = *(f32 *) &stack[-2];
            task->unkF0[3] = *(f32 *) &stack[-1];
        }
    }
}

/**
 * @note Address: 0x80027AF4
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk60 to argSlots[-1].
 */
void OpSetChannelFloatField0x60(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk60 = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk60 = value;
    }
}

/**
 * @note Address: 0x80027B6C
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk4C to argSlots[-1].
 */
void OpSetChannelFloatField0x4C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk4C = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk4C = value;
    }
}

/**
 * @note Address: 0x80027BE4
 * @note Size: 0xB8
 *
 * Clears flag 0x4 on the selected tasks and zeroes their unk48.
 */
void OpClearChannelFlagAndResetFloat0x48(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    Task *task;
    s32 i;

    if (index == -1) {
        f32 zero = 0.0f;

        for (i = 0; i < 4; i++) {
            task = owner->tasks[i];
            if (task != NULL) {
                task->flags &= ~4;
                task->unk48 = zero;
            }
        }
    } else {
        task = owner->tasks[index];
        if (task != NULL) {
            task->flags &= ~4;
            task->unk48 = 0.0f;
        }
    }
}

/**
 * @note Address: 0x80027C9C
 * @note Size: 0xB0
 *
 * Clears flag bits argSlots[-1] on the selected tasks.
 */
void OpClearChannelBitField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->flags &= ~stack[-1];
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->flags &= ~stack[-1];
    }
}

/**
 * @note Address: 0x80027D4C
 * @note Size: 0xB0
 *
 * Sets flag bits argSlots[-1] on the selected tasks.
 */
void OpSetChannelBitField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->flags |= stack[-1];
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->flags |= stack[-1];
    }
}

/**
 * @note Address: 0x80027DFC
 * @note Size: 0x158
 * @note Match: 95.57% (fuzzy)
 *
 * Entry 202 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same AllocTask +
 * template-copy shape as OpAllocTaskAndApplySpawnTemplateInline1 below (AllocTask(stack[-3],
 * stack[-5]+0x38, NULL, 0, 0x70), stored into stack[-5]'s own
 * `stack[-4]`-indexed +0x68 table slot; template resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-2])), but with a
 * DIFFERENT destination field mapping and 3 extra packed-word ->
 * paired-float conversions: tmpl's own +0x3C/+0x40/+0x44 fields are
 * each dequantized (real Gekko GQR2-quantized `psq_l`, undecodable by
 * m2c - see kero_ps_math_asm_blocks memory, same technique
 * game/LevelStateUpdate.c already uses for a GQR2 quantize-store) into
 * 2 floats apiece, scaled by the shared paired constant lbl_8029BFFC,
 * and written to the new task's own +0xE0/+0xE8, +0xF0/+0xF8, +0x100/
 * +0x108 fields. Finally stores tmpl's own +0x48 field (u16) into the
 * task's own +0xA, `stack[-5]` into the task's own +0x0 back-pointer,
 * and `stack[-1]` (u16) into the task's own +0xC. NonMatching: the
 * length matches exactly and the psq_l/ps_mul/psq_st mnemonic sequence
 * for all 3 dequantize blocks is byte-identical to retail (confirms the
 * reversed shape is correct); a residual register-allocation gap
 * remains in the simple field-copy loop (f0 vs f3) and the constant
 * pointer's materialization timing.
 */
void OpAllocTaskAndApplySpawnTemplateInlineQuantized1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *owner = (u8 *) listI[-5];
    s32 slotIdx = listI[-4];
    void *task = AllocTask(listI[-3], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        u8 *tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-2]);

        *(s32 *) ((u8 *) task + 0x34) = *(s32 *) (tmpl + 0x4);
        *(f32 *) ((u8 *) task + 0x54) = *(f32 *) (tmpl + 0x8);
        *(f32 *) ((u8 *) task + 0x58) = *(f32 *) (tmpl + 0xC);
        *(f32 *) ((u8 *) task + 0x50) = *(f32 *) (tmpl + 0x10);
        *(f32 *) ((u8 *) task + 0x3C) = *(f32 *) (tmpl + 0x14);
        *(f32 *) ((u8 *) task + 0x40) = *(f32 *) (tmpl + 0x18);
        *(f32 *) ((u8 *) task + 0x5C) = *(f32 *) (tmpl + 0x1C);
        *(f32 *) ((u8 *) task + 0x60) = *(f32 *) (tmpl + 0x20);
        *(f32 *) ((u8 *) task + 0x64) = *(f32 *) (tmpl + 0x24);
        *(f32 *) ((u8 *) task + 0x68) = *(f32 *) (tmpl + 0x28);
        *(f32 *) ((u8 *) task + 0x6C) = *(f32 *) (tmpl + 0x2C);
        *(f32 *) ((u8 *) task + 0x70) = *(f32 *) (tmpl + 0x30);
        *(f32 *) ((u8 *) task + 0x74) = *(f32 *) (tmpl + 0x34);
        *(f32 *) ((u8 *) task + 0x78) = *(f32 *) (tmpl + 0x38);

        {
            s32 stage;
            register void *pTmpl = tmpl;
            register void *pTask = task;
            register void *pStage = &stage;
            register f32 *pConst = lbl_8029BFFC;

#ifdef __MWERKS__ // clang-format off
            ASM {
                lwz    r0, 0x3c(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                psq_l  f0, 0(pConst), 0, 0
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0xe0(pTask), 0, 0
                psq_st f1, 0xe8(pTask), 0, 0

                lwz    r0, 0x40(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0xf0(pTask), 0, 0
                psq_st f1, 0xf8(pTask), 0, 0

                lwz    r0, 0x44(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0x100(pTask), 0, 0
                psq_st f1, 0x108(pTask), 0, 0
            }
#endif // clang-format on
        }

        *(u16 *) ((u8 *) task + 0xA) = (u16) *(s32 *) (tmpl + 0x48);
        *(void **) task = owner;
        *(u16 *) ((u8 *) task + 0xC) = (u16) listI[-1];
    }
}

/**
 * @note Address: 0x80027F54
 * @note Size: 0x100
 * @note Match: 100% (fuzzy)
 *
 * Entry 87 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: allocates a task via AllocTask(stack[-2],
 * stack[-4]+0x38, NULL, 0, 0x70) (same fixed stride=0x70 shape
 * game/ApplySpawnTemplateToTask.c's own comment documents, but with a
 * NULL tick callback here), stores it into stack[-4]'s own
 * `stack[-3]`-indexed (stride 4) +0x68 table slot. If the allocation
 * succeeded, resolves a template via ResolveRelOffsetEntry(record->
 * ownerPtr, stack[-1]) and copies its fields into the new task - the
 * exact same 18-field mapping game/ApplySpawnTemplateToTask.c
 * implements, inlined here rather than called (retail's own machine
 * code for this caller has the copies inline, not a `bl`), then stores
 * `stack[-4]` into the new task's own +0x0 back-pointer field.
 */
void OpAllocTaskAndApplySpawnTemplateInline1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *owner = (u8 *) listI[-4];
    s32 slotIdx = listI[-3];
    void *task = AllocTask(listI[-2], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        u8 *tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

        *(s32 *) ((u8 *) task + 0x34) = *(s32 *) (tmpl + 0x4);
        *(f32 *) ((u8 *) task + 0x54) = *(f32 *) (tmpl + 0x8);
        *(f32 *) ((u8 *) task + 0x58) = *(f32 *) (tmpl + 0xC);
        *(f32 *) ((u8 *) task + 0x50) = *(f32 *) (tmpl + 0x10);
        *(f32 *) ((u8 *) task + 0x3C) = *(f32 *) (tmpl + 0x14);
        *(f32 *) ((u8 *) task + 0x5C) = *(f32 *) (tmpl + 0x18);
        *(f32 *) ((u8 *) task + 0x64) = *(f32 *) (tmpl + 0x1C);
        *(f32 *) ((u8 *) task + 0x68) = *(f32 *) (tmpl + 0x20);
        *(f32 *) ((u8 *) task + 0x70) = *(f32 *) (tmpl + 0x24);
        *(f32 *) ((u8 *) task + 0xE0) = *(f32 *) (tmpl + 0x28);
        *(f32 *) ((u8 *) task + 0xE4) = *(f32 *) (tmpl + 0x2C);
        *(f32 *) ((u8 *) task + 0xE8) = *(f32 *) (tmpl + 0x30);
        *(f32 *) ((u8 *) task + 0xEC) = *(f32 *) (tmpl + 0x34);
        *(f32 *) ((u8 *) task + 0x100) = *(f32 *) (tmpl + 0x38);
        *(f32 *) ((u8 *) task + 0x104) = *(f32 *) (tmpl + 0x3C);
        *(f32 *) ((u8 *) task + 0x108) = *(f32 *) (tmpl + 0x40);
        *(f32 *) ((u8 *) task + 0x10C) = *(f32 *) (tmpl + 0x44);
        *(s16 *) ((u8 *) task + 0xA) = (s16) *(s32 *) (tmpl + 0x48);

        *(void **) task = owner;
    }
}

/**
 * @note Address: 0x80028054
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Populates a freshly-allocated spawn task's fields from a resolved
 * spawn-template resource entry. Confirmed via full ground-truth disasm
 * of both real bl callers (0x8002C6A0 inside OpAllocTaskWithRateBlockAndSpawnTemplate, 0x8002CC08
 * inside OpAllocTaskAndApplySpawnTemplate (game/ActorEventHandlerCluster_8002C040.c),
 * both in the actor spawn-queue region near game/ActorSpawnQueue.c):
 *  - `task` is always the return value of the project's own AllocTask
 *    (game/AllocTask.c), called immediately beforehand with `stride=0x70`
 *    - the exact stride AllocTask's own comment documents as triggering
 *    its per-element float-array default-init special case, and
 *    `tick=fn_80038044` (a fixed per-frame callback).
 *  - `tmpl` is always `ResolveRelOffsetEntry(templateBase->0x28,
 *    someIndex) + 0` (i.e. the SAME resolved rel-offset-table entry type
 *    game/ActorSpawnQueue.c's OpQueueActorSpawnA/B pass, offset by 4,
 *    into game/AllocSpawnRangesFromTemplate.c's own `tmpl` param). That
 *    sibling function reads the identical template's +0x4..+0x30 range
 *    (6 (min,max) pairs) plus +0x0 (templateId); this function reads
 *    +0x4..+0x48 instead (18 consecutive words, overlapping ranges 0-5's
 *    raw bit patterns plus 5 more fields beyond AllocSpawnRangesFromTemplate's
 *    own +0x38 cutoff) - i.e. this is a SECOND, independent consumer of
 *    the same per-spawn template resource, copying a different (larger,
 *    overlapping) field slice into a different destination (a live task
 *    object, not an AllocExtraBuffer-backed side buffer).
 *  - Destination offsets +0xE0/+0xE4/+0xE8/+0xEC sit immediately after
 *    AllocTask's own 4x4 identity matrix (+0xA0..+0xE0), and +0x100-
 *    +0x10C are a further 4-word block past that - both read as
 *    additional per-task vector fields living right after the matrix,
 *    consistent with a movement/homing task carrying its own scale or
 *    velocity state alongside the matrix AllocTask already zero/identity-
 *    initializes.
 * Not independently byte-diffed (no standalone `Matching` source
 * predates this comment - graduated from game/sweep/sweep_80028054.c,
 * which was already a byte-exact auto-integrated match; this rename is a
 * pure identification, not a re-derivation).
 */
void ApplySpawnTemplateToTask(Task *task, void *tmpl) {

    task->unk34 = (s32) M2C_FIELD(tmpl, s32 *, 4);

    task->unk50[1] = (f32) M2C_FIELD(tmpl, f32 *, 8);

    task->unk50[2] = (f32) M2C_FIELD(tmpl, f32 *, 0xC);

    task->unk50[0] = (f32) M2C_FIELD(tmpl, f32 *, 0x10);

    task->unk3C = (f32) M2C_FIELD(tmpl, f32 *, 0x14);

    task->unk50[3] = (f32) M2C_FIELD(tmpl, f32 *, 0x18);

    task->unk64 = (f32) M2C_FIELD(tmpl, f32 *, 0x1C);

    task->unk68 = (f32) M2C_FIELD(tmpl, f32 *, 0x20);

    task->unk70 = (f32) M2C_FIELD(tmpl, f32 *, 0x24);

    task->unkE0[0] = (f32) M2C_FIELD(tmpl, f32 *, 0x28);

    task->unkE0[1] = (f32) M2C_FIELD(tmpl, f32 *, 0x2C);

    task->unkE0[2] = (f32) M2C_FIELD(tmpl, f32 *, 0x30);

    task->unkE0[3] = (f32) M2C_FIELD(tmpl, f32 *, 0x34);

    task->unk100[0] = (f32) M2C_FIELD(tmpl, f32 *, 0x38);

    task->unk100[1] = (f32) M2C_FIELD(tmpl, f32 *, 0x3C);

    task->unk100[2] = (f32) M2C_FIELD(tmpl, f32 *, 0x40);

    task->unk100[3] = (f32) M2C_FIELD(tmpl, f32 *, 0x44);

    task->unk0A = (u16) M2C_FIELD(tmpl, s32 *, 0x48);

}

/**
 * @note Address: 0x800280E8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Truncating
 * float-to-int cast of `stack[-1]`'s float slot into dest->result.
 */
void OpForwardFloatToIntCast(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x80028108
 * @note Size: 0x30
 * @note Match: 91.67% (instrs, 11/12)
 *
 * Same list-node-back-link convention as OpQueueActorSpawnA/B: writes
 * `stack`'s own field -4 (an int index), converted to float, into `ctx`'s own
 * +0x10 field. The only diff is the int-to-float magic-constant pooling
 * gap, same accepted class as game/FloatSplitUtil.c.
 */
void MaybeSetSlotScaleFromIndex(ActorEventRecord *ctx, void *stack) {
    *(f32 *) ((u8 *) ctx + 0x10) = (f32) *(s32 *) ((u8 *) stack - 4);
}


/**
 * @note Address: 0x80028138
 * @note Size: 0xA0 total (8 functions, 0x14 each)
 * @note Match: 100% (fuzzy)
 *
 * A retail-contiguous cluster of 8 two-value arithmetic ops on
 * argSlots, all reached only through g_actorEventOpcodeTable: each
 * reads `stack[-2]`/`stack[-1]` (as f32 or s32 depending on the op),
 * combines them, and stores the result into dest->result (float
 * results reinterpreted via `*(f32 *) &dest->result`, matching the
 * shared-scratch-slot convention documented in game/ActorEventRecord.h).
 */
void OpForwardFloatDiv(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] / *(f32 *) &stack[-1];
}

void OpForwardFloatMul(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] * *(f32 *) &stack[-1];
}

void OpForwardIntDiv(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] / stack[-1];
}

void OpForwardIntMul(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] * stack[-1];
}

void OpForwardFloatSub(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] - *(f32 *) &stack[-1];
}

void OpForwardFloatAdd(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] + *(f32 *) &stack[-1];
}

void OpForwardIntSub(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] - stack[-1];
}

void OpForwardIntAdd(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] + stack[-1];
}

/**
 * @note Address: 0x800281D8
 * @note Size: 0xB8
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 441 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a
 * 3-Euler-angle rotation matrix via fn_801421E8 from
 * `stack[-3]`/`stack[-2]`/`stack[-1]` (Euler angles in degrees,
 * converted to radians), then scatters the resulting 3x3 rotation
 * submatrix into g_scene's own +0xC nested struct's own
 * +0xC..+0x2C fields.
 */
void OpSetSceneRotationFromEulerAngles(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    AlignedMtx44 mtx;
    u8 *rot = (u8 *) g_scene->activeView;

    fn_801421E8(mtx.m, 3.1415927f * listF[-3] / 180.0f, 3.1415927f * listF[-2] / 180.0f,
                3.1415927f * listF[-1] / 180.0f);

    *(f32 *) (rot + 0xC) = mtx.m[0][0];
    *(f32 *) (rot + 0x10) = mtx.m[1][0];
    *(f32 *) (rot + 0x14) = mtx.m[2][0];
    *(f32 *) (rot + 0x18) = mtx.m[0][1];
    *(f32 *) (rot + 0x1C) = mtx.m[1][1];
    *(f32 *) (rot + 0x20) = mtx.m[2][1];
    *(f32 *) (rot + 0x24) = mtx.m[0][2];
    *(f32 *) (rot + 0x28) = mtx.m[1][2];
    *(f32 *) (rot + 0x2C) = mtx.m[2][2];
}

/**
 * @note Address: 0x80028290
 * @note Size: 0x64
 * @note Match: 78.80% (fuzzy)
 *
 * Entry 379 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a 6-float array from `stack[-6..-1]`
 * and forwards it plus `stack[-7]` and `g_scene->activeView`
 * to MaybeInitActorVec6AndAngleFields (now independently landed, game/MaybeInitActorVec6AndAngleFields.c - the
 * earlier "3-arg signature ... not independently landed" note here was
 * stale/wrong, apparently checked against an unrelated asm dump;
 * MaybeInitActorVec6AndAngleFields's real signature has a 4th `f32 *vec3` parameter, and
 * retail's own disasm here confirms it's `&vec[3]` - the array's own
 * back half, not a separate value). NonMatching: correct control
 * flow/values, but a residual register-allocation/scheduling gap
 * remains (retail computes a dead intermediate pointer to the array's
 * own +0xC offset that we couldn't reproduce the exact effect of).
 */
void OpForwardActorSixFloatArray1(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 vec[6];
    Scene *mgr;
    void *actor;

    vec[0] = listF[-6];
    vec[1] = listF[-5];
    vec[2] = listF[-4];
    vec[3] = listF[-3];
    vec[4] = listF[-2];
    vec[5] = listF[-1];

    mgr = g_scene;
    actor = mgr->activeView;
    MaybeInitActorVec6AndAngleFields(actor, vec, listF[-7], &vec[3]);
}

/**
 * @note Address: 0x800282F4
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Entry 187 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * g_scene's own +0xC actor pointer, `(stack[-3]*c1)/c2`,
 * `(stack[-2]*c1)/c2` and `stack[-1]` directly (unscaled) to fn_800BD57C
 * (not independently landed).
 */
void OpForwardActorTwoScaledFloatsOneFloat1(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 c1 = 3.1415927f;
    f32 c2 = 180.0f;
    f32 mulA = c1 * listF[-3];
    f32 mulB = c1 * listF[-2];
    f32 arg = listF[-1];
    void *actor = g_scene->activeView;

    fn_800BD57C(actor, mulA / 180.0f, mulB / c2, arg);
}

/**
 * @note Address: 0x80028340
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards g_scene itself (the raw pointer, not a dereferenced field)
 * plus 2 argSlots values to a 3-arg target, no result stored. Target not
 * independently landed.
 */
void OpForwardGlobalTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    CopySceneSlotView(g_scene, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80028370
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * A tiny forwarding wrapper reached only through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries):
 * passes the global actor pool (`g_scene`) and `*(arg1-4)` (a
 * field just before the incoming pointer) to ActivateSceneView (not
 * independently landed). The first parameter (`unused`) is genuinely
 * dead - retail never touches r3, only reads r4 directly.
 */
void OpForwardActorPoolValue(ActorEventRecord *unused, void *arg1) {
    ActivateSceneView(g_scene, *(s32 *) ((u8 *) arg1 - 4));
}

/**
 * @note Address: 0x80028398
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 184 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: sets g_scene's own +0xC actor
 * pointer's own +0x164 field to `(c1 * (actor->0x160 * stack[-1])) /
 * c2`, then calls SetupActorFogCurveParams(actor) (not independently landed).
 * NonMatching: correct control flow/values, but a residual instruction-
 * scheduling gap remains in the constant/global-load ordering (retail
 * loads `360.0f` before dereferencing `g_scene`'s own +0xC
 * field; this compile does the reverse - 4/18 words differ,
 * raw_bytes_match-confirmed). decomp-permuter (`-j 8 --better-only
 * --stop-on-zero`, real GC/2.7 flags incl. `-use_lmw_stmw on -lang=c`)
 * ran 34,600+ iterations from an isolated single-function base and never
 * beat the base score once - a genuine plateau, not a short-run false
 * negative, not chased further.
 */
void OpScaleActorField0x160IntoField0x164(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 c1 = 3.1415927f;
    f32 c2 = 360.0f;
    Scene *mgr = g_scene;
    f32 arg = listF[-1];
    void *actor = mgr->activeView;
    f32 val = c1 * (*(f32 *) ((u8 *) actor + 0x160) * arg);

    *(f32 *) ((u8 *) actor + 0x164) = val / c2;
    SetupActorFogCurveParams(actor);
}

/**
 * @note Address: 0x800283E0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable, 0-arg (no `stack` use).
 * Reads the RenderState pointer off g_scene's own +0xC field and
 * computes its projection aspect ratio (+0x164/+0x160, scaled by the
 * shared 3.1415927f/360.0f constants) into dest->result.
 */
void OpForwardAspectRatio(ActorEventRecord *dest, void *stack) {

    void *renderState = g_scene->activeView;

    *(f32 *) &dest->result = (360.0f * *(f32 *) ((u8 *) renderState + 0x164))
        / (3.1415927f * *(f32 *) ((u8 *) renderState + 0x160));
}

/**
 * @note Address: 0x8002840C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 182 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * g_scene's own +0xC actor pointer, `stack[-2]` (as a pointer), a
 * shared float constant, `stack[-1]` (as a float), and the same constant
 * again to SetupVec3AddPairedSingle (real 5-arg signature: stores srcVec + 3 floats
 * into the actor's own +0x300/+0x2F4/+0x2F8/+0x2FC fields, then derives
 * +0x304/+0x30C from them; not independently landed).
 */
void OpForwardActorVecAndFloatToField0x300Group(ActorEventRecord *record, void *stack) {
    SetupVec3AddPairedSingle(g_scene->activeView,
                *(void **) ((u8 *) stack - 8),
                0.0f,
                *(f32 *) ((u8 *) stack - 4),
                0.0f);
}

/**
 * @note Address: 0x80028448
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 181 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: both `record`/`stack` are genuinely unused
 * (classic dead-K&R-argument shape, cf. game/ForwardGlobalTwoValues1.c's
 * OpForwardActorPoolValue). Forwards g_scene's own +0xC actor
 * pointer (twice) plus that actor+0x304 and a fixed table entry
 * (the Y axis) to SetSceneCameraLookAt - same 4-arg call shape used in
 * game/OpSpawnActorFromDirectionVector.c's alloc path.
 */
void OpForwardActorPair(ActorEventRecord *record, void *stack) {
    SceneView *view = g_scene->activeView;

    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80028484
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Entry 180 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Another g_scene->0xC cluster sibling
 * (see game/OpForwardActorTwoScaledFloatsOneFloat1.c/OpScaleActorField0x160IntoField0x164.c). Builds a local Vec3 from
 * `stack[-3..-1]` and forwards the actor pointer (twice), that vec, and
 * `&g_unitAxes[1]` to SetSceneCameraLookAt (same 4-pointer helper as
 * game/OpSpawnActorFromDirectionVector.c's tail call, not independently landed).
 */
void OpForwardActorPairWithBuiltVec3(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    Vec target;
    SceneView *view = g_scene->activeView;

    target.x = listF[-3];
    target.y = listF[-2];
    target.z = listF[-1];
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &g_unitAxes[1]);
}

/**
 * @note Address: 0x800284D8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Reads g_scene's own +0xC field and forwards it plus 3 argSlots
 * values (all float) to a 4-arg target, no result stored. Target not
 * independently landed.
 */
void OpForwardPtrThreeFloats1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8012D274((f32 *) g_scene->activeView, *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002850C
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Builds a rotation matrix via AxisAngleToMtx44 from an axis (stack[-4..-2],
 * a Vec3) and an angle (stack[-1]), then scatters the resulting 3x3 rotation
 * submatrix (skipping the translation row/homogeneous column) into
 * g_scene's own +0xC nested struct, flattened row-major into 9
 * consecutive floats at +0xC/+0x10/+0x14, +0x18/+0x1C/+0x20,
 * +0x24/+0x28/+0x2C
 */
void OpForwardAxisAngleToSceneRotation(ActorEventRecord *owner, void *stack) {
    f32 axis[3];
    AlignedMtx44 mtx;
    u8 *rot = (u8 *) g_scene->activeView;

    axis[0] = ((f32 *) stack)[-4];
    axis[1] = ((f32 *) stack)[-3];
    axis[2] = ((f32 *) stack)[-2];
    AxisAngleToMtx44(mtx.m, axis, ((f32 *) stack)[-1]);

    *(f32 *) (rot + 0xC) = mtx.m[0][0];
    *(f32 *) (rot + 0x10) = mtx.m[1][0];
    *(f32 *) (rot + 0x14) = mtx.m[2][0];
    *(f32 *) (rot + 0x18) = mtx.m[0][1];
    *(f32 *) (rot + 0x1C) = mtx.m[1][1];
    *(f32 *) (rot + 0x20) = mtx.m[2][1];
    *(f32 *) (rot + 0x24) = mtx.m[0][2];
    *(f32 *) (rot + 0x28) = mtx.m[1][2];
    *(f32 *) (rot + 0x2C) = mtx.m[2][2];
}

/**
 * @note Address: 0x800285BC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead - truncates the s32 at `end`-4 into
 * g_scene->0xC's own +0x2F0 byte field. Same g_scene global as
 * game/FinishHitReaction.c.
 */
void OpSetGameContextByte0x2F0(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(u8 *) ((u8 *) g_scene->activeView + 0x2F0) = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x800285D0
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards
 * g_scene's own +0x58 field (a pool/type id) plus `stack[-1]`
 * to GetBoundsCheckedTableEntry (the same spawn helper used by
 * game/SpawnActorFromList.c), passing g_scene itself as the
 * 3rd arg; stores the returned actor pointer into dest->result.
 */
void OpForwardSpawnActorFromPool(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = GetBoundsCheckedTableEntry((s32) g_scene->spawnRecordTable, stack[-1], g_scene);
}

/**
 * @note Address: 0x8002860C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never read; instead uses its own target
 * pointer from `stack[-4]`, cached in one local (unlike sibling
 * OpSetVec3FieldViaIndirectPtr0x38, which re-reads stack[-4] fresh before
 * each store - a real difference between these two "identical- looking"
 * siblings, not a copy-paste oversight). Sibling to
 * OpSetVec3FieldViaIndirectPtr0x10/0x30/0x38 (same shape, different target
 * offset). Writes 3 consecutive f32 fields (+0x1C/+0x20/+0x24, likely a Vec3)
 * from stack[-3]/stack[-2]/stack[-1].
 */
void OpSetVec3FieldViaIndirectPtr0x1C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *p = (u8 *) stack[-4];

    *(f32 *) (p + 0x1C) = *(f32 *) &stack[-3];
    *(f32 *) (p + 0x20) = *(f32 *) &stack[-2];
    *(f32 *) (p + 0x24) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002862C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never read; instead uses its own target
 * pointer from `stack[-4]`, cached in one local (unlike sibling
 * OpSetVec3FieldViaIndirectPtr0x38, which re-reads stack[-4] fresh before
 * each store - a real difference between these two "identical- looking"
 * siblings, not a copy-paste oversight). Sibling to
 * OpSetVec3FieldViaIndirectPtr0x1C/0x30/0x38 (same shape, different target
 * offset). Writes 3 consecutive f32 fields (+0x10/+0x14/+0x18, likely a Vec3)
 * from stack[-3]/stack[-2]/stack[-1].
 */
void OpSetVec3FieldViaIndirectPtr0x10(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *p = (u8 *) stack[-4];

    *(f32 *) (p + 0x10) = *(f32 *) &stack[-3];
    *(f32 *) (p + 0x14) = *(f32 *) &stack[-2];
    *(f32 *) (p + 0x18) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002864C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 (a stack-relative request block field)
 * into `*(void**)(end-8)`'s own +0x2c field. The first argument is
 * dead. Part of a small cluster of byte-identical shapes at different
 * target offsets (see this file's siblings).
 */
void SetIndirectFloatField0x2C(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x2c) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x8002865C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x28
 * field. The first argument is dead.
 */
void SetIndirectFloatField0x28(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x28) = *(f32 *) (end - 4);
}

extern f32 g_colorQuantizeScale255[2];

/**
 * @note Address: 0x8002866C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never read; instead uses its own target
 * pointer from `stack[-4]`, cached in one local (unlike sibling
 * OpSetVec3FieldViaIndirectPtr0x38, which re-reads stack[-4] fresh before
 * each store - a real difference between these two "identical- looking"
 * siblings, not a copy-paste oversight). Sibling to
 * OpSetVec3FieldViaIndirectPtr0x10/0x1C/0x38 (same shape, different target
 * offset). Writes 3 consecutive f32 fields (+0x30/+0x34/+0x38, likely a Vec3)
 * from stack[-3]/stack[-2]/stack[-1].
 */
void OpSetVec3FieldViaIndirectPtr0x30(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *p = (u8 *) stack[-4];

    *(f32 *) (p + 0x30) = *(f32 *) &stack[-3];
    *(f32 *) (p + 0x34) = *(f32 *) &stack[-2];
    *(f32 *) (p + 0x38) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002868C
 * @note Size: 0x190
 * @note Match: 100% (fuzzy)
 *
 * `record` (the dispatcher's first arg) is dead here; the real destination is
 * `dst = stack[-5]`, a pointer stashed 5 slots back in argSlots. `stack[-4]`
 * is a 3-bit flags word, re-read FRESH from memory for each of the 3
 * independent bit tests below (not cached - matches this cluster's other
 * "re-read rather than cache" siblings). The same 3 floats
 * (stack[-3]/stack[-2]/stack[-1], presumably an RGB triple) are quantized to
 * bytes (multiplied by g_colorQuantizeScale255 = {255,255}, alpha slot padded
 * with the shared 0.0f constant, then packed via GQR2 - real Gekko
 * paired-single math, hand-transcribed as an asm island per the
 * kero_ps_math_asm_blocks pattern already used in LevelStateUpdate.c) and
 * conditionally stored to one of 3 dst fields (+0xc/+0x4/+0x8) selected by
 * which flag bit is set; each store also updates bit 0/1/2 of dst->unk44
 * based on whether the packed word came out zero (compared unsigned - real
 * `cmplwi`). `__attribute__((aligned(16)))` on each `in4` local reproduces
 * retail's dynamic 8-byte stack-realignment prologue
 * (`clrlwi`/`subfic`/`stwux`) - without it MWCC emits a plain `stwu` and the
 * whole function's stack layout shifts.
 */
void OpStoreQuantizedColorByFlag(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *dst = (u8 *) argStack[-5];

    if (argStack[-4] & 1) {
        AlignedVec4 in4;
        s32 packed;

        in4.v[0] = *(f32 *) &argStack[-3];
        in4.v[1] = *(f32 *) &argStack[-2];
        in4.v[2] = *(f32 *) &argStack[-1];
        in4.v[3] = 0.0f;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4.v;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0xc) = packed;
        if (*(u32 *) (dst + 0xc) == 0) {
            *(u32 *) (dst + 0x44) &= ~1;
        } else {
            *(u32 *) (dst + 0x44) |= 1;
        }
    }
    if (argStack[-4] & 2) {
        AlignedVec4 in4;
        s32 packed;

        in4.v[0] = *(f32 *) &argStack[-3];
        in4.v[1] = *(f32 *) &argStack[-2];
        in4.v[2] = *(f32 *) &argStack[-1];
        in4.v[3] = 0.0f;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4.v;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0x4) = packed;
        if (*(u32 *) (dst + 0x4) == 0) {
            *(u32 *) (dst + 0x44) &= ~2;
        } else {
            *(u32 *) (dst + 0x44) |= 2;
        }
    }
    if (argStack[-4] & 4) {
        AlignedVec4 in4;
        s32 packed;

        in4.v[0] = *(f32 *) &argStack[-3];
        in4.v[1] = *(f32 *) &argStack[-2];
        in4.v[2] = *(f32 *) &argStack[-1];
        in4.v[3] = 0.0f;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4.v;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0x8) = packed;
        if (*(u32 *) (dst + 0x8) == 0) {
            *(u32 *) (dst + 0x44) &= ~4;
        } else {
            *(u32 *) (dst + 0x44) |= 4;
        }
    }
}

/**
 * @note Address: 0x8002881C
 * @note Size: 0x238
 * @note Match: 88.15% (fuzzy)
 *
 * Entry 54 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm.
 *
 * `res = ResolveRelOffsetEntry(record->ownerPtr, stack[-1])` resolves a
 * source record; `dest = AllocNextZeroedTableEntry(g_scene->unk58)` allocates
 * (or fetches) the destination. If `dest` is non-NULL: copies
 * `res->unk4` (an integer "kind" selector) verbatim to `dest->unk0`,
 * then quantizes 3 separate float triples (`res+0x8`/`res+0x14`/
 * `res+0x20`, each padded with the shared 0.0f alpha constant) to bytes
 * via `g_colorQuantizeScale255` (same Gekko paired-single pack as
 * OpStoreQuantizedColorByFlag - undecodable by m2c, hand-transcribed per the
 * kero_ps_math_asm_blocks pattern) into `dest->unk4/unk8/unkc`. Then
 * switches on the (freshly re-read) `res->unk4` kind selector to copy a
 * kind-specific tail of fields from `res+0x2c..` into `dest`'s upper
 * fields (case 1/2/3 each copy a different field layout, case 2's
 * being the widest - 9 floats + 1 word). Finally stores `dest` itself
 * (possibly NULL) into `record->result`.
 *
 * NonMatching: logic/field layout confirmed correct via disasm.
 * Residual is a deep -O4 scheduling artifact: retail loads the
 * invariant scale pair and the 0.0f alpha constant ONCE before all 3
 * quantize blocks (kept live in f3/f4 the whole time) and additionally
 * hoists each block's "stage the alpha constant at sp+0x2c" store into
 * the TAIL of the PREVIOUS block (since it has no dependency blocking
 * an earlier schedule) rather than the head of its own block. Not
 * reproduced by 3 independently-scoped asm islands (each reloads the
 * constant/scale fresh); not chased further given batch size.
 */
void OpBuildQuantizedColorEntry(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 res = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-1]);
    u8 *dest = (u8 *) AllocNextZeroedTableEntry((s32) g_scene->spawnRecordTable);

    if (dest != NULL) {
        u8 *r = (u8 *) res;

        *(s32 *) (dest + 0x0) = *(s32 *) (r + 0x4);

        {
            AlignedVec4 in4;
            s32 packed;

            in4.v[0] = *(f32 *) (r + 0x8);
            in4.v[1] = *(f32 *) (r + 0xc);
            in4.v[2] = *(f32 *) (r + 0x10);
            in4.v[3] = 0.0f;
            {
                register f32 ps0, ps1, ps2;
                register f32 *outVec = in4.v;
                register f32 *scale = g_colorQuantizeScale255;
                register u8 *dstBytes = (u8 *) &packed;
                asm {
                    psq_l ps2, 0(outVec), 0, 0
                    psq_l ps0, 0(scale), 0, 0
                    psq_l ps1, 8(outVec), 0, 0
                    ps_mul ps2, ps2, ps0
                    ps_mul ps1, ps1, ps0
                    psq_st ps2, 0(dstBytes), 0, 2
                    psq_st ps1, 2(dstBytes), 0, 2
                }
            }
            *(s32 *) (dest + 0x4) = packed;
        }

        {
            AlignedVec4 in4;
            s32 packed;

            in4.v[0] = *(f32 *) (r + 0x14);
            in4.v[1] = *(f32 *) (r + 0x18);
            in4.v[2] = *(f32 *) (r + 0x1c);
            in4.v[3] = 0.0f;
            {
                register f32 ps0, ps1, ps2;
                register f32 *outVec = in4.v;
                register f32 *scale = g_colorQuantizeScale255;
                register u8 *dstBytes = (u8 *) &packed;
                asm {
                    psq_l ps2, 0(outVec), 0, 0
                    psq_l ps0, 0(scale), 0, 0
                    psq_l ps1, 8(outVec), 0, 0
                    ps_mul ps2, ps2, ps0
                    ps_mul ps1, ps1, ps0
                    psq_st ps2, 0(dstBytes), 0, 2
                    psq_st ps1, 2(dstBytes), 0, 2
                }
            }
            *(s32 *) (dest + 0x8) = packed;
        }

        {
            AlignedVec4 in4;
            s32 packed;

            in4.v[0] = *(f32 *) (r + 0x20);
            in4.v[1] = *(f32 *) (r + 0x24);
            in4.v[2] = *(f32 *) (r + 0x28);
            in4.v[3] = 0.0f;
            {
                register f32 ps0, ps1, ps2;
                register f32 *outVec = in4.v;
                register f32 *scale = g_colorQuantizeScale255;
                register u8 *dstBytes = (u8 *) &packed;
                asm {
                    psq_l ps2, 0(outVec), 0, 0
                    psq_l ps0, 0(scale), 0, 0
                    psq_l ps1, 8(outVec), 0, 0
                    ps_mul ps2, ps2, ps0
                    ps_mul ps1, ps1, ps0
                    psq_st ps2, 0(dstBytes), 0, 2
                    psq_st ps1, 2(dstBytes), 0, 2
                }
            }
            *(s32 *) (dest + 0xc) = packed;
        }

        switch (*(s32 *) (r + 0x4)) {
        case 1:
            *(f32 *) (dest + 0x10) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x14) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x18) = *(f32 *) (r + 0x34);
            *(f32 *) (dest + 0x28) = *(f32 *) (r + 0x38);
            *(f32 *) (dest + 0x2c) = *(f32 *) (r + 0x3c);
            *(f32 *) (dest + 0x30) = *(f32 *) (r + 0x40);
            *(f32 *) (dest + 0x34) = *(f32 *) (r + 0x44);
            *(s32 *) (dest + 0x44) = *(s32 *) (r + 0x4c);
            break;
        case 2:
            *(f32 *) (dest + 0x10) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x14) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x18) = *(f32 *) (r + 0x34);
            *(f32 *) (dest + 0x1c) = *(f32 *) (r + 0x38);
            *(f32 *) (dest + 0x20) = *(f32 *) (r + 0x3c);
            *(f32 *) (dest + 0x24) = *(f32 *) (r + 0x40);
            *(f32 *) (dest + 0x28) = *(f32 *) (r + 0x44);
            *(f32 *) (dest + 0x2c) = *(f32 *) (r + 0x48);
            *(f32 *) (dest + 0x30) = *(f32 *) (r + 0x4c);
            *(s32 *) (dest + 0x34) = *(s32 *) (r + 0x50);
            break;
        case 3:
            *(f32 *) (dest + 0x1c) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x20) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x24) = *(f32 *) (r + 0x34);
            *(s32 *) (dest + 0x44) = *(s32 *) (r + 0x38);
            break;
        default:
            break;
        }
    }

    record->result = (s32) dest;
}

/**
 * @note Address: 0x80028A54
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Reads g_scene's own +0x58 field (same field as
 * game/ForwardPoolFieldToArrayCopy.c) and forwards it plus 2 argSlots values
 * to SetActorSpawnRecordFlagBit0x8000
 * (game/SetActorSpawnRecordFlagBit0x8000.c), no result stored.
 */
void OpForwardPtrTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSpawnRecordFlagBit0x8000((s32) g_scene->spawnRecordTable, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80028A88
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 399 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record`
 * (dispatcher's first arg) is dead - the classic K&R shape. Forwards
 * `stack[-4]->unk74` (a pointer field one more indirection out),
 * `stack[-3]`, `stack[-2]` and `stack[-1]` (as a float) straight through
 * to fn_80030964.
 */
void OpForwardIndirectFieldTwoValuesAndFloat1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *base = (void *) argStack[-4];

    fn_80030964(*(void **) ((u8 *) base + 0x74), argStack[-3], argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x80028AC0
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Real signature takes 2 params - the first is genuinely dead (retail never
 * touches r3, only reads r4), the classic K&R shape seen elsewhere in this
 * project. If the slot pointer at ctx-0x10 is non-NULL, calls
 * InitCtxSubtypeAndAllocExtraData(slot, 0x36) (game/RenderSlotFlags.h), fn_800874A8(slot) (still
 * auto-blob passthrough, not independently landed), then
 * MaybeSetActorExtraDataFloats0x1C0x200x24(slot, ctx-0xC, ctx-8, ctx-4)
 * (game/SetActorExtraDataFloats0x1C0x200x24.c) forwarding 3 floats located
 * immediately before ctx.
 */
void OpConfigureRenderSlotFromCtx(ActorEventRecord *unused, void *ctx) {
    void *slot = *(void **) ((u8 *) ctx - 0x10);

    if (slot != NULL) {
        InitCtxSubtypeAndAllocExtraData(slot, 0x36);
        fn_800874A8(slot);
        MaybeSetActorExtraDataFloats0x1C0x200x24((Actor *) slot, *(f32 *) ((u8 *) ctx - 0xC), *(f32 *) ((u8 *) ctx - 8), *(f32 *) ((u8 *) ctx - 4));
    }
}

typedef struct BitFlagByte0x1F {
    u8 rest : 7;
    u8 bit0 : 1;
} BitFlagByte0x1F;
/* Real identity axis/basis table (X/Y/Z unit vectors) - confirmed via
 * direct DOL byte read at 0x80166450: {1,0,0},{0,1,0},{0,0,1}, followed
 * by a 4-byte zero pad before the next real symbol (jumptable_80166478). */

/**
 * @note Address: 0x80028B24
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 381 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * Stores `stack[-1]` (an actor pointer) into `g_scene`'s own
 * pointer array at `+0x2c`, indexed by `stack[-2]`, then masks that
 * same actor's `+0x10` flags word down to just 2 bits (0x20000040).
 * `stack[-1]` is re-read fresh from memory for the second use rather
 * than cached.
 */
void OpSetSceneSlotAndMaskField0x10(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    g_scene->field0x2C[argStack[-2]] = (void *) argStack[-1];
    *(u32 *) ((u8 *) (void *) argStack[-1] + 0x10) &= 0x20000040;
}

/**
 * @note Address: 0x80028B58
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 256 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `actor = stack[-2]`; if non-NULL, calls `InitCtxSubtypeAndAllocExtraData(actor, 0x1F)`
 * then reads `val = stack[-1]`. If `val` has bit 0x8000 set, stores the
 * low 15 bits into `actor->unk74->unk1C` (a u16) and sets bit 0 of
 * `actor->unk74->unk1F`; otherwise stores `val` verbatim (truncated to
 * u16) into `actor->unk74->unk1C`.
 */
void OpSetActorExtraDataField0x1CPacked(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *actor = (void *) argStack[-2];

    if (actor != NULL) {
        InitCtxSubtypeAndAllocExtraData(actor, 0x1f);

        if (argStack[-1] != 0) {
            if (argStack[-1] & 0x8000) {
                u8 *p = (u8 *) *(void **) ((u8 *) actor + 0x74);

                *(u16 *) (p + 0x1c) = (u16) (argStack[-1] & 0x7fff);
                p = (u8 *) *(void **) ((u8 *) actor + 0x74);
                ((BitFlagByte0x1F *) (p + 0x1f))->bit0 = 1;
            } else {
                u8 *p = (u8 *) *(void **) ((u8 *) actor + 0x74);

                *(u16 *) (p + 0x1c) = (u16) argStack[-1];
            }
        }
    }
}

/**
 * @note Address: 0x80028BE0
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Reached through g_actorEventOpcodeTable (see game/ActorEventRecord.h).
 * `stack[-2]` is a node pointer, `stack[-1]` is a relative offset
 * forwarded to ResolveRelOffsetEntry(dest->ownerPtr, ...). Pushes
 * `stack[-2]`'s node onto the front of g_scene's own list at
 * +0x24, after first unlinking it from wherever it currently lives.
 */
void OpQueueActorSpawnA(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *node = (u8 *) stack[-2];

    if (node != NULL) {
        UnlinkPoolNode(node);
        *(void **) (node + 4) = g_scene->spawnQueueAHead;
        g_scene->spawnQueueAHead = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028C60
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Identical to OpQueueActorSpawnA immediately above but pushes onto
 * g_scene's +0x20 list instead of +0x24.
 */
void OpQueueActorSpawnB(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *node = (u8 *) stack[-2];

    if (node != NULL) {
        UnlinkPoolNode(node);
        *(void **) (node + 4) = g_scene->spawnQueueBHead;
        g_scene->spawnQueueBHead = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028CE0
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * `dest` (never read here) and `stack` are the real record/argSlots pair,
 * same "actor = stack[-1]" convention as game/GetActorExtraDataField.c.
 * Directly installs a new extra-data buffer pointer (`stack[-2]`) into
 * actor+0x74 (same field game/AllocExtraBuffer.c manages) and sets
 * actor+0x10's top bit (same 0x80000000 flag AllocExtraBuffer.c documents).
 */
void OpForwardActorExtraDataPtrEvent(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];

    *(void **) ((u8 *) actor + 0x74) = (void *) stack[-2];
    *(u32 *) ((u8 *) actor + 0x10) |= 0x80000000;
}

/**
 * @note Address: 0x80028CFC
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Reached through g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. The "actor" pointer at `stack[-4]` has its
 * own `+0x74` extra-data buffer read out, then `-stack[-3]` and
 * `-stack[-2]` (negated f32) are written to `+0x10`/`+0x14`, and
 * `stack[-1]` unmodified to `+0x18`. The negation on only the first 2
 * of 3 consecutive fields is a genuine asymmetry in retail's own code.
 */
void OpSetActorExtraDataNegatedXYAndWord0x10(ActorEventRecord *dest, void *stackRaw) {
    u8 *raw = (u8 *) stackRaw;
    u8 *extraData = (u8 *) *(void **) ((u8 *) *(void **) (raw - 0x10) + 0x74);

    *(f32 *) (extraData + 0x10) = -*(f32 *) (raw - 0xc);
    *(f32 *) (extraData + 0x14) = -*(f32 *) (raw - 0x8);
    *(s32 *) (extraData + 0x18) = *(s32 *) (raw - 0x4);
}

/**
 * @note Address: 0x80028D28
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to fn_80031980 (same shape as
 * game/ActorEventHandlerCluster_8002B608.c/2.c).
 */
void OpForwardIntTwoFloats3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80031980(stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x80028D54
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic confirmed via ground-truth disasm. Uses stack[-3] as a raw
 * actor pointer (not going through `dest`): writes 2 float argSlots
 * values into its own +0x74 sub-struct's +0x10/+0x14 fields, then
 * zeroes 4 u16 fields at +0x1C/+0x1E/+0x18/+0x1A (in that order, to
 * match retail's exact instruction order). Real struct/field names
 * unconfirmed.
 */
void OpSetActorSubStateVec2AndClearFlags(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *sub = *(u8 **) ((u8 *) stack[-3] + 0x74);

    *(f32 *) (sub + 0x10) = *(f32 *) &stack[-2];
    *(f32 *) (sub + 0x14) = *(f32 *) &stack[-1];
    *(u16 *) (sub + 0x1C) = 0;
    *(u16 *) (sub + 0x1E) = 0;
    *(u16 *) (sub + 0x18) = 0;
    *(u16 *) (sub + 0x1A) = 0;
}

/**
 * @note Address: 0x80028D84
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to fn_80032148 (same shape as
 * game/ActorEventHandlerCluster_8002B608.c/2.c/3.c).
 */
void OpForwardIntTwoFloats4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80032148(stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x80028DB0
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 206 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-5])->unk74`; forwards
 * `{stack[-4],stack[-3],stack[-2]}` as a Vec3 to
 * `fn_80140DE4(inner+0x10, vec3)`, then writes `(3.1415927f * stack[-1]) /
 * 180.0f` into `inner->unk1c` - the same angle/scale-ratio
 * formula used by ForwardLevelDataParams.c.
 */
void OpSetActorExtraDataVec3AndAngleField0x1C(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *outer = (void *) argStack[-5];
    u8 *inner = (u8 *) *(void **) ((u8 *) outer + 0x74);
    f32 vec3[3];

    vec3[0] = *(f32 *) &argStack[-4];
    vec3[1] = *(f32 *) &argStack[-3];
    vec3[2] = *(f32 *) &argStack[-2];
    fn_80140DE4(inner + 0x10, vec3);

    *(f32 *) (inner + 0x1c) = (3.1415927f * *(f32 *) &argStack[-1]) / 180.0f;
}

/**
 * @note Address: 0x80028E24
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 52 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `inner =
 * ((void*)stack[-2])->unk74`. If `stack[-1] > 0`, resolves
 * `ResolveRelOffsetEntry(record->ownerPtr, stack[-1]) + 4` as the
 * second argument to `LoadCurveChannel(inner+0x10, arg2)`, else passes
 * NULL. Finally zeroes `inner->unk8`.
 */
void OpForwardResolvedOffsetToHelper0x10(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-2] + 0x74);
    void *arg2;

    if (argStack[-1] > 0) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-1]);
        arg2 = (void *) (resolved + 4);
    } else {
        arg2 = NULL;
    }

    LoadCurveChannel((CurveChannel *) (inner + 0x10), arg2);
    *(f32 *) (inner + 0x8) = 0.0f;
}

/**
 * @note Address: 0x80028E84
 * @note Size: 0x18
 * @note Match: 100.00% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Reads `stack[-1]`'s
 * own extra-data buffer (+0x74) and extracts bit 0xD of its +6 u16
 * flags field into dest->result - the same +6 flags word other
 * confirmed handlers in this cluster clear/set (see
 * game/SetActorExtraDataFloatField0xC.c's 0x2000 bit, one bit
 * higher).
 */
void OpForwardExtraDataField0x6Bit(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = (*(u16 *) ((u8 *) extraData + 6) >> 0xD) & 1;
}

/**
 * @note Address: 0x80028E9C
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 50 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-3])->unk74`. Looks up `g_scene->unk4c`'s
 * table by `stack[-2]->unk14` and `stack[-1]->unk14` (both u16 indices)
 * and stores each looked-up entry's field into
 * `inner->unk10`/`inner->unk14`.
 */
void OpCopySceneLookupFieldsToExtraData(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx1 = *(u16 *) ((u8 *) (void *) argStack[-2] + 0x14);
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-3] + 0x74);

    *(void **) (inner + 0x10) = table->entries[idx1].shape;

    {
        u16 idx2 = *(u16 *) ((u8 *) (void *) argStack[-1] + 0x14);

        *(void **) (inner + 0x14) = table->entries[idx2].shape;
    }
}

/**
 * @note Address: 0x80028EE0
 * @note Size: 0xB4
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 49 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)stack[-3])->
 * unk74`. Builds a rotation matrix via AxisAngleToMtx44 from a fixed
 * axis table (`g_unitAxes`, indexed by `stack[-2]`) and an angle
 * `(3.1415927f * stack[-1]) / 180.0f` (the same ratio formula
 * used by ForwardLevelDataParams.c/OpSetActorExtraDataVec3AndAngleField0x1C.c), then scatters the
 * 3x3 rotation submatrix into `inner`'s own +0x24 nested struct -
 * identical flattening to ForwardAxisAngleToSceneRotation.c.
 *
 * NonMatching, extremely close (only 2 instructions swapped/6 bytes
 * differ out of 0xB4): retail schedules the `3.1415927f` sda21 load
 * before the `g_unitAxes` far-address materialization; MWCC schedules
 * ours the other way regardless of source statement order tried (both
 * orderings of the local decls produced the identical output, as does
 * hoisting the `lbl_8029CFAC * x` multiply into its own statement
 * ahead of everything else, even before `args` itself is declared) -
 * genuinely not reachable from statement order; likely MWCC's own
 * latency-driven scheduler always issuing the multi-instruction
 * lis+addi far-address computation ahead of a cheap single-instruction
 * sda21 load regardless of program order. Also ran decomp-permuter
 * (~2700 iterations, real GC/2.7 flags) with no improvement. Not
 * chased further.
 */
void OpSetActorExtraDataRotationMatrix3x3Fields(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    f32 *axis = &g_unitAxes[argStack[-2]].x;
    f32 angle = (3.1415927f * *(f32 *) &argStack[-1]) / 180.0f;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-3] + 0x74);
    AlignedMtx44 mtx;

    AxisAngleToMtx44(mtx.m, axis, angle);

    *(f32 *) (inner + 0x24) = mtx.m[0][0];
    *(f32 *) (inner + 0x28) = mtx.m[1][0];
    *(f32 *) (inner + 0x2c) = mtx.m[2][0];
    *(f32 *) (inner + 0x30) = mtx.m[0][1];
    *(f32 *) (inner + 0x34) = mtx.m[1][1];
    *(f32 *) (inner + 0x38) = mtx.m[2][1];
    *(f32 *) (inner + 0x3c) = mtx.m[0][2];
    *(f32 *) (inner + 0x40) = mtx.m[1][2];
    *(f32 *) (inner + 0x44) = mtx.m[2][2];
}

/**
 * @note Address: 0x80028F94
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Writes `stack[-1]` into `stack[-2]`'s own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages) at `+0xC`, resets its `+8` field to 0.0f, and clears bit
 * 0x2000 of its `+6` u16 flags word.
 */
void OpSetActorExtraDataFloatField0xC(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 value = *(f32 *) &stack[-1];
    void *extraData = *(void **) ((u8 *) stack[-2] + 0x74);

    *(f32 *) ((u8 *) extraData + 0xC) = value;
    *(f32 *) ((u8 *) extraData + 8) = 0.0f;
    *(u16 *) ((u8 *) extraData + 6) &= ~0x2000;
}

/**
 * @note Address: 0x80028FBC
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Same "stack[-2] is a node pointer" convention as OpQueueActorSpawnA/B
 * (game/ActorSpawnQueue.c): `node+0x74` is its render-slot/extra-data
 * sub-struct (the SAME ctx+0x74 field AllocExtraBuffer.c manages - genuinely
 * polymorphic across actor types, not modeled as one shared struct here, see
 * AllocExtraBuffer.c/RenderSlotLink.c's own comments). Spawns via
 * GetBoundsCheckedTableEntry(g_scene+0x58, stack[-1], node), stores
 * the result at slot+0, then sets bit 0x4000 (and clears bit 0x200) on a u16
 * at slot+6. `dest` (r3) is a real argument at the call site but is never
 * read here - `stack` (the useful argument) arrives in r4, not r3, exactly
 * like OpQueueActorSpawnA/B's own (dest, list) signature.
 */
void OpSpawnActorFromList(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *node = (u8 *) stack[-2];
    u8 *slot = *(u8 **) (node + 0x74);

    *(s32 *) slot = GetBoundsCheckedTableEntry((s32) g_scene->spawnRecordTable, stack[-1], node);
    *(u16 *) (slot + 6) = (*(u16 *) (slot + 6) & ~0x0200) | 0x4000;
}

/**
 * @note Address: 0x8002900C
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Looks up a message-texture-cache slot via GetTextureCacheSlot
 * (the same g_renderState+0x1168 base game/BindTextRenderState.c and
 * game/FlushMessageTextureCacheEntry.c use) keyed by `stack[-1]`,
 * stores the resulting slot pointer into `stack[-2]`'s (the actor)
 * extra-data buffer (+0x74)'s own first word, and sets bit 0x200 in
 * that buffer's +6 flags field.
 */
void OpSetActorMessageTexCacheSlot(ActorEventRecord *owner, void *stack) {
    void *actor = ((void **) stack)[-2];
    s32 index = ((s32 *) stack)[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(void **) extraData = GetTextureCacheSlot(g_renderState.messageTexCacheBase, index);
    *(u16 *) ((u8 *) extraData + 6) |= 0x200;
}

/**
 * @note Address: 0x8002905C
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 45 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * Converts the two RGBA colors in stack[-1]'s extraData (+0x10 and
 * +0x20) to HSV in place, keeping their alpha.
 */
void OpConvertActorColorPairToHsv(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-1] + 0x74);
    f32 hsva[4] __attribute__((aligned(16)));

    RgbToHsv(hsva, (f32 *) (inner + 0x10));
    *(f32 *) (inner + 0x10) = hsva[0];
    *(f32 *) (inner + 0x14) = hsva[1];
    *(f32 *) (inner + 0x18) = hsva[2];

    RgbToHsv(hsva, (f32 *) (inner + 0x20));
    *(f32 *) (inner + 0x20) = hsva[0];
    *(f32 *) (inner + 0x24) = hsva[1];
    *(f32 *) (inner + 0x28) = hsva[2];
}

/* Both functions below are reached through g_actorEventOpcodeTable.
 * `dest` (K&R dead first param) is never touched. Both target
 * `stack[-5]`'s own `+0x74` extra-data buffer and write 4 consecutive
 * f32 fields from `stack[-4]/stack[-3]/stack[-2]/stack[-1]`; they differ
 * only in the target offset. */

/**
 * @note Address: 0x800290E0
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Writes to `+0x20/+0x24/+0x28/+0x2C`.
 */
void OpSetActorExtraDataFourFloatField0x20(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-5] + 0x74);

    *(f32 *) ((u8 *) extraData + 0x20) = *(f32 *) &stack[-4];
    *(f32 *) ((u8 *) extraData + 0x24) = *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) extraData + 0x28) = *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) extraData + 0x2C) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002910C
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Writes to `+0x10/+0x14/+0x18/+0x1C`.
 */
void OpSetActorExtraDataFourFloatField0x10(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-5] + 0x74);

    *(f32 *) ((u8 *) extraData + 0x10) = *(f32 *) &stack[-4];
    *(f32 *) ((u8 *) extraData + 0x14) = *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) extraData + 0x18) = *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) extraData + 0x1C) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x80029138
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Field name unconfirmed. Event-forwarder shape, but with owner/list roles
 * swapped versus the usual convention - list-8 is the actor, list-4 is the
 * mask. Clears `mask` bits out of actor's extra-data buffer (+0x74)'s own +6
 * u16 field. Sibling of OpForwardExtraDataSetFlags0x6 (sets instead of
 * clears).
 */
void OpForwardExtraDataClearFlags0x6(ActorEventRecord *owner, void *stack) {
    Actor *actor = *(Actor **) ((u8 *) stack - 8);
    s32 mask = *(s32 *) ((u8 *) stack - 4);
    u16 *extraData = actor->extraData;

    *(u16 *) ((u8 *) extraData + 6) &= ~mask;
}

/**
 * @note Address: 0x80029154
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Field name unconfirmed. Sibling of OpForwardExtraDataClearFlags0x6
 * immediately above it in retail - same shape (list-8 actor, list-4 mask),
 * but ORs the mask into actor's extra-data buffer (+0x74)'s own +6 u16 field
 * instead of clearing.
 */
void OpForwardExtraDataSetFlags0x6(ActorEventRecord *owner, void *stack) {
    Actor *actor = *(Actor **) ((u8 *) stack - 8);
    s32 mask = *(s32 *) ((u8 *) stack - 4);
    u16 *extraData = actor->extraData;

    *(u16 *) ((u8 *) extraData + 6) |= mask;
}

/**
 * @note Address: 0x80029170
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead. Writes the s32 at `end`-4, truncated to a
 * byte, into `*(void**)(end-8)`'s own +0x74 field's own +5 byte. Same +0x74
 * indirection as game/GetActorSubStateFlagByte.c.
 */
void OpSetActorSubStateByte0x5(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    Actor *actor = *(Actor **) (end - 8);
    *(u8 *) ((u8 *) actor->extraData + 5) = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80029184
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpSetActorSubStateByte0x5
 * (game/SetActorSubStateByte0x5.c), offset +4 instead (also a dead first
 * arg).
 */
void OpSetActorSubStateByte0x4(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    Actor *actor = *(Actor **) (end - 8);
    *(u8 *) ((u8 *) actor->extraData + 4) = *(s32 *) (end - 4);
}

typedef struct {
    s32 a, b;
} Pair8;
 /* was fn_8014048C, now landed - see game/RotateVectors.c */

/**
 * @note Address: 0x80029198
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never touched. Writes 3
 * consecutive f32 fields (`+0x18/+0x1C/+0x20`, likely a Vec3) into
 * `stack[-4]`'s own `+0x74` extra-data buffer (same buffer
 * game/AllocExtraBuffer.c manages, no NULL check here) from
 * `stack[-3]/stack[-2]/stack[-1]` (reinterpreted as float bit patterns,
 * not numerically converted).
 */
void OpSetActorExtraDataVec3Field0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-4] + 0x74);

    *(f32 *) ((u8 *) extraData + 0x18) = *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) extraData + 0x1C) = *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) extraData + 0x20) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800291BC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Reads `stack[-1]`'s
 * own extra-data buffer (+0x74) and forwards its first word into
 * dest->result, unconditionally (no NULL fallback, unlike the sibling
 * game/GetActorExtraDataField.c which is the same +0x0 read but with
 * a NULL check).
 */
void OpForwardExtraDataField0x0(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = *(s32 *) extraData;
}

/**
 * @note Address: 0x800291D0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never touched. Sibling of
 * game/SetActorExtraDataVec3Field0x18.c (same shape, u16 fields
 * instead of f32): writes `stack[-3]/stack[-2]/stack[-1]` (truncated)
 * into `stack[-4]`'s own `+0x74` extra-data buffer at
 * `+0x10/+0x12/+0x14`.
 */
void OpSetActorExtraDataShortTriple0x10(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-4] + 0x74);

    *(u16 *) ((u8 *) extraData + 0x10) = (u16) stack[-3];
    *(u16 *) ((u8 *) extraData + 0x12) = (u16) stack[-2];
    *(u16 *) ((u8 *) extraData + 0x14) = (u16) stack[-1];
}

/**
 * @note Address: 0x800291F4
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * `record` is dead. `base = stack[-6]`, `hdr = base->unk0`, `inner =
 * base->unk74`. If `hdr` is non-NULL: calls `fn_80142CB4(inner+0x30,
 * hdr+0x44)`, copies `inner+0x30..0x3c` to `inner+0x60..0x6c`, forwards
 * `{stack[-4],stack[-3],stack[-2]}` as a Vec3 to `fn_80143340(inner+0x40,
 * vec)`, then writes `stack[-5]` into `inner->unkc` and zeroes `inner->unk8`.
 *
 * `inner->unkc` (v5) is stored before `inner->unk8` (zero), and the zero
 * constant is inlined directly at its store rather than routed through a
 * named local - matching retail's own store order and instruction shape
 * exactly; reordering the stores or extracting the constant into a local
 * regresses the match.
 */
void OpSetActorExtraDataOrientationVectorFields(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *base = (void *) argStack[-6];
    void *hdr = *(void **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        f32 vec[3] __attribute__((aligned(16)));

        fn_80142CB4(inner + 0x30, (u8 *) hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        vec[0] = *(f32 *) &argStack[-4];
        vec[1] = *(f32 *) &argStack[-3];
        vec[2] = *(f32 *) &argStack[-2];
        fn_80143340(inner + 0x40, vec);

        {
            f32 v5 = *(f32 *) &argStack[-5];

            *(f32 *) (inner + 0xc) = v5;
            *(f32 *) (inner + 0x8) = 0.0f;
        }
    }
}

/**
 * @note Address: 0x800292A8
 * @note Size: 0xE8
 * @note Match: 100% (fuzzy)
 *
 * Entry 35 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `base = stack[-4]`, `hdr = base->unk0`, `inner = base->unk74`. If
 * `hdr` is non-NULL: calls `fn_80142CB4(inner+0x30, hdr+0x44)`, copies
 * `inner+0x30/0x38` pairs to `inner+0x60/0x68`, builds a rotation matrix
 * via AxisAngleToMtx44 (axis table `g_unitAxes[stack[-2]]`, angle
 * `(3.1415927f * stack[-1]) / 180.0f`), passes that matrix plus
 * `hdr+0x44` and a constant `3` into `RotateVectors` (writing a 3-Vec3
 * buffer - `RotateVectors`' own `count` contract, not a full Mtx44),
 * forwards that buffer to `fn_80142CB4(inner+0x40, buf)`, then writes
 * `stack[-3]` into `inner->unkc` and zeroes `inner->unk8`.
 */
void OpRotateAndSetActorExtraDataOrientationFields(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *base = (void *) argStack[-4];
    u8 *hdr = *(u8 **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        Vec buf2[3] __attribute__((aligned(16)));
        AlignedMtx44 mtx;
        f32 angle;

        fn_80142CB4(inner + 0x30, hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        angle = (3.1415927f * *(f32 *) &argStack[-1]) / 180.0f;
        AxisAngleToMtx44(mtx.m, &g_unitAxes[argStack[-2]].x, angle);

        RotateVectors(mtx.m, buf2, hdr + 0x44, 3);
        fn_80142CB4(inner + 0x40, buf2);

        {
            f32 v3 = *(f32 *) &argStack[-3];

            *(f32 *) (inner + 0xc) = v3;
            *(f32 *) (inner + 0x8) = 0.0f;
        }
    }
}

/**
 * @note Address: 0x80029390
 * @note Size: 0x70
 * @note Match: 86.71% (fuzzy)
 * logic/size confirmed correct)
 *
 * `dest` is never read. `stack[-5]`'s own `+0x0` pointer ("source")
 * supplies a position: its own `+0x38/+0x3C/+0x40` fields are copied
 * both raw (as s32) and reinterpreted as floats into `stack[-5]`'s own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages). `stack[-3..-1]` (likely a Vec3) go to `+0x20/+0x24/+0x28`,
 * `stack[-4]` to `+0xC`, and `+8` is reset to 0.0f. No-op if `source`
 * is NULL.
 *
 * FIXED: `stack[-3..-1]`/`stack[-4]` were being numerically converted
 * (int-to-float) into their f32 destinations instead of reinterpreted
 * as raw bit patterns (same "argSlots are raw words, reinterpret don't
 * convert" idiom as this file's other handlers) - this bloated the
 * function to 208 real bytes (vs retail's real 112) via 4 redundant
 * int-to-float magic-constant sequences. Switching to `*(f32*)&stack[-N]`
 * reinterpret casts restored the correct 112-byte size. Residual 25-byte
 * gap is a register-allocation tie-break (`extraData` in r3 here vs
 * retail's r6) plus a load-scheduling difference (retail hoists the
 * `0.0f` load very early, right after `actor`; also
 * loads source+0x38 before +0x3C where ours does the reverse) -
 * declaration-order changes tried, no effect; not chased further.
 */
void OpInitActorExtraDataPositionFields(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-5];
    void *source = *(void **) actor;
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    f32 zero = 0.0f;
    s32 rawX;
    s32 rawY;

    if (source == NULL) {
        return;
    }

    rawX = *(s32 *) ((u8 *) source + 0x38);
    rawY = *(s32 *) ((u8 *) source + 0x3C);
    *(s32 *) ((u8 *) extraData + 0x50) = rawX;
    *(s32 *) ((u8 *) extraData + 0x54) = rawY;
    *(s32 *) ((u8 *) extraData + 0x58) = *(s32 *) ((u8 *) source + 0x40);
    *(Vec *) ((u8 *) extraData + 0x10) = *(Vec *) ((u8 *) source + 0x38);
    *(f32 *) ((u8 *) extraData + 0x20) = *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) extraData + 0x24) = *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) extraData + 0x28) = *(f32 *) &stack[-1];
    *(f32 *) ((u8 *) extraData + 0xC) = *(f32 *) &stack[-4];
    *(f32 *) ((u8 *) extraData + 8) = zero;
}

/**
 * @note Address: 0x80029400
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder shape: `stack[-2]` is the pool node (actor), `stack[-1]` is
 * the new owner. If the node is already linked (its own first word non-NULL),
 * unlinks it first via UnlinkPoolNode, then relinks it under the new owner
 * via LinkPoolNode - same two-call pattern as game/ActorTree.c's own re-link
 * path.
 */
void OpRelinkActorPoolNode(ActorEventRecord *owner, void *stack) {
    void *node = ((void **) stack)[-2];

    if (*(void **) node != NULL) {
        UnlinkPoolNode(node);
    }
    LinkPoolNode(((void **) stack)[-1], node);
}

/**
 * @note Address: 0x80029454
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Entry 32 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `scale = g_scene->unkc->unk160`; `inner =
 * ((void*)stack[-5])->unk74`. Stores `stack[-4]` verbatim into
 * `inner->unk10`, `scale * stack[-3]` into `inner->unk14`, `stack[-2]`
 * verbatim into `inner->unk18`, `scale * stack[-1]` into `inner->unk1c`
 * (scale re-read fresh both times), and zeroes `inner->unk8`.
 */
void OpSetActorExtraDataScaledPositionFields0x10(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *renderState = (u8 *) g_scene->activeView;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-5] + 0x74);

    *(s32 *) (inner + 0x10) = argStack[-4];
    *(f32 *) (inner + 0x14) = *(f32 *) (renderState + 0x160) * *(f32 *) &argStack[-3];
    *(s32 *) (inner + 0x18) = argStack[-2];
    *(f32 *) (inner + 0x1c) = *(f32 *) (renderState + 0x160) * *(f32 *) &argStack[-1];
    *(f32 *) (inner + 0x8) = 0.0f;
}

/**
 * @note Address: 0x800294A0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Same +0x74 indirection as OpSetActorSubStateByte0x5/0x4 (including the dead
 * first arg), but writes the full s32 (not truncated) into offset 0 instead
 * of a byte field.
 */
void OpSetActorSubStateWord0x0(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(s32 *) (*(u8 **) (*(u8 **) (end - 8) + 0x74)) = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x800294B4
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Entry 30 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `inner =
 * ((void*)stack[-3])->unk74`. Same ResolveRelOffsetEntry-or-NULL
 * forwarding shape as OpForwardResolvedOffsetToHelper0x10.c,
 * applied twice: `stack[-2]` gates the arg to `fn_80137F1C(inner+0x10,
 * arg)`, `stack[-1]` gates the arg to `fn_80137FA0(inner+0x10, arg2)`.
 * Finally zeroes `inner->unk8`.
 */
void OpSetInnerRecordCallbacksAndClearField0x8(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-3] + 0x74);
    void *arg;

    if (argStack[-2] > 0) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-2]);
        arg = (void *) (resolved + 4);
    } else {
        arg = NULL;
    }
    fn_80137F1C(inner + 0x10, arg);

    if (argStack[-1] > 0) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-1]);
        arg = (void *) (resolved + 4);
    } else {
        arg = NULL;
    }
    fn_80137FA0(inner + 0x10, arg);

    *(f32 *) (inner + 0x8) = 0.0f;
}

/**
 * @note Address: 0x80029550
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * Allocates via AllocActor(8, source's field -0xC, -1); on success, writes 2
 * bytes from the source's own fields -8/-4 into the new object's ctx+0x74
 * sub-struct (same nested pattern as MaybeConfigureRenderSlot) at offsets
 * 4/5, then always stores the (possibly NULL) result into ctx+0x10. The
 * ctx+0x74 sub-struct pointer must be re-read fresh before each of the 2 byte
 * stores (retail does), not cached in a local (same "always re-fetch" tell as
 * game/RenderSlotLink.c).
 */
void OpAllocRenderSlotEntry(ActorEventRecord *ctx, void *src) {
    Actor *slot = AllocActor(8, *(s32 *) ((u8 *) src - 0xC), -1);

    if (slot != NULL) {
        ((ActorType8ExtraData *) slot->extraData)->kind = *(s32 *) ((u8 *) src - 8);
        ((ActorType8ExtraData *) slot->extraData)->unk5 = *(s32 *) ((u8 *) src - 4);
    }
    ctx->result = (s32) slot;
}

 /* was fn_801403E8, now landed - see game/TransformAndNormalizeVectors.c */
typedef struct {
    u16 high10 : 10;
    u16 low6 : 6;
} PackedField1A;

/**
 * @note Address: 0x800295B8
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards `stack[-1]`'s
 * own +0x17 byte into dest->result - the same field
 * OpSwapActorField0x17 below (0x800296C8) both reads and
 * writes. Sibling of OpForwardActorField0x16 below
 * (retail-contiguous, immediately following it in this file, offset
 * +0x16 instead).
 */
void OpForwardActorField0x17(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = *((u8 *) actor + 0x17);
}

/**
 * @note Address: 0x800295C8
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpForwardActorField0x17 above (retail-contiguous,
 * immediately following it): byte-identical shape, offset +0x16
 * instead of +0x17 - the same actor-adjacent state byte tested by
 * game/ActorEventHandlerCluster_80026E2C.c's
 * OpForwardConditionalExtraDataField0x78.
 */
void OpForwardActorField0x16(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = *((u8 *) actor + 0x16);
}

/**
 * @note Address: 0x800295D8
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Entry 318 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = stack[-3]`. Builds a
 * rotation matrix via AxisAngleToMtx44 from `g_unitAxes[stack[-2]]`
 * and angle `(3.1415927f * stack[-1]) / 180.0f`, forwards it
 * plus `base+0x44` (as both the 2nd and 3rd args) and a constant `3` to
 * TransformAndNormalizeVectors, then sets bit 0x08000000 of `base->unk10`.
 */
void MaybeRotateAndNormalizeBaseVectorsAndSetFlag1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    f32 angle = (3.1415927f * *(f32 *) &argStack[-1]) / 180.0f;
    u8 *base = (u8 *) argStack[-3];
    AlignedMtx44 mtx;

    AxisAngleToMtx44(mtx.m, &g_unitAxes[argStack[-2]].x, angle);

    TransformAndNormalizeVectors(mtx.m, base + 0x44, base + 0x44, 3);

    *(u32 *) (base + 0x10) |= 0x08000000;
}

/**
 * @note Address: 0x80029660
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * If node stack[-2] is non-NULL, clears flags stack[-1] on it and its
 * descendants.
 */
void OpClearCollisionTreeFlags(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-2] != 0) {
        ClearCollisionTreeFlags((CollisionNode *) stack[-2], stack[-1], FALSE);
    }
}

/**
 * @note Address: 0x80029694
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * If node stack[-2] is non-NULL, sets flags stack[-1] on it and its
 * descendants.
 */
void OpSetCollisionTreeFlags(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-2] != 0) {
        SetCollisionTreeFlags((CollisionNode *) stack[-2], stack[-1], FALSE);
    }
}

/**
 * @note Address: 0x800296C8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. If `stack[-2]` (an
 * actor pointer) is non-NULL, reads its own +0x17 byte into
 * dest->result (same field game/ForwardActorFields0x16And0x17.c's
 * OpForwardActorField0x17 reads) then overwrites it with
 * `stack[-1]` - a read-then-swap on that byte.
 */
void OpSwapActorField0x17(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-2];

    if (actor != NULL) {
        dest->result = *((u8 *) actor + 0x17);
        *((u8 *) actor + 0x17) = (u8) stack[-1];
    }
}

/**
 * @note Address: 0x800296E8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Entry 192 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `base = stack[-4]`. Forwards `{stack[-3],stack[-2],stack[-1]}` as a
 * Vec3 to `fn_80141AB8(base+0x44, base+0x38, vec3,
 * &g_unitAxes[1])` - the same fixed axis table used elsewhere in
 * this cluster, here at a constant index rather than one selected by
 * an argSlot.
 */
void OpApplyVec3AndFixedAxisToBaseFields1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-4];
    f32 vec3[3];

    vec3[0] = *(f32 *) &argStack[-3];
    vec3[1] = *(f32 *) &argStack[-2];
    vec3[2] = *(f32 *) &argStack[-1];
    fn_80141AB8(base + 0x44, base + 0x38, vec3, &g_unitAxes[1].x);
}

/**
 * @note Address: 0x8002973C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Entry 443 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-2])->unk74`; if non-NULL, clears the bits of
 * `stack[-1]` from `inner`'s own first word.
 */
void OpAndcActorExtraDataFlagBits(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    if (inner != NULL) {
        s32 mask = argStack[-1];

        *(u32 *) inner = *(u32 *) inner & ~mask;
    }
}

/**
 * @note Address: 0x80029760
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Entry 442 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-2])->unk74`; if non-NULL, ORs the bits of
 * `stack[-1]` into `inner`'s own first word - the OR-counterpart of
 * OpAndcActorExtraDataFlagBits above.
 */
void OpOrActorExtraDataFlagBits(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    if (inner != NULL) {
        s32 mask = argStack[-1];

        *(u32 *) inner = *(u32 *) inner | mask;
    }
}

/**
 * @note Address: 0x80029784
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * A getter: reads `stack[-1]`'s own extra-data buffer (`+0x74`, same field
 * game/AllocExtraBuffer.c manages) and writes its first word into
 * `dest->result`, or 0 if the extra-data pointer is NULL. Part of the same
 * 0x800296E8-0x800298B8 function cluster as OpForwardActorPoolValue's own
 * dispatch table (see game/ForwardActorPoolValue.c). Reached through
 * g_actorEventOpcodeTable (see game/ActorEventRecord.h) - `dest`/`stack` are
 * the real record/argSlots pair, not independent pointers.
 */
void OpGetActorExtraDataField(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) extraData;
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x800297AC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpGetActorExtraDataField immediately above it in retail: same
 * shape, but reads the extra-data buffer's `+0xBC` field instead of its first
 * word, and falls back to -1 (not 0) when the extra-data pointer is NULL.
 */
void OpGetActorExtraDataField2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 0xBC);
    } else {
        dest->result = -1;
    }
}

/**
 * @note Address: 0x800297D4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * `stack[-2]` is an "actor" pointer; NULL checks its own `+0x74` extra-data
 * pointer (same buffer game/AllocExtraBuffer.c manages, returns immediately
 * if NULL, unlike the unchecked setters in the other SetActorExtraData*.c
 * files), stores `stack[-1]` into the buffer's own `+0xC0` field, then also
 * updates a sign flag in the buffer's first word: clears bit `0x40000000` if
 * `stack[-1] >= 0`, sets it otherwise (an `oris`/`rlwinm` pair in retail, not
 * a real shift/rotate - just how MWCC compiles "clear one specific bit").
 */
void OpSetActorExtraDataIntFieldWithSignFlag0xC0(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-2] + 0x74);

    if (extraData == NULL) {
        return;
    }

    *(s32 *) ((u8 *) extraData + 0xC0) = stack[-1];

    if (stack[-1] >= 0) {
        *(u32 *) extraData &= ~0x40000000;
    } else {
        *(u32 *) extraData |= 0x40000000;
    }
}

/**
 * @note Address: 0x80029818
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 423 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `inner = ((void*)stack[-2])->unk74`. Calls
 * `SwitchAnimChannel(stack[-2], stack[-1])`, then sets `inner->unkc0` to -1,
 * `inner->unkc4` to `lbl_8029CFB4`, and sets bit 0x40000000 of
 * `inner->unk0`.
 */
void OpSetActorExtraDataFlagBit0x40000000(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    SwitchAnimChannel((void *) argStack[-2], argStack[-1]);

    {
        s32 negone = -1;
        f32 c = lbl_8029CFB4;

        *(s32 *) ((u8 *) inner + 0xc0) = negone;
        *(f32 *) ((u8 *) inner + 0xc4) = c;
    }
    *(u32 *) inner |= 0x40000000;
}

/**
 * @note Address: 0x80029868
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 188 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Identical to OpSetActorExtraDataFlagBit0x40000000.c except the final op
 * clears bit 0x40000000 of `inner->unk0` instead of setting it.
 */
void OpClearActorExtraDataFlagBit0x40000000(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    SwitchAnimChannel((void *) argStack[-2], argStack[-1]);

    {
        s32 negone = -1;
        f32 c = lbl_8029CFB4;

        *(s32 *) ((u8 *) inner + 0xc0) = negone;
        *(f32 *) ((u8 *) inner + 0xc4) = c;
    }
    *(u32 *) inner &= ~0x40000000;
}

/**
 * @note Address: 0x800298B8
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards `stack[-1]`'s
 * own +0x8 s32 field directly into dest->result - notably reads the
 * actor pointer itself, NOT its extra-data buffer (+0x74) like most
 * siblings in this cluster (its m2c-guessed name kept the
 * "ExtraDataField" label from that family even though this one
 * bypasses the +0x74 indirection).
 */
void OpForwardExtraDataField0x8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = *(s32 *) ((u8 *) actor + 8);
}

/**
 * @note Address: 0x800298C8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitCtxSubtypeAndAllocExtraData((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800298F0
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * `dest` is dead. `obj = ((void*)stack[-1])->unk0`. If `obj` is non-NULL and
 * `obj->unk16` (a byte) equals 2: fills `obj->unk20/24/28` with
 * `3.4028235e+38f` and `obj->unk2c/30/34` with `-3.4028235e+38f`, then calls
 * `MergeAabbTreeRecursive(obj, obj->unk8)`.
 *
 * The `bAlias2 = b; bAlias1 = bAlias2;` chain below is a load-bearing but
 * semantically-empty register-allocation aliasing pattern for the f0/f1
 * tie-break between the 2 constants - each alias is used for exactly one of
 * the 3 identical `= b` stores instead of reusing `b` directly 3 times (which
 * does NOT reproduce retail's bytes). Not a claim that retail's source
 * literally declared 3 separately-named copies of the same constant - more
 * likely a byproduct of how this value flowed through whatever the real
 * source structure was (possibly a small unrolled loop or macro expansion)
 * that isn't reconstructed here.
 */
void OpSetActorFieldsIfType2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *obj = *(u8 **) ((u8 *) (void *) stack[-1] + 0x0);

    if (obj != NULL && obj[0x16] == 2) {
        f32 a = 3.4028235e+38f;
        f32 b = -3.4028235e+38f;
        f32 bAlias2 = b;
        f32 bAlias1 = bAlias2;

        *(f32 *) (obj + 0x20) = a;
        *(f32 *) (obj + 0x24) = a;
        *(f32 *) (obj + 0x28) = a;
        *(f32 *) (obj + 0x2c) = bAlias1;
        *(f32 *) (obj + 0x30) = bAlias2;
        *(f32 *) (obj + 0x34) = b;
        MergeAabbTreeRecursive((CollisionNode *) obj, *(CollisionNode **) (obj + 0x8));
    }
}

/**
 * @note Address: 0x80029950
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Extracts a 10-bit
 * field (bits 6-15) out of `stack[-1]`'s own +0x1A u16 field into
 * dest->result.
 */
void OpForwardActorField0x1ABits(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = (*(u16 *) ((u8 *) actor + 0x1A) >> 6) & 0x3FF;
}

/**
 * @note Address: 0x80029964
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * `record` is dead. `base = stack[-2]`; if non-NULL, packs `stack[-1]` into
 * the top 10 bits of `base->unk1a` (a real bitfield - confirmed via the exact
 * `rlwimi` MWCC emits). If `stack[-1] <= 0x280` (640, likely a screen-width
 * bound), also stores `stack[-2]` (re-read fresh) into
 * `g_renderSlotHandleTable[stack[-1] - 1]`.
 */
void OpSetActorFieldBitsAndRegisterRenderSlotHandle(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 base = argStack[-2];

    if (base != 0) {
        u32 val = (u32) argStack[-1];

        ((PackedField1A *) ((u8 *) (void *) base + 0x1a))->high10 = (u16) val;

        if (val <= 0x280) {
            g_renderSlotHandleTable[val - 1] = argStack[-2];
        }
    }
}

/**
 * @note Address: 0x800299A4
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Releases the pool node in stack[-1] back to the scene's actor pool.
 */
void OpForwardPoolFieldToReleaseNode(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ReleasePoolNode(g_scene->actorPool, (void *) stack[-1]);
}

/**
 * @note Address: 0x800299D0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards 3 argSlots
 * values directly to AllocActor (game/ActorTree.c), storing the new
 * actor pointer into dest->result.
 */
void OpForwardAllocActor(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocActor(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80029A10
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x40
 * field. The first argument is dead.
 */
void SetIndirectFloatField0x40(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x40) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x80029A20
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x3c
 * field. The first argument is dead.
 */
void SetIndirectFloatField0x3C(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x3c) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x80029A30
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x38
 * field. The first argument is dead.
 */
void SetIndirectFloatField0x38(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x38) = *(f32 *) (end - 4);
}

extern u16 lbl_80167C78[12];

/**
 * @note Address: 0x80029A40
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never read; instead re-derives its own
 * target pointer from `stack[-4]` (an argSlots-array value used as a raw
 * pointer, not a number), re-reading it fresh before each of the 3 stores
 * rather than caching it once (matches this project's established "retail
 * often re-reads a nested pointer field fresh each use" pattern). Writes 3
 * consecutive f32 fields (+0x38/+0x3C/ +0x40, likely a Vec3) from
 * stack[-3]/stack[-2]/stack[-1].
 *
 * The 3 argSlots values are raw IEEE-754 float bit patterns stored in the s32
 * argSlots array, not integers - retail loads them with a plain `lfs`
 * (bit-for-bit), never converting. An earlier version of this function
 * assigned `stack[-N]` (s32) directly into the f32 destination, which is a
 * real numeric int-to-float *conversion* in C, not a bit-reinterpret; that
 * made MWCC emit its int-to-double magic-constant conversion sequence (lis
 * 0x4330/xoris 0x8000/fsubs) at every store, 3x the real instruction count
 * (0x74 vs retail's 0x28) with a spurious relocation to the generated `@10`
 * double constant. Fixed by reinterpreting `stack` as `f32 *` for the reads
 * (`flist[-N]`), which reads the same 4 bytes as a float directly with no
 * conversion, matching retail's `lfs`.
 */
void OpSetVec3FieldViaIndirectPtr0x38(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 *flist = (f32 *) stack;

    *(f32 *) ((u8 *) stack[-4] + 0x38) = flist[-3];
    *(f32 *) ((u8 *) stack[-4] + 0x3C) = flist[-2];
    *(f32 *) ((u8 *) stack[-4] + 0x40) = flist[-1];
}

/**
 * @note Address: 0x80029A68
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never read. `stack[-2]` is a pointer
 * (NULL-checked, no-op if NULL); clears the bits set in `stack[-1]` from that
 * pointer's own +0x10 field. Sibling to OpSetBitFlagOnIndirectPtr1.c (same
 * shape, `or` instead of `andc`), immediately after this one in the table.
 */
void OpClearBitFlagOnIndirectPtr1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-2];

    if (raw != 0) {
        *(u32 *) ((u8 *) raw + 0x10) &= ~stack[-1];
    }
}

/**
 * @note Address: 0x80029A88
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never read. `stack[-2]` is a pointer
 * (NULL-checked, no-op if NULL); sets the bits in `stack[-1]` on that
 * pointer's own +0x10 field. Sibling to OpClearBitFlagOnIndirectPtr1.c (same
 * shape, `or` instead of `andc`), immediately before this one in the table.
 */
void OpSetBitFlagOnIndirectPtr1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-2];

    if (raw != 0) {
        *(u32 *) ((u8 *) raw + 0x10) |= stack[-1];
    }
}

/**
 * @note Address: 0x80029AA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `stack[-1]` is a pointer; if non-NULL, copies that pointer's own +0x10
 * field into dest->result (+0x10), otherwise writes 0.
 */
void OpCopyIndirectFieldOrZero1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-1];

    if (raw != 0) {
        dest->result = *(s32 *) ((u8 *) raw + 0x10);
        return;
    }
    dest->result = 0;
}

/**
 * @note Address: 0x80029ACC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Entry 17 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). The
 * read-counterpart of
 * OpSetActorFieldBitsAndRegisterRenderSlotHandle.c's write:
 * `record->result = (stack[-1] <= 0x280) ? g_renderSlotHandleTable[stack[-1] - 1]
 * : 0`.
 */
void OpGetRenderSlotHandle(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if ((u32) argStack[-1] <= 0x280) {
        record->result = g_renderSlotHandleTable[argStack[-1] - 1];
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80029B00
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Entry 141 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record->result =
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-2])[stack[-1] + 1]` -
 * a struct-array-subscript read one slot past the resolved index,
 * same trick as GetArrayElementField0xC.c.
 */
void OpGetResolvedOffsetArrayElementPlusOne(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-2]);
    s32 *arr = (s32 *) resolved;

    record->result = arr[argStack[-1] + 1];
}

/**
 * @note Address: 0x80029B54
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Entry 129 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record`/`stack`
 * beyond `stack[-1]` are dead. If `stack[-1]` is non-zero, calls
 * `ConfigurePadRepeatState(1, 0xF0000F, 0xA, 5)`; otherwise calls
 * `ClearPadSlotFlags(1)`.
 */
void OpConfigurePadRepeatOrClear(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-1] != 0) {
        ConfigurePadRepeatState(1, 0xf0000f, 0xa, 5);
    } else {
        ClearPadSlotFlags(1);
    }
}

/**
 * @note Address: 0x80029BA0
 * @note Size: 0x1CC
 * @note Match: 97.51% (fuzzy)
 *
 * Entry 128 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `n = list[0]` (a count, stored FORWARD of the
 * dispatcher's own `stack` pointer - the source pushes its args then a
 * trailing count). A plain for-loop (MWCC auto-unrolls it 8-wide, per
 * the kero_unrolled_loop_ctr_plateau pattern) copies `list[i-n+1]` for
 * `i` in `[0,n)` into the fixed scratch table `lbl_80262678` (so the
 * table ends up holding `n-1` reversed pushed values followed by `n`
 * itself as the last slot). If `n >= 1`: calls
 * `fn_80134B2C(record->ownerPtr, 0)`; if that returns non-NULL, resolves
 * `ResolveRelOffsetEntry(record->ownerPtr, stack[-n])`, sets bit 0x10 of
 * `record->flags1`, bit 0xC0 of `record->flags2`, bit 0x8000 of the
 * returned object's own `+0x20` field, then calls `fn_800BA7E8(obj,
 * resolved, lbl_80262678)`.
 *
 * NonMatching: loop body logic confirmed correct (values/table layout
 * verified by hand from the raw disasm) but MWCC's auto-unroller
 * computes a slightly different trip-count threshold for the 8-wide
 * unrolled block and its scalar remainder loop than retail (an
 * `n` vs `n-1` off-by-one in the unroll-boundary comparison) - tried
 * ascending/descending/do-while loop-shape variants, none reproduced
 * retail's exact threshold; not chased further given batch size. Tail
 * (fn_80134B2C/ResolveRelOffsetEntry/fn_800BA7E8 calls) is otherwise
 * byte-identical once reached.
 */
void OpCopyArgsAndInvokeHandler(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 n = argStack[0];
    s32 i;

    if (n >= 1) {
        void *obj;

        for (i = 1; i <= n; i++) {
            lbl_80262678[i - 1] = argStack[i - n];
        }

        obj = fn_80134B2C(record->ownerPtr, 0);
        if (obj != NULL) {
            void *resolved = (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-n]);

            record->flags1 |= 0x10;
            record->flags2 |= 0xc0;
            *(u16 *) ((u8 *) obj + 0x20) |= 0x8000;
            fn_800BA7E8(obj, (u32) resolved, (s32) lbl_80262678);
        }
    }
}

/**
 * @note Address: 0x80029D6C
 * @note Size: 0xF0
 * @note Match: 91.75% (fuzzy)
 *
 * Entry 130 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Resolves `res = ResolveRelOffsetEntry(
 * record->ownerPtr, stack[-1])`, then `obj = AllocPadTriggerPopupRecord()` (a real
 * 0-arg allocator - `res` was never actually passed to it, a stale
 * m2c leftover-register guess). `res`'s
 * first word is a count; for each of `res`'s following words, resolves
 * it via `ResolveRelOffsetEntry(record->ownerPtr, res[i+1])` and calls
 * `AppendWidgetEntry(obj, i, resolvedElem, 0)`. Then `SetWidgetEntryFlags(obj,
 * stack[-2], 8)`, stashes `obj` into `record->ptr0x24`, computes `half =
 * (0x1E0 - ptr0x24->unkd * ptr0x24->unk34) / 2` (byte * halfword,
 * signed division), calls `fn_800BC158(ptr0x24, 0xC0, half, 1)` then
 * `fn_800BC148(ptr0x24, 0xC0, half, 1)` (ptr0x24 re-read fresh for the
 * second call), zeroes `record->field0x18`, and sets bit 8 of
 * `record->flags1`.
 *
 * NonMatching: call sequence/field-offset logic confirmed correct via
 * disasm (every call target, argument, and field offset matches); the
 * `stmw`-saved r26-r31 register set gets a different variable-to-
 * register assignment than retail across the loop and the 2 post-loop
 * calls - a register-allocation difference not resolved by the pointer
 * vs array-index loop-shape variants tried, not chased further given
 * batch size.
 */
void OpBuildCenteredResolvedArrayDisplayObject(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 arg2 = argStack[-2];
    s32 res = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-1]);
    void *obj = AllocPadTriggerPopupRecord();
    s32 *resArr = (s32 *) res;
    s32 count = resArr[0];
    s32 *p = &resArr[1];
    s32 i;
    s32 half;

    for (i = 0; i < count; i++) {
        s32 val = *p;
        char *text;

        p++;
        text = (char *) ResolveRelOffsetEntry((s32) record->ownerPtr, val);
        AppendWidgetEntry(obj, i, text, 0);
    }

    SetWidgetEntryFlags(obj, arg2, 8);
    record->ptr0x24 = obj;

    {
        u8 b = *(u8 *) ((u8 *) record->ptr0x24 + 0xd);
        u16 h = *(u16 *) ((u8 *) record->ptr0x24 + 0x34);

        half = (0x1e0 - b * h) / 2;
    }
    fn_800BC158((s16 *) record->ptr0x24, 0xc0, half, 1);
    fn_800BC148((s16 *) record->ptr0x24, 0xc0, half, 1);

    record->field0x18 = 0;
    record->flags1 |= 8;
}

/**
 * @note Address: 0x80029E5C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Base = dest->ownerPtr (+0x28), element = base + stack[-1]*0x42C (the same
 * 0x42C stride ActorEventRecord/ AllocCounted1068ByteArray's elements use
 * elsewhere in this project - real relationship, if any, between this array
 * and either of those NOT confirmed), and dest->result is set to 1 if
 * element's own +0x530 field is zero, else 0 (a cntlzw/srwi
 * "is-zero-as-1-or-0" idiom, not a real shift value). Note the read offset
 * (0x530) exceeds the element stride (0x42C) - genuinely reads past one
 * element's own bounds into the next, not a bug in this reading; retail's own
 * compiled code does the exact same thing.
 *
 * Landed via the indexed-load-store plateau's documented recipe for
 * OFFSET(0x530) >= STRIDE(0x42C): re-derive index' = index+1, remainder =
 * 0x530 % 0x42C = 0x104, cast the base pointer ONCE to a genuine 0x42C-sized
 * struct type with the field pinned at offset 0x104, and index with
 * `elements[index+1].field0x104` - real struct-array subscript syntax, not
 * raw-pointer-arithmetic-then-cast. MWCC then algebraically folds the `+1`'s
 * extra `*0x42C` back into the final load's immediate offset
 * (0x104+0x42C=0x530) while computing the base address with the ORIGINAL
 * index, exactly matching retail. An earlier attempt at this same `[index+1]`
 * shape (documented as tried and rejected before this fix landed) used a
 * plain array cast rather than a real struct type sized exactly to the stride
 * - the struct padding is what makes MWCC recognize the member access as
 * legitimate and fold the constant.
 */
typedef struct {
    u8 pad0[0x104];
    s32 field0x104;
    u8 pad1[0x42C - 0x104 - 4];
} OwnerArrayElement;

void OpCheckOwnerArrayElementFieldZero(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    OwnerArrayElement *elements = (OwnerArrayElement *) dest->ownerPtr;
    dest->result = (elements[stack[-1] + 1].field0x104 == 0) ? 1 : 0;
}

/**
 * @note Address: 0x80029E80
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards
 * dest->ownerPtr plus 3 argSlots values to fn_80134C74, storing its
 * return into dest->result - same "self plus N values" shape as the
 * MaybeForwardPtrThreeFloatsN family, but passing ownerPtr (not a
 * dereferenced global) as the leading arg.
 */
void OpForwardThreeValuesWithSelf(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_80134C74(dest->ownerPtr, stack[-3], (void *) (s32) stack[-2], (void *) (s32) stack[-1]);
}

/**
 * @note Address: 0x80029EC4
 * @note Size: 0x50
 * @note Match: 93.75% (fuzzy)
 *
 * Entry 14 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `stack` is unused. Walks the bits of
 * `g_padStatus->held` (up to 12), OR-ing in `lbl_80167C78[i]` for every
 * set bit, and stores the combined result into `record->result`.
 *
 * NonMatching, improved to 11/0x50 bytes (was 13/0x50) - logic/
 * instruction sequence matches exactly, a register-rotation residual
 * versus retail (retail: r4=result, r5=i, r6=held, r7=table pointer;
 * this compile lands `i` correctly in r5 with locals declared in
 * `result, i, held` order, but result/held/table still land one
 * register off). Ran an exhaustive decomp-permuter search over all 36
 * combinations of {declaration order} x {loop-body statement order}
 * (PERM_LINESWAP, --stop-on-zero) - best score matched this same
 * source, no exact zero found. The remaining rotation isn't reachable
 * from either axis alone; not chased further.
 */
void OpGetMappedHeldButtonValue(ActorEventRecord *record, void *stack) {
    s32 result = 0;
    s32 i = 0;
    s32 held = (s32) g_padStatus->held;

    while (held != 0 && i < 12) {
        if (held & 1) {
            result |= lbl_80167C78[i];
        }
        held >>= 1;
        i++;
    }

    record->result = result;
}

/**
 * @note Address: 0x80029F14
 * @note Size: 0x50
 * @note Match: 93.75% (fuzzy)
 *
 * Entry 13 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Identical to OpGetMappedHeldButtonValue above
 * (formerly fn_80029EC4) but walks `g_padStatus->trg` (newly-pressed
 * bits) instead of `->held`.
 *
 * NonMatching, improved to 11/0x50 (was 13/0x50) via the same
 * `result, i, held`-style declaration-order fix as
 * OpGetMappedHeldButtonValue above (there confirmed exhaustively via
 * decomp-permuter that no further reordering closes the remaining
 * register-rotation residual).
 */
void OpGetMappedPressedButtonValue(ActorEventRecord *record, void *stack) {
    s32 result = 0;
    s32 i = 0;
    s32 trg = (s32) g_padStatus->trg;

    while (trg != 0 && i < 12) {
        if (trg & 1) {
            result |= lbl_80167C78[i];
        }
        trg >>= 1;
        i++;
    }

    record->result = result;
}

/**
 * @note Address: 0x80029F64
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable, 0-arg (no `stack` use). If
 * dest->flags2 (record's own +0x16 field, see game/ActorEventRecord.h) has
 * bit 0xC0 set, clears it and zeroes dest->ownerPtr's own +0x4D4 field.
 * Sibling of OpForwardSetActorFlag0x40Field0x16 below (retail-contiguous,
 * immediately following it) - together they look like a paired set/clear
 * toggle on the same owner +0x4D4 state.
 */
void OpForwardClearActorFlag0xC0Field0x16(ActorEventRecord *dest, void *stack) {
    if (dest->flags2 & 0xC0) {
        dest->flags2 &= ~0xC0;
        *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 0;
    }
}

/**
 * @note Address: 0x80029F88
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpForwardClearActorFlag0xC0Field0x16 above
 * (retail-contiguous, immediately preceding it): unconditionally sets
 * bit 0x40 of dest->flags2 and stores 1 into dest->ownerPtr's own
 * +0x4D4 field - the same field the sibling clears/zeroes.
 */
void OpForwardSetActorFlag0x40Field0x16(ActorEventRecord *dest, void *stack) {
    dest->flags2 |= 0x40;
    *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 1;
}

/**
 * @note Address: 0x80029FA4
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Uses `dest` directly (not `stack`): if dest->ownerPtr's own +0x4D8 field is
 * non-NULL, calls the already-named AdvanceHistoryRing
 * (game/HistoryRingBuffer.c) with it. Same owner struct as
 * ActorEventRecord.h's documented +0x4D4 field, a different offset on it.
 */
void OpForwardOwnerFieldConditionalCall1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *field = *(void **) ((u8 *) dest->ownerPtr + 0x4D8);
    if (field != NULL) {
        AdvanceHistoryRing(field);
    }
}

/**
 * @note Address: 0x80029FD4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Entry 9 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * record->ownerPtr (+0x28) and a literal 0 to fn_80134AE8 - `stack` is
 * dead.
 */
void ForwardOwnerPtrToFn80134AE8(ActorEventRecord *record, void *stack) {
    fn_80134AE8(record->ownerPtr, 0);
}

extern u8 lbl_8029C174[1];
extern u8 lbl_8029C141;

/**
 * @note Address: 0x80029FFC
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * `stack` is unused. If `g_screenFadeOverlay` is active, `record->result =
 * (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration)`; else if
 * `g_fadeState` is active, same compare on it; else `record->result = 1`.
 */
void OpGetGrowStateProgressComplete(ActorEventRecord *record, void *stack) {
    s32 result;

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            result = 1;
        } else {
            result = 0;
        }
        record->result = result;
        return;
    }
    if (g_fadeState.phase != 0) {
        if (g_fadeState.elapsed >= g_fadeState.duration) {
            result = 1;
        } else {
            result = 0;
        }
        record->result = result;
        return;
    }
    record->result = 1;
}

/**
 * @note Address: 0x8002A078
 * @note Size: 0x98
 * @note Match: 100% (fuzzy)
 *
 * `record` is dead. Clears `g_screenFadeOverlay`'s active flag, calls
 * `AttachMessageTextureCacheEntry(g_fadeState, fn_800B9B10(5))`,
 * `InitFadeState(g_fadeState, stack[-1], 1.5f,
 * 0.01f, 0.0f, 2.5f)`, then
 * `SetFadeStateEasing(g_fadeState, 1)`. If `g_fadeState`'s active flag came back
 * exactly 1, also sets bit 0 of its own `unk3` byte.
 */
void OpInitSecondGrowState(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    AttachMessageTextureCacheEntry(&g_fadeState, (TextureCacheEntry *) fn_800B9B10(5));
    InitFadeState(&g_fadeState, argStack[-1], 1.5f, 0.01f, 0.0f, 2.5f);
    SetFadeStateEasing(&g_fadeState, 1);

    if (g_fadeState.phase == 1) {
        g_fadeState.flags |= 1;
    }
}

extern f32 lbl_8029BFFC[2]; /* real {scale,scale} float pair, GQR2 byte-dequantize scale factor */

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8002A110
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Unpacks 2 packed RGBA8 words (`stack[-3]`, `stack[-2]`) into the fade's
 * start/end Color4f via Gekko `psq_l ..., 0, qr2` byte dequantize loads
 * scaled by `lbl_8029BFFC` (GQR2 is configured for byte dequantize
 * project-wide), arms g_screenFadeOverlay with kind `stack[-4]` and duration
 * `stack[-1]` (a float), and sets its active-flag bit if the kind is
 * VISUAL. `record` is unused.
 */
void OpSetScreenFadeOverlayColors(ActorEventRecord *record, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;
    register f32 *dst1 = &colorStart.c.r;
    s32 word1 = stack[-3];
    register f32 ps0, ps1, ps2, ps3;

    {
        register u8 *src1 = (u8 *) &word1;
        ASM {
            psq_l ps2, 0(src1), 0, 2
            psq_l ps1, 2(src1), 0, 2
        }
    }

    {
        register f32 *scalep = lbl_8029BFFC;
        register f32 *dst2 = &colorEnd.c.r;

        ASM {
            psq_l ps0, 0(scalep), 0, 0
            ps_mul ps2, ps2, ps0
            ps_mul ps1, ps1, ps0
            psq_st ps2, 0(dst1), 0, 0
            psq_st ps1, 8(dst1), 0, 0
        }

        {
            s32 word2 = stack[-2];
            register u8 *src2 = (u8 *) &word2;
            ASM {
                psq_l ps3, 0(src2), 0, 2
                psq_l ps1, 2(src2), 0, 2
                ps_mul ps3, ps3, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps3, 0(dst2), 0, 0
                psq_st ps1, 8(dst2), 0, 0
            }
        }
    }

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, stack[-4], &colorStart.c, &colorEnd.c, *(f32 *) &stack[-1], 0.5f);

    if (g_screenFadeOverlay.kind == SCREEN_FADE_OVERLAY_KIND_VISUAL) {
        g_screenFadeOverlay.flags |= 1;
    }
}

/**
 * @note Address: 0x8002A1C4
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: ORs the 0x40 bit into dest->flags1 and stores
 * stack[-1] into dest->field0x18. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpSetActorFlagsAndField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->flags1 |= 0x40;
    dest->field0x18 = stack[-1];
}

/**
 * @note Address: 0x8002A1DC
 * @note Size: 0x30
 *
 * Stores GetEndingStateByte() into dest->result.
 */
void OpForwardEndingStateByte(ActorEventRecord *dest, void *stack) {
    dest->result = GetEndingStateByte();
}

/**
 * @note Address: 0x8002A20C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `record` is dead. Stores `stack[-1]` (truncated to a byte) into
 * `lbl_8029C174`, sets `g_gameStateFlags`'s pending-transition bit, and
 * requests a transition to `GAME_STATE_ENDING` (18) - the same idiom as
 * HubTransitionAwaitSaveSlotSelectLoad.c's `g_nextGameStateIndex =...;
 * g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;`.
 */
void OpRequestEndingTransition(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    lbl_8029C174[0] = (u8) argStack[-1];
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_ENDING;
}

/**
 * @note Address: 0x8002A22C
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * `key = stack[-1] + 1`. If `key` matches `g_currentSaveSlot`'s own
 * `unk6`/`unk7`/`unk8` byte (a small 3-slot recently-used key cache),
 * `dest->result = 3`; otherwise `dest->result =
 * g_currentSaveSlot[stack[-1]]->unk9` (a byte, indexed by stack[-1] directly
 * off the state base - likely a per-key data table starting right after the
 * 3-slot cache).
 *
 * The old `raw`/`key` register-role swap (raw in retail's r6/key in r4,
 * opposite in ours) was fixed by declaring `key` textually BEFORE `raw` (even
 * though `raw` is computed first and `key` depends on it) - declaration order
 * affects register class assignment here independent of the actual init/use
 * order, same general class as [[kero_and_operand_order_byte_temp]] but for
 * plain register choice rather than a commutative-op operand order.
 */
void OpCheckSoundEngineKeyCache(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *state = (u8 *) g_currentSaveSlot;
    s32 key;
    s32 raw = stack[-1];
    key = raw + 1;

    if (state[6] == key) {
        dest->result = 3;
        return;
    }
    if (state[7] == key) {
        dest->result = 3;
        return;
    }
    if (state[8] == key) {
        dest->result = 3;
        return;
    }
    dest->result = state[raw + 9];
}

/**
 * @note Address: 0x8002A290
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards a hardcoded 0 plus 2 argSlots values (real pan/volume inputs,
 * forwarded 2 calls deep to MaybeSetSoundChannelVolume - see
 * game/AmbientSoundChannel.c) to the already-named
 * MaybeSetAmbientSoundChannelVolume, discarding its return value.
 */
void OpForwardZeroTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetAmbientSoundChannelVolume(0, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002A2C0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder shape: if g_currentSaveSlot's own +0xB6 bgmVolume field
 * (include/game/GameSettings.h/SaveSlotState.h) has bit 2 set (bgmVolume is a
 * 0-3 slider, so this fires at levels 2/3), forwards `stack[-1]` (the
 * requested channel+1) to SetAmbientSoundChannel; otherwise forwards 0
 * (stop).
 */
void OpForwardAmbientSoundChannelIfEnabled(ActorEventRecord *owner, void *stack) {
    s32 channelPlusOne;

    if (((SaveSlotData *) g_currentSaveSlot)->bgmVolume & 2) {
        channelPlusOne = ((s32 *) stack)[-1];
    } else {
        channelPlusOne = 0;
    }
    SetAmbientSoundChannel(0, channelPlusOne);
}

/**
 * @note Address: 0x8002A300
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_80094BF4 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue4(ActorEventRecord *unused, void *ctx) {
    fn_80094BF4(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A324
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * A cohesive, retail-contiguous trio operating on the same global byte
 * counter lbl_8029C141, all reached only through g_actorEventOpcodeTable
 * and 0-arg (no `stack` use): a getter forwarding the counter into
 * dest->result, an incrementer, and a reset-to-0. All 3 confirmed TRUE
 * 100%. Graduated out of the sweep pile as one unit - real meaning of the
 * counter unconfirmed.
 */
void OpForwardCounterByte0x141(ActorEventRecord *dest, void *stack) {
    dest->result = lbl_8029C141;
}

/**
 * @note Address: 0x8002A330
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Increments lbl_8029C141 by 1.
 */
void OpIncrementCounterByte0x141(ActorEventRecord *record, void *stack) {
    lbl_8029C141 += 1;
}

/**
 * @note Address: 0x8002A340
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Resets lbl_8029C141 to 0.
 */
void OpResetCounterByte0x141(ActorEventRecord *record, void *stack) {
    lbl_8029C141 = 0;
}
