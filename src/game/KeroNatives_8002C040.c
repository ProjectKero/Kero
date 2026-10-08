#include "game/CollisionTree.h"
#include "game/ActorCode.h"
#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/GetLanguage.h"
#include <game/GameState.h>
#include <dolphin/mtx.h>
#include "game/GetKeroResource.h"
#include "game/ActorCounterByte0x32.h"
#include "game/AllocTask.h"
#include "game/ApplySpawnTemplateToTask.h"
#include "game/InterpolateEasedValue.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/BuildRotationMatrices.h"
#include "game/MtxRowConcat.h"
#include "game/ReleasePoolNodeFromScene.h"
#include "game/SettleYOnGround.h"

#include "game/GetActorExtraDataIntField0x24.h"
#include "game/AppendMotionFrame.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/ActorCode41.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/AllocActorType8Kind12.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/InitTinyTee.h"
#include "game/UpdateParticleBoxEmitter.h"
#include "game/UpdateQuadParticleEmitter.h"
#include "game/SetSceneViewLookAt.h"
#include "game/StartSceneViewDuel.h"
#include "game/StartCameraBlendBetweenEyes.h"
#include "game/TryPickUpItem.h"
#include "game/InitActorCode37Link.h"
#include "game/ResetLinkedActorList.h"
#include "game/LevelEffectActors.h"
#include "game/SpinParticleEaseOut.h"
#include "game/StartTimedSequence.h"
#include "game/AppendActorCode40Record.h"
#include "game/InitActorCode40.h"
#include "game/SetCannonRange.h"
#include "game/AddCannonPart.h"
#include "game/InitActorCode3B.h"
#include "game/AppendPositionHistory.h"
#include "game/InitActorCode3A.h"
#include "game/IsInLocalBox.h"
#include "game/IsInLocalRadius.h"
#include "game/HandOverSceneView.h"
#include "game/StartSceneView.h"
#include "game/StartSceneViewCloseOrbit.h"
#include "game/Scene.h"
#include "game/OpDecrementActorCounterByte0x32.h"
#include "game/OpIncrementActorCounterByte0x32.h"
#include "game/OpReleasePoolNodeFromScene.h"
#include "game/OpReleaseActorPoolNode.h"
#include "game/OpStartCloseOrbitCamera.h"
#include "game/OpSettleYOnGround.h"
#include "game/OpInitActorCode41.h"
#include "game/OpExtraDataFloatField0x2C.h"
#include "game/OpAppendActorCode40Record.h"
#include "game/OpHandOverSceneView.h"
#include "game/OpStartSceneView.h"
#include "game/OpAddCannonPart.h"
#include "game/OpRestoreSceneLightColor.h"
#include "game/OpProjectActorDecal.h"
#include "game/OpInitActorCode3A.h"
#include "game/OpSetActorExtraDataShortField0x28.h"
#include "game/OpSetActorCode41Catcher.h"
#include "game/OpInitActorCode37Link.h"
#include "game/OpTryPickUpItem.h"
#include "game/OpAllocChildActorWithShapeRecordBuffer.h"
#include "game/OpInitActorCode40.h"
#include "game/OpGetActorExtraDataIntField0x24.h"
#include "game/OpGetLevelEffectActor.h"
#include "game/OpAllocActorType8Kind12.h"
#include "game/OpInstallEasedValueInterpolator.h"
#include "game/OpSetTaskDrawFlags.h"
#include "game/OpSetTaskCone.h"
#include "game/OpSetTaskField0C.h"
#include "game/OpSetScriptCamera.h"
#include "game/SetResultToCurrentLanguage.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"


#include "game/ProjectActorDecal.h"
#include "game/KeroVM.h"
#include "game/ClearActorCode35Set.h"
#include "game/InitActorCode35.h"
#include "game/OpInitActorCode35.h"
#include "game/OpGetActivePlayer.h"
#include "game/OpSetViewDuelOrbit.h"
#include "game/ClassifySlotHeight.h"
#include "game/EmptyOp348Body.h"
#include "game/GetMysterySpaceRadius.h"
#include "game/GetMysterySpaceKind.h"
#include "game/GetActorCode2DCenter.h"
#include "game/AppendPairedTimedEvent1.h"
#include "game/AddBlackHoleIdleFramePair.h"
#include "game/LinkAlphaFollower.h"
#include "game/InitActorCode33.h"
#include "game/InitActorCode2D.h"
#include "game/StartTurningActor.h"
#include "game/SetActorPosFromExtraData.h"
#include "game/SetMysterySpaceBobMode.h"
#include "game/SetMysterySpacePrize.h"
#include "game/SpawnGimmickModels.h"
#include "game/InitMysterySpace.h"
#include "game/InitMysterySpaceNoDecal.h"
#include "game/WeightedRollTable.h"
#include "game/StartSceneViewShake.h"
#include "game/OpStartTurningActor.h"
#include "game/OpResetTurningActor.h"
#include "game/OpInitTurningActor.h"
#include "game/OpGetMysterySpaceRadius.h"
#include "game/OpSetActorPosFromExtraData.h"
#include "game/OpSetActorCode2DLaunch.h"
#include "game/OpInitMysterySpace.h"
#include "game/OpAddWeightedRollOutcome.h"
#include "game/OpLinkAlphaFollower.h"
#include "game/OpSetMysterySpacePrize.h"
#include "game/OpSetMysterySpaceBobMode.h"
#include "game/OpRollWeightedTable.h"
#include "game/OpGetMysterySpaceKind.h"
#include "game/OpGetActorCode2DCenter.h"
#include "game/OpClassifySlotHeight.h"
#include "game/OpSpawnGimmickModels.h"
#include "game/OpEmpty348.h"
#include "game/OpClearWeightedRollTables.h"
#include "game/DolphinRuntimeState.h"
#include "game/ResetTimedEventLog.h"
#include "game/InitBlackHolePair.h"
#include "game/InitSwitch.h"
#include "game/SetBlackHoleLaunchSpeed.h"
#include "game/SetSwitchFrontEffect.h"
#include "game/ReleaseSwitchPlayer.h"
#include "game/SetCatchZoneTable.h"
#include "game/SetCurrentActorContext.h"
#include "game/OpReleaseSwitchPlayer.h"
#include "game/OpSetSwitchLaunch.h"
#include "game/OpSetSwitchFrontEffect.h"
#include "game/OpSetCatchZoneTable.h"
#include "game/ResetSpawnParamRecordCluster.h"
#include "game/NotifyActorSoundEvent.h"
#include "game/SetCornerShotField4.h"
#include "game/SetCornerShotSpread.h"
#include "game/SetBubbleGhostTimes.h"
#include "game/TriggerBubbleGhostEffect.h"
#include "game/SetBubbleGhostLaunch.h"
#include "game/InitBubbleGhost.h"
#include "game/AppendTimedEventLog3.h"
#include "game/AppendTimedEventLog2.h"
#include "game/AppendTimedEventLog1.h"
#include "game/AppendTimedEventLog0.h"
#include "game/AppendTimedEventLogEntry.h"
#include "game/AddFrozoComboTarget.h"
#include "game/SpawnFrozo.h"
#include "game/OrbitRing.h"
#include "game/AppendActorCode2ABox.h"
#include "game/AddCatchZoneRingRadius1.h"
#include "game/AddCatchZoneRingRadius0.h"
#include "game/SetCornerShotBase.h"
#include "game/SetCornerShotCorner.h"
#include "game/ComboTarget.h"
#include "game/SetBubbleGhostPointTier.h"
#include "game/OpAppendTimedEventLog2.h"
#include "game/OpAppendTimedEventLog1.h"
#include "game/OpAppendTimedEventLog0.h"
#include "game/OpNotifyActorSoundEvent.h"
#include "game/OpSetCornerShotSpread.h"
#include "game/OpSetCornerShotField4.h"
#include "game/OpAppendTimedEventLogEntry.h"
#include "game/OpSetCornerShotBase.h"
#include "game/OpSetCornerShotCorner.h"
#include "game/OpResetComboTarget.h"
#include "game/OpTriggerBubbleGhostEffect.h"
#include "game/OpSetExtraDataFlagBits0x1F.h"
#include "game/OpAppendActorCode2ABox.h"
#include "game/OpAppendTimedEventLog3.h"
#include "game/OpSetBubbleGhostTimes.h"
#include "game/OpAddFrozoComboTarget.h"
#include "game/OpSetBubbleGhostPointTier.h"
#include "game/OpSetComboTargetPoints.h"
#include "game/OpSetComboTargetOneShot.h"
#include "game/ResetTimedEventLogSet.h"
#include "game/InitChomp.h"
#include "game/AppendTimedEventPhase2.h"
#include "game/AppendTimedEventPhase1.h"
#include "game/AppendTimedEventPhase0.h"
#include "game/AppendTimedEventPhase3.h"
#include "game/AppendTimedEventPhaseLogEntry.h"
#include "game/InitClod.h"
#include "game/SetActorExtraDataByteField0x25.h"
#include "game/SetChompLaunch.h"
#include "game/OpAppendTimedEventPhase2.h"
#include "game/OpAppendTimedEventPhase1.h"
#include "game/OpAppendTimedEventPhase0.h"
#include "game/OpAppendTimedEventPhase3.h"
#include "game/OpAppendTimedEventPhaseLogEntry.h"
#include "game/OpSetClodLinkedActor.h"
#include "game/OpInitClod.h"
#include "game/OpSetChompLaunch.h"
#include "game/OpSetActorExtraDataByteField0x25.h"
#include "game/ResetTimedEventPhaseLogs.h"
#include "game/RenderSlotLink.h"
#include "game/InitActorLink.h"
#include "game/InitBomb.h"
#include "game/OpLinkRenderSlot.h"
#include "game/OpInitActorLink.h"
#include "game/OpEmpty471.h"
#include "game/InitTaskFromSpawnTemplate.h"
#include "game/UpdateDelayedEmitter.h"
#include "game/ParticleEmitter.h"
#include "game/QuadParticleTask.h"
#include "game/ParticleTask.h"
#include "game/ActorCode1FExtraData.h"
#include "game/OpSpawnTaskWithResolvedOffset.h"
#include "game/OpFindNthChildOfType.h"
#include <string.h>
#include "game/InitActorMotion.h"
#include "game/SpawnSalamanderController.h"
#include "game/SetSlotVec3Field.h"
#include "game/DinoBirdLists.h"
#include "game/AppendDinoBirdSecondPathPoint.h"
#include "game/AppendDinoBirdPathPoint.h"
#include "game/InitDinoBird.h"
#include "game/InitFrogLauncher.h"
#include "game/AppendMotionTrailActor.h"
#include "game/InitActorCode11Config.h"
#include "game/LinkActorPair.h"
#include "game/InitSpiderweb.h"
#include "game/AppendS32RingBufferEntry.h"
#include "game/SetCatchCreatureTier.h"
#include "game/AppendSecondTimedPoint.h"
#include "game/AppendTimedPoint.h"
#include "game/InitActorCode29.h"
#include "game/AddSalamanderComboTarget.h"
#include "game/Atan2Poly.h"
#include "game/MotionTrailBuffer.h"
#include "game/SetActorExtraDataVec3Field0x54.h"
#include "game/IsSpiderwebPicked.h"
#include "game/SinPoly.h"
#include "game/OpAppendMotionTrailActor.h"
#include "game/OpSetCatchCreatureTier.h"
#include "game/OpInitActorMotion.h"
#include "game/OpSlotGroundPosition.h"
#include "game/OpAddSalamanderComboTarget.h"
#include "game/OpAppendS32RingBufferEntry.h"
#include "game/OpAddDinoBirdComboTarget.h"
#include "game/OpAddDinoBirdLastSegmentChoice.h"
#include "game/OpIsSpiderwebPicked.h"
#include "game/OpSpawnSalamanderController.h"
#include "game/MathConstants.h"
#include "game/ForwardVoidCallToResetSpawnParamRecordCluster.h"
#include "game/ForwardVoidCallToResetTimedEventLog.h"
#include "game/OpPlaceActorAtOffset.h"
#include "game/OpAllocTaskAndApplyExtendedSpawnFields1.h"
#include "game/OpSpawnQuadParticleTask.h"
#include "game/OpAllocTaskAndApplySpawnTemplate.h"
#include "game/OpAllocTaskWithRateBlockAndSpawnTemplate.h"
#include "game/OpAppendMotionFrame.h"
#include "game/OpAppendMotionTrailHistoryEntries.h"
#include "game/OpAppendPositionHistory.h"
#include "game/OpAppendTrailBufferEntry.h"
#include "game/OpInitActorCode42.h"
#include "game/OpApplyAxisAngleRotationToTaskSlots.h"
#include "game/OpClearActorCode35Set.h"
#include "game/OpSetCurrentComboTargetPoints.h"
#include "game/OpInitActorCode11Config.h"
#include "game/OpInitTinyTee.h"
#include "game/OpInitBomb.h"
#include "game/OpAppendSecondTimedPoint.h"
#include "game/OpAppendTimedPoint.h"
#include "game/OpAppendDinoBirdSecondPathPoint.h"
#include "game/OpAppendDinoBirdPathPoint.h"
#include "game/OpInitFrogLauncher.h"
#include "game/OpLookupToSetCurrentActorContext.h"
#include "game/OpSpawnFrozo.h"
#include "game/OpInitBlackHolePair.h"
#include "game/OpThreeLookupsOneFloatClampNegative1.h"
#include "game/OpThreeLookupsOneFloatClampNegative2.h"
#include "game/OpAddBlackHoleIdleFramePair.h"
#include "game/OpAppendPairedTimedEvent1.h"
#include "game/OpTwoLookupsWithOffsetAndResult1.h"
#include "game/OpInitDinoBird.h"
#include "game/OpAddCatchZoneRingRadius.h"
#include "game/OpGetSceneElementField0x70Component.h"
#include "game/OpInitBubbleGhost.h"
#include "game/OpInitActorCode2D.h"
#include "game/OpInitActorCode33.h"
#include "game/OpInitActorCode3B.h"
#include "game/OpInitChomp.h"
#include "game/OpInitBubbleTower.h"
#include "game/OpInitSwitch.h"
#include "game/OpIsInLocalBox.h"
#include "game/OpIsInLocalRadius.h"
#include "game/OpResetLinkedActorList.h"
#include "game/OpResetTimedEventLogSet.h"
#include "game/OpResetTimedEventPhaseLogs.h"
#include "game/OpResetTrailBufferAndComputeScale.h"
#include "game/OpInitSpiderweb.h"
#include "game/OpSetCannonRange.h"
#include "game/OpSetBubbleTowerParams.h"
#include "game/OpSetBlackHoleLaunchSpeed.h"
#include "game/OpSetSceneViewLookAt.h"
#include "game/OpSetBubbleGhostLaunch.h"
#include "game/OpSetTaskParticleSpin.h"
#include "game/OpSetTrailBufferPairKindsAndMode.h"
#include "game/OpStartCameraBlendBetweenEyes.h"
#include "game/OpStartSceneLightFade.h"
#include "game/OpStartSceneViewDuel.h"
#include "game/OpStartSceneViewShake.h"
#include "game/OpStartTimedSequence.h"

