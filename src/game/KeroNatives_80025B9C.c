#include <stddef.h>
#include "game/BitArray.h"
#include "game/MotionNodeState.h"
#include "game/RenderSlotExtraData.h"
#include "game/ParticleTask.h"
#include "game/ActorCode1FExtraData.h"
#include "game/ActorCode.h"
#include <dolphin/types.h>
#include "game/EndingState.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include <game/KeroVM.h>
#include <game/GameState.h>
#include "game/BuildRotationMatrices.h"
#include "game/RotatePoint.h"
#include "game/SetSceneViewFollowTarget.h"
#include "game/SceneCamera.h"
#include "game/MTRandom.h"
#include "game/CopySceneSlotView.h"
#include "game/ActivateSceneView.h"
#include "game/AlignedMtx44.h"

#include "game/Vec3NormalizeH.h"
#include "game/UnitAxes.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/SetResultToGameStateIndex.h"
#include "game/SetResultToPrevGameStateIndex.h"
#include "game/KeroVM.h"
#include "game/SceneLightResource.h"
#include "game/GameState.h"
#include "game/OpSetLandingViewHeight.h"
#include "game/SaveSlotState.h"
#include "game/SetResultToUnlockMask.h"
#include "game/SetUnlockFlag.h"
#include "game/OpApplyUnlockMask.h"
#include "game/ReadSearchTableWord.h"
#include "game/NextTableSearchHit.h"
#include "game/StartTableSearch.h"
#include "game/GetKeroResource.h"
#include "game/OpStartTableSearch.h"
#include "game/OpNextTableSearchHit.h"
#include "game/OpReadSearchTableWord.h"
#include "game/OpDispatchLevelDataField.h"
#include "game/CalcProjectileRange.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/GetReflectionAngle.h"
#include "game/AimLevelPlayerAlongDirection.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"
#include "game/IndexedElementArray.h"
#include "game/MTRandomFloat.h"
#include "game/SharedConstants.h"

#include "game/ArcSinPoly.h"
#include "game/AlignedVec4.h"
#include "game/PointAimAt.h"
#include "game/OpSetCpuAiScript.h"
#include "game/LinkPoolNodeToChain.h"
#include "game/OpGetIndirectU16ArrayField0x46.h"
#include "game/RenderPipelineState.h"
#include "game/AssignResultsPlaceScaleRecords.h"
#include "game/OpAssignResultsPlaceScaleRecords.h"
#include "game/SetResultsWidgetText.h"
#include "game/FreeResultsWidget.h"
#include "game/CreateResultsWidget.h"
#include "game/GetTextureCacheSlot.h"
#include "game/OpSetResultsWidgetText.h"
#include "game/OpFreeResultsWidget.h"
#include "game/OpCreateResultsWidget.h"
#include "game/OpGetGimmickSeenBits.h"
#include "game/OpUnlockBottleCap.h"
#include "game/ResultsScreenContext.h"
#include "game/UnlockBottleCap.h"
#include "game/SaveScreenMessage.h"
#include "game/IsResultsMessageFinished.h"
#include "game/ShiftAndStoreHistoryByte.h"
#include "game/OpShiftAndStoreHistoryByte.h"
#include "game/OpConditionalExtraDataField0x78.h"
#include "game/OpSetActorResultFromGameStateThunk.h"
#include "game/OpSetResultsPhaseStep.h"
#include "game/SelectScreenState.h"
#include "game/SetResultsMessageText.h"
#include "game/PlayUISound.h"
#include "game/GetResultsValue.h"
#include "game/SpawnCharacterActor.h"
#include "game/PlayStreamTrack.h"
#include "game/OpGetSelectScreenPhase.h"
#include "game/OpSpawnCharacterActor.h"
#include "game/OpGetResultsValue.h"
#include "game/OpSetSelectScreenPhase1.h"
#include "game/GetLanguage.h"
#include "game/OpLevelTransitionFlagBits0x96.h"
#include "game/StateAssetTable.h"
#include "game/RequestCourseSelectTransitionOut.h"
#include "game/PlayWorldHubMovie.h"
#include "game/OpPlayWorldHubMovie.h"
#include "game/OpIsSelectScreenPhase9.h"
#include "game/OpRequestCourseSelectTransitionOut.h"
#include "game/OpSetIntroCurveTable.h"
#include "game/OpSetFrogColor.h"
#include "game/ComboScoreTable.h"
#include "game/OpLevelTransitionFields0x94.h"
#include "game/OpSetPhaseStep.h"
#include "game/SetLevelSubState.h"
#include "game/OpSetLevelSubState4.h"
#include "game/OpSetLevelSubState6.h"
#include "game/OpAddToLevelTally.h"
#include "game/RecordPlayerTurn.h"
#include "game/ApplySpawnTemplateToTask.h"
#include "game/AllocTask.h"
#include "game/GetLevelDataValue.h"
#include "game/StepTrailPool.h"
#include "game/FillBurstPoolFromShape.h"
#include "game/OpClearTaskFlags.h"
#include "game/OpResumeTaskEmission.h"
#include "game/OpSetTaskFlags.h"
#include "game/OpAddStatePositionOffsetToTarget.h"
#include "game/OpExtraDataField0x4WithFallback.h"
#include "game/OpFillBurstPoolFromShape.h"
#include "game/OpGetLevelDataValue.h"
#include "game/OpSetTaskSpeedSpread.h"
#include "game/OpSetTaskRadius.h"
#include "game/OpSetTaskLifeSpread.h"
#include "game/OpSetTaskGravitySpread.h"
#include "game/OpSetTaskSizeSpread.h"
#include "game/OpSetTaskColorSpread.h"
#include "game/OpSetIndexedTaskRadius.h"
#include "game/OpFloatToIntCast.h"
#include "game/OpIntToFloat.h"
#include "game/StartSceneViewTransition.h"
#include "game/PlaceFollowViewEye.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/SetVecXYZ.h"
#include "game/OpActivateView.h"
#include "game/OpAspectRatio.h"
#include "game/OpAxisAngleToSceneRotation.h"
#include "game/OpFloatAdd.h"
#include "game/OpFloatDiv.h"
#include "game/OpFloatMul.h"
#include "game/OpFloatSub.h"
#include "game/OpCopySceneSlotView.h"
#include "game/OpIntAdd.h"
#include "game/OpIntDiv.h"
#include "game/OpIntMul.h"
#include "game/OpIntSub.h"
#include "game/OpSetVecXYZ.h"
#include "game/OpSetCameraMode.h"
#include "game/OpGetSceneLight.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x10.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x1C.h"
#include "game/SetIndirectFloatField0x28.h"
#include "game/SetIndirectFloatField0x2C.h"
#include "game/OpSetSceneLightEnabled.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x30.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SetActorExtraDataFloats0x1C0x200x24.h"
#include "game/BuildShapePathExtraData.h"
#include "game/OpConfigureActorFromCtx.h"
#include "game/PoolNodeList.h"
#include "game/AllocSpawnRangesFromTemplate.h"
#include "game/ScatterTreeTextureOffsets.h"
#include "game/CurveKey.h"
#include "game/NormalizeVec3Into.h"
#include "game/FloatSplitUtil.h"
#include "game/OpActorExtraDataPtrEvent.h"
#include "game/OpExtraDataField0x6Bit.h"
#include "game/OpScatterTreeTextureOffsets.h"
#include "game/OpInitScrollMotion.h"
#include "game/OpQueueActorSpawnA.h"
#include "game/OpQueueActorSpawnB.h"
#include "game/OpSetActorExtraDataFloatField0xC.h"
#include "game/OpSetActorExtraDataFourFloatField0x10.h"
#include "game/OpSetActorExtraDataFourFloatField0x20.h"
#include "game/OpInitScrollSurfaceMotion.h"
#include "game/OpSetActorMessageTexCacheSlot.h"
#include "game/OpSetTextureScroll.h"
#include "game/OpSetNodeSceneLight.h"
#include "game/OpExtraDataClearFlags0x6.h"
#include "game/OpExtraDataSetFlags0x6.h"
#include "game/OpSetActorSubStateByte0x4.h"
#include "game/OpSetActorSubStateByte0x5.h"
#include "game/Actor.h"
#include "game/RotateVectors.h"
#include "game/QuatMath.h"
#include "game/QuatToMtx44.h"
#include "game/OpExtraDataField0x0.h"
#include "game/OpInitActorExtraDataPositionFields.h"
#include "game/OpRelinkActorPoolNode.h"
#include "game/OpSetActorExtraDataShortTriple0x10.h"
#include "game/OpSetMotionPlacePoint.h"
#include "game/OpSetMotionTarget.h"
#include "game/AllocActor.h"
#include "game/OpAllocRenderSlotEntry.h"
#include "game/ActorType8ExtraData.h"
#include <game/AllocActor.h>
#include "game/TransformAndNormalizeVectors.h"
#include "game/CollisionTree.h"
#include "game/SetDirectionBasisLookAt.h"
#include "game/RenderSlotAnim.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/OpGetActorType.h"
#include "game/OpGetActorSubtype.h"
#include "game/OpGetActorRenderSlot.h"
#include "game/OpAllocActor.h"
#include "game/OpClearCollisionTreeFlags.h"
#include "game/OpSetCollisionTreeFlags.h"
#include "game/OpExtraDataField0x8.h"
#include "game/OpReleaseActor.h"
#include "game/OpInitCtxSubtypeAndAllocExtraData.h"
#include "game/OpGetRenderSlotFlags.h"
#include "game/OpGetActorExtraDataField2.h"
#include "game/OpSetActorExtraDataIntFieldWithSignFlag0xC0.h"
#include "game/OpSetActorFieldsIfType2.h"
#include "game/OpSetActorSubtype.h"
#include "game/DolphinRuntimeState.h"
#include "game/SetIndirectFloatField0x40.h"
#include "game/SetIndirectFloatField0x3C.h"
#include "game/SetIndirectFloatField0x38.h"
#include "game/StartKeroFiberAt.h"
#include "game/game.h"
#include "game/GameSystem.h"
#include "game/HistoryRingBuffer.h"
#include "game/PadTriggerPopup.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/WidgetRecord.h"
#include "game/OpCheckOwnerArrayElementFieldZero.h"
#include "game/OpClearActorFlags.h"
#include "game/OpGetActorFlags.h"
#include "game/OpEndBlockingEvent.h"
#include "game/OpNewWidgetTextLine.h"
#include "game/OpBeginBlockingEvent.h"
#include "game/OpStartScript.h"
#include "game/OpSetActorFlags.h"
#include "game/OpSetActorPos.h"
#include "game/EventMessageWidget.h"
#include "game/AmbientSoundChannel.h"
#include "game/ResourceSlotTable.h"
#include "game/FadeState.h"
#include "game/StrokePlayThrowKind.h"
#include "game/ScreenFadeOverlay.h"
#include "game/OpCheckSoundEngineKeyCache.h"
#include "game/OpSetStrokePlayRampGate.h"
#include "game/OpAmbientSoundChannelIfEnabled.h"
#include "game/OpCounterByte0x141.h"
#include "game/OpGetEndingStateByte.h"
#include "game/OpSetAmbientSoundChannelVolume.h"
#include "game/OpIncrementCounterByte0x141.h"
#include "game/OpResetCounterByte0x141.h"
#include "game/OpWait.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/Color4f.h"
#include "game/GetEndingStateByte.h"
#include "game/PsVec.h"
#include "game/MathConstants.h"
#include <float.h>
#include "game/ForwardVoidCallToRecordPlayerTurn.h"
#include "game/OpAddSceneLight.h"
#include "game/OpAdvanceStateByteAndStorePayload0x150.h"
#include "game/OpAllocTaskAndApplySpawnTemplateInline1.h"
#include "game/OpAllocTaskAndApplySpawnTemplateInlineQuantized1.h"
#include "game/OpAndcActorExtraDataFlagBits.h"
#include "game/OpFaceToward.h"
#include "game/OpBuildCenteredResolvedArrayDisplayObject.h"
#include "game/OpClearActorExtraDataFlagBit0x40000000.h"
#include "game/OpClearBottleCapUnlocked.h"
#include "game/OpCloseEventMessageWidget.h"
#include "game/OpConfigurePadRepeatOrClear.h"
#include "game/OpConvertActorColorPairToHsv.h"
#include "game/OpCopySceneLookupFieldsToExtraData.h"
#include "game/OpRefreshCameraLookAt.h"
#include "game/OpSetCameraFollowTarget.h"
#include "game/OpFlagsToChain.h"
#include "game/OpSetActorAnimChannelNodeFlag.h"
#include "game/OpValueAndShowLocalizedMessage.h"
#include "game/OpValueAndShowMessage.h"
#include "game/OpAimAt.h"
#include "game/OpAimAtAimTarget.h"
#include "game/OpGetActor.h"
#include "game/OpGetGrowStateProgressComplete.h"
#include "game/OpGetMappedHeldButtonValue.h"
#include "game/OpGetMappedPressedButtonValue.h"
#include "game/OpGetResolvedOffsetArrayElementPlusOne.h"
#include "game/OpInitSecondGrowState.h"
#include "game/OpInitUvRotateMotion.h"
#include "game/OpLoadCurveChannel.h"
#include "game/OpOrActorExtraDataFlagBits.h"
#include "game/OpOrChainElementField.h"
#include "game/OpOrChainElementFieldAlt.h"
#include "game/OpSetGimmickSeenBits.h"
#include "game/OpPlaceFollowViewEye.h"
#include "game/OpPlayUISoundAndShowLocalizedMessage.h"
#include "game/OpReadSoundEngineField.h"
#include "game/OpGetResultsCharacterPart.h"
#include "game/OpRecordLevelTransitionValueSlot.h"
#include "game/OpRequestEndingTransition.h"
#include "game/OpRequestGameStateTransition.h"
#include "game/OpRotateAndSetActorExtraDataOrientationFields.h"
#include "game/OpSetCameraFov.h"
#include "game/OpSelectLevelTransitionCandidates.h"
#include "game/OpInitActorCode1F.h"
#include "game/OpSwitchAnimAndHold.h"
#include "game/OpSetActorExtraDataOrientationVectorFields.h"
#include "game/OpSetMotionPlaceRotation.h"
#include "game/OpSetActorExtraDataScaledPositionFields0x10.h"
#include "game/OpSetActorExtraDataVec3AndAngleField0x1C.h"
#include "game/OpSetActorFieldBitsAndRegisterActor.h"
#include "game/OpSetAnimChannelNodeFlag.h"
#include "game/OpSetLevelTransitionByte.h"
#include "game/OpSetShapePrimitiveTexture.h"
#include "game/OpSetMotionTracks.h"
#include "game/OpSetSceneCameraLookAt.h"
#include "game/OpSetSceneRotationFromEulerAngles.h"
#include "game/OpSetSceneCollisionActor.h"
#include "game/OpSetScreenFadeOverlayColors.h"
#include "game/OpSetSkyDomePosition.h"
#include "game/OpShowFormattedEventMessage.h"
#include "game/OpSpawnActorFromDirectionVector.h"
#include "game/OpStartCameraTransition.h"
#include "game/OpStepTrailPool.h"
#include "game/OpStoreQuantizedColorByFlag.h"
#include "game/OpTestBottleCapUnlocked.h"
#include "game/OpTrySpendClampedCounterField0x13D8.h"
#include "game/OpUpdateLevelTallySoundAndCounter.h"
#include "game/RotateAndNormalizeBaseVectorsAndSetFlag1.h"


/**
 * @note Address: 0x80025B9C
 * @note Size: 0x19C
 * @note Match: 100.00% (fuzzy)
 *
 * Moves the script camera (view 2, copied from view 0) beside actor stack[-2]:
 * 0.5 out along its flat facing turned 30 degrees either way at random, raised
 * by stack[-2]'s height above stack[-1], following and looking at stack[-1].
 * Sets LEVEL_FLAG_SCRIPT_CAMERA; with either actor NULL, goes back to view 0
 * and clears it.
 */
void OpSpawnActorFromDirectionVector(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    Actor *obj1 = (Actor *) listI[-2];
    Actor *obj2;
    Scene *pool = g_scene;

    obj2 = (Actor *) listI[-1];

    if (obj1 == NULL || obj2 == NULL) {
        ActivateSceneView(pool, 0);
        g_levelData->flags &= ~LEVEL_FLAG_SCRIPT_CAMERA;
        return;
    }

    {
        Vec dir = obj1->rot[2];

        dir.y = 0.0f;

        if (NormalizeVec3(&dir) > 1e-07f) {
            SceneView *newActor;
            f32 randAngle;
            AlignedMtx44 mtx;
            f32 diff;

            CopySceneSlotView(pool, 2, 0);
            newActor = ActivateSceneView(pool, 2);
            g_levelData->flags |= LEVEL_FLAG_SCRIPT_CAMERA;

            randAngle = (MTRandomSmall() & 1) ? -0.5235988f : 0.5235988f;

            RotYToMtx44(mtx.m, randAngle);
            RotatePoint(&dir.x, &dir.x, mtx.m);

            diff = obj1->pos.y - obj2->pos.y;
            ScaleAddVec(&newActor->camera.eye, &dir, 0.5f, &obj1->pos);
            newActor->camera.eye.y += diff;

            SetSceneViewFollowTarget(newActor, obj2, 0.0f, 0.0f, 0.0f);

            newActor->status = 0;
            SetSceneCameraLookAt(&newActor->camera, &newActor->camera.eye, &newActor->lookTarget, &g_unitAxes[1]);
        }
    }
}

/**
 * @note Address: 0x80025D38
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Shows or hides node stack[-2] of actor stack[-3]'s model (stack[-1] the
 * visibility, SetAnimChannelNodeFlag); does nothing for a NULL actor.
 */
void OpSetActorAnimChannelNodeFlag(KeroFiber *record, void *stack) {
    void *a = (void *) ((s32 *) stack)[-3];

    if (a != NULL) {
        SetAnimChannelNodeFlag((Actor *) a, ((s32 *) stack)[-2], ((s32 *) stack)[-1]);
    }
}

/**
 * @note Address: 0x80025D70
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns g_prevGameStateIndex.
 */
void SetResultToPrevGameStateIndex(KeroFiber *dest, void *stack) {
    dest->result = (s32) g_prevGameStateIndex;
}

/**
 * @note Address: 0x80025D7C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns g_gameStateIndex.
 */
void SetResultToGameStateIndex(KeroFiber *dest, void *stack) {
    dest->result = (s32) g_gameStateIndex;
}

/**
 * @note Address: 0x80025D88
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets the overhead landing view's height (landingViewHeight) to stack[-1].
 */