/* The actor in a script's 1-based actor slot. */
static inline Actor *ActorInSlot(s32 slot) {
    return g_actorTable[slot - 1];
}


/**
 * @note Address: 0x8002C040
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Decrements the stack[-1] actor's counter byte
 * (DecrementActorCounterByte0x32).
 */
void OpDecrementActorCounterByte0x32(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x32(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C064
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Increments the stack[-1] actor's counter byte
 * (IncrementActorCounterByte0x32).
 */
void OpIncrementActorCounterByte0x32(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x32(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C088
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitTinyTee for the stack[-11] actor with link stack[-10], event
 * stack[-9], child kind stack[-8], and the shapeIndex of each of the seven
 * actors stack[-7..-1].
 */
void OpInitTinyTee(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitTinyTee(
        (Actor *) argStack[-11], (Actor *) argStack[-10], argStack[-9], argStack[-8],
        ((Actor *) argStack[-7])->shapeIndex, ((Actor *) argStack[-6])->shapeIndex,
        ((Actor *) argStack[-5])->shapeIndex, ((Actor *) argStack[-4])->shapeIndex,
        ((Actor *) argStack[-3])->shapeIndex, ((Actor *) argStack[-2])->shapeIndex,
        ((Actor *) argStack[-1])->shapeIndex);
}

/**
 * @note Address: 0x8002C110
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the kind of the stack[-3] owner's task stack[-2] (-1: all four) to
 * stack[-1].
 */
void OpSetTaskField0C(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->kind = stack[-1];
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->kind = stack[-1];
    }
}

/**
 * @note Address: 0x8002C198
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ReleasePoolNodeFromScene(stack[-1]).
 */
void OpReleasePoolNodeFromScene(KeroFiber *unused, void *ctx) {
    ReleasePoolNodeFromScene(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C1BC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns AllocActorType8Kind12(stack[-1]).
 */
void OpAllocActorType8Kind12(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocActorType8Kind12(stack[-1]);
}

/**
 * @note Address: 0x8002C1F0
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetActorExtraDataShortField0x28 with the stack[-2] actor and
 * stack[-1].
 */
void OpSetActorExtraDataShortField0x28(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorExtraDataShortField0x28((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C218
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Appends a motion frame to the stack[-4] actor: the stack[-3] actor's
 * shapeIndex as the frame, held stack[-2] seconds, with mode stack[-1].
 *
 * Not byte-identical: retail loads the float argument before the others
 * (scheduling).
 */
void OpAppendMotionFrame(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    AppendMotionFrame((void *) argStack[-4], ((Actor *) argStack[-3])->shapeIndex, *(f32 *) &argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002C250
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ReleaseActorPoolNode on the stack[-1] node reference.
 */
void OpReleaseActorPoolNode(KeroFiber *unused, void *ctx) {
    ReleaseActorPoolNode((void **) *(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C274
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns AllocChildActorWithShapeRecordBuffer for the stack[-1] parent.
 */
void OpAllocChildActorWithShapeRecordBuffer(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocChildActorWithShapeRecordBuffer((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002C2A8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the current language (GetLanguage).
 */
void SetResultToCurrentLanguage(KeroFiber *dest, void *stack) {
    dest->result = GetLanguage();
}

/**
 * @note Address: 0x8002C2D8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Settles the stack[-1] actor onto the ground at its own position
 * (SettleYOnGround); does nothing for NULL.
 */
void OpSettleYOnGround(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *ctx = (void *) stack[-1];

    if (ctx != NULL) {
        SettleYOnGround((Actor *) ctx, &((Actor *) ctx)->pos);
    }
}

/**
 * @note Address: 0x8002C308
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Sets LEVEL_FLAG_SCRIPT_CAMERA in g_levelData->flags when stack[-1] is
 * nonzero, and clears it otherwise.
 */
void OpSetScriptCamera(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-1] != 0) {
        g_levelData->flags |= LEVEL_FLAG_SCRIPT_CAMERA;
    } else {
        g_levelData->flags &= ~LEVEL_FLAG_SCRIPT_CAMERA;
    }
}

/**
 * @note Address: 0x8002C33C
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Makes the stack[-2] actor a code 0x42 actor
 * (InitCtxSubtypeAndAllocExtraData). A nonzero stack[-1] becomes its
 * points; with bit 0x8000 set, the low 15 bits are stored and multiplier is
 * set to 1. Does nothing for a NULL actor.
 */
void OpInitActorCode42(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *actor = (Actor *) argStack[-2];
    s32 flags;

    if (actor == NULL) {
        return;
    }

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_42);

    flags = argStack[-1];
    if (flags != 0) {
        if (flags & 0x8000) {
            ((ActorCode1FExtraData *) actor->extraData)->points = flags & 0x7FFF;
            ((ActorCode1FExtraData *) actor->extraData)->multiplier = 1;
        } else {
            ((ActorCode1FExtraData *) actor->extraData)->points = (u16) flags;
        }
    }
}

/**
 * @note Address: 0x8002C3C4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the stack[-1] actor as the catcher of the stack[-2] code 0x41 actor
 * (SetActorCode41Catcher).
 */
void OpSetActorCode41Catcher(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorCode41Catcher((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002C3EC
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Returns whether the stack[-1] actor is in the XZ box (min/max X, min/max
 * Z: stack[-5..-2]) around (stack[-7], 0, stack[-6]) in the stack[-8]
 * node's local space.
 *
 * Not byte-identical: retail loads the 0.0f constant before the four floats
 * (scheduling).
 */
void OpIsInLocalBox(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;
    f32 b = *(f32 *) &argStack[-5];
    f32 c = *(f32 *) &argStack[-4];
    f32 d = *(f32 *) &argStack[-3];
    f32 e = *(f32 *) &argStack[-2];

    pos.x = *(f32 *) &argStack[-7];
    pos.y = 0.0f;
    pos.z = *(f32 *) &argStack[-6];

    record->result = IsInLocalBox((Actor *) argStack[-8], &pos, b, c, d, e, (Actor *) argStack[-1]);
}

/**
 * @note Address: 0x8002C454
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns whether the stack[-1] actor is within radius stack[-2] of
 * (stack[-4], 0, stack[-3]) in the stack[-5] node's local space.
 *
 * Not byte-identical: retail loads the 0.0f constant one instruction
 * earlier (scheduling).
 */
void OpIsInLocalRadius(KeroFiber *record, void *stack) {
    f32 y = 0.0f;
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-4];
    pos.y = y;
    pos.z = *(f32 *) &argStack[-3];

    record->result = IsInLocalRadius((Actor *) argStack[-5], &pos, *(f32 *) &argStack[-2], (Actor *) argStack[-1]);
}

/**
 * @note Address: 0x8002C4B0
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitActorCode41 for the stack[-2] actor with stack[-1].
 */
void OpInitActorCode41(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitActorCode41((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C4E8
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Calls StartTimedSequence on the stack[-5] actor with parent stack[-4] and
 * offset (stack[-3], stack[-2], stack[-1]).
 */
void OpStartTimedSequence(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    StartTimedSequence((Actor *) argStack[-5], (Actor *) argStack[-4], &pos);
}

/**
 * @note Address: 0x8002C52C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendActorCode40Record with stack[-4..-1].
 */
void OpAppendActorCode40Record(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendActorCode40Record(stack[-4], stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C560
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitActorCode40 for the stack[-1] node.
 */
void OpInitActorCode40(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitActorCode40((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002C594
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Restores scene light stack[-1]'s full-intensity color.
 */
void OpRestoreSceneLightColor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    RestoreSceneLightColor(g_scene->lights, stack[-1]);
}

/**
 * @note Address: 0x8002C5C0
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Fades scene light stack[-4]'s intensity from stack[-3] to stack[-2] over
 * duration stack[-1].
 */
void OpStartSceneLightFade(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartSceneLightFade(g_scene->lights, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                        *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002C5FC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ProjectActorDecal with the scene's octree, stack[-2] and the float
 * stack[-1].
 *
 * NonMatching: 4 bytes longer than retail; not investigated.
 */
void OpProjectActorDecal(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ProjectActorDecal((void *) g_scene->octree, (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002C630
 * @note Size: 0x13C
 * @note Match: 99.62% (fuzzy)
 *
 * Allocates a particle task (UpdateParticleBoxEmitter, stride 0x70) of
 * stack[-2] particles at the stack[-4] actor's position, stores it in that
 * actor's particleTasks[stack[-3]], and applies spawn template resource
 * stack[-1] and binds it to the actor. If the stack[-5] actor is non-NULL,
 * sets the task's prevPos to (scale.x * X extent, 1.0, scale.z * Z extent)
 * of that actor (even when the allocation failed) and copies its pos and
 * rot to the stack[-4] actor.
 *
 * NonMatching: scheduling of the extent math around the 1.0f load, and the
 * rot copy's load/store pairing.
 */
void OpAllocTaskWithRateBlockAndSpawnTemplate(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-4];
    s32 index = argStack[-3];
    ParticleTask *task = AllocTask(argStack[-2], &base->pos, UpdateParticleBoxEmitter, 0, 0x70);
    void *src;

    *(void **) ((u8 *) base + 0x68 + index * 4) = task;

    if (task != NULL) {
        ApplySpawnTemplateToTask(task, GetKeroResource(record->vm, argStack[-1]));
        task->bounds = base;
    }

    src = (void *) argStack[-5];
    if (src != NULL) {
        Actor *s = (Actor *) src;
        f32 v2c = s->extentMax.x;
        f32 v20 = s->extentMin.x;
        f32 v68 = s->scale.x;
        f32 diff1 = v2c - v20;
        f32 v34 = s->extentMax.z;
        f32 v28 = s->extentMin.z;
        f32 v70 = s->scale.z;
        f32 rate1 = v68 * diff1;
        f32 c = 1.0f;
        f32 diff2 = v34 - v28;

        task->prevPos.x = rate1;

        {
            f32 rate2 = v70 * diff2;

            task->prevPos.y = c;
            task->prevPos.z = rate2;
        }

        base->pos = s->pos;
        base->rot[0] = s->rot[0];
        base->rot[1] = s->rot[1];
        base->rot[2] = s->rot[2];
    }
}

/**
 * @note Address: 0x8002C76C
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * When stack[-4] is 0, sets the cone of the stack[-3] owner's task
 * stack[-2] (-1: all four) to stack[-1].
 */
void OpSetTaskCone(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                switch (stack[-4]) {
                case 0:
                    owner->tasks[i]->cone = value;
                    break;
                }
            }
        }
    } else if (owner->tasks[index] != NULL) {
        switch (stack[-4]) {
        case 0:
            owner->tasks[index]->cone = value;
            break;
        }
    }
}

/**
 * @note Address: 0x8002C82C
 * @note Size: 0x164
 * @note Match: 100.00% (fuzzy)
 *
 * If the stack[-1] actor is non-NULL, allocates a quad particle task
 * (UpdateQuadParticleEmitter, StepQuadParticles, stride 0x5C) of stack[-3]
 * particles at the stack[-5] actor's position, stores it in that actor's
 * particleTasks[stack[-4]], and fills it from QuadParticleTemplate resource
 * stack[-2] (rolls in radians): animated (table 3, 6 frame rows, delay 2),
 * textured from the stack[-1] actor's shape, kind 0x10.
 *
 * Not byte-identical: retail hoists the `li r0,0x10` for `kind` between the
 * PI_F/180 loads. `k2` is declared in the outer block to match retail's
 * float registers.
 */
void OpAllocTaskAndApplyExtendedSpawnFields1(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-5];
    s32 index = argStack[-4];
    Actor *actor = (Actor *) argStack[-1];

    if (actor != NULL) {
        f32 k2;
        QuadParticleTask *task = AllocTask(argStack[-3], &base->pos, UpdateQuadParticleEmitter, (s32) StepQuadParticles, 0x5C);

        *(void **) ((u8 *) base + 0x68 + index * 4) = task;

        if (task != NULL) {
            QuadParticleTemplate *tmpl;
            f32 k1;

            task->table = 3;
            task->frameRows = 6;
            task->frameDelay = 2;

            tmpl = GetKeroResource(record->vm, argStack[-2]);

            task->emitRate = tmpl->emitRate;
            k1 = PI_F;
            k2 = 180.0f;
            task->life = tmpl->life;
            task->lifeSpread = tmpl->lifeSpread;
            task->cone = tmpl->cone;
            task->field58 = tmpl->field14;
            task->speed = tmpl->speed;
            task->speedEnd = tmpl->speedEnd;
            task->gravity = tmpl->gravity;
            task->gravityEnd = tmpl->gravityEnd;
            task->size = tmpl->size;
            task->sizeEnd = tmpl->sizeEnd;
            task->roll = k1 * tmpl->roll / k2;
            task->rollSpread = k1 * tmpl->rollSpread / k2;
            task->alpha = tmpl->alpha;
            task->alphaSpread = tmpl->alphaSpread;
            task->alphaEnd = tmpl->alphaEnd;
            task->vertexArray = (u16) tmpl->vertexArray;
            task->bounds = base;

            {
                u16 idx = actor->shapeIndex;
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                task->textureName = shape->firstPrimitive.textureId;
            }
            task->kind = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002C990
 * @note Size: 0xB8
 * @note Match: 97.87% (fuzzy)
 *
 * ORs stack[-1] into the drawFlags of the stack[-3] actor's quad particle
 * task stack[-2] (-1: all four); does nothing for a NULL actor.
 *
 * NonMatching: register allocation only. The second pair is reached by
 * advancing `pair` by 8, as retail addresses it.
 */
void OpSetTaskDrawFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *base = (Actor *) stack[-3];
    s32 index;
    QuadParticleTask *target;

    if (base == NULL) {
        return;
    }

    index = stack[-2];

    if (index == -1) {
        void **pair = (void **) base->particleTasks;

        target = pair[0];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }

        pair = (void **) ((u8 *) pair + 8);

        target = pair[0];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
    } else {
        target = (QuadParticleTask *) base->particleTasks[index];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
    }
}

/**
 * @note Address: 0x8002CA48
 * @note Size: 0x154
 * @note Match: 100.00% (fuzzy)
 *
 * If the stack[-1] actor is non-NULL, allocates a quad particle task
 * (UpdateQuadParticleEmitter, StepQuadParticles, stride 0x5C) of stack[-3]
 * particles at the stack[-5] actor's position, stores it in that actor's
 * particleTasks[stack[-4]], and fills it from QuadParticleTemplate resource
 * stack[-2] (rolls in radians): table 2, textured from the stack[-1]
 * actor's shape, kind 0x10.
 *
 * Not byte-identical: retail hoists the `li r0,0x10` for `kind` between the
 * PI_F/180 loads. `k2` is declared in the outer block to match retail's
 * float registers.
 */
void OpSpawnQuadParticleTask(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-5];
    s32 index = argStack[-4];
    Actor *actor = (Actor *) argStack[-1];

    if (actor != NULL) {
        f32 k2;
        QuadParticleTask *task = AllocTask(argStack[-3], &base->pos, UpdateQuadParticleEmitter, (s32) StepQuadParticles, 0x5C);

        *(void **) ((u8 *) base + 0x68 + index * 4) = task;

        if (task != NULL) {
            QuadParticleTemplate *tmpl;
            f32 k1;

            task->table = 2;

            tmpl = GetKeroResource(record->vm, argStack[-2]);

            task->emitRate = tmpl->emitRate;
            k1 = PI_F;
            k2 = 180.0f;
            task->life = tmpl->life;
            task->lifeSpread = tmpl->lifeSpread;
            task->cone = tmpl->cone;
            task->field58 = tmpl->field14;
            task->speed = tmpl->speed;
            task->speedEnd = tmpl->speedEnd;
            task->gravity = tmpl->gravity;
            task->gravityEnd = tmpl->gravityEnd;
            task->size = tmpl->size;
            task->sizeEnd = tmpl->sizeEnd;
            task->roll = k1 * tmpl->roll / k2;
            task->rollSpread = k1 * tmpl->rollSpread / k2;
            task->alpha = tmpl->alpha;
            task->alphaSpread = tmpl->alphaSpread;
            task->alphaEnd = tmpl->alphaEnd;
            task->vertexArray = (u16) tmpl->vertexArray;
            task->bounds = base;

            {
                u16 idx = actor->shapeIndex;
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                task->textureName = shape->firstPrimitive.textureId;
            }
            task->kind = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002CB9C
 * @note Size: 0xBC
 * @note Match: 100.00% (fuzzy)
 *
 * If the stack[-1] actor is non-NULL, allocates a particle task with no
 * tick (stride 0x70) of stack[-3] particles at the stack[-5] actor's
 * position, stores it in that actor's particleTasks[stack[-4]], applies
 * spawn template resource stack[-2], and binds it to the actor. Uses the
 * stack[-1] actor's shape texture when vertexArray is 0, and sets kind 0xF.
 */
void OpAllocTaskAndApplySpawnTemplate(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-5];
    s32 index = argStack[-4];
    Actor *actor = (Actor *) argStack[-1];

    if (actor != NULL) {
        ParticleTask *task = AllocTask(argStack[-3], &base->pos, NULL, 0, 0x70);

        *(void **) ((u8 *) base + 0x68 + index * 4) = task;

        if (task != NULL) {
            ApplySpawnTemplateToTask(task, GetKeroResource(record->vm, argStack[-2]));
            task->bounds = base;

            if (task->vertexArray == 0) {
                u16 idx = actor->shapeIndex;
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                task->textureName = shape->firstPrimitive.textureId;
            }
            task->kind = 0xF;
        }
    }
}

/**
 * @note Address: 0x8002CC58
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Moves the stack[-5] actor to the stack[-4] actor's position plus
 * (stack[-3], stack[-2], stack[-1]); does nothing if either is NULL.
 */
void OpPlaceActorAtOffset(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *src = (Actor *) argStack[-4];
    Actor *dst = (Actor *) argStack[-5];

    if (src == NULL) {
        return;
    }
    if (dst == NULL) {
        return;
    }

    dst->pos.x = src->pos.x + *(f32 *) &argStack[-3];
    dst->pos.y = src->pos.y + *(f32 *) &argStack[-2];
    dst->pos.z = src->pos.z + *(f32 *) &argStack[-1];
}

/**
 * @note Address: 0x8002CCA4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Appends (stack[-3], stack[-2], stack[-1]) to the stack[-4] actor's
 * position history.
 */
void OpAppendPositionHistory(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    AppendPositionHistory((Actor *) argStack[-4], &pos);
}

/**
 * @note Address: 0x8002CCE4
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitActorCode3A on the stack[-4] actor with angle stack[-3] and the
 * floats stack[-2] and stack[-1].
 */
void OpInitActorCode3A(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitActorCode3A((Actor *) stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CD18
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Returns component stack[-1] (0 x, 1 y, 2 z) of scene view stack[-2]'s
 * camera eye as raw float bits; any other component leaves the result
 * unchanged.
 */
void OpGetSceneElementField0x70Component(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 index = argStack[-2];
    s32 code = argStack[-1];
    SceneView *base = &g_scene->views[index];

    switch (code) {
        case 0:
            record->result = *(s32 *) &base->camera.eye.x;
            break;
        case 1:
            record->result = *(s32 *) &base->camera.eye.y;
            break;
        case 2:
            record->result = *(s32 *) &base->camera.eye.z;
            break;
    }
}

/**
 * @note Address: 0x8002CD78
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the stack[-2] cannon's range to stack[-1].
 */
void OpSetCannonRange(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetCannonRange((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002CDA0
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AddCannonPart with stack[-3], stack[-2] and the float stack[-1].
 */
void OpAddCannonPart(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddCannonPart(stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CDD0
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitActorCode3B for the stack[-4] actor with the float stack[-3]
 * and the yaw and pitch stack[-2] and stack[-1].
 */
void OpInitActorCode3B(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitActorCode3B((Actor *) argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002CE14
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Starts the active view's close orbit camera around the stack[-1] actor;
 * does nothing for NULL.
 */
void OpStartCloseOrbitCamera(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-1] != 0) {
        StartSceneViewCloseOrbit(g_scene->activeView, (Actor *) stack[-1]);
    }
}

/**
 * @note Address: 0x8002CE48
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the level's effect actor stack[-1], made on first use.
 */
void OpGetLevelEffectActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) GetLevelEffectActor(stack[-1]);
}

/**
 * @note Address: 0x8002CE7C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Hands scene view stack[-2] over to the stack[-3] actor
 * (HandOverSceneView), copying the camera when stack[-1] is set.
 */
void OpHandOverSceneView(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    HandOverSceneView(g_scene, (Actor *) stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CEB0
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Starts scene view stack[-2] for the stack[-3] owner (StartSceneView),
 * copying the camera when stack[-1] is set.
 */
void OpStartSceneView(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    StartSceneView(g_scene, (Actor *) stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CEE4
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns GetActorExtraDataIntField0x24 for the stack[-1] actor.
 */
void OpGetActorExtraDataIntField0x24(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetActorExtraDataIntField0x24((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002CF18
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetSceneViewLookAt on the active view with stack[-8], stack[-7] and
 * the points (stack[-6..-4]) and (stack[-3..-1]).
 */
void OpSetSceneViewLookAt(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v1, v2;

    v1.x = *(f32 *) &argStack[-6];
    v1.y = *(f32 *) &argStack[-5];
    v1.z = *(f32 *) &argStack[-4];
    v2.x = *(f32 *) &argStack[-3];
    v2.y = *(f32 *) &argStack[-2];
    v2.z = *(f32 *) &argStack[-1];

    SetSceneViewLookAt(g_scene->activeView, argStack[-8], argStack[-7], &v1, &v2);
}

/**
 * @note Address: 0x8002CF84
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the stack[-1] actor's vecB.x, truncated to an integer.
 */
void OpExtraDataFloatField0x2C(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    dest->result = (s32) actor->vecB.x;
}

/**
 * @note Address: 0x8002CFA8
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Starts the active view's duel camera (StartSceneViewDuel): target
 * stack[-8], partner stack[-7], radius, angle, height, lift and blend
 * stack[-6..-2], keep-view flag stack[-1].
 */
void OpStartSceneViewDuel(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartSceneViewDuel(g_scene->activeView, (Actor *) argStack[-8], (Actor *) argStack[-7], *(f32 *) &argStack[-6],
                *(f32 *) &argStack[-5], *(f32 *) &argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002CFF4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Blends the active view's camera from the stack[-5] actor to the stack[-4]
 * target (StartCameraBlendBetweenEyes), with near and far distance and
 * duration stack[-3..-1].
 */
void OpStartCameraBlendBetweenEyes(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartCameraBlendBetweenEyes(g_scene->activeView, (Actor *) argStack[-5], (Actor *) argStack[-4], *(f32 *) &argStack[-3],
                *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D034
 * @note Size: 0x2F8
 * @note Match: 97.55% (fuzzy)
 *
 * Turns the spawn velocities of the stack[-6] actor's particle task
 * stack[-4] (-1: all four) by the angles stack[-3..-1] in degrees, and sets
 * PARTICLE_TASK_ROTATE_VELOCITY. For all four, it rotates about the
 * stack[-5] actor's rot axes (AxisAngleToMtx44), read even when that actor
 * is NULL; for one task, it uses RotXToMtx44/RotYToMtx44/RotZToMtx44. Does
 * nothing for a NULL stack[-6].
 *
 * NonMatching: register allocation across axisBase/iter/task, and 4 bytes
 * of length. Each path is duplicated on stack[-5] as in retail; `mtx` is an
 * AlignedMtx44 to reproduce retail's realigned stack frame.
 */
void OpApplyAxisAngleRotationToTaskSlots(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *iterBase = (Actor *) argStack[-6];
    Actor *axisBase = (Actor *) argStack[-5];
    s32 selector = argStack[-4];
    AlignedMtx44 mtx;

    if (iterBase == NULL) {
        return;
    }

    if (selector == -1) {
        s32 i;
        Actor *iter = iterBase;

        if (axisBase != NULL) {
            for (i = 0; i < 4; i++) {
                ParticleTask *task = iter->particleTasks[0];

                if (task != NULL) {
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[0], PI_F * *(f32 *) &argStack[-3] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[1], PI_F * *(f32 *) &argStack[-2] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[2], PI_F * *(f32 *) &argStack[-1] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
                }
                iter = (Actor *) ((u8 *) iter + 4);
            }
        } else {
            iter = iterBase;
            for (i = 0; i < 4; i++) {
                ParticleTask *task = iter->particleTasks[0];

                if (task != NULL) {
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[0], PI_F * *(f32 *) &argStack[-3] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[1], PI_F * *(f32 *) &argStack[-2] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[2], PI_F * *(f32 *) &argStack[-1] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
                }
                iter = (Actor *) ((u8 *) iter + 4);
            }
        }
        return;
    }

    if (axisBase != NULL) {
        ParticleTask *task = iterBase->particleTasks[selector];

        if (task != NULL) {
            RotXToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-3] / 180.0f);
            RotYToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-2] / 180.0f);
            RotZToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-1] / 180.0f);
            ConcatMtx44(task->transform, task->transform, mtx.m);
            task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
        }
    } else {
        ParticleTask *task = iterBase->particleTasks[selector];

        if (task != NULL) {
            RotXToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-3] / 180.0f);
            RotYToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-2] / 180.0f);
            RotZToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-1] / 180.0f);
            ConcatMtx44(task->transform, task->transform, mtx.m);
            task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
        }
    }
}

/**
 * @note Address: 0x8002D32C
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the hook of the stack[-2] actor's particle task stack[-1] to
 * InterpolateEasedValue, without a NULL check.
 */
void OpInstallEasedValueInterpolator(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ParticleTask **channels = ((Actor *) stack[-2])->particleTasks;
    ParticleTask *target = channels[stack[-1]];

    *(void **) &target->hook = (void *) InterpolateEasedValue;
}

/**
 * @note Address: 0x8002D350
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Gives the stack[-3] actor's particle task stack[-2] a spin of stack[-1]
 * degrees (stored in rollSpread as radians) and the SpinParticleEaseOut
 * hook; does nothing if the actor or the task is NULL.
 */
void OpSetTaskParticleSpin(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *iterBase = (Actor *) argStack[-3];
    ParticleTask *task;

    if (iterBase == NULL) {
        return;
    }

    task = iterBase->particleTasks[argStack[-2]];
    if (task == NULL) {
        return;
    }

    task->rollSpread = 3.1415927f * *(f32 *) &argStack[-1] / 180.0f;
    *(void **) &task->hook = (void *) SpinParticleEaseOut;
}

/**
 * @note Address: 0x8002D39C
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Has the stack[-2] carrier try to pick up the stack[-1] item
 * (TryPickUpItem).
 */
void OpTryPickUpItem(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TryPickUpItem((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D3C4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitActorCode37Link with the stack[-2] owner and the stack[-1]
 * partner.
 */
void OpInitActorCode37Link(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitActorCode37Link((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D3EC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ResetLinkedActorList with the actors stack[-4..-1].
 */
void OpResetLinkedActorList(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    ResetLinkedActorList((Actor *) argStack[-4], (Actor *) argStack[-3], (Actor *) argStack[-2], (Actor *) argStack[-1]);
}

/**
 * @note Address: 0x8002D420
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears the code 0x35 actor set (ClearActorCode35Set).
 */
void OpClearActorCode35Set(KeroFiber *record, void *stack) {
    ClearActorCode35Set();
}

/**
 * @note Address: 0x8002D440
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Registers the stack[-1] actor as a code 0x35 actor (InitActorCode35).
 */
void OpInitActorCode35(KeroFiber *unused, void *ctx) {
    InitActorCode35(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D464
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns g_levelData->activePlayer.
 */
void OpGetActivePlayer(KeroFiber *dest, void *stack) {
    dest->result = g_levelData->activePlayer;
}

/**
 * @note Address: 0x8002D474
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets the active scene view's duelOrbit to stack[-1].
 */
void OpSetViewDuelOrbit(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_scene->activeView->duelOrbit = *(s32 *) (end - 4);
}


/**
 * @note Address: 0x8002D488
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Shakes the active view (StartSceneViewShake) with tag stack[-4] and the
 * right and up amplitudes and duration stack[-3..-1].
 */
void OpStartSceneViewShake(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartSceneViewShake(g_scene->activeView, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D4C4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Starts the stack[-1] turning actor turning (StartTurningActor).
 */
void OpStartTurningActor(KeroFiber *unused, void *ctx) {
    StartTurningActor(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D4E8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Puts the stack[-1] turning actor back to its saved orientation and stops
 * it (ResetTurningActor).
 */
void OpResetTurningActor(KeroFiber *unused, void *ctx) {
    ResetTurningActor(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D50C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Makes the stack[-1] actor a turning actor (InitTurningActor).
 */
void OpInitTurningActor(KeroFiber *unused, void *ctx) {
    InitTurningActor(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D530
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Returns the stack[-1] mystery space's radius, truncated to an integer.
 */
void OpGetMysterySpaceRadius(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) GetMysterySpaceRadius((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D570
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls SetActorPosFromExtraData with source stack[-3], dest stack[-2] and
 * lift stack[-1].
 */
void OpSetActorPosFromExtraData(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorPosFromExtraData((Actor *) stack[-3], (Actor *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D5A0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] mystery space's bob mode to stack[-1].
 */
void OpSetMysterySpaceBobMode(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetMysterySpaceBobMode((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D5C8
 * @note Size: 0x34
 *
 * Returns the stack[-1] mystery space's kind.
 */
void OpGetMysterySpaceKind(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetMysterySpaceKind((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D5FC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetMysterySpacePrize(stack[-2], stack[-1]).
 */
void OpSetMysterySpacePrize(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetMysterySpacePrize(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D624
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * stack[0] is the argument count. With 2, sets up the actor in slot
 * stack[-2] as a mystery space without a decal (InitMysterySpaceNoDecal);
 * with 3, sets up the actor in slot stack[-3] linked to the one in slot
 * stack[-2] (InitMysterySpace). Both get the float stack[-1].
 *
 * stack[0] is read at each compare rather than cached, to match retail's
 * register allocation.
 */
void OpInitMysterySpace(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 idx1 = stack[-2];
    f32 dead = *(f32 *) &stack[-1];
    Actor *v1 = g_actorTable[idx1 - 1];

    if (stack[0] == 2) {
        InitMysterySpaceNoDecal(v1, dead);
    } else if (stack[0] == 3) {
        Actor *v2 = g_actorTable[stack[-3] - 1];

        InitMysterySpace(v2, v1, dead);
    }
}

/**
 * @note Address: 0x8002D68C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls SpawnGimmickModels.
 */
void OpSpawnGimmickModels(KeroFiber *record, void *stack) {
    SpawnGimmickModels();
}

/**
 * @note Address: 0x8002D6AC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns a roll of weighted table stack[-1] (RollWeightedTable).
 */
void OpRollWeightedTable(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = RollWeightedTable(stack[-1]);
}

/**
 * @note Address: 0x8002D6E0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls EmptyOp348Body, which does nothing.
 */
void OpEmpty348(KeroFiber *record, void *stack) {
    EmptyOp348Body();
}

/**
 * @note Address: 0x8002D700
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Adds outcome stack[-2] with weight stack[-1] to weighted table stack[-3].
 */
void OpAddWeightedRollOutcome(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddWeightedRollOutcome(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D730
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears every weighted roll table.
 */
void OpClearWeightedRollTables(KeroFiber *record, void *stack) {
    ClearWeightedRollTables();
}

/**
 * @note Address: 0x8002D750
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Makes the stack[-1] actor an alpha follower of the stack[-2] owner
 * (LinkAlphaFollower).
 */
void OpLinkAlphaFollower(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LinkAlphaFollower((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D778
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Returns InitActorCode33 for parent stack[-6] and actor stack[-5], with
 * template resource stack[-4] and position (stack[-3], stack[-2],
 * stack[-1]).
 */
void OpInitActorCode33(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    record->result = (s32) InitActorCode33((Actor *) argStack[-6], (Actor *) argStack[-5],
                                  (Actor51Template *) GetKeroResource(record->vm, argStack[-4]), &pos);
}

/**
 * @note Address: 0x8002D7E8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns ClassifySlotHeight for the stack[-1] actor.
 */
void OpClassifySlotHeight(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = ClassifySlotHeight((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D81C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns GetActorCode2DCenter for the stack[-1] actor.
 */
void OpGetActorCode2DCenter(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetActorCode2DCenter((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D850
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls SetActorCode2DLaunch on the stack[-3] actor with stack[-2] and the
 * float stack[-1].
 */
void OpSetActorCode2DLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorCode2DLaunch((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D880
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitActorCode2D for the actors in slots stack[-2] and stack[-3],
 * with the float stack[-1].
 */
void OpInitActorCode2D(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitActorCode2D(ActorInSlot(argStack[-2]), ActorInSlot(argStack[-3]), *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D8DC
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendPairedTimedEvent1 with the actors in slots stack[-3] and
 * stack[-2] and stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: retail loads the 1/30 constant before the slot
 * lookups (scheduling).
 */
void OpAppendPairedTimedEvent1(KeroFiber *record, void *stack) {

    s32 *argStack = (s32 *) stack;

    AppendPairedTimedEvent1(g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1], (1.0f / 30.0f) * (f32) argStack[-1]);
}

/**
 * @note Address: 0x8002D948
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AddBlackHoleIdleFramePair with the actors in slots stack[-3] and
 * stack[-2] and stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendPairedTimedEvent1.
 */
void OpAddBlackHoleIdleFramePair(KeroFiber *record, void *stack) {

    s32 *argStack = (s32 *) stack;

    AddBlackHoleIdleFramePair(g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1], (1.0f / 30.0f) * (f32) argStack[-1]);
}

/**
 * @note Address: 0x8002D9B4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetTimedEventLog.
 */
void ForwardVoidCallToResetTimedEventLog(KeroFiber *record, void *stack) {
    ResetTimedEventLog();
}

/**
 * @note Address: 0x8002D9D4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] black hole's launch speed to stack[-1].
 */
void OpSetBlackHoleLaunchSpeed(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetBlackHoleLaunchSpeed((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D9FC
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Sets up a black hole pair (InitBlackHolePair) from the actors in slots
 * stack[-6..-1]: the first hole, its aux and tag, then the second's.
 */
void OpInitBlackHolePair(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitBlackHolePair(g_actorTable[argStack[-6] - 1], g_actorTable[argStack[-5] - 1], g_actorTable[argStack[-4] - 1],
                g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1], g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DA70
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Releases the player held by the stack[-1] switch (ReleaseSwitchPlayer).
 */
void OpReleaseSwitchPlayer(KeroFiber *owner, void *stack) {
    ReleaseSwitchPlayer(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002DA94
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetSwitchFrontEffect on the stack[-2] actor with stack[-1].
 */
void OpSetSwitchFrontEffect(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetSwitchFrontEffect((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DABC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls SetSwitchLaunch on the stack[-3] actor with stack[-2] and the float
 * stack[-1].
 */
void OpSetSwitchLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetSwitchLaunch((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DAEC
 * @note Size: 0x70
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitSwitch for the button in slot stack[-4] and the parts in
 * slots stack[-3..-1].
 */
void OpInitSwitch(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *a = ActorInSlot(argStack[-4]);

    record->result = (s32) InitSwitch(a, ActorInSlot(argStack[-3]), ActorInSlot(argStack[-2]), ActorInSlot(argStack[-1]));
}

/**
 * @note Address: 0x8002DB5C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCatchZoneTable on the stack[-2] actor with stack[-1].
 */
void OpSetCatchZoneTable(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCatchZoneTable((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DB84
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * stack[0] is the argument count. With 1, sets the current combo target's
 * points to stack[-1]; with 2, arms the current combo target with the
 * stack[-2] actor and stack[-1] (ArmCurrentComboTarget).
 *
 * Written as if/else-if, not switch, to keep retail's compare order.
 */
void OpSetCurrentComboTargetPoints(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[0] == 1) {
        SetCurrentComboTargetPoints(argStack[-1]);
    } else if (argStack[0] == 2) {
        ArmCurrentComboTarget((Actor *) argStack[-2], argStack[-1]);
    }
}

/**
 * @note Address: 0x8002DBCC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Makes the actor in slot stack[-1] the current actor
 * (SetCurrentActorContext).
 */
void OpLookupToSetCurrentActorContext(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetCurrentActorContext(g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DC04
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetSpawnParamRecordCluster.
 */
void ForwardVoidCallToResetSpawnParamRecordCluster(KeroFiber *record, void *stack) {
    ResetSpawnParamRecordCluster();
}

/**
 * @note Address: 0x8002DC24
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendActorCode2ABox with table stack[-4], index stack[-3] and
 * half-extents stack[-2] (X) and stack[-1] (Z).
 */
void OpAppendActorCode2ABox(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendActorCode2ABox(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DC58
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Calls AddCatchZoneRingRadius0 (stack[-3] 0) or AddCatchZoneRingRadius1
 * (stack[-3] 1) with stack[-2] and the float stack[-1]; other values do
 * nothing.
 */
void OpAddCatchZoneRingRadius(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    switch (argStack[-3]) {
    case 0:
        AddCatchZoneRingRadius0(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    case 1:
        AddCatchZoneRingRadius1(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    }
}

/**
 * @note Address: 0x8002DCAC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Calls NotifyActorSoundEvent for the actor in slot stack[-1].
 */
void OpNotifyActorSoundEvent(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    NotifyActorSoundEvent(g_actorTable[stack[-1] - 1]);
}

/**
 * @note Address: 0x8002DCE4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotBase with the stack[-1] actor.
 */
void OpSetCornerShotBase(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotBase((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002DD08
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotCorner(stack[-1]).
 */
void OpSetCornerShotCorner(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotCorner(stack[-1]);
}

/**
 * @note Address: 0x8002DD2C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotSpread with the float stack[-1].
 */
void OpSetCornerShotSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotSpread(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD50
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotField4 with the float stack[-1].
 */
void OpSetCornerShotField4(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotField4(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD74
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] combo target's points to stack[-1]
 * (SetComboTargetPoints).
 */
void OpSetComboTargetPoints(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetComboTargetPoints((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DD9C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * ORs 0x10 into the combo target mode of the stack[-1] actor; no NULL
 * check.
 */
void OpSetComboTargetOneShot(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ActorCode1FExtraData *extraData = ((Actor *) stack[-1])->extraData;

    extraData->mode |= 0x10;
}

/**
 * @note Address: 0x8002DDBC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Resets the stack[-1] combo target (ResetComboTarget).
 */
void OpResetComboTarget(KeroFiber *owner, void *stack) {
    ResetComboTarget(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002DDE0
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sets the combo target mode of the stack[-1] actor to 1.
 */
void OpSetExtraDataFlagBits0x1F(KeroFiber *owner, void *stack) {
    Actor *actor = ((Actor **) stack)[-1];
    ActorCode1FExtraData *extraData = actor->extraData;

    extraData->mode = 1;
}

/**
 * @note Address: 0x8002DDFC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddFrozoComboTarget(stack[-2], stack[-1]).
 */
void OpAddFrozoComboTarget(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddFrozoComboTarget(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DE24
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Returns SpawnFrozo for the actor in slot stack[-1].
 */
void OpSpawnFrozo(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) SpawnFrozo(g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DE6C
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetBubbleTowerParams with the floats stack[-5..-1], converting
 * stack[-5] and stack[-3] from degrees to radians.
 *
 * Not byte-identical: retail loads both constants up front (scheduling).
 */
void OpSetBubbleTowerParams(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetBubbleTowerParams(PI_F * *(f32 *) &argStack[-5] / 180.0f, *(f32 *) &argStack[-4],
                PI_F * *(f32 *) &argStack[-3] / 180.0f, *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002DEB8
 * @note Size: 0x124
 * @note Match: 89.90% (fuzzy)
 *
 * Sets up the bubble tower (InitBubbleTower) from the actors in slots
 * stack[-17..-1], passing slot stack[-15] before slot stack[-16].
 */
void OpInitBubbleTower(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitBubbleTower(g_actorTable[argStack[-0x11] - 1], g_actorTable[argStack[-0xF] - 1], g_actorTable[argStack[-0x10] - 1],
                g_actorTable[argStack[-0xE] - 1], g_actorTable[argStack[-0xD] - 1], g_actorTable[argStack[-0xC] - 1],
                g_actorTable[argStack[-0xB] - 1], g_actorTable[argStack[-0xA] - 1], g_actorTable[argStack[-9] - 1],
                g_actorTable[argStack[-8] - 1], g_actorTable[argStack[-7] - 1], g_actorTable[argStack[-6] - 1],
                g_actorTable[argStack[-5] - 1], g_actorTable[argStack[-4] - 1], g_actorTable[argStack[-3] - 1],
                g_actorTable[argStack[-2] - 1], g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DFDC
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendTimedEventLogEntry with the float stack[-3], stack[-2] and
 * stack[-1].
 */
void OpAppendTimedEventLogEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLogEntry(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E008
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] bubble ghost's point tier to stack[-1].
 */
void OpSetBubbleGhostPointTier(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetBubbleGhostPointTier((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E030
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls TriggerBubbleGhostEffect on the stack[-1] actor.
 */
void OpTriggerBubbleGhostEffect(KeroFiber *owner, void *stack) {
    TriggerBubbleGhostEffect(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002E054
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Calls SetBubbleGhostLaunch with stack[-5], stack[-4], stack[-3] and the
 * floats stack[-2] and stack[-1].
 */
void OpSetBubbleGhostLaunch(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetBubbleGhostLaunch((void *) argStack[-5], argStack[-4], argStack[-3], *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E08C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Calls SetBubbleGhostTimes with the floats stack[-3..-1].
 */
void OpSetBubbleGhostTimes(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetBubbleGhostTimes(*(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E0B8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Returns InitBubbleGhost for the ghost in slot stack[-2] and the partner
 * in slot stack[-1].
 */
void OpInitBubbleGhost(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitBubbleGhost(g_actorTable[argStack[-2] - 1], g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E10C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog3 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: the int-to-float constant is this file's own pooled
 * double rather than retail's, and two loads are scheduled later.
 */
void OpAppendTimedEventLog3(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog3(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E16C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog2 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventLog2(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog2(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E1CC
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog1 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventLog1(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog1(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E22C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog0 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventLog0(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog0(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E28C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetTimedEventLogSet.
 */
void OpResetTimedEventLogSet(KeroFiber *record, void *stack) {
    ResetTimedEventLogSet();
}

/**
 * @note Address: 0x8002E2AC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetActorExtraDataByteField0x25 on the stack[-2] actor with
 * stack[-1].
 */
void OpSetActorExtraDataByteField0x25(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorExtraDataByteField0x25((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E2D4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetClodLinkedActor on the stack[-3] actor with stack[-2] and the
 * float stack[-1], which the callee ignores.
 */
void OpSetClodLinkedActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    SetClodLinkedActor((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E304
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Returns InitClod for the actor in slot stack[-10] with the points
 * (stack[-9..-7]), (stack[-6..-4]) and (stack[-3..-1]).
 *
 * The Vec locals are declared v1, v3, v2 and filled v3 first to match
 * retail's frame layout.
 */
void OpInitClod(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Vec v1, v3, v2;
    Actor *actor = g_actorTable[stack[-10] - 1];

    v3.x = *(f32 *) &stack[-3];
    v3.y = *(f32 *) &stack[-2];
    v3.z = *(f32 *) &stack[-1];
    v2.x = *(f32 *) &stack[-6];
    v2.y = *(f32 *) &stack[-5];
    v2.z = *(f32 *) &stack[-4];
    v1.x = *(f32 *) &stack[-9];
    v1.y = *(f32 *) &stack[-8];
    v1.z = *(f32 *) &stack[-7];

    dest->result = (s32) InitClod(actor, &v1, &v2, &v3);
}

/**
 * @note Address: 0x8002E3A0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendTimedEventPhaseLogEntry with the float stack[-3], stack[-2]
 * and stack[-1].
 */
void OpAppendTimedEventPhaseLogEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhaseLogEntry(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E3CC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls SetChompLaunch on the stack[-4] actor with stack[-3], stack[-2] and
 * the float stack[-1].
 */
void OpSetChompLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetChompLaunch((void *) stack[-4], stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E400
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Returns InitChomp for the actor in slot stack[-1].
 */
void OpInitChomp(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitChomp(g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E448
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase2 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase2(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase2(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E4A8
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase1 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase1(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase1(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E508
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase0 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase0(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase0(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E568
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase3 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase3(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase3(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E5C8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetTimedEventPhaseLogs.
 */
void OpResetTimedEventPhaseLogs(KeroFiber *record, void *stack) {
    ResetTimedEventPhaseLogs();
}

/**
 * @note Address: 0x8002E5E8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls InitBomb with stack[-2] and the float stack[-1].
 */
void OpInitBomb(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitBomb(argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E610
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls LinkRenderSlot with stack[-3], link stack[-2] and scale stack[-1].
 */
void OpLinkRenderSlot(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LinkRenderSlot((void *) stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E640
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls InitActorLink with the stack[-2] owner and the stack[-1] actor.
 */
void OpInitActorLink(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitActorLink((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002E668
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Does nothing.
 */
void OpEmpty471(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x8002E66C
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Allocates an emitter task (UpdateDelayedEmitter, UpdateEmitterParticles,
 * stride 0x70) of stack[-2] particles at the stack[-4] actor's position,
 * stores it in that actor's particleTasks[stack[-3]], and on success fills
 * it from spawn template resource stack[-1] (InitTaskFromSpawnTemplate) and
 * binds it to the actor.
 *
 * GetKeroResource is called in the argument list; a named local adds a
 * move.
 */
void OpSpawnTaskWithResolvedOffset(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *owner = (Actor *) stack[-4];
    s32 idx3 = stack[-3];
    void *task;

    task = AllocTask(stack[-2], &owner->pos, UpdateDelayedEmitter, (s32) UpdateEmitterParticles, 0x70);
    *(void **) ((u8 *) owner + idx3 * 4 + 0x68) = task;

    if (task != NULL) {
        InitTaskFromSpawnTemplate(task, GetKeroResource(dest->vm, stack[-1]));
        ((ParticleEmitter *) task)->bounds = owner;
    }
}


/**
 * @note Address: 0x8002E708
 * @note Size: 0x1A8
 * @note Match: 100% (fuzzy)
 *
 * Fills emitter task `task` from EmitterTemplate `tmpl`: kind 2, stride
 * 0x70, the template's rates, lifetimes, channels and colors (channel 3's
 * angles converted from degrees to radians), and marks every particle free
 * (age -1).
 */
void InitTaskFromSpawnTemplate(void *task, void *tmpl) {
    ParticleEmitter *t = (ParticleEmitter *) task;
    EmitterTemplate *s = (EmitterTemplate *) tmpl;
    s32 i;

    t->vertexArray = s->vertexArray;
    t->kind = 2;
    t->flags = 0;
    t->stride = 0x70;
    t->emitRate = s->emitRate;
    t->liveCount = 0;
    t->channel0Start = s->channel0Start;
    t->channel0Spread = s->channel0Spread;
    t->field44 = 0.0f;
    t->emitAccum = 0.0f;
    t->field4C = 0.0f;
    t->delay = s->delay;
    t->life = s->life;
    t->lifeSpread = s->lifeSpread;
    t->channel1Rate = s->channel1Rate;
    t->channel1Spread = s->channel1Spread;
    t->channel2Start = s->channel2Start;
    t->channel2End = s->channel2End;
    t->channel3Start = (3.1415927f * s->channel3Start) / 180.0f;
    t->channel3Spread = (3.1415927f * s->channel3Spread) / 180.0f;
    t->channel3End = (3.1415927f * s->channel3End) / 180.0f;
    t->colorAStart[0] = s->colorAStart[0];
    t->colorAStart[1] = s->colorAStart[1];
    t->colorAStart[2] = s->colorAStart[2];
    t->colorAStart[3] = s->colorAStart[3];
    t->colorASpread[0] = s->colorASpread[0];
    t->colorASpread[1] = s->colorASpread[1];
    t->colorASpread[2] = s->colorASpread[2];
    t->colorASpread[3] = s->colorASpread[3];
    t->colorAEnd[0] = s->colorAEnd[0];
    t->colorAEnd[1] = s->colorAEnd[1];
    t->colorAEnd[2] = s->colorAEnd[2];
    t->colorAEnd[3] = s->colorAEnd[3];
    t->colorBStart[0] = s->colorBStart[0];
    t->colorBStart[1] = s->colorBStart[1];
    t->colorBStart[2] = s->colorBStart[2];
    t->colorBStart[3] = s->colorBStart[3];
    t->colorBSpread[0] = s->colorBSpread[0];
    t->colorBSpread[1] = s->colorBSpread[1];
    t->colorBSpread[2] = s->colorBSpread[2];
    t->colorBSpread[3] = s->colorBSpread[3];
    t->colorBEnd[0] = s->colorBEnd[0];
    t->colorBEnd[1] = s->colorBEnd[1];
    t->colorBEnd[2] = s->colorBEnd[2];
    t->colorBEnd[3] = s->colorBEnd[3];

    /* through `task`, not `t`: retail keeps a second copy of the pointer */
    for (i = 0; i < t->count; i++) {
        ((ParticleEmitter *) task)->particles[i].age = -1.0f;
    }
}

/**
 * @note Address: 0x8002E8B0
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Returns the stack[-1]'th (0-based) child of the stack[-3] actor whose
 * type is stack[-2], or 0 if there are fewer.
 *
 * The empty `if (container && container)` and the per-iteration `result`
 * store reproduce retail's branches and registers.
 */
void OpFindNthChildOfType(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *container = (Actor *) stack[-3];
    s32 count = 0;
    s32 typeValue = stack[-2];
    s32 result;
    s32 wantedIndex = stack[-1];
    Actor *node = container->child;

    while (node != NULL) {
        result = (s32) node;
        if (node->type == typeValue) {
            if (wantedIndex == count) {
                if (container && container) {
                }
                goto found;
            }
            count++;
        }
        node = node->next;
    }

    node = NULL;
    result = (s32) node;

found:
    dest->result = result;
}

/**
 * @note Address: 0x8002E8FC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Returns the wantedIndex'th (0-based) child of `parent` whose treeState is
 * `treeState`, or NULL if there are fewer.
 */
Actor *FindNthChildByTreeState(Actor *parent, s32 treeState, s32 wantedIndex) {
    Actor *node = parent->child;
    s32 count = 0;

    while (node != NULL) {
        if (node->treeState == treeState) {
            if (wantedIndex == count) {
                return node;
            }
            count++;
        }
        node = node->next;
    }

    return NULL;
}

extern MotionTrailBuffer g_motionTrailBuffer;

/**
 * @note Address: 0x8002E934
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Calls InitSpiderweb for the actor in slot stack[-3] with the floats
 * stack[-2] and stack[-1].
 */
void OpInitSpiderweb(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitSpiderweb(g_actorTable[argStack[-3] - 1], *(f32 *) &argStack[-2],
                                                      *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E974
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitActorCode11Config with the actors in slots stack[-7],
 * stack[-6], stack[-4], stack[-3] and stack[-2] and the floats stack[-5]
 * and stack[-1], in stack order.
 *
 * Not byte-identical: retail loads the stack[-5] float between the slot
 * lookups (scheduling).
 */
void OpInitActorCode11Config(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitActorCode11Config(g_actorTable[argStack[-7] - 1], g_actorTable[argStack[-6] - 1], *(f32 *) &argStack[-5],
                g_actorTable[argStack[-4] - 1], g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E9E8
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Calls LinkActorPair with the actor in slot stack[-4] (NULL when stack[-4]
 * is negative), the actors in slots stack[-3] and stack[-2], and the float
 * stack[-1].
 */
void OpThreeLookupsOneFloatClampNegative1(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *a = (argStack[-4] >= 0) ? ActorInSlot(argStack[-4]) : NULL;
    Actor *b = ActorInSlot(argStack[-3]);

    LinkActorPair(a, b, ActorInSlot(argStack[-2]), *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EA5C
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * The same as OpThreeLookupsOneFloatClampNegative1, in another
 * g_keroNatives slot.
 */
void OpThreeLookupsOneFloatClampNegative2(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *a = (argStack[-4] >= 0) ? ActorInSlot(argStack[-4]) : NULL;
    Actor *b = ActorInSlot(argStack[-3]);

    LinkActorPair(a, b, ActorInSlot(argStack[-2]), *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EAD0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddSalamanderComboTarget(stack[-2], stack[-1]).
 */
void OpAddSalamanderComboTarget(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddSalamanderComboTarget(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EAF8
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls SetSlotVec3Field on the stack[-4] actor with the point (stack[-2],
 * 0, stack[-1]) and mode stack[-3].
 */
void OpSlotGroundPosition(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 values[3];

    values[0] = *(f32 *) &stack[-2];
    values[1] = 0.0f;
    values[2] = *(f32 *) &stack[-1];

    SetSlotVec3Field((Actor *) stack[-4], values, stack[-3]);
}

/**
 * @note Address: 0x8002EB40
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns SpawnSalamanderController for the stack[-1] parent.
 */
void OpSpawnSalamanderController(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnSalamanderController((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002EB74
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendS32RingBufferEntry(stack[-2], stack[-1]).
 */
void OpAppendS32RingBufferEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendS32RingBufferEntry(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EB9C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCatchCreatureTier with stack[-4], stack[-3], the float stack[-2]
 * and stack[-1].
 */
void OpSetCatchCreatureTier(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCatchCreatureTier(stack[-4], stack[-3], *(f32 *) &stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EBD0
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendSecondTimedPoint with stack[-5], the point (stack[-4],
 * stack[-3], stack[-2]) and the float stack[-1].
 */
void OpAppendSecondTimedPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendSecondTimedPoint(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EC18
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendTimedPoint with stack[-5], the point (stack[-4], stack[-3],
 * stack[-2]) and the float stack[-1].
 */
void OpAppendTimedPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendTimedPoint(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EC60
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitActorCode29 for the actor in slot stack[-2] with the position
 * of the actor in slot stack[-1].
 */
void OpTwoLookupsWithOffsetAndResult1(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *source = ActorInSlot(argStack[-2]);

    record->result = (s32) InitActorCode29(source, &ActorInSlot(argStack[-1])->pos);
}

/**
 * @note Address: 0x8002ECBC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddDinoBirdComboTarget on the stack[-2] actor with stack[-1].
 */
void OpAddDinoBirdComboTarget(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddDinoBirdComboTarget((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ECE4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddDinoBirdLastSegmentChoice on the stack[-2] actor with stack[-1].
 */
void OpAddDinoBirdLastSegmentChoice(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddDinoBirdLastSegmentChoice((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ED0C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendDinoBirdSecondPathPoint with stack[-5], the point (stack[-4],
 * stack[-3], stack[-2]) and the float stack[-1].
 */
void OpAppendDinoBirdSecondPathPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendDinoBirdSecondPathPoint(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ED54
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendDinoBirdPathPoint with stack[-5], the point (stack[-4],
 * stack[-3], stack[-2]) and the float stack[-1].
 */
void OpAppendDinoBirdPathPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendDinoBirdPathPoint(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ED9C
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitDinoBird for the actors in slots stack[-2] and stack[-1].
 */
void OpInitDinoBird(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    Actor *source = ActorInSlot(argStack[-2]);

    record->result = (s32) InitDinoBird(source, ActorInSlot(argStack[-1]));
}

/**
 * @note Address: 0x8002EDF4
 * @note Size: 0x130
 * @note Match: 93.42% (fuzzy)
 *
 * Appends to g_motionTrailBuffer. If stack[-3] >= 0, writes the color
 * (stack[-6], stack[-5], stack[-4], 0xFF) and stack[-3] frames in seconds
 * to ring[ringCounter], stores ringCounter in the previous entry's
 * prevCounter, and increments ringCounter without wrapping. If stack[-1] >=
 * 0, appends the param2 of the actor in slot stack[-2] and stack[-1] frames
 * in seconds to entryKinds2/entryTimes2.
 *
 * NonMatching: retail clamps the previous index (ringCounter - 1, at least
 * 0) with an addc/subfe idiom.
 */
void OpAppendMotionTrailHistoryEntries(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-3] >= 0) {
        u16 counter = g_motionTrailBuffer.ringCounter;
        u32 color = ((argStack[-6] & 0xFF) << 24) | ((argStack[-5] & 0xFF) << 16) | ((argStack[-4] & 0xFF) << 8) | 0xFF;
        s32 prevIdx = (counter > 0) ? counter - 1 : 0;

        g_motionTrailBuffer.ring[counter].color = color;
        g_motionTrailBuffer.ring[counter].time = (1.0f / 30.0f) * (f32) argStack[-3];
        g_motionTrailBuffer.ring[prevIdx].prevCounter = counter;
        g_motionTrailBuffer.ringCounter++;
    }

    if (argStack[-1] >= 0) {
        Actor *ptr = g_actorTable[argStack[-2] - 1];

        g_motionTrailBuffer.entryKinds2[g_motionTrailBuffer.entryCount2] = ptr->param2;
        g_motionTrailBuffer.entryTimes2[g_motionTrailBuffer.entryCount2] = (1.0f / 30.0f) * (f32) argStack[-1];
        g_motionTrailBuffer.entryCount2++;
    }
}

/**
 * @note Address: 0x8002EF24
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendMotionTrailActor with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendMotionTrailActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendMotionTrailActor(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002EF84
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Sets g_motionTrailBuffer's pairKindA and pairKindADup to the param2 of
 * the actor in slot stack[-2], pairKindB to that of the actor in slot
 * stack[-1], and mode to 3.
 */
void OpSetTrailBufferPairKindsAndMode(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u16 kindA = g_actorTable[argStack[-2] - 1]->param2;

    g_motionTrailBuffer.pairKindA = kindA;

    {
        u16 kindB = g_actorTable[argStack[-1] - 1]->param2;

        g_motionTrailBuffer.pairKindB = kindB;
    }

    g_motionTrailBuffer.pairKindADup = kindA;
    g_motionTrailBuffer.mode = 3;
}

/**
 * @note Address: 0x8002EFD0
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Appends an entry to g_motionTrailBuffer: the param2 of the actor in slot
 * stack[-2] as its kind and stack[-1] frames in seconds (1/30 s) as its
 * time.
 */
void OpAppendTrailBufferEntry(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *ptr = g_actorTable[argStack[-2] - 1];

    g_motionTrailBuffer.entryKinds[g_motionTrailBuffer.entryCount] = ptr->param2;
    g_motionTrailBuffer.entryTimes[g_motionTrailBuffer.entryCount] = (1.0f / 30.0f) * (f32) argStack[-1];
    g_motionTrailBuffer.entryCount++;
}

/**
 * @note Address: 0x8002F050
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Zeroes g_motionTrailBuffer and sets its distanceScale to 0.4575 /
 * SinPoly(Atan2Poly(0.4575, 3.2)).
 */
void OpResetTrailBufferAndComputeScale(KeroFiber *record, void *stack) {
    memset(&g_motionTrailBuffer, 0, sizeof(g_motionTrailBuffer));
    g_motionTrailBuffer.distanceScale = 0.4575f / SinPoly(Atan2Poly(0.4575f, 3.2f));
}

/**
 * @note Address: 0x8002F0A4
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Sets up a frog launcher (InitFrogLauncher) from the marker in slot
 * stack[-4] and the landing in slot stack[-3], then sets its extra data
 * vector at +0x54 to (stack[-2], 0, stack[-1]).
 */
void OpInitFrogLauncher(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *obj = InitFrogLauncher(g_actorTable[argStack[-4] - 1], g_actorTable[argStack[-3] - 1]);
    Vec v;

    v.x = *(f32 *) &argStack[-2];
    v.y = 0.0f;
    v.z = *(f32 *) &argStack[-1];

    SetActorExtraDataVec3Field0x54(obj, (f32 *) &v);
}

/**
 * @note Address: 0x8002F114
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitActorMotion for the actor in slot stack[-5] with the floats
 * stack[-4..-1], converting stack[-3] from degrees to radians.
 */
void OpInitActorMotion(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 scaled = (PI_F * *(f32 *) &stack[-3]) / 180.0f;

    InitActorMotion(g_actorTable[stack[-5] - 1], *(f32 *) &stack[-4], scaled, *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002F16C
 * @note Size: 0x34
 *
 * Returns IsSpiderwebPicked for the stack[-1] actor.
 */
void OpIsSpiderwebPicked(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = IsSpiderwebPicked((Actor *) stack[-1]);
}