void OpSetLandingViewHeight(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_levelData->landingViewHeight = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x80025D9C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Returns the save slot's unlockMask, or 0 without a save slot.
 */
void SetResultToUnlockMask(KeroFiber *dest, void *stack) {
    if (g_currentSaveSlot != NULL) {
        dest->result = g_currentSaveSlot->unlockMask;
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80025DC0
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * ORs stack[-1] into the save slot's unlockMask and returns the new mask,
 * calling SetUnlockFlag(8) for bit 0x10 and SetUnlockFlag(7) for bit 0x20.
 * Returns 0 without a save slot. Retail re-reads stack[-1] for each use.
 */
void OpApplyUnlockMask(KeroFiber *ctx, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    if (g_currentSaveSlot != NULL) {
        g_currentSaveSlot->unlockMask |= *(s32 *) (end - 4);
        ctx->result = g_currentSaveSlot->unlockMask;
        if (*(s32 *) (end - 4) & 0x10) {
            SetUnlockFlag(8);
        }
        if (*(s32 *) (end - 4) & 0x20) {
            SetUnlockFlag(7);
        }
    } else {
        ctx->result = 0;
    }
}

/**
 * @note Address: 0x80025E44
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Moves the scene's sky dome, if it has one, to stack[-3..-1].
 */
void OpSetSkyDomePosition(KeroFiber *record, void *stack) {
    SkyDome *dome = g_scene->skyDome;

    if (dome != NULL) {
        dome->pos.x = ((f32 *) stack)[-3];
        dome->pos.y = ((f32 *) stack)[-2];
        dome->pos.z = ((f32 *) stack)[-1];
    }
}

/**
 * @note Address: 0x80025E70
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Returns word stack[-1] of record stack[-2] of the table the current search
 * runs over (ReadSearchTableWord), or -1 past its last record.
 */
void OpReadSearchTableWord(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = ReadSearchTableWord(g_levelData, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80025EB0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns the next record the current table search found, or 0 when none are left.
 */
void OpNextTableSearchHit(KeroFiber *dest, void *stack) {

    dest->result = NextTableSearchHit(g_levelData);
}

/**
 * @note Address: 0x80025EE4
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * Starts a table search (StartTableSearch) over the script resource stack[-4]
 * with stride stack[-3], angle stack[-2] in degrees and range stack[-1], and
 * returns its result.
 */
void OpStartTableSearch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = StartTableSearch(g_levelData,
        (u32 *) GetKeroResource(dest->vm, stack[-4]),
        stack[-3],
        (PI_F * *(f32 *) &stack[-2]) / 180.0f,
        *(f32 *) &stack[-1]);
}


/* The script reads a float result as its bits; retail moves them through
 * memory. */
static inline void SetResultF32(KeroFiber *record, f32 value) {
    record->result = *(s32 *) &value;
}

/**
 * @note Address: 0x80025F50
 * @note Size: 0x640
 * @note Match: 94.29% (fuzzy)
 *
 * The shot query: stack[-2] (0-32) picks an operation on the level's shot
 * (LevelData.sweep) and the active player, stack[-1] is its argument, and float
 * results are returned as their bits. It reads and sets the launch speed and
 * angle (in degrees), turns the heading, measures the distances (XZ or 3D)
 * between the origin, landing, aim point, aim target and the player's frog, the
 * angle between the landing and aim directions (case 0) and the aim point's
 * elevation (case 23), and runs the landing simulation (case 21). The CPU
 * players' AI scripts also use it to hold the aim phase while they choose
 * (19/20, LEVEL_FLAG_CPU_AIMING) and to set their aim point, power target and
 * timing accuracy (24-26, 30, 32).
 */
void OpDispatchLevelDataField(KeroFiber *record, void *stack) {
    u32 code = ((u32 *) stack)[-2];
    LevelData *level = g_levelData;
    MotionSweep *sweep = &level->sweep;
    PlayerState *player = &level->playerStates[level->activePlayer];

    switch (code) {
    case 4:
        sweep->angle = (PI_F * ((f32 *) stack)[-1]) / 180.0f;
        return;
    case 7:
        sweep->angle += (PI_F * ((f32 *) stack)[-1]) / 180.0f;
        /* fallthrough */
    case 1:
        SetResultF32(record, (180.0f * sweep->angle) / PI_F);
        return;
    case 0: {
        /* The signed angle between the XZ directions from the origin to
         * the landing and to the aim point; the cross product's y picks
         * the side. */
        Vec delta1;
        Vec delta2;
        f32 dot, mag;
        s32 sign = 1;

        ComputeNormalizedXZDelta(&delta1, &sweep->origin, &sweep->landing);
        ComputeNormalizedXZDelta(&delta2, &sweep->origin, &sweep->aimPoint);
        dot = DotVec(&delta1, &delta2);
        if (dot < 1.0f) {
            Vec cross;

            CrossVec(&delta1, &delta2, &cross);
            if (cross.y < 0.0f) {
                sign = -1;
            }
        }
        mag = GetReflectionAngle(dot);
        SetResultF32(record, (f32) sign * ((180.0f * mag) / PI_F));
        return;
    }
    case 3:
    case 6: {
        /* Turns the heading about Y by the argument (degrees). */
        Mtx44 rotMtx;
        RotYToMtx44(rotMtx, (PI_F * ((f32 *) stack)[-1]) / 180.0f);
        RotatePoint(&sweep->anchor, &sweep->anchor, rotMtx);
        NormalizeVec3(&sweep->anchor);
        AimLevelPlayerAlongDirection(level, sweep);
        return;
    }
    case 5:
        sweep->speed = ((f32 *) stack)[-1];
        return;
    case 8:
        sweep->speed += ((f32 *) stack)[-1];
        if (sweep->speed > sweep->maxSpeed) {
            sweep->speed = sweep->maxSpeed;
            record->result = 0.0f;
            return;
        }
        /* fallthrough */
    case 2:
        SetResultF32(record, sweep->speed);
        return;
    case 9: {
        AlignedVec delta;
        SubVecXZ(&delta, &sweep->origin, &sweep->aimPoint);
        SetResultF32(record, ComputeXZDistance(&delta.x));
        return;
    }
    case 10: {
        AlignedVec delta;
        SubVec(&delta, &sweep->aimPoint, &player->frog->pos);
        SetResultF32(record, ComputeDistance3D(&delta.x));
        return;
    }
    case 11:
        SetResultF32(record, sweep->aimPoint.y - sweep->origin.y);
        return;
    case 12: {
        AlignedVec delta;
        SubVecXZ(&delta, &sweep->landing, &sweep->origin);
        SetResultF32(record, ComputeXZDistance(&delta.x));
        return;
    }
    case 13: {
        AlignedVec delta;
        SubVec(&delta, &sweep->landing, &sweep->origin);
        SetResultF32(record, ComputeDistance3D(&delta.x));
        return;
    }
    case 14:
        SetResultF32(record, sweep->landing.y - sweep->origin.y);
        return;
    case 15: {
        AlignedVec delta;
        SubVecXZ(&delta, &level->aimTarget, &sweep->origin);
        SetResultF32(record, ComputeXZDistance(&delta.x));
        return;
    }
    case 16: {
        AlignedVec delta;
        SubVec(&delta, &level->aimTarget, &sweep->origin);
        SetResultF32(record, ComputeDistance3D(&delta.x));
        return;
    }
    case 17:
        SetResultF32(record, level->aimTarget.y - sweep->origin.y);
        return;
    case 18:
        SetResultF32(record, CalcProjectileRange(sweep->speed, sweep->angle, sweep->gravityScale));
        return;
    case 19:
        level->flags |= LEVEL_FLAG_CPU_AIMING;
        return;
    case 20:
        level->flags &= ~LEVEL_FLAG_CPU_AIMING;
        return;
    case 21:
        if (sweep->path == NULL) {
            sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
            CollectSweepHits(sweep);
        }
        return;
    case 22:
        sweep->speed = CalcProjectileSpeed(((f32 *) stack)[-1], sweep->angle, sweep->gravityScale);
        return;
    case 23: {
        /* The aim point's elevation from the origin in degrees: the angle
         * between the delta and its XZ projection, negative when the aim
         * point is above. */
        AlignedVec delta;
        AlignedVec deltaXZ;
        f32 dot, angle, ratio, rawDeltaY;

        SubVec(&delta, &sweep->aimPoint, &sweep->origin);
        rawDeltaY = delta.y;
        deltaXZ.x = delta.x;
        deltaXZ.y = 0.0f;
        deltaXZ.z = delta.z;
        NormalizeVec3(&delta);
        NormalizeVec3(&deltaXZ);
        dot = DotVec(&delta, &deltaXZ);
        angle = GetReflectionAngle(dot);
        ratio = (180.0f * angle) / PI_F;
        if (rawDeltaY > 0.0f) {
            ratio = -ratio;
        }
        SetResultF32(record, ratio);
        return;
    }
    case 24:
        *(f32 *) &player->cpuAimPoint = ((f32 *) stack)[-1];
        return;
    case 25:
        SetResultF32(record, *(f32 *) &level->playerStates[((s32 *) stack)[-1]].cpuAimPoint);
        return;
    case 26:
        SetResultF32(record, *(f32 *) &player->cpuAimPoint);
        return;
    case 27: {
        AlignedVec delta;
        SubVecXZ(&delta, &level->aimTarget, &sweep->aimPoint);
        SetResultF32(record, ComputeXZDistance(&delta.x));
        return;
    }
    case 28: {
        AlignedVec delta;
        SubVec(&delta, &level->aimTarget, &sweep->aimPoint);
        SetResultF32(record, ComputeDistance3D(&delta.x));
        return;
    }
    case 29:
        SetResultF32(record, level->aimTarget.y - sweep->aimPoint.y);
        return;
    case 30:
        level->cpuPowerTarget = ((f32 *) stack)[-1];
        return;
    case 31:
        SetResultF32(record, MTRandomFloat());
        return;
    case 32:
        player->cpuAccuracy = ((s8 *) stack)[-1];
        return;
    }
}

/**
 * @note Address: 0x80026590
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Aims the active player at the level's aimTarget, one unit lower (PointAimAt).
 */
void OpAimAtAimTarget(KeroFiber *record, void *stack) {
    Vec vec;

    vec.x = g_levelData->aimTarget.x;
    vec.y = g_levelData->aimTarget.y - 1.0f;
    vec.z = g_levelData->aimTarget.z;
    PointAimAt(&vec);
}

/**
 * @note Address: 0x800265D8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Aims the active player at the point stack[-3..-1] (PointAimAt).
 */
void OpAimAt(KeroFiber *record, void *stack) {
    Vec vec;

    vec.x = ((f32 *) stack)[-3];
    vec.y = ((f32 *) stack)[-2];
    vec.z = ((f32 *) stack)[-1];
    PointAimAt(&vec);
}

/**
 * @note Address: 0x80026614
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sets player stack[-2]'s cpuAiScript (the AI script started each turn) to stack[-1].
 */
void OpSetCpuAiScript(KeroFiber *owner, void *stack) {
    PlayerState *records = g_levelData->playerStates;
    s32 index = *(s32 *) ((u8 *) stack - 8);
    s32 value = *(s32 *) ((u8 *) stack - 4);
    records[index].cpuAiScript = value;
}


/**
 * @note Address: 0x80026630
 * @note Size: 0x98
 * @note Match: 100% (fuzzy)
 *
 * Returns a save slot value picked by stack[-1]: 0 progress, 1 the three
 * clearedCourses bytes packed low to high, 2 worldMask, 3 courseHole, 4 money.
 * Returns 0 without a save slot or for any other index.
 */
void OpReadSoundEngineField(KeroFiber *record, void *stack) {
    SaveSlotData *slot = g_currentSaveSlot;
    u8 *snd = (u8 *) slot;

    record->result = 0;
    if (snd == NULL) {
        return;
    }

    switch (((s32 *) stack)[-1]) {
    case 0:
        record->result = slot->progress;
        break;
    case 1:
        record->result = slot->clearedCourses[0] + (slot->clearedCourses[1] << 8) + (slot->clearedCourses[2] << 16);
        break;
    case 2:
        record->result = slot->worldMask;
        break;
    case 3:
        record->result = slot->courseHole;
        break;
    case 4:
        record->result = slot->money;
        break;
    }
}

/**
 * @note Address: 0x800266C8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Returns the save slot's rivalWins[stack[-1]] (Champion wins against that
 * rival), or 0 without a save slot. Read as halfword stack[-1] + 35 of the slot,
 * which gives retail's addressing.
 */
void OpGetIndirectU16ArrayField0x46(KeroFiber *dest, void *stackRaw) {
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
 * Appends the shape of every child of node stack[-1] to node stack[-2]'s shape
 * chain (LinkPoolNodeToChain), setting flag 0x20 on the shapes of children with
 * flag 4, then sets flags 0x20000240 on stack[-1].
 */
void OpFlagsToChain(KeroFiber *record, void *stack) {
    Actor *arg1 = (Actor *) ((s32 *) stack)[-2];
    Actor *arg2 = (Actor *) ((s32 *) stack)[-1];
    Actor *node = arg2->child;

    while (node != NULL) {
        ShapeRecord *ret = LinkPoolNodeToChain(g_scene->shapeTable,
                                 arg1->shapeIndex,
                                 node->shapeIndex);

        if (node->flags & 4) {
            ret->flags |= 0x20;
        }
        node = node->next;
    }
    {
        u32 flags = arg2->flags;
        flags |= 0x20000000;
        flags |= 0x240;
        arg2->flags = flags;
    }
}

/**
 * @note Address: 0x80026784
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * ORs stack[-1] into the flags of primitive stack[-2] of shape stack[-3] in the
 * model (extraData->link) of render slot actor stack[-4]. Does nothing for an
 * out-of-range shape or primitive.
 */
void OpOrChainElementField(KeroFiber *record, void *stack) {
    Actor *a = (Actor *) ((s32 *) stack)[-4];
    s32 idx = ((s32 *) stack)[-3];
    RenderSlotExtraData *table = a->extraData;
    ParsedBlobHeader *arr = table->link;
    u16 count = arr->recordCount;

    if (idx < count) {
        ShapeRecord **arrBase = arr->recordTable;
        ShapeRecord *elem = arrBase[idx];
        s32 n = elem->primitiveCount;
        s32 i;
        ShapePrimitive *cur = &elem->firstPrimitive;

        for (i = 0; i < n; i++) {
            if (i == ((s32 *) stack)[-2]) {
                s32 val = cur->flags | ((s32 *) stack)[-1];
                cur->flags = (u16) val;
                return;
            }
            cur = NextShapePrimitive(cur);
        }
    }
}

/**
 * @note Address: 0x800267F8
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * ORs stack[-1] into the flags of primitive stack[-2] of node stack[-3]'s
 * shape, looked up through g_renderState.texBindingCache.
 */
void OpOrChainElementFieldAlt(KeroFiber *record, void *stack) {
    Actor *src = (Actor *) ((s32 *) stack)[-3];
    s32 idx2 = src->shapeIndex;
    u8 *base = g_renderState.texBindingCache;
    /* the binding cache is read with a ShapeTable's layout here */
    ShapeRecord *elem = ((ShapeTable *) base)->entries[idx2].shape;
    s32 n = elem->primitiveCount;
    s32 i;
    ShapePrimitive *cur = &elem->firstPrimitive;

    for (i = 0; i < n; i++) {
        if (i == ((s32 *) stack)[-2]) {
            s32 val = cur->flags | ((s32 *) stack)[-1];
            cur->flags = (u16) val;
            return;
        }
        cur = NextShapePrimitive(cur);
    }
}

/**
 * @note Address: 0x80026864
 * @note Size: 0x1A8
 * @note Match: 82.34% (fuzzy)
 *
 * Loads the LevelTransitionScript resource stack[-1] into
 * g_levelTransitionParams (exit reason, course, player count and each player's
 * record), sorts the four players by score, highest first, and fills rank with
 * their ids and time with their scores.
 *
 * NonMatching: register allocation and addressing; retail keeps the source
 * pointer and stride offsets in separate registers with indexed loads.
 */
void OpSelectLevelTransitionCandidates(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    LevelTransitionScript *src = GetKeroResource(record->vm, listI[-1]);
    LevelTransitionParams *base = &g_levelTransitionParams;
    LevelTransitionScriptPlayer *cur = src->players;
    u8 *entry = (u8 *) base;
    s32 strideA = 0x1C;
    s32 strideB = 0x20;
    s32 i;
    u8 order[4];
    u8 *readPtr;
    s32 *dstB;
    s8 *dstA;

    base->exitReason = src->exitReason;
    base->courseIndex = src->courseIndex;
    base->playerCount = src->playerCount;
    base->field3 = src->field3;

    for (i = 0; i < base->playerCount; i++) {
        LevelTransitionPlayerRecord *rec = (LevelTransitionPlayerRecord *) (entry + 4);

        rec->id = cur->id;
        rec->score = cur->score;
        rec->floatB = *(f32 *) ((u8 *) src + strideA);
        strideA += 0x1C;
        rec->floatA = *(f32 *) ((u8 *) src + strideB);
        strideB += 0x1C;
        rec->shortA = cur->shortA;
        rec->shortB = cur->shortB;
        rec->shortC = cur->shortC;
        cur++;
        entry += 0x24;
    }

    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;

    for (i = 0; i < 4; i++) {
        s32 j;

        for (j = i + 1; j < 4; j++) {
            LevelTransitionPlayerRecord *entryI = &base->players[order[i]];
            u32 weightI = entryI->score;
            LevelTransitionPlayerRecord *entryJ = &base->players[order[j]];
            u32 weightJ = entryJ->score;

            if (weightI < weightJ) {
                u8 tmp = order[i];

                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    dstA = base->rank;
    dstB = base->time;
    readPtr = order;

    for (i = 0; i < base->playerCount; i++) {
        LevelTransitionPlayerRecord *entryK = (LevelTransitionPlayerRecord *) ((u8 *) base->players + *readPtr * 0x24);

        readPtr++;
        *dstA = entryK->id;
        dstA++;
        *dstB = entryK->score;
        dstB++;
    }
}

/**
 * @note Address: 0x80026A0C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Sets the results screen's per-player place banners, or clears them when
 * stack[-1] is 0 (AssignResultsPlaceScaleRecords).
 */
void OpAssignResultsPlaceScaleRecords(KeroFiber *unused, void *ctx) {
    AssignResultsPlaceScaleRecords(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x80026A30
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Tries to spend stack[-1] on the results screen: if the save slot's money plus
 * moneyCounter covers it, sets moneyClamped to moneyCounter minus the cost (at
 * most 999999) and returns 1; otherwise returns 0.
 */
void OpTrySpendClampedCounterField0x13D8(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u32 total = (u32) g_currentSaveSlot->money + g_resultsScreenContext->moneyCounter;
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
 * Retextures primitive stack[-2] of shape stack[-3] in the model of render slot
 * actor stack[-4]: the first item of the primitive's texture cache slot
 * (GetTextureCacheSlot) gets texture stack[-1] plus the model's firstTexIndex.
 */
void OpSetShapePrimitiveTexture(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    Actor *a = (Actor *) listI[-4];
    RenderSlotExtraData *table = a->extraData;
    ParsedBlobHeader *root = table->link;
    ShapeRecord **arrBase = root->recordTable;
    ShapeRecord *elem = arrBase[listI[-3]];
    s32 n = elem->primitiveCount;
    ShapePrimitive *cur = &elem->firstPrimitive;
    s32 i;

    for (i = 0; i < n; i++) {
        if (i == listI[-2]) {
            s32 texId = cur->textureId;
            void *base = g_renderState.texBindingCache;
            DrawItemList *slot = GetTextureCacheSlot(base, texId);
            u16 val = (u16) (listI[-1] + root->firstTexIndex);

            slot->items->unk8 = val;
            return;
        }
        cur = NextShapePrimitive(cur);
    }
}

/**
 * @note Address: 0x80026B38
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Sets the results widget's text at column stack[-3], row stack[-2] to the script string stack[-1].
 */
void OpSetResultsWidgetText(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetResultsWidgetText(stack[-3], stack[-2], GetKeroResource(dest->vm, stack[-1]));
}

/**
 * @note Address: 0x80026B7C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Frees the results screen's widget.
 */
void OpFreeResultsWidget(KeroFiber *record, void *stack) {
    FreeResultsWidget();
}

/**
 * @note Address: 0x80026B9C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Creates the results screen's widget from stack[-4..-1] (CreateResultsWidget).
 */
void OpCreateResultsWidget(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    CreateResultsWidget(stack[-4], stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80026BD0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Returns the save slot's gimmickSeen[stack[-1]] bits (0 without a save slot).
 * The course scripts test these to award gimmick Bottle Caps.
 */
void OpGetGimmickSeenBits(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_currentSaveSlot != NULL) {
        dest->result = g_currentSaveSlot->gimmickSeen[stack[-1]];
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80026C00
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * ORs the bits stack[-1] into the save slot's gimmickSeen[stack[-2]] and returns
 * the result (0 without a save slot). The course scripts call it as each gimmick
 * event is seen.
 */
void OpSetGimmickSeenBits(KeroFiber *record, void *stack) {
    SaveSlotData *slot = g_currentSaveSlot;

    if (slot != NULL) {
        s32 i = ((s32 *) stack)[-2];
        s32 val = slot->gimmickSeen[i] | ((s32 *) stack)[-1];

        slot->gimmickSeen[i] = (u16) val;
        record->result = (u16) val;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026C40
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Returns 1 if Bottle Cap stack[-1] is collected (its bottleCaps bit is set),
 * else 0; 0 without a save slot.
 *
 * NonMatching: retail branches `beq; b` around the zero store where MWCC emits
 * a single `bne`.
 */
void OpTestBottleCapUnlocked(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    SaveSlotData *slot = g_currentSaveSlot;

    if (slot != NULL) {
        record->result = BIT_ARRAY_TEST(slot->bottleCaps, listI[-1]) ? 1 : 0;
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80026C8C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Clears Bottle Cap stack[-1]'s bit in the save slot's bottleCaps; does nothing without a save slot.
 */
void OpClearBottleCapUnlocked(KeroFiber *record, void *stack) {

    if (g_currentSaveSlot != NULL) {
        s32 idx = ((s32 *) stack)[-1];

        BIT_ARRAY_CLEAR(g_currentSaveSlot->bottleCaps, idx);
    }
}

/**
 * @note Address: 0x80026CC0
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Collects Bottle Cap stack[-1] (0-49) as UnlockBottleCap does; does nothing
 * without a save slot.
 */
void OpUnlockBottleCap(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 idx;
    s32 mask;
    u8 *snd = (u8 *) g_currentSaveSlot;

    if (snd == NULL) {
        return;
    }

    idx = stack[-1];

    /* Same as UnlockBottleCap's bottleCaps access, but through a byte
     * pointer to the slot: the field form allocates registers differently. */
    {
        u8 byteVal = snd[(idx >> 3) + offsetof(SaveSlotData, bottleCaps)];
        mask = BIT_ARRAY_MASK(idx);

        if (byteVal & mask) {
            return;
        }
        snd[(idx >> 3) + offsetof(SaveSlotData, bottleCaps)] |= mask;
    }

    g_currentSaveSlot->bottleCapNotice = 1;

    if (g_currentSaveSlot->bottleCapCount >= 0x1E) {
        return;
    }
    (g_currentSaveSlot->bottleCapCount)++;

    if (g_currentSaveSlot->bottleCapCount >= 0xA) {
        SetUnlockFlag(1);
    }
    if (g_currentSaveSlot->bottleCapCount >= 0x14) {
        SetUnlockFlag(4);
    }
    if (g_currentSaveSlot->bottleCapCount >= 0x1E) {
        SetUnlockFlag(6);
    }
}

/**
 * @note Address: 0x80026D7C
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Collects Bottle Cap `a`: if its bottleCaps bit is clear, sets it, raises
 * bottleCapNotice (the world hub's "New BottleCap!" popup) and counts it in
 * bottleCapCount, up to 30, calling SetUnlockFlag(1), (4) and (6) once the
 * count reaches 10, 20 and 30.
 */
void UnlockBottleCap(s32 a) {
    s32 mask;
    {
        u8 byteVal = g_currentSaveSlot->bottleCaps[a >> 3];
        mask = BIT_ARRAY_MASK(a);

        if (byteVal & mask) {
            return;
        }
        g_currentSaveSlot->bottleCaps[a >> 3] |= mask;
    }

    g_currentSaveSlot->bottleCapNotice = 1;

    if (g_currentSaveSlot->bottleCapCount >= 0x1E) {
        return;
    }
    (g_currentSaveSlot->bottleCapCount)++;

    if (g_currentSaveSlot->bottleCapCount >= 0xA) {
        SetUnlockFlag(1);
    }
    if (g_currentSaveSlot->bottleCapCount >= 0x14) {
        SetUnlockFlag(4);
    }
    if (g_currentSaveSlot->bottleCapCount >= 0x1E) {
        SetUnlockFlag(6);
    }
}

/**
 * @note Address: 0x80026E2C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Returns the modelKind of actor stack[-1] if it is a type 4 actor, else -1.
 */
void OpConditionalExtraDataField0x78(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];

    dest->result = -1;
    if ((s32) actor->type == 4) {
        RenderSlotExtraData *extraData = actor->extraData;
        dest->result = extraData->modelKind;
    }
}

/**
 * @note Address: 0x80026E54
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Returns the results screen's characterParts[stack[-2]][stack[-1]].
 */
void OpGetResultsCharacterPart(KeroFiber *record, void *stack) {
    record->result = (s32) g_resultsScreenContext->characterParts[((s32 *) stack)[-2]][((s32 *) stack)[-1]];
}

/**
 * @note Address: 0x80026E7C
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Returns whether the results screen's or the save screen's message has
 * finished typing out, whichever screen is current; in any other game state the
 * result is left alone.
 */
void OpSetActorResultFromGameStateThunk(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        dest->result = IsResultsMessageFinished();
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        dest->result = IsSaveScreenMessageFinished();
    }
}

/**
 * @note Address: 0x80026ECC
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets the results screen's step within its current phase
 * (ResultsScreenContext.phaseStep); the script-side sibling of OpSetPhaseStep.
 */
void OpSetResultsPhaseStep(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_resultsScreenContext->phaseStep = (u8) *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80026EDC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Passes stack[-1] to ShiftAndStoreHistoryByte, which moves the results
 * screen's current byte into its previous slot and stores the new one.
 */
void OpShiftAndStoreHistoryByte(KeroFiber *unused, void *ctx) {
    ShiftAndStoreHistoryByte(*(s32 *) ((u8 *) ctx - 4));
}

extern s8 g_resultsListLanguageOffset[4];

/**
 * @note Address: 0x80026F00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns the results screen value picked by stack[-1] (GetResultsValue).
 */
void OpGetResultsValue(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetResultsValue(stack[-1]);
}

/**
 * @note Address: 0x80026F34
 * @note Size: 0x104
 * @note Match: 100.00% (fuzzy)
 *
 * Plays UI sound stack[-6] (if positive), then shows the current language's
 * message (the argument at g_resultsListLanguageOffset[language] - 1; 0 for
 * none) on the results or save screen. On the results screen in language 1
 * nothing is shown when a sound was given.
 */
void OpPlayUISoundAndShowLocalizedMessage(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    s32 language = GetLanguage();

    if (listI[-6] > 0) {
        PlayUISound(listI[-6]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        if (GetLanguage() == 1 && listI[-6] != 0) {
            return;
        }
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[g_resultsListLanguageOffset[language] - 1];

        if (val == 0) {
            SetResultsMessageText(0);
        } else {
            SetResultsMessageText(GetKeroResource(record->vm, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[g_resultsListLanguageOffset[language] - 1];

        if (val == 0) {
            SetSaveScreenMessageText(0);
        } else {
            SetSaveScreenMessageText(GetKeroResource(record->vm, val));
        }
    }
}

/**
 * @note Address: 0x80027038
 * @note Size: 0x104
 * @note Match: 100.00% (fuzzy)
 *
 * As OpPlayUISoundAndShowLocalizedMessage, but stack[-6] is a stream track
 * (PlayStreamTrack).
 */
void OpValueAndShowLocalizedMessage(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    s32 language = GetLanguage();

    if (listI[-6] > 0) {
        PlayStreamTrack(listI[-6]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        if (GetLanguage() == 1 && listI[-6] != 0) {
            return;
        }
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[g_resultsListLanguageOffset[language] - 1];

        if (val == 0) {
            SetResultsMessageText(0);
        } else {
            SetResultsMessageText(GetKeroResource(record->vm, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[g_resultsListLanguageOffset[language] - 1];

        if (val == 0) {
            SetSaveScreenMessageText(0);
        } else {
            SetSaveScreenMessageText(GetKeroResource(record->vm, val));
        }
    }
}

/**
 * @note Address: 0x8002713C
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Plays stream track stack[-2] (if positive) and shows the message string
 * stack[-1] (0 for none) on the results or save screen.
 */
void OpValueAndShowMessage(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;

    if (listI[-2] > 0) {
        PlayStreamTrack(listI[-2]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[-1];

        if (val == 0) {
            SetResultsMessageText(0);
        } else {
            SetResultsMessageText(GetKeroResource(record->vm, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[-1];

        if (val == 0) {
            SetSaveScreenMessageText(0);
        } else {
            SetSaveScreenMessageText(GetKeroResource(record->vm, val));
        }
    }
}

/**
 * @note Address: 0x800271E0
 * @note Size: 0x78
 *
 * Appends stack[-1] to g_levelTransitionParams.rank: stores it at
 * rank[playerCount] (at most rank[3]), advances playerCount below 4 and returns
 * the index used. A negative stack[-1] resets the ranks to -1 and playerCount
 * to 0 and returns -1.
 */
void OpRecordLevelTransitionValueSlot(KeroFiber *record, void *stack) {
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

        g_levelTransitionParams.rank[count] = listI[-1];
        record->result = count;
    }
}

/**
 * @note Address: 0x80027258
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Spawns character stack[-1]'s model actors and returns the primary one.
 */
void OpSpawnCharacterActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnCharacterActor(stack[-1]);
}

/**
 * @note Address: 0x8002728C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns the active select screen's phase.
 */
void OpGetSelectScreenPhase(KeroFiber *dest, void *stack) {
    dest->result = g_selectScreenState.common->phase;
}

/**
 * @note Address: 0x8002729C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Moves the active select screen to phase 1, latching the previous phase
 * and clearing phaseStep.
 */
void OpSetSelectScreenPhase1(KeroFiber *record, void *stack) {
    g_selectScreenState.common->prevPhase = g_selectScreenState.common->phase;
    g_selectScreenState.common->phase = 1;
    g_selectScreenState.common->phaseStep = 0;
}

/**
 * @note Address: 0x800272C4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets flag 0x4 of g_levelTransitionParams and stores stack[-1] as players[1].id.
 */
void OpSetLevelTransitionByte(KeroFiber *record, void *stack) {

    g_levelTransitionParams.flags |= 0x4;
    g_levelTransitionParams.players[1].id = (u8) ((s32 *) stack)[-1];
}

/**
 * @note Address: 0x800272E4
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * ORs stack[-1] into g_levelTransitionParams.flags.
 */
void OpLevelTransitionFlagBits0x96(KeroFiber *owner, void *stack) {
    s32 value = *(s32 *) ((u8 *) stack - 4);
    g_levelTransitionParams.flags |= value;
}


/**
 * @note Address: 0x80027300
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Returns whether the active select screen is in phase 9.
 */
void OpIsSelectScreenPhase9(KeroFiber *dest, void *stack) {
    dest->result = (g_selectScreenState.common->phase == 9);
}

/**
 * @note Address: 0x8002731C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Plays world hub movie stack[-1].
 */
void OpPlayWorldHubMovie(KeroFiber *unused, void *ctx) {
    PlayWorldHubMovie(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x80027340
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Loads stage stack[-1]: if it has an entry in g_stateAssetTable, stores it in
 * g_pendingStageIndex and requests a transition to GAME_STATE_NOW_LOADING.
 */
void OpRequestGameStateTransition(KeroFiber *record, void *stack) {
    s32 idx = ((s32 *) stack)[-1];

    if (g_stateAssetTable[idx] != NULL) {
        g_pendingStageIndex = idx;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_NOW_LOADING;
    }
}

/**
 * @note Address: 0x80027378
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Leaves the course select: RequestCourseSelectTransitionOut(stack[-2], stack[-1]).
 */
void OpRequestCourseSelectTransitionOut(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    RequestCourseSelectTransitionOut(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800273A0
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Course select: moves to phase 5 (stack[-2] nonzero) or 6 unless already
 * there, storing stack[-1] in field0x150, latching the previous phase and
 * clearing phaseStep.
 */
void OpAdvanceStateByteAndStorePayload0x150(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    WorldHubState *state = g_selectScreenState.courseSelect;
    s32 newPhase = (listI[-2] != 0) ? 5 : 6;

    if (newPhase != state->phase) {
        state->field0x150 = listI[-1];
        state->prevPhase = state->phase;
        state->phase = (u8) newPhase;
        state->phaseStep = 0;
    }
}

/**
 * @note Address: 0x800273E4
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * As OpSetActorAnimChannelNodeFlag, for the course select's actor stack[-3]
 * (the pointer at word stack[-3] + 7 of its state); does nothing for a NULL
 * entry.
 */
void OpSetAnimChannelNodeFlag(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    void **arr = (void **) g_selectScreenState.courseSelect;
    void *a = arr[listI[-3] + 7];

    if (a != NULL) {
        SetAnimChannelNodeFlag((Actor *) a, listI[-2], listI[-1]);
    }
}

/**
 * @note Address: 0x8002742C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Sets g_levelData->introCurveTable (the course intro fly-over curves) to the
 * script resource stack[-1], past its first word.
 */
void OpSetIntroCurveTable(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    g_levelData->introCurveTable = (void **) ((u8 *) GetKeroResource(dest->vm, stack[-1]) + 4);
}

/**
 * @note Address: 0x80027464
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Scores event `stack[-2]`, variant `stack[-1]` (see ComboScoreEntry): for
 * non-negative points, plays the combo sound for g_levelData's field77B combo
 * counter (0x133-0x136); a penalty plays 0x169 instead, unless the active item
 * (-1 while flag 0x08000000 is set) is 0xF, where it scores 0 silently. Returns
 * (combo + 1) * points, then resets or raises the combo per the entry's masks.
 */
void OpUpdateLevelTallySoundAndCounter(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    ComboScoreEntry *entry = &g_comboScoreTable[listI[-2]];
    s32 level = entry->points[listI[-1]];
    s32 soundId = -1;

    if (level >= 0) {
        switch (g_levelData->field77B) {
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
        s32 pendingId = (g_levelData->flags & 0x08000000) ? -1 : g_levelData->activeItem;

        if (pendingId == 0xF) {
            level = 0;
        } else {
            soundId = 0x169;
        }
    }

    if (soundId >= 0) {
        PlayUISound(soundId);
    }
    {
        s32 counter = g_levelData->field77B;

        record->result = (counter + 1) * level;
    }

    if (entry->breakMask & (1 << listI[-1])) {
        g_levelData->field77B = 0;
        return;
    }
    if (entry->comboMask & (1 << listI[-1])) {
        g_levelData->field77B += 1;
        if (g_levelData->field77B > 3) {
            g_levelData->field77B = 3;
        }
    }
}

/**
 * @note Address: 0x800275D0
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Sets the active player's nextColor (the color the frog takes on landing) to
 * stack[-1], unless the active item (-1 while flag 0x08000000 is set) is 0xF
 * (Power-Star) and the current value is already below it.
 */
void OpSetFrogColor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 idx = g_levelData->activePlayer;
    u32 flags = g_levelData->flags;
    PlayerState *player = &g_levelData->playerStates[idx];
    s32 mode;

    if (flags & 0x08000000) {
        mode = -1;
    } else {
        mode = g_levelData->activeItem;
    }

    if (mode == 0xF) {
        if (player->nextColor < stack[-1]) {
            return;
        }
    }
    player->nextColor = (u8) stack[-1];
}

/**
 * @note Address: 0x80027620
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Stores stack[-2] in g_levelTransitionParams.mode1 and stack[-1] in mode0.
 */
void OpLevelTransitionFields0x94(KeroFiber *owner, void *stack) {
    g_levelTransitionParams.mode1 = *(s32 *) ((u8 *) stack - 8);
    g_levelTransitionParams.mode0 = *(s32 *) ((u8 *) stack - 4);
}

/**
 * @note Address: 0x8002763C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets the level's step within its current phase (LevelData.phaseStep), so a
 * script can move a phase on, e.g. to step 3 or 4.
 */
void OpSetPhaseStep(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_levelData->phaseStep = (s8) *(s32 *) (end - 4);
}

/**
 * @note Address: 0x8002764C / 0x80027670
 * @note Size: 0x24 each
 * @note Match: 100% (fuzzy)
 *
 * Set the level's sub-state to 4 and 6 respectively (SetLevelSubState).
 */
void OpSetLevelSubState4(KeroFiber *record, void *stack) {
    SetLevelSubState(4);
}

void OpSetLevelSubState6(KeroFiber *record, void *stack) {
    SetLevelSubState(6);
}

/**
 * @note Address: 0x80027694
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Adds `stack[-1]` to the active player's score, clamped to [0, 999999], and
 * returns the new score. A negative amount is dropped while the active item is
 * 0xF (Power-Star). Retail keeps g_levelData + activePlayer * 0xA0 across the
 * clamp, hence the score is reached as playerStates[0] of LevelDataPlus.
 */
static inline u8 *LevelDataPlus(s32 offset) {
    return (u8 *) g_levelData + offset;
}

void OpAddToLevelTally(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 val = stack[-1];

    if (val < 0) {
        s32 flag;

        if (g_levelData->flags & 0x08000000) {
            flag = -1;
        } else {
            flag = g_levelData->activeItem;
        }
        if (flag == 0xF) {
            val = 0;
        }
    }

    {
        LevelData *sub = (LevelData *) LevelDataPlus(g_levelData->activePlayer * sizeof(PlayerState));

        val = sub->playerStates[0].score + val;

        if (val < 0) {
            val = 0;
        } else if (val > 999999) {
            val = 999999;
        }
        sub->playerStates[0].score = val;
        dest->result = val;
    }
}

/**
 * @note Address: 0x8002770C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Records the active player's turn (RecordPlayerTurn).
 */
void ForwardVoidCallToRecordPlayerTurn(KeroFiber *record, void *stack) {
    RecordPlayerTurn();
}


/* The task ops below act on the four particle Tasks a TaskOwner keeps
 * (TaskOwner.tasks): index -1 means all four, skipping NULL ones, any other
 * index just that one. */

/**
 * @note Address: 0x8002772C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Returns the second word of actor stack[-1]'s extraData, or 0 if it has none.
 */
void OpExtraDataField0x4WithFallback(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    void *extraData = actor->extraData;

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 4); /* extra data type unknown here */
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80027754
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Moves actor stack[-4] to the level's aimTarget plus the offset
 * stack[-3..-1]; does nothing for a NULL actor or without level data.
 */
void OpAddStatePositionOffsetToTarget(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *target = (Actor *) stack[-4];
    LevelData *state;

    if (target == NULL) {
        return;
    }

    state = g_levelData;
    if (state == NULL) {
        return;
    }

    target->pos.x = state->aimTarget.x + *(f32 *) &stack[-3];
    target->pos.y = state->aimTarget.y + *(f32 *) &stack[-2];
    target->pos.z = state->aimTarget.z + *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800277A0
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Returns level value stack[-2] (0-19), for player stack[-1] where it applies
 * (GetLevelDataValue).
 */
void OpGetLevelDataValue(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = GetLevelDataValue(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800277D8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets the radius of task stack[-2] of owner stack[-3] to stack[-1]; unlike
 * OpSetTaskRadius it takes no -1 and does not check for a NULL task.
 */
void OpSetIndexedTaskRadius(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ParticleTask **channels = ((TaskOwner *) stack[-3])->tasks;
    ParticleTask *target = channels[stack[-2]];

    target->radius = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800277F8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Fills particle pool stack[-2] of owner stack[-3] from the points of actor
 * stack[-1]'s shape (FillBurstPoolFromShape).
 */
void OpFillBurstPoolFromShape(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    FillBurstPoolFromShape((void *) stack[-3], stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x80027828
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Steps pool stack[-3] of owner stack[-4] in mode stack[-2] (StepTrailPool),
 * with the TrailPoolParams in script resource stack[-1], past its first word.
 */
void OpStepTrailPool(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    void *a = (void *) listI[-4];
    void *b = (void *) listI[-3];
    u8 *resolved = GetKeroResource(record->vm, listI[-1]);

    StepTrailPool((Actor *) a, (s32) b, listI[-2], resolved + 4);
}

/**
 * @note Address: 0x8002788C
 * @note Size: 0x78
 *
 * Sets the selected tasks' lifeSpread to stack[-1].
 */
void OpSetTaskLifeSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->lifeSpread = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->lifeSpread = value;
    }
}

/**
 * @note Address: 0x80027904
 * @note Size: 0x78
 *
 * Sets the selected tasks' speedSpread to stack[-1].
 */
void OpSetTaskSpeedSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->speedSpread = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->speedSpread = value;
    }
}

/**
 * @note Address: 0x8002797C
 * @note Size: 0x78
 *
 * Sets the selected tasks' sizeSpread to stack[-1].
 */
void OpSetTaskSizeSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->sizeSpread = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->sizeSpread = value;
    }
}

/**
 * @note Address: 0x800279F4
 * @note Size: 0x100
 *
 * Sets the selected tasks' colorSpread to stack[-4..-1].
 */
void OpSetTaskColorSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-6];
    s32 index = stack[-5];
    ParticleTask *task;
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            task = owner->tasks[i];
            if (task != NULL) {
                task->colorSpread[0] = *(f32 *) &stack[-4];
                task->colorSpread[1] = *(f32 *) &stack[-3];
                task->colorSpread[2] = *(f32 *) &stack[-2];
                task->colorSpread[3] = *(f32 *) &stack[-1];
            }
        }
    } else {
        task = owner->tasks[index];
        if (task != NULL) {
            task->colorSpread[0] = *(f32 *) &stack[-4];
            task->colorSpread[1] = *(f32 *) &stack[-3];
            task->colorSpread[2] = *(f32 *) &stack[-2];
            task->colorSpread[3] = *(f32 *) &stack[-1];
        }
    }
}

/**
 * @note Address: 0x80027AF4
 * @note Size: 0x78
 *
 * Sets the selected tasks' gravitySpread to stack[-1].
 */
void OpSetTaskGravitySpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->gravitySpread = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->gravitySpread = value;
    }
}

/**
 * @note Address: 0x80027B6C
 * @note Size: 0x78
 *
 * Sets the selected tasks' radius to stack[-1].
 */
void OpSetTaskRadius(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->radius = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->radius = value;
    }
}

/**
 * @note Address: 0x80027BE4
 * @note Size: 0xB8
 *
 * Clears PARTICLE_TASK_PAUSED on the selected tasks and zeroes their emitAccum.
 */
void OpResumeTaskEmission(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    ParticleTask *task;
    s32 i;

    if (index == -1) {
        f32 zero = 0.0f;

        for (i = 0; i < 4; i++) {
            task = owner->tasks[i];
            if (task != NULL) {
                task->flags &= ~PARTICLE_TASK_PAUSED;
                task->emitAccum = zero;
            }
        }
    } else {
        task = owner->tasks[index];
        if (task != NULL) {
            task->flags &= ~PARTICLE_TASK_PAUSED;
            task->emitAccum = 0.0f;
        }
    }
}

/**
 * @note Address: 0x80027C9C
 * @note Size: 0xB0
 *
 * Clears flag bits stack[-1] on the selected tasks.
 */
void OpClearTaskFlags(KeroFiber *dest, void *stackRaw) {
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
 * Sets flag bits stack[-1] on the selected tasks.
 */
void OpSetTaskFlags(KeroFiber *dest, void *stackRaw) {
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
 * @note Match: 100.00% (fuzzy)
 *
 * Allocates task stack[-3] of owner stack[-5] into its tasks[stack[-4]]
 * (AllocTask, stride 0x70) and fills it from the PackedParticleTemplate script
 * resource stack[-2]: rates, life, speed, gravity, size and roll with their
 * spreads, the three packed colors unpacked to floats, and the vertex array.
 * Then sets the owner as its bounds and stack[-1] as its kind.
 *
 * NonMatching: retail loads the g_colorByteScale pair once for all three
 * colors; UnpackColor4f reloads it for the second and third.
 */
void OpAllocTaskAndApplySpawnTemplateInlineQuantized1(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *owner = (u8 *) listI[-5];
    s32 slotIdx = listI[-4];
    ParticleTask *task = AllocTask(listI[-3], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        PackedParticleTemplate *tmpl = GetKeroResource(record->vm, listI[-2]);

        task->emitRate = tmpl->emitRate;
        task->life = tmpl->life;
        task->lifeSpread = tmpl->lifeSpread;
        task->cone = tmpl->cone;
        task->speed = tmpl->speed;
        task->speedSpread = tmpl->speedSpread;
        task->gravity = tmpl->gravity;
        task->gravitySpread = tmpl->gravitySpread;
        task->gravityEnd = tmpl->gravityEnd;
        task->size = tmpl->size;
        task->sizeSpread = tmpl->sizeSpread;
        task->sizeEnd = tmpl->sizeEnd;
        task->roll = tmpl->roll;
        task->rollSpread = tmpl->rollSpread;

        {
            GXColor start;
            GXColor spread;
            GXColor end;

            PsPair scale;

            start = tmpl->colorStart;
            scale = UnpackColor4f(task->colorStart, &start.r, g_colorByteScale);
            spread = tmpl->colorSpread;
            UnpackColor4fK(task->colorSpread, &spread.r, scale);
            end = tmpl->colorEnd;
            UnpackColor4fK(task->colorEnd, &end.r, scale);
        }

        task->vertexArray = (u16) tmpl->vertexArray;
        task->bounds = (Actor *) owner;
        task->kind = (u16) listI[-1];
    }
}

/**
 * @note Address: 0x80027F54
 * @note Size: 0x100
 * @note Match: 100% (fuzzy)
 *
 * Allocates task stack[-2] of owner stack[-4] into its tasks[stack[-3]]
 * (AllocTask, stride 0x70) and fills it from the ParticleTemplate script
 * resource stack[-1] as ApplySpawnTemplateToTask does (inlined in retail), then
 * sets the owner as its bounds.
 */
void OpAllocTaskAndApplySpawnTemplateInline1(KeroFiber *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *owner = (u8 *) listI[-4];
    s32 slotIdx = listI[-3];
    ParticleTask *task = AllocTask(listI[-2], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        ParticleTemplate *tmpl = GetKeroResource(record->vm, listI[-1]);

        task->emitRate = tmpl->emitRate;
        task->life = tmpl->life;
        task->lifeSpread = tmpl->lifeSpread;
        task->cone = tmpl->cone;
        task->speed = tmpl->speed;
        task->gravity = tmpl->gravity;
        task->gravityEnd = tmpl->gravityEnd;
        task->size = tmpl->size;
        task->sizeEnd = tmpl->sizeEnd;
        task->colorStart[0] = tmpl->colorStart[0];
        task->colorStart[1] = tmpl->colorStart[1];
        task->colorStart[2] = tmpl->colorStart[2];
        task->colorStart[3] = tmpl->colorStart[3];
        task->colorEnd[0] = tmpl->colorEnd[0];
        task->colorEnd[1] = tmpl->colorEnd[1];
        task->colorEnd[2] = tmpl->colorEnd[2];
        task->colorEnd[3] = tmpl->colorEnd[3];
        task->vertexArray = (s16) tmpl->vertexArray;

        task->bounds = (Actor *) owner;
    }
}

/**
 * @note Address: 0x80028054
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Copies a ParticleTemplate's emission rate, life, cone, speed, gravity, size,
 * start and end colors and vertex array into a freshly allocated particle task.
 */
void ApplySpawnTemplateToTask(ParticleTask *task, ParticleTemplate *tmpl) {
    task->emitRate = tmpl->emitRate;
    task->life = tmpl->life;
    task->lifeSpread = tmpl->lifeSpread;
    task->cone = tmpl->cone;
    task->speed = tmpl->speed;
    task->gravity = tmpl->gravity;
    task->gravityEnd = tmpl->gravityEnd;
    task->size = tmpl->size;
    task->sizeEnd = tmpl->sizeEnd;
    task->colorStart[0] = tmpl->colorStart[0];
    task->colorStart[1] = tmpl->colorStart[1];
    task->colorStart[2] = tmpl->colorStart[2];
    task->colorStart[3] = tmpl->colorStart[3];
    task->colorEnd[0] = tmpl->colorEnd[0];
    task->colorEnd[1] = tmpl->colorEnd[1];
    task->colorEnd[2] = tmpl->colorEnd[2];
    task->colorEnd[3] = tmpl->colorEnd[3];
    task->vertexArray = tmpl->vertexArray;
}

/**
 * @note Address: 0x800280E8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Returns stack[-1], a float, truncated to an integer.
 */
void OpFloatToIntCast(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x80028108
 * @note Size: 0x30
 * @note Match: 91.67% (instrs, 11/12)
 *
 * Returns stack[-1] converted to a float, as its bits. The remaining difference
 * is where the int-to-float bias constant is pooled.
 */
void OpIntToFloat(KeroFiber *ctx, void *stack) {
    *(f32 *) &ctx->result = (f32) *(s32 *) ((u8 *) stack - 4);
}


/**
 * @note Address: 0x80028138
 * @note Size: 0xA0 total (8 functions, 0x14 each)
 * @note Match: 100% (fuzzy)
 *
 * Script arithmetic: each returns stack[-2] op stack[-1], as floats (OpFloat*,
 * the result as its bits) or integers (OpInt*).
 */
void OpFloatDiv(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] / *(f32 *) &stack[-1];
}

void OpFloatMul(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] * *(f32 *) &stack[-1];
}

void OpIntDiv(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] / stack[-1];
}

void OpIntMul(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] * stack[-1];
}

void OpFloatSub(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] - *(f32 *) &stack[-1];
}

void OpFloatAdd(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] + *(f32 *) &stack[-1];
}

void OpIntSub(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] - stack[-1];
}

void OpIntAdd(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] + stack[-1];
}

/**
 * @note Address: 0x800281D8
 * @note Size: 0xB8
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the active view's camera basis from the Euler angles stack[-3..-1] in
 * degrees (RotZXYToMtx44, transposed).
 */
void OpSetSceneRotationFromEulerAngles(KeroFiber *record, void *stack) {
    f32 *listF = (f32 *) stack;
    AlignedMtx44 mtx;
    SceneView *rot = g_scene->activeView;

    RotZXYToMtx44(mtx.m, PI_F * listF[-3] / 180.0f, PI_F * listF[-2] / 180.0f,
                PI_F * listF[-1] / 180.0f);

    rot->camera.basis[0][0] = mtx.m[0][0];
    rot->camera.basis[0][1] = mtx.m[1][0];
    rot->camera.basis[0][2] = mtx.m[2][0];
    rot->camera.basis[1][0] = mtx.m[0][1];
    rot->camera.basis[1][1] = mtx.m[1][1];
    rot->camera.basis[1][2] = mtx.m[2][1];
    rot->camera.basis[2][0] = mtx.m[0][2];
    rot->camera.basis[2][1] = mtx.m[1][2];
    rot->camera.basis[2][2] = mtx.m[2][2];
}

/**
 * @note Address: 0x80028290
 * @note Size: 0x64
 * @note Match: 91.52% (fuzzy)
 *
 * Starts a camera transition of the active view, lasting stack[-7], to the eye
 * stack[-6..-4], looking at stack[-3..-1].
 *
 * NonMatching: instruction scheduling and register numbering only.
 */
void OpStartCameraTransition(KeroFiber *record, void *stack) {
    f32 *listF = (f32 *) stack;
    Vec points[2];
    f32 time;

    points[0].x = listF[-6];
    points[0].y = listF[-5];
    points[0].z = listF[-4];
    points[1].x = listF[-3];
    points[1].y = listF[-2];
    time = listF[-7];
    points[1].z = listF[-1];
    StartSceneViewTransition(g_scene->activeView, &points[0], time, &points[1]);
}

/**
 * @note Address: 0x800282F4
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Places the active view's follow eye at yaw stack[-3] and pitch stack[-2]
 * (degrees) and distance stack[-1] (PlaceFollowViewEye).
 */
void OpPlaceFollowViewEye(KeroFiber *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 c1 = PI_F;
    f32 c2 = 180.0f;
    f32 mulA = c1 * listF[-3];
    f32 mulB = c1 * listF[-2];
    f32 arg = listF[-1];
    SceneView *actor = g_scene->activeView;

    PlaceFollowViewEye(actor, mulA / 180.0f, mulB / c2, arg);
}

/**
 * @note Address: 0x80028340
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Copies scene view slot stack[-1] into slot stack[-2] (CopySceneSlotView).
 */
void OpCopySceneSlotView(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    CopySceneSlotView(g_scene, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80028370
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Activates scene view stack[-1].
 */
void OpActivateView(KeroFiber *unused, void *arg1) {
    ActivateSceneView(g_scene, *(s32 *) ((u8 *) arg1 - 4));
}

/**
 * @note Address: 0x80028398
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the active view's fovY to stack[-1] * aspect * PI / 360 and updates its
 * projection.
 *
 * NonMatching: scheduling only; retail loads 360.0f before reading g_scene.
 */
void OpSetCameraFov(KeroFiber *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 c1 = PI_F;
    f32 c2 = 360.0f;
    Scene *mgr = g_scene;
    f32 arg = listF[-1];
    SceneView *actor = mgr->activeView;
    f32 val = c1 * (actor->aspect * arg);

    actor->fovY = val / c2;
    UpdateSceneViewProjection(actor);
}

/**
 * @note Address: 0x800283E0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Returns the active view's field of view in OpSetCameraFov's units,
 * 360 * fovY / (PI * aspect), as float bits.
 */
void OpAspectRatio(KeroFiber *dest, void *stack) {

    SceneView *renderState = g_scene->activeView;

    *(f32 *) &dest->result = (360.0f * renderState->fovY)
        / (PI_F * renderState->aspect);
}

/**
 * @note Address: 0x8002840C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Makes the active view follow node stack[-2] with the target offset
 * (0, stack[-1], 0) (SetSceneViewFollowTarget).
 */
void OpSetCameraFollowTarget(KeroFiber *record, void *stack) {
    SetSceneViewFollowTarget(g_scene->activeView,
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
 * Re-aims the active view's camera from its eye at its lookTarget, Y up.
 */
void OpRefreshCameraLookAt(KeroFiber *record, void *stack) {
    SceneView *view = g_scene->activeView;

    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}

/**
 * @note Address: 0x80028484
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Aims the active view's camera from its eye at the point stack[-3..-1], Y up.
 */
void OpSetSceneCameraLookAt(KeroFiber *record, void *stack) {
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
 * Moves the active view's camera eye to stack[-3..-1].
 */
void OpSetVecXYZ(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetVecXYZ((f32 *) g_scene->activeView, *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002850C
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Sets the active view's camera basis to a rotation of stack[-1] about the
 * axis stack[-4..-2] (AxisAngleToMtx44, transposed).
 */
void OpAxisAngleToSceneRotation(KeroFiber *owner, void *stack) {
    Vec axis;
    AlignedMtx44 mtx;
    SceneView *rot = g_scene->activeView;

    axis.x = ((f32 *) stack)[-4];
    axis.y = ((f32 *) stack)[-3];
    axis.z = ((f32 *) stack)[-2];
    AxisAngleToMtx44(mtx.m, &axis, ((f32 *) stack)[-1]);

    rot->camera.basis[0][0] = mtx.m[0][0];
    rot->camera.basis[0][1] = mtx.m[1][0];
    rot->camera.basis[0][2] = mtx.m[2][0];
    rot->camera.basis[1][0] = mtx.m[0][1];
    rot->camera.basis[1][1] = mtx.m[1][1];
    rot->camera.basis[1][2] = mtx.m[2][1];
    rot->camera.basis[2][0] = mtx.m[0][2];
    rot->camera.basis[2][1] = mtx.m[1][2];
    rot->camera.basis[2][2] = mtx.m[2][2];
}

/**
 * @note Address: 0x800285BC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets the active view's status (its camera mode) to stack[-1].
 */
void OpSetCameraMode(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_scene->activeView->status = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x800285D0
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Returns scene light stack[-1], or NULL if there is no such light.
 */
void OpGetSceneLight(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = (s32) GetSceneLight(g_scene->lights, stack[-1]);
}

/**
 * @note Address: 0x8002860C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets the direction of scene light stack[-4] (from OpGetSceneLight) to stack[-3..-1].
 */
void OpSetVec3FieldViaIndirectPtr0x1C(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SceneLight *p = (SceneLight *) stack[-4];

    p->desc.dir.x = *(f32 *) &stack[-3];
    p->desc.dir.y = *(f32 *) &stack[-2];
    p->desc.dir.z = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002862C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets the position of scene light stack[-4] (from OpGetSceneLight) to stack[-3..-1].
 */
void OpSetVec3FieldViaIndirectPtr0x10(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SceneLight *p = (SceneLight *) stack[-4];

    p->desc.pos.x = *(f32 *) &stack[-3];
    p->desc.pos.y = *(f32 *) &stack[-2];
    p->desc.pos.z = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002864C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets scene light stack[-2]'s desc.unk2C to stack[-1].
 */
void SetIndirectFloatField0x2C(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    (*(SceneLight **) (end - 8))->desc.unk2C = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x8002865C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets scene light stack[-2]'s range to stack[-1].
 */
void SetIndirectFloatField0x28(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    (*(SceneLight **) (end - 8))->desc.range = *(f32 *) (end - 4);
}


/**
 * @note Address: 0x8002866C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets scene light stack[-4]'s attenuation factors attnK[0..2] to stack[-3..-1].
 */
void OpSetVec3FieldViaIndirectPtr0x30(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SceneLight *p = (SceneLight *) stack[-4];

    p->desc.attnK[0] = *(f32 *) &stack[-3];
    p->desc.attnK[1] = *(f32 *) &stack[-2];
    p->desc.attnK[2] = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002868C
 * @note Size: 0x190
 * @note Match: 100% (fuzzy)
 *
 * Quantizes the RGB color stack[-3..-1] (alpha 0) and stores it in light
 * description stack[-5]'s unk0C, color and unk08 for bits 1, 2 and 4 of
 * stack[-4]; each store sets the matching bit of flags if the color is nonzero
 * and clears it otherwise. The 16-byte-aligned AlignedVec4 locals reproduce
 * retail's stack-realigning prologue.
 */
void OpStoreQuantizedColorByFlag(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    LightDesc *dst = (LightDesc *) argStack[-5];

    if (argStack[-4] & 1) {
        AlignedVec4 in4;
        s32 packed;

        in4.v[0] = *(f32 *) &argStack[-3];
        in4.v[1] = *(f32 *) &argStack[-2];
        in4.v[2] = *(f32 *) &argStack[-1];
        in4.v[3] = 0.0f;
        QuantizeColor4f((u8 *) &packed, in4.v);
        dst->unk0C = packed;
        if (*(u32 *) &dst->unk0C == 0) {
            dst->flags &= ~1;
        } else {
            dst->flags |= 1;
        }
    }
    if (argStack[-4] & 2) {
        AlignedVec4 in4;
        s32 packed;

        in4.v[0] = *(f32 *) &argStack[-3];
        in4.v[1] = *(f32 *) &argStack[-2];
        in4.v[2] = *(f32 *) &argStack[-1];
        in4.v[3] = 0.0f;
        QuantizeColor4f((u8 *) &packed, in4.v);
        *(s32 *) &dst->color = packed;
        if (*(u32 *) &dst->color == 0) {
            dst->flags &= ~2;
        } else {
            dst->flags |= 2;
        }
    }
    if (argStack[-4] & 4) {
        AlignedVec4 in4;
        s32 packed;

        in4.v[0] = *(f32 *) &argStack[-3];
        in4.v[1] = *(f32 *) &argStack[-2];
        in4.v[2] = *(f32 *) &argStack[-1];
        in4.v[3] = 0.0f;
        QuantizeColor4f((u8 *) &packed, in4.v);
        *(s32 *) &dst->unk08 = packed;
        if (*(u32 *) &dst->unk08 == 0) {
            dst->flags &= ~4;
        } else {
            dst->flags |= 4;
        }
    }
}

/**
 * @note Address: 0x8002881C
 * @note Size: 0x238
 * @note Match: 96.97% (fuzzy)
 *
 * Adds a scene light built from the script's light resource `stack[-1]`: its
 * type, three RGB colors (made u8 with alpha 0), then the type's own
 * parameters. Returns the light (NULL if none).
 *
 * NonMatching: retail loads the quantize scale once, before the first
 * color; QuantizeColor4f reloads it for each.
 */
void OpAddSceneLight(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    SceneLightResource *res = GetKeroResource(record->vm, argStack[-1]);
    SceneLight *light = AddSceneLight(g_scene->lights);

    if (light != NULL) {
        AlignedVec4 in4;
        GXColor color;
        GXColor unk08;
        s32 unk0C;

        light->desc.type = res->type;

        in4.v[0] = res->color[0];
        in4.v[1] = res->color[1];
        in4.v[2] = res->color[2];
        in4.v[3] = 0.0f;
        QuantizeColor4f((u8 *) &color, in4.v);
        light->desc.color = color;

        in4.v[0] = res->unk08[0];
        in4.v[1] = res->unk08[1];
        in4.v[2] = res->unk08[2];
        in4.v[3] = 0.0f;
        QuantizeColor4f((u8 *) &unk08, in4.v);
        light->desc.unk08 = unk08;

        in4.v[0] = res->unk0C[0];
        in4.v[1] = res->unk0C[1];
        in4.v[2] = res->unk0C[2];
        in4.v[3] = 0.0f;
        QuantizeColor4f((u8 *) &unk0C, in4.v);
        light->desc.unk0C = unk0C;

        switch (res->type) {
        case LIGHT_POINT:
            light->desc.pos.x = res->point.pos.x;
            light->desc.pos.y = res->point.pos.y;
            light->desc.pos.z = res->point.pos.z;
            light->desc.range = res->point.range;
            light->desc.unk2C = res->point.unk2C;
            light->desc.attnK[0] = res->point.attnK[0];
            light->desc.attnK[1] = res->point.attnK[1];
            light->desc.attnK[2] = res->point.attnK[2];
            light->desc.flags = res->point.flags;
            break;
        case LIGHT_SPOT:
            light->desc.pos.x = res->spot.pos.x;
            light->desc.pos.y = res->spot.pos.y;
            light->desc.pos.z = res->spot.pos.z;
            light->desc.dir.x = res->spot.dir.x;
            light->desc.dir.y = res->spot.dir.y;
            light->desc.dir.z = res->spot.dir.z;
            light->desc.range = res->spot.range;
            light->desc.unk2C = res->spot.unk2C;
            light->desc.attnK[0] = res->spot.attnK[0];
            light->desc.attnK[1] = res->spot.attnK[1];
            light->desc.attnK[2] = res->spot.attnK[2];
            light->desc.spotAngle = res->spot.spotAngle;
            light->desc.unk40 = res->spot.unk40;
            light->desc.flags = res->spot.flags;
            break;
        case LIGHT_DIRECTIONAL:
            light->desc.dir.x = res->directional.dir.x;
            light->desc.dir.y = res->directional.dir.y;
            light->desc.dir.z = res->directional.dir.z;
            light->desc.flags = res->directional.flags;
            break;
        default:
            break;
        }
    }

    record->result = (s32) light;
}

/**
 * @note Address: 0x80028A54
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Enables (`stack[-1]` nonzero) or disables scene light `stack[-2]`.
 */
void OpSetSceneLightEnabled(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetSceneLightEnabled(g_scene->lights, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80028A88
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Sets up a texture rotation on motion node stack[-4] (InitUvRotateMotion): the
 * texture of node stack[-3]'s shape, its item stack[-2], turning at stack[-1]
 * degrees per second.
 */
void OpInitUvRotateMotion(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *base = (void *) argStack[-4];

    InitUvRotateMotion((MotionNodeState *) ((Actor *) base)->extraData, (Actor *) argStack[-3], argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x80028AC0
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Makes node stack[-4] a path (ACTOR_CODE_36): sets its code and extra data,
 * builds the path from its shape (BuildShapePathExtraData) and sets the path's
 * radius, speed and pull to stack[-3..-1]. Does nothing for a NULL node.
 */
void OpConfigureActorFromCtx(KeroFiber *unused, void *ctx) {
    void *slot = *(void **) ((u8 *) ctx - 0x10);

    if (slot != NULL) {
        InitCtxSubtypeAndAllocExtraData(slot, ACTOR_CODE_36);
        BuildShapePathExtraData(slot);
        SetActorExtraDataFloats0x1C0x200x24((Actor *) slot, *(f32 *) ((u8 *) ctx - 0xC), *(f32 *) ((u8 *) ctx - 8), *(f32 *) ((u8 *) ctx - 4));
    }
}

/**
 * @note Address: 0x80028B24
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Stores actor stack[-1] in g_scene->field0x2C[stack[-2]] and masks its flags
 * down to 0x20000040. Retail re-reads stack[-1] for the second use.
 */
void OpSetSceneCollisionActor(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    g_scene->field0x2C[argStack[-2]] = (void *) argStack[-1];
    ((Actor *) argStack[-1])->flags &= 0x20000040;
}

/**
 * @note Address: 0x80028B58
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Makes actor stack[-2] an ACTOR_CODE_1F actor and, for a nonzero stack[-1],
 * sets its points: with bit 0x8000 set, the low 15 bits are the points and its
 * multiplier is set to 1. Does nothing for a NULL actor.
 */
void OpInitActorCode1F(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *actor = (Actor *) argStack[-2];

    if (actor != NULL) {
        InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_1F);

        if (argStack[-1] != 0) {
            if (argStack[-1] & 0x8000) {
                ActorCode1FExtraData *p = actor->extraData;

                p->points = (u16) (argStack[-1] & 0x7fff);
                p = actor->extraData;
                p->multiplier = 1;
            } else {
                ActorCode1FExtraData *p = actor->extraData;

                p->points = (u16) argStack[-1];
            }
        }
    }
}

/**
 * @note Address: 0x80028BE0
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Unlinks node stack[-2] and pushes it on g_scene's spawn queue A, then sets up
 * its spawn ranges from the script resource stack[-1], past its first word
 * (AllocSpawnRangesFromTemplate). Does nothing for a NULL node.
 */
void OpQueueActorSpawnA(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *node = (Actor *) stack[-2];

    if (node != NULL) {
        UnlinkPoolNode(node);
        node->next = g_scene->spawnQueueAHead;
        g_scene->spawnQueueAHead = node;
        AllocSpawnRangesFromTemplate(node, (u8 *) GetKeroResource(dest->vm, stack[-1]) + 4);
    }
}

/**
 * @note Address: 0x80028C60
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * As OpQueueActorSpawnA, for spawn queue B.
 */
void OpQueueActorSpawnB(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *node = (Actor *) stack[-2];

    if (node != NULL) {
        UnlinkPoolNode(node);
        node->next = g_scene->spawnQueueBHead;
        g_scene->spawnQueueBHead = node;
        AllocSpawnRangesFromTemplate(node, (u8 *) GetKeroResource(dest->vm, stack[-1]) + 4);
    }
}

/**
 * @note Address: 0x80028CE0
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets actor stack[-1]'s extraData to stack[-2] and sets its flag 0x80000000.
 */
void OpActorExtraDataPtrEvent(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];

    actor->extraData = (void *) stack[-2];
    actor->flags |= 0x80000000;
}

/**
 * @note Address: 0x80028CFC
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets motion node stack[-4]'s words: field10 and field14 to the negated
 * stack[-3] and stack[-2], field18 to stack[-1].
 */
void OpInitScrollSurfaceMotion(KeroFiber *dest, void *stackRaw) {
    u8 *raw = (u8 *) stackRaw;
    MotionNodeState *extraData = (*(Actor **) (raw - 0x10))->extraData;

    extraData->u.scrollSurface.scrollU = -*(f32 *) (raw - 0xc);
    extraData->u.scrollSurface.scrollV = -*(f32 *) (raw - 0x8);
    extraData->u.scrollSurface.slotOffset = *(s32 *) (raw - 0x4);
}

/**
 * @note Address: 0x80028D28
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Shifts the texture coordinates under scroll motion node stack[-3] by random
 * amounts up to stack[-2] (u) and stack[-1] (v) (ScatterTreeTextureOffsets).
 */
void OpScatterTreeTextureOffsets(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ScatterTreeTextureOffsets((Actor *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x80028D54
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Sets scroll motion node stack[-3]'s speeds to stack[-2] (u) and stack[-1] (v)
 * and zeroes unk18, unk1C, minU and minV (stored in retail's order).
 */
void OpSetTextureScroll(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MotionNodeState *sub = ((Actor *) stack[-3])->extraData;

    sub->u.scroll.speedU = *(f32 *) &stack[-2];
    sub->u.scroll.speedV = *(f32 *) &stack[-1];
    sub->u.scroll.unk1C = 0;
    sub->u.scroll.minV = 0;
    sub->u.scroll.unk18 = 0;
    sub->u.scroll.minU = 0;
}

/**
 * @note Address: 0x80028D84
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Starts a texture scroll on node stack[-3] at speeds stack[-2] (u) and
 * stack[-1] (v) (InitScrollMotion).
 */
void OpInitScrollMotion(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitScrollMotion((Actor *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x80028DB0
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Sets spin motion node stack[-5]'s axis to the normalized stack[-4..-2] and its
 * full turn to stack[-1] degrees.
 */
void OpSetActorExtraDataVec3AndAngleField0x1C(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *outer = (Actor *) argStack[-5];
    MotionNodeState *inner = outer->extraData;
    Vec vec3;

    vec3.x = *(f32 *) &argStack[-4];
    vec3.y = *(f32 *) &argStack[-3];
    vec3.z = *(f32 *) &argStack[-2];
    NormalizeVec3Into(&inner->u.spin.axis, &vec3);

    inner->u.spin.angle = (3.1415927f * *(f32 *) &argStack[-1]) / 180.0f;
}

/**
 * @note Address: 0x80028E24
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Loads curve motion node stack[-2]'s channel from the script resource
 * stack[-1], past its first word (none for an entry of 0 or less), and restarts
 * its timer.
 */
void OpLoadCurveChannel(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    MotionNodeState *inner = ((Actor *) argStack[-2])->extraData;
    void *arg2;

    if (argStack[-1] > 0) {
        u8 *resolved = GetKeroResource(record->vm, argStack[-1]);
        arg2 = resolved + 4;
    } else {
        arg2 = NULL;
    }

    LoadCurveChannel(&inner->u.curve, arg2);
    inner->time = 0.0f;
}

/**
 * @note Address: 0x80028E84
 * @note Size: 0x18
 * @note Match: 100.00% (fuzzy)
 *
 * Returns whether motion node stack[-1]'s timer has run out (MOTION_FLAG_DONE).
 */
void OpExtraDataField0x6Bit(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    MotionNodeState *extraData = actor->extraData;
    dest->result = (extraData->flags >> 0xD) & 1;
}

/**
 * @note Address: 0x80028E9C
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Sets motion node stack[-3]'s shapes.first and shapes.second to the shapes of
 * nodes stack[-2] and stack[-1].
 */
void OpCopySceneLookupFieldsToExtraData(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx1 = ((Actor *) argStack[-2])->shapeIndex;
    MotionNodeState *inner = ((Actor *) argStack[-3])->extraData;

    inner->u.shapes.first = table->entries[idx1].shape;

    {
        u16 idx2 = ((Actor *) argStack[-1])->shapeIndex;

        inner->u.shapes.second = table->entries[idx2].shape;
    }
}

/**
 * @note Address: 0x80028EE0
 * @note Size: 0xB4
 * @note Match: 100.00% (fuzzy)
 *
 * Fills place motion node stack[-3]'s basis with a rotation of stack[-1]
 * degrees about unit axis stack[-2] (transposed).
 *
 * NonMatching: scheduling only; retail loads PI_F before forming the address
 * of g_unitAxes.
 */
void OpSetMotionPlaceRotation(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec *axis = &g_unitAxes[argStack[-2]];
    f32 angle = (PI_F * *(f32 *) &argStack[-1]) / 180.0f;
    MotionNodeState *inner = ((Actor *) argStack[-3])->extraData;
    AlignedMtx44 mtx;

    AxisAngleToMtx44(mtx.m, axis, angle);

    inner->u.place.basis[0].x = mtx.m[0][0];
    inner->u.place.basis[0].y = mtx.m[1][0];
    inner->u.place.basis[0].z = mtx.m[2][0];
    inner->u.place.basis[1].x = mtx.m[0][1];
    inner->u.place.basis[1].y = mtx.m[1][1];
    inner->u.place.basis[1].z = mtx.m[2][1];
    inner->u.place.basis[2].x = mtx.m[0][2];
    inner->u.place.basis[2].y = mtx.m[1][2];
    inner->u.place.basis[2].z = mtx.m[2][2];
}

/**
 * @note Address: 0x80028F94
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sets motion node stack[-2]'s duration to stack[-1], restarts its timer and
 * clears MOTION_FLAG_DONE.
 */
void OpSetActorExtraDataFloatField0xC(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 value = *(f32 *) &stack[-1];
    MotionNodeState *extraData = ((Actor *) stack[-2])->extraData;

    extraData->duration = value;
    extraData->time = 0.0f;
    extraData->flags &= ~MOTION_FLAG_DONE;
}

/**
 * @note Address: 0x80028FBC
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Makes motion node stack[-2] drive scene light stack[-1] (NULL if none): sets
 * it as the target, sets MOTION_FLAG_LOCAL and clears flag 0x200.
 */
void OpSetNodeSceneLight(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *node = (Actor *) stack[-2];
    MotionNodeState *slot = node->extraData;

    slot->target = GetSceneLight(g_scene->lights, stack[-1]);
    slot->flags = (slot->flags & ~0x0200) | MOTION_FLAG_LOCAL;
}

/**
 * @note Address: 0x8002900C
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Makes motion node stack[-2] drive texture cache slot stack[-1]
 * (GetTextureCacheSlot): sets it as the target and sets flag 0x200.
 */
void OpSetActorMessageTexCacheSlot(KeroFiber *owner, void *stack) {
    Actor *actor = ((Actor **) stack)[-2];
    s32 index = ((s32 *) stack)[-1];
    MotionNodeState *extraData = actor->extraData;

    extraData->target = GetTextureCacheSlot(g_renderState.texBindingCache, index);
    extraData->flags |= 0x200;
}

/**
 * @note Address: 0x8002905C
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * Converts the two RGBA colors of motion node stack[-1] to HSV in place,
 * keeping their alpha.
 */
void OpConvertActorColorPairToHsv(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    MotionNodeState *inner = ((Actor *) argStack[-1])->extraData;
    f32 hsva[4] __attribute__((aligned(16)));

    RgbToHsv(hsva, inner->u.colors.first);
    inner->u.colors.first[0] = hsva[0];
    inner->u.colors.first[1] = hsva[1];
    inner->u.colors.first[2] = hsva[2];

    RgbToHsv(hsva, inner->u.colors.second);
    inner->u.colors.second[0] = hsva[0];
    inner->u.colors.second[1] = hsva[1];
    inner->u.colors.second[2] = hsva[2];
}

/**
 * @note Address: 0x800290E0
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets slide motion node stack[-5]'s end point to stack[-4..-2] and its end
 * field of view to stack[-1].
 */
void OpSetActorExtraDataFourFloatField0x20(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MotionNodeState *extraData = ((Actor *) stack[-5])->extraData;

    extraData->u.slide.to.x = *(f32 *) &stack[-4];
    extraData->u.slide.to.y = *(f32 *) &stack[-3];
    extraData->u.slide.to.z = *(f32 *) &stack[-2];
    extraData->u.slide.fovTo = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002910C
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets slide motion node stack[-5]'s start point to stack[-4..-2] and its start
 * field of view to stack[-1].
 */
void OpSetActorExtraDataFourFloatField0x10(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MotionNodeState *extraData = ((Actor *) stack[-5])->extraData;

    extraData->u.slide.from.x = *(f32 *) &stack[-4];
    extraData->u.slide.from.y = *(f32 *) &stack[-3];
    extraData->u.slide.from.z = *(f32 *) &stack[-2];
    extraData->u.slide.fovFrom = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x80029138
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Clears flags stack[-1] on motion node stack[-2].
 */
void OpExtraDataClearFlags0x6(KeroFiber *owner, void *stack) {
    Actor *actor = *(Actor **) ((u8 *) stack - 8);
    s32 mask = *(s32 *) ((u8 *) stack - 4);
    MotionNodeState *extraData = actor->extraData;

    extraData->flags &= ~mask;
}

/**
 * @note Address: 0x80029154
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sets flags stack[-1] on motion node stack[-2].
 */
void OpExtraDataSetFlags0x6(KeroFiber *owner, void *stack) {
    Actor *actor = *(Actor **) ((u8 *) stack - 8);
    s32 mask = *(s32 *) ((u8 *) stack - 4);
    MotionNodeState *extraData = actor->extraData;

    extraData->flags |= mask;
}

/**
 * @note Address: 0x80029170
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets motion node stack[-2]'s easing to stack[-1].
 */
void OpSetActorSubStateByte0x5(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    Actor *actor = *(Actor **) (end - 8);
    ((MotionNodeState *) actor->extraData)->easing = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80029184
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets motion node stack[-2]'s kind to stack[-1].
 */
void OpSetActorSubStateByte0x4(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    Actor *actor = *(Actor **) (end - 8);
    ((MotionNodeState *) actor->extraData)->kind = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80029198
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Sets place motion node stack[-4]'s point to stack[-3..-1].
 */
void OpSetMotionPlacePoint(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MotionNodeState *extraData = ((Actor *) stack[-4])->extraData;

    extraData->u.place.point.x = *(f32 *) &stack[-3];
    extraData->u.place.point.y = *(f32 *) &stack[-2];
    extraData->u.place.point.z = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800291BC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Returns the first word of actor stack[-1]'s extraData (no NULL check).
 */
void OpExtraDataField0x0(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    void *extraData = actor->extraData;
    dest->result = *(s32 *) extraData;
}

/**
 * @note Address: 0x800291D0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Sets snap motion node stack[-4]'s vertices (the parent's attach points it sits
 * between) to stack[-3..-1].
 */
void OpSetActorExtraDataShortTriple0x10(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MotionNodeState *extraData = ((Actor *) stack[-4])->extraData;

    extraData->u.snap.vertices[0] = (u16) stack[-3];
    extraData->u.snap.vertices[1] = (u16) stack[-2];
    extraData->u.snap.vertices[2] = (u16) stack[-1];
}

/**
 * @note Address: 0x800291F4
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Starts a turn on motion node stack[-6], from its parent's current rotation
 * (also stored as `last`) to the rotation about the axis stack[-4..-2], over
 * stack[-5] seconds. Does nothing without a parent.
 */
void OpSetActorExtraDataOrientationVectorFields(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-6];
    Actor *hdr = base->parent;
    MotionNodeState *inner = base->extraData;

    if (hdr != NULL) {
        /* Only the axis is set: the angle AxisAngleToQuat reads is whatever
         * the stack held. */
        AlignedAxisAngle vec;

        Mtx33ToQuat(&inner->u.turn.from, hdr->rotMtx);

        inner->u.turn.last = inner->u.turn.from;

        vec.axis.x = *(f32 *) &argStack[-4];
        vec.axis.y = *(f32 *) &argStack[-3];
        vec.axis.z = *(f32 *) &argStack[-2];
        AxisAngleToQuat(&inner->u.turn.to, &vec);

        {
            f32 v5 = *(f32 *) &argStack[-5];

            inner->duration = v5;
            inner->time = 0.0f;
        }
    }
}

/**
 * @note Address: 0x800292A8
 * @note Size: 0xE8
 * @note Match: 100% (fuzzy)
 *
 * Starts a turn on motion node stack[-4], from its parent's current rotation to
 * that rotation turned stack[-1] degrees about unit axis stack[-2], over
 * stack[-3] seconds. Does nothing without a parent.
 */
void OpRotateAndSetActorExtraDataOrientationFields(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-4];
    Actor *hdr = base->parent;
    MotionNodeState *inner = base->extraData;

    if (hdr != NULL) {
        Vec buf2[3] __attribute__((aligned(16)));
        AlignedMtx44 mtx;
        f32 angle;

        Mtx33ToQuat(&inner->u.turn.from, hdr->rotMtx);

        inner->u.turn.last = inner->u.turn.from;

        angle = (PI_F * *(f32 *) &argStack[-1]) / 180.0f;
        AxisAngleToMtx44(mtx.m, &g_unitAxes[argStack[-2]], angle);

        RotateVectors(mtx.m, buf2, hdr->rot, 3);
        Mtx33ToQuat(&inner->u.turn.to, *(Mtx33 *) buf2);

        {
            f32 v3 = *(f32 *) &argStack[-3];

            inner->duration = v3;
            inner->time = 0.0f;
        }
    }
}

/**
 * @note Address: 0x80029390
 * @note Size: 0x70
 * @note Match: 100.00% (fuzzy)
 *
 * Starts a slide on motion node stack[-5] from its parent's position (also
 * stored as `current`) to stack[-3..-1] over stack[-4] seconds. Does nothing
 * without a parent.
 */
void OpInitActorExtraDataPositionFields(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-5];
    Actor *parent = actor->parent;
    MotionNodeState *extraData = actor->extraData;

    if (parent == NULL) {
        return;
    }

    extraData->u.slide.current = parent->pos;
    extraData->u.slide.from.x = parent->pos.x;
    extraData->u.slide.from.y = parent->pos.y;
    extraData->u.slide.from.z = parent->pos.z;
    extraData->u.slide.to.x = *(f32 *) &stack[-3];
    extraData->u.slide.to.y = *(f32 *) &stack[-2];
    extraData->u.slide.to.z = *(f32 *) &stack[-1];
    extraData->duration = *(f32 *) &stack[-4];
    extraData->time = 0.0f;
}

/**
 * @note Address: 0x80029400
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Moves node stack[-2] under parent stack[-1], unlinking it first if it is linked.
 */
void OpRelinkActorPoolNode(KeroFiber *owner, void *stack) {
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
 * Sets field-of-view motion node stack[-5] to go from stack[-3] at tick
 * stack[-4] to stack[-1] at tick stack[-2], both scaled by the active view's
 * aspect, and restarts its timer.
 */
void OpSetActorExtraDataScaledPositionFields0x10(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    SceneView *renderState = g_scene->activeView;
    MotionNodeState *inner = ((Actor *) argStack[-5])->extraData;

    inner->u.fov.startTick = argStack[-4];
    inner->u.fov.from = renderState->aspect * *(f32 *) &argStack[-3];
    inner->u.fov.endTick = argStack[-2];
    inner->u.fov.to = renderState->aspect * *(f32 *) &argStack[-1];
    inner->time = 0.0f;
}

/**
 * @note Address: 0x800294A0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets motion node stack[-2]'s target to stack[-1].
 */
void OpSetMotionTarget(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(s32 *) (*(u8 **) (*(u8 **) (end - 8) + 0x74)) = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x800294B4
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Gives motion node stack[-3] the position track at script entry stack[-2] and
 * the rotation track at entry stack[-1] (an entry of 0 or less clears the
 * track) and restarts its timer.
 */
void OpSetMotionTracks(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    MotionNodeState *state = ((Actor *) argStack[-3])->extraData;
    TrackFile *src;

    if (argStack[-2] > 0) {
        u8 *resolved = GetKeroResource(record->vm, argStack[-2]);
        src = (TrackFile *) (resolved + 4);
    } else {
        src = NULL;
    }
    SetMotionPosTrack(&state->u.tracks, src);

    if (argStack[-1] > 0) {
        u8 *resolved = GetKeroResource(record->vm, argStack[-1]);
        src = (TrackFile *) (resolved + 4);
    } else {
        src = NULL;
    }
    SetMotionRotTrack(&state->u.tracks, src);

    state->time = 0.0f;
}

/**
 * @note Address: 0x80029550
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * Allocates a motion node (actor type 8) from stack[-3], sets its kind to
 * stack[-2] and easing to stack[-1], and returns it (NULL on failure). Retail
 * re-reads extraData for each store.
 */
void OpAllocRenderSlotEntry(KeroFiber *ctx, void *src) {
    Actor *slot = AllocActor(8, *(s32 *) ((u8 *) src - 0xC), -1);

    if (slot != NULL) {
        ((ActorType8ExtraData *) slot->extraData)->kind = *(s32 *) ((u8 *) src - 8);
        ((ActorType8ExtraData *) slot->extraData)->unk5 = *(s32 *) ((u8 *) src - 4);
    }
    ctx->result = (s32) slot;
}

typedef struct {
    u16 high10 : 10;
    u16 low6 : 6;
} PackedField1A;

/**
 * @note Address: 0x800295B8
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns actor stack[-1]'s subtype.
 */
void OpGetActorSubtype(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    dest->result = actor->subtype;
}

/**
 * @note Address: 0x800295C8
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns actor stack[-1]'s type.
 */
void OpGetActorType(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    dest->result = actor->type;
}

/**
 * @note Address: 0x800295D8
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Turns node stack[-3]'s basis stack[-1] degrees about unit axis stack[-2]
 * (TransformAndNormalizeVectors) and sets its flag 0x08000000.
 */
void RotateAndNormalizeBaseVectorsAndSetFlag1(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    f32 angle = (PI_F * *(f32 *) &argStack[-1]) / 180.0f;
    Actor *base = (Actor *) argStack[-3];
    AlignedMtx44 mtx;

    AxisAngleToMtx44(mtx.m, &g_unitAxes[argStack[-2]], angle);

    TransformAndNormalizeVectors(mtx.m, base->rot, base->rot, 3);

    base->flags |= 0x08000000;
}

/**
 * @note Address: 0x80029660
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * If node stack[-2] is non-NULL, clears flags stack[-1] on it and its
 * descendants.
 */
void OpClearCollisionTreeFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-2] != 0) {
        ClearCollisionTreeFlags((Actor *) stack[-2], stack[-1], FALSE);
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
void OpSetCollisionTreeFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-2] != 0) {
        SetCollisionTreeFlags((Actor *) stack[-2], stack[-1], FALSE);
    }
}

/**
 * @note Address: 0x800296C8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-2]'s subtype to stack[-1] and returns the old one; does
 * nothing for a NULL actor.
 */
void OpSetActorSubtype(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-2];

    if (actor != NULL) {
        dest->result = actor->subtype;
        actor->subtype = (u8) stack[-1];
    }
}

/**
 * @note Address: 0x800296E8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Turns node stack[-4]'s basis to look from its position at the point
 * stack[-3..-1], Y up (SetDirectionBasisLookAt).
 */
void OpFaceToward(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-4];
    f32 vec3[3];

    vec3[0] = *(f32 *) &argStack[-3];
    vec3[1] = *(f32 *) &argStack[-2];
    vec3[2] = *(f32 *) &argStack[-1];
    SetDirectionBasisLookAt((DirectionBasis *) (base + 0x44), (Vec *) (base + 0x38), (Vec *) vec3, &g_unitAxes[1]);
}

/**
 * @note Address: 0x8002973C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Clears bits stack[-1] in the first word of actor stack[-2]'s extraData, if it has one.
 */
void OpAndcActorExtraDataFlagBits(KeroFiber *record, void *stack) {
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
 * Sets bits stack[-1] in the first word of actor stack[-2]'s extraData, if it has one.
 */
void OpOrActorExtraDataFlagBits(KeroFiber *record, void *stack) {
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
 * Returns the first word of actor stack[-1]'s extraData, or 0 if it has none.
 */
void OpGetRenderSlotFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    void *extraData = actor->extraData;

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
 * Returns render slot actor stack[-1]'s animIndex, or -1 if it has no extra data.
 */
void OpGetActorExtraDataField2(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    RenderSlotExtraData *extraData = actor->extraData;

    if (extraData != NULL) {
        dest->result = extraData->animIndex;
    } else {
        dest->result = -1;
    }
}

/**
 * @note Address: 0x800297D4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Sets render slot actor stack[-2]'s pendingAnim (started when the current one
 * ends) to stack[-1], setting RENDER_SLOT_ANIM_HOLD for a negative value and
 * clearing it otherwise. Does nothing without extra data.
 */
void OpSetActorExtraDataIntFieldWithSignFlag0xC0(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    RenderSlotExtraData *extraData = ((Actor *) stack[-2])->extraData;

    if (extraData == NULL) {
        return;
    }

    extraData->pendingAnim = stack[-1];

    if (stack[-1] >= 0) {
        extraData->flags &= ~RENDER_SLOT_ANIM_HOLD;
    } else {
        extraData->flags |= RENDER_SLOT_ANIM_HOLD;
    }
}

/**
 * @note Address: 0x80029818
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Switches render slot actor stack[-2] to animation stack[-1]
 * (SwitchAnimChannel) at speed 1 with no pending animation, holding at the end
 * (RENDER_SLOT_ANIM_HOLD).
 */
void OpSwitchAnimAndHold(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    RenderSlotExtraData *inner = ((Actor *) argStack[-2])->extraData;

    SwitchAnimChannel((void *) argStack[-2], argStack[-1]);

    {
        s32 negone = -1;
        f32 c = 1.0f;

        inner->pendingAnim = negone;
        inner->animSpeed = c;
    }
    inner->flags |= RENDER_SLOT_ANIM_HOLD;
}

/**
 * @note Address: 0x80029868
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * As OpSwitchAnimAndHold, but clears RENDER_SLOT_ANIM_HOLD so the animation loops.
 */
void OpClearActorExtraDataFlagBit0x40000000(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    RenderSlotExtraData *inner = ((Actor *) argStack[-2])->extraData;

    SwitchAnimChannel((void *) argStack[-2], argStack[-1]);

    {
        s32 negone = -1;
        f32 c = 1.0f;

        inner->pendingAnim = negone;
        inner->animSpeed = c;
    }
    inner->flags &= ~RENDER_SLOT_ANIM_HOLD;
}

/**
 * @note Address: 0x800298B8
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns actor stack[-1]'s word at 0x08 (Actor.unk08).
 */
void OpExtraDataField0x8(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    dest->result = actor->unk08;
}

/**
 * @note Address: 0x800298C8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-2] a type 0xC actor with code (subtype) stack[-1] and
 * allocates that code's extra data (InitCtxSubtypeAndAllocExtraData).
 */
void OpInitCtxSubtypeAndAllocExtraData(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitCtxSubtypeAndAllocExtraData((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800298F0
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * If the parent of node stack[-1] is a branch (treeState 2), empties its bounds
 * and regrows them over its children (MergeAabbTreeRecursive).
 */
void OpSetActorFieldsIfType2(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *obj = ((Actor *) stack[-1])->parent;

    if (obj != NULL && obj->treeState == 2) {
        f32 a = FLT_MAX;
        f32 b = -FLT_MAX;

        obj->extentMin.x = a;
        obj->extentMin.y = a;
        obj->extentMin.z = a;
        obj->extentMax.x = b;
        obj->extentMax.y = b;
        obj->extentMax.z = b;
        MergeAabbTreeRecursive(obj, obj->child);
    }
}

/**
 * @note Address: 0x80029950
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Returns actor stack[-1]'s render slot.
 */
void OpGetActorRenderSlot(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    dest->result = actor->renderSlot;
}

/**
 * @note Address: 0x80029964
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-2]'s render slot to stack[-1] and, for slots up to 640,
 * registers it in g_actorTable[stack[-1] - 1]. Does nothing for a NULL actor.
 */
void OpSetActorFieldBitsAndRegisterActor(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 base = argStack[-2];

    if (base != 0) {
        u32 val = (u32) argStack[-1];

        ((PackedField1A *) ((u8 *) (void *) base + 0x1a))->high10 = (u16) val;

        if (val <= 0x280) {
            g_actorTable[val - 1] = (Actor *) argStack[-2];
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
void OpReleaseActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ReleasePoolNode(g_scene->actorPool, (void *) stack[-1]);
}

/**
 * @note Address: 0x800299D0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Allocates an actor of type stack[-3] (AllocActor, with stack[-2] and stack[-1]) and returns it.
 */
void OpAllocActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocActor(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80029A10
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-2]'s pos.z to stack[-1].
 */
void SetIndirectFloatField0x40(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x40) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x80029A20
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-2]'s pos.y to stack[-1].
 */
void SetIndirectFloatField0x3C(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x3c) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x80029A30
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-2]'s pos.x to stack[-1].
 */
void SetIndirectFloatField0x38(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(f32 *) (*(u8 **) (end - 8) + 0x38) = *(f32 *) (end - 4);
}

extern u16 g_scriptButtonMasks[12];

/**
 * @note Address: 0x80029A40
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Moves actor stack[-4] to stack[-3..-1]. Retail re-reads stack[-4] for each store.
 */
void OpSetActorPos(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 *flist = (f32 *) stack;

    ((Actor *) stack[-4])->pos.x = flist[-3];
    ((Actor *) stack[-4])->pos.y = flist[-2];
    ((Actor *) stack[-4])->pos.z = flist[-1];
}

/**
 * @note Address: 0x80029A68
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears flags stack[-1] on actor stack[-2]; does nothing for a NULL actor.
 */
void OpClearActorFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-2];

    if (raw != 0) {
        ((Actor *) raw)->flags &= ~stack[-1];
    }
}

/**
 * @note Address: 0x80029A88
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets flags stack[-1] on actor stack[-2]; does nothing for a NULL actor.
 */
void OpSetActorFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-2];

    if (raw != 0) {
        ((Actor *) raw)->flags |= stack[-1];
    }
}

/**
 * @note Address: 0x80029AA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Returns actor stack[-1]'s flags, or 0 for a NULL actor.
 */
void OpGetActorFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-1];

    if (raw != 0) {
        dest->result = ((Actor *) raw)->flags;
        return;
    }
    dest->result = 0;
}

/**
 * @note Address: 0x80029ACC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns the actor in render slot stack[-1] (g_actorTable), or 0 for a slot above 640.
 */
void OpGetActor(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if ((u32) argStack[-1] <= 0x280) {
        record->result = (s32) g_actorTable[argStack[-1] - 1];
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80029B00
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Returns word stack[-1] + 1 of the script resource stack[-2] (entry stack[-1] after its count).
 */
void OpGetResolvedOffsetArrayElementPlusOne(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *resolved = GetKeroResource(record->vm, argStack[-2]);
    s32 *arr = (s32 *) resolved;

    record->result = arr[argStack[-1] + 1];
}

/**
 * @note Address: 0x80029B54
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Turns pad key repeat on (ConfigurePadRepeatState(1, 0xF0000F, 10, 5)) when
 * stack[-1] is nonzero, else clears pad slot 1's flags.
 */
void OpConfigurePadRepeatOrClear(KeroFiber *record, void *stack) {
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
 * Shows a formatted message in the event message widget. stack[0] is the
 * argument count n: the format string is the script resource stack[-n], and
 * stack[1-n..0] are copied into g_eventMessageArgs as its values. The fiber
 * waits for the message box (waitFlags 0x10) and holds it (blockFlags 0xC0).
 *
 * NonMatching: the unrolled copy loop's trip-count check is off by one
 * against retail's.
 */
void OpShowFormattedEventMessage(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 n = argStack[0];
    s32 i;

    if (n >= 1) {
        WidgetRecord *obj;

        for (i = 1; i <= n; i++) {
            g_eventMessageArgs[i - 1].i = argStack[i - n];
        }

        obj = OpenEventMessageWidget(record->vm, 0);
        if (obj != NULL) {
            void *resolved = GetKeroResource(record->vm, argStack[-n]);

            record->waitFlags |= 0x10;
            record->blockFlags |= 0xc0;
            obj->flags |= 0x8000;
            SetWidgetRecordFormattedText(obj, resolved, g_eventMessageArgs);
        }
    }
}

/**
 * @note Address: 0x80029D6C
 * @note Size: 0xF0
 * @note Match: 92.00% (fuzzy)
 *
 * Opens a choice popup with one item per string of the script resource
 * stack[-1] (a count, then the entries), item stack[-2] flagged 8, at x 0xC0
 * and centered on the 480-line screen. The fiber waits for the answer
 * (waitFlags 0x8, popup).
 *
 * NonMatching: register allocation only.
 */
void OpBuildCenteredResolvedArrayDisplayObject(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 arg2 = argStack[-2];
    u8 *res = GetKeroResource(record->vm, argStack[-1]);
    PadTriggerPopupRecord *obj = AllocPadTriggerPopupRecord();
    s32 *resArr = (s32 *) res;
    s32 count = resArr[0];
    s32 *p = &resArr[1];
    s32 i;
    s16 half;

    for (i = 0; i < count; i++) {
        s32 val = *p;
        char *text;

        p++;
        text = GetKeroResource(record->vm, val);
        AddPadTriggerPopupItem(obj, i, text, 0);
    }

    SetPadTriggerPopupItemFlags(obj, arg2, 8);
    record->popup = obj;

    half = (0x1e0 - record->popup->visibleCount * record->popup->lineHeight) / 2;
    SetPadTriggerPopupPos(record->popup, 0xc0, half, 1);
    SetPadTriggerPopupSlidePos(record->popup, 0xc0, half, 1);

    record->waitFrames = 0;
    record->waitFlags |= 8;
}

/**
 * @note Address: 0x80029E5C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Returns 1 if fiber stack[-1] of this fiber's VM is free (its code is NULL),
 * else 0. The fibers are reached as 0x42C-byte elements counted from one before
 * vm->fibers, so the load folds to retail's offset.
 */
typedef struct {
    u8 pad0[0x104];
    s32 field0x104;
    u8 pad1[0x42C - 0x104 - 4];
} OwnerArrayElement;

void OpCheckOwnerArrayElementFieldZero(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    OwnerArrayElement *elements = (OwnerArrayElement *) dest->vm;
    dest->result = (elements[stack[-1] + 1].field0x104 == 0) ? 1 : 0;
}

/**
 * @note Address: 0x80029E80
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Starts a fiber in this fiber's VM at code index stack[-3] with the arguments
 * stack[-2] and stack[-1] (StartKeroFiberAt) and returns its result.
 */
void OpStartScript(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = StartKeroFiberAt(dest->vm, stack[-3], (void *) (s32) stack[-2], (void *) (s32) stack[-1]);
}

/**
 * @note Address: 0x80029EC4
 * @note Size: 0x50
 * @note Match: 93.75% (fuzzy)
 *
 * Returns the held pad buttons as script button bits: g_scriptButtonMasks[i]
 * for each set bit i of g_padStatus->held, up to 12.
 *
 * NonMatching: register allocation only.
 */
void OpGetMappedHeldButtonValue(KeroFiber *record, void *stack) {
    s32 result = 0;
    s32 i = 0;
    s32 held = (s32) g_padStatus->held;

    while (held != 0 && i < 12) {
        if (held & 1) {
            result |= g_scriptButtonMasks[i];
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
 * As OpGetMappedHeldButtonValue, for the newly pressed buttons
 * (g_padStatus->trg).
 *
 * NonMatching: register allocation only.
 */
void OpGetMappedPressedButtonValue(KeroFiber *record, void *stack) {
    s32 result = 0;
    s32 i = 0;
    s32 trg = (s32) g_padStatus->trg;

    while (trg != 0 && i < 12) {
        if (trg & 1) {
            result |= g_scriptButtonMasks[i];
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
 * Releases the message box: if this fiber holds it (blockFlags 0xC0), clears
 * those bits and the VM's widgetActive.
 */
void OpEndBlockingEvent(KeroFiber *dest, void *stack) {
    if (dest->blockFlags & 0xC0) {
        dest->blockFlags &= ~0xC0;
        ((KeroVM *) dest->vm)->widgetActive = 0;
    }
}

/**
 * @note Address: 0x80029F88
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Holds the message box: sets blockFlags 0x40 and the VM's widgetActive, so
 * input waits.
 */
void OpBeginBlockingEvent(KeroFiber *dest, void *stack) {
    dest->blockFlags |= 0x40;
    ((KeroVM *) dest->vm)->widgetActive = 1;
}

/**
 * @note Address: 0x80029FA4
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Starts a new text line in the VM's first message widget, if one is open.
 */
void OpNewWidgetTextLine(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    WidgetRecord *field = ((KeroVM *) dest->vm)->widgets[0];
    if (field != NULL) {
        NewWidgetTextLine(field);
    }
}

/**
 * @note Address: 0x80029FD4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Closes the VM's event message widget.
 */
void OpCloseEventMessageWidget(KeroFiber *record, void *stack) {
    CloseEventMessageWidget(record->vm, 0);
}

extern u8 g_scriptCounter;

/**
 * @note Address: 0x80029FFC
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Returns whether the current fade has finished: g_screenFadeOverlay if
 * active, else g_fadeState if running; 1 if neither is.
 */
void OpGetGrowStateProgressComplete(KeroFiber *record, void *stack) {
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
 * Cancels g_screenFadeOverlay and starts g_fadeState in phase stack[-1] with
 * the texture of resource slot 5: duration 1.5, level 0.01, scale 0 to 2.5,
 * easing 1. Sets the fade's flag 1 when its phase is 1.
 */
void OpInitSecondGrowState(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    AttachMessageTextureCacheEntry(&g_fadeState, GetResourceSlot(5));
    InitFadeState(&g_fadeState, argStack[-1], 1.5f, 0.01f, 0.0f, 2.5f);
    SetFadeStateEasing(&g_fadeState, 1);

    if (g_fadeState.phase == 1) {
        g_fadeState.flags |= 1;
    }
}


/**
 * @note Address: 0x8002A110
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Arms g_screenFadeOverlay with kind stack[-4], start and end colors unpacked
 * from the RGBA8 words stack[-3] and stack[-2], and duration stack[-1]
 * (SetScreenFadeOverlayThresholds); sets its flag 1 for a VISUAL fade.
 */
void OpSetScreenFadeOverlayColors(KeroFiber *record, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;
    s32 startWord = stack[-3];
    PsPair scale = UnpackColor4f(&colorStart.c.r, (u8 *) &startWord, g_colorByteScale);

    {
        s32 endWord = stack[-2];

        UnpackColor4fK(&colorEnd.c.r, (u8 *) &endWord, scale);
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
 * Makes the fiber wait stack[-1] frames (waitFlags 0x40).
 */
void OpWait(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->waitFlags |= 0x40;
    dest->waitFrames = stack[-1];
}

/**
 * @note Address: 0x8002A1DC
 * @note Size: 0x30
 *
 * Returns GetEndingStateByte() (g_endingState's second byte, 0 without one).
 */
void OpGetEndingStateByte(KeroFiber *dest, void *stack) {
    dest->result = GetEndingStateByte();
}

/**
 * @note Address: 0x8002A20C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Starts the ending: stores stack[-1] in g_endingVariant and requests a
 * transition to GAME_STATE_ENDING.
 */
void OpRequestEndingTransition(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    g_endingVariant = (u8) argStack[-1];
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_ENDING;
}

/**
 * @note Address: 0x8002A22C
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Returns 3 if frog stack[-1] (a roster index) is in the save slot's party
 * (partyFrogs holds index + 1), else its frogGrowth stage. Declaring `key`
 * before `raw` gives retail's register assignment.
 */
void OpCheckSoundEngineKeyCache(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SaveSlotData *slot = g_currentSaveSlot;
    u8 *state = (u8 *) slot;
    s32 key;
    s32 raw = stack[-1];
    key = raw + 1;

    if (slot->partyFrogs[0] == key) {
        dest->result = 3;
        return;
    }
    if (slot->partyFrogs[1] == key) {
        dest->result = 3;
        return;
    }
    if (slot->partyFrogs[2] == key) {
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
 * Fades the ambient channel: SetAmbientSoundChannelVolume(0, volume,
 * fadeMs) with the top two stack values.
 */
void OpSetAmbientSoundChannelVolume(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetAmbientSoundChannelVolume(0, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002A2C0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Starts ambient channel stack[-1] (channel + 1) when bit 2 of the save slot's
 * bgmVolume is set, else stops it.
 */
void OpAmbientSoundChannelIfEnabled(KeroFiber *owner, void *stack) {
    s32 channelPlusOne;

    if (g_currentSaveSlot->bgmVolume & 2) {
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
 * Sets the stroke-play ramp gate, which picks the direction of
 * g_strokePlayRamp, to stack[-1].
 */
void OpSetStrokePlayRampGate(KeroFiber *unused, void *ctx) {
    SetStrokePlayRampGate(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A324
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns g_scriptCounter, a byte counter the scripts read, step and reset
 * (the two natives below).
 */
void OpCounterByte0x141(KeroFiber *dest, void *stack) {
    dest->result = g_scriptCounter;
}

/**
 * @note Address: 0x8002A330
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Increments g_scriptCounter by 1.
 */
void OpIncrementCounterByte0x141(KeroFiber *record, void *stack) {
    g_scriptCounter += 1;
}

/**
 * @note Address: 0x8002A340
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Resets g_scriptCounter to 0.
 */
void OpResetCounterByte0x141(KeroFiber *record, void *stack) {
    g_scriptCounter = 0;
}
