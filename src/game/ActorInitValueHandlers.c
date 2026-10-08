/* Real definition of g_actorEventOpcodeTable[508] - the actor-event
 * bytecode dispatcher's real 508-entry "code >= 0x100" handler table (see
 * include/game/ActorEventRecord.h for the full dispatcher mechanism this
 * table drives, and game/ActorEventVM.c for the dispatch call
 * site: g_actorEventOpcodeTable[code-0x100](record,
 * &record->argSlots[argSlotIndex])). Each entry is labelled with the
 * opcode that selects it (ACTOR_OP_BASE + index), so an opcode seen in a
 * script can be grepped straight to its handler. Confirmed real address .data:0x80166C58
 * per that header's own disasm writeup. Every one of these 508 entries is a
 * CONFIRMED real R_PPC_ADDR32 relocation, extracted directly from
 * decomp-toolkit's own auto-generated reference object for this span (see
 * tools/elfutil.py's read_relocations()) - nothing here is guessed. Index N
 * (0-based) is real event/opcode value 0x100+N, matching configure.py's own
 * "Entry N of g_actorEventOpcodeTable" comments and
 * include/game/ActorEventOpcode.h's ACTOR_OP_* enum for every already-named
 * entry (cross-checked byte-for-byte against 12 already-known indices before
 * writing this file - all matched exactly). Most of the 508 targets are NOT
 * yet independently ported to C (still full auto-.text-blob addresses,
 * confirmed real names via config/GKREB2/symbols.txt) - each gets its own
 * local `extern void Name(ActorEventRecord *record, void *list);` forward
 * declaration in this file only (never included elsewhere), matching this
 * project's own established convention for this exact situation (see
 * game/GameStates.c). Where a target already has a real, independently-
 * decompiled signature elsewhere in the project (many are DECLARED with
 * fewer/differently-typed parameters than the dispatcher's real richest-usage
 * 2-arg ABI shape, e.g. OpEmpty261(void) or
 * OpSetBitFlagInRecordArray1(ActorEventRecord*, s32*) - see
 * kero_dispatch_table_signature_consistency memory), this file's own local
 * placeholder declaration doesn't conflict with it - each .c file's
 * declarations are scoped to itself. IMPORTANT: this does NOT mean those
 * functions' REAL signatures genuinely take fewer args - an unread trailing
 * register argument costs zero instructions under the real PowerPC EABI
 * calling convention, so a function that ignores `stack` compiles byte-
 * identically whether its true prototype has 1 arg or 2; the declared
 * parameter count in each case is whatever that function's own decompiler
 * chose to write, not something provable from its own disasm alone (same
 * class of trap as ApplyActorInitValue35 - see kero_no_kr_functions/empty-body
 * memory). */

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/OpFaceToward.h"
#include "game/OpDispatchOneArgByFlag1.h"
#include "game/OpActorExtraDataAngle0x14FromDegrees.h"
#include "game/OpStartSceneViewShake.h"
#include "game/OpInitUvRotateMotion.h"
#include "game/OpInitBomb.h"
#include "game/OpLoadCurveChannel.h"
#include "game/OpSetAnimChannelNodeFlag.h"
#include "game/OpInitChomp.h"
#include "game/OpStepTrailPool.h"
#include "game/OpInitActorCode33.h"
#include "game/OpGetGrowStateProgressComplete.h"
#include "game/OpInitOwnerHandleAndForwardResolvedOffset.h"
#include "game/OpInitSecondGrowState.h"
#include "game/RotateAndNormalizeBaseVectorsAndSetFlag1.h"
#include "game/OpRotateAndSetActorExtraDataOrientationFields.h"
#include "game/OpSetActorExtraDataOrientationVectorFields.h"
#include "game/OpSetActorExtraDataScaledPositionFields0x10.h"
#include "game/OpSpawnActorExtended1.h"
#include "game/OpSpawnPositionedSfxActor.h"
#include "game/OpSpawnSfxActor.h"
#include "game/OpUpdateLevelTallySoundAndCounter.h"
#include "game/OpPlaySfxAtActorOffsetA.h"
#include "game/OpPlaySfxAtActorA.h"
#include "game/OpPlaySfxAtActorOffsetB.h"
#include "game/OpPlaySfxAtActorB.h"
#include "game/OpAccumulateVec3Field0x38.h"
#include "game/FrogGrowth.h"
#include "game/OpAdvanceStateByteAndStorePayload0x150.h"
#include "game/OpAllocTaskAndApplyExtendedSpawnFields1.h"
#include "game/OpAllocTaskAndApplyExtendedSpawnFields2.h"
#include "game/OpAllocTaskAndApplySpawnTemplate.h"
#include "game/OpAllocTaskAndApplySpawnTemplateInline1.h"
#include "game/OpAllocTaskAndApplySpawnTemplateInlineQuantized1.h"
#include "game/OpAllocTaskWithRateBlockAndSpawnTemplate.h"
#include "game/OpAndcActorExtraDataFlagBits.h"
#include "game/OpAppendMotionTrailHistoryEntries.h"
#include "game/OpAppendTrailBufferEntry.h"
#include "game/OpApplyActorFlagAndSetExtraDataShortField0x1C.h"
#include "game/OpApplyAxisAngleRotationToTaskSlots.h"
#include "game/OpBuildCenteredResolvedArrayDisplayObject.h"
#include "game/OpAddSceneLight.h"
#include "game/OpClearActorExtraDataFlagBit0x40000000.h"
#include "game/OpClearBottleCapUnlocked.h"
#include "game/OpConfigurePadRepeatOrClear.h"
#include "game/OpCopySceneLookupFieldsToExtraData.h"
#include "game/OpShowFormattedEventMessage.h"
#include "game/OpDispatchActorExtraDataField0x1C.h"
#include "game/OpSetActorExtraDataFloatField0x68.h"
#include "game/OpSetActorExtraDataFloatField0x78.h"
#include "game/OpSetActorField0x17AndExtraDataShortField0x56.h"
#include "game/OpRefreshCameraLookAt.h"
#include "game/OpSetSceneCameraLookAt.h"
#include "game/OpStartCameraTransition.h"
#include "game/OpPlaceFollowViewEye.h"
#include "game/OpSetCameraFollowTarget.h"
#include "game/OpSetFiveFloatGlobalFields.h"
#include "game/OpInitActorCode11Config.h"
#include "game/OpFlagsToChain.h"
#include "game/OpInitTinyTee.h"
#include "game/OpInitSwitch.h"
#include "game/OpResetLinkedActorList.h"
#include "game/OpAppendMotionFrame.h"
#include "game/OpAppendSecondTimedPoint.h"
#include "game/OpAppendTimedPoint.h"
#include "game/OpAppendDinoBirdSecondPathPoint.h"
#include "game/OpAppendDinoBirdPathPoint.h"
#include "game/OpInitFrogLauncher.h"
#include "game/OpLookupToSetCurrentActorContext.h"
#include "game/OpSpawnFrozo.h"
#include "game/OpStartSceneLightFade.h"
#include "game/OpSetBlackHoleLaunchSpeed.h"
#include "game/OpInitActorCollisionShapeAndLevelExitCallback.h"
#include "game/OpInitFly.h"
#include "game/OpInitBubbleTower.h"
#include "game/OpInitBlackHolePair.h"
#include "game/OpThreeLookupsOneFloatClampNegative1.h"
#include "game/OpThreeLookupsOneFloatClampNegative2.h"
#include "game/OpSetActorAnimChannelNodeFlag.h"
#include "game/OpSetSubFieldsAndClampGap.h"
#include "game/OpAppendPairedTimedEvent0.h"
#include "game/OpAppendPairedTimedEvent1.h"
#include "game/OpInitActorCode2D.h"
#include "game/OpTwoLookupsWithOffsetAndResult1.h"
#include "game/OpInitDinoBird.h"
#include "game/OpInitBubbleGhost.h"
#include "game/OpStartCameraBlendBetweenEyes.h"
#include "game/OpStartSceneViewDuel.h"
#include "game/OpTwoValuesSwitch1.h"
#include "game/OpSetSceneViewLookAt.h"
#include "game/OpSetCannonRange.h"
#include "game/OpValueAndShowLocalizedMessage.h"
#include "game/OpValueAndShowMessage.h"
#include "game/OpInitActorCode3B.h"
#include "game/OpAimAt.h"
#include "game/OpIsInLocalBox.h"
#include "game/OpIsInLocalRadius.h"
#include "game/OpAppendPositionHistory.h"
#include "game/OpStartTimedSequence.h"
#include "game/OpAimAtAimTarget.h"
#include "game/OpGetSceneElementField0x70Component.h"
#include "game/OpGetMappedHeldButtonValue.h"
#include "game/OpGetMappedPressedButtonValue.h"
#include "game/OpGetActor.h"
#include "game/OpGetResolvedOffsetArrayElementPlusOne.h"
#include "game/OpIncrementSoundCategoryCounter.h"
#include "game/OpOrActorExtraDataFlagBits.h"
#include "game/OpOrChainElementField.h"
#include "game/OpOrChainElementFieldAlt.h"
#include "game/OpSetGimmickSeenBits.h"
#include "game/OpPlayUISoundAndShowLocalizedMessage.h"
#include "game/OpReadSoundEngineField.h"
#include "game/OpReadTableField.h"
#include "game/OpRecordLevelTransitionValueSlot.h"
#include "game/OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter.h"
#include "game/OpRequestEndingTransition.h"
#include "game/OpRequestGameStateTransition.h"
#include "game/OpRequestScorecardTransition.h"
#include "game/OpResetTrailBufferAndComputeScale.h"
#include "game/OpSetCameraFov.h"
#include "game/OpSelectLevelTransitionCandidates.h"
#include "game/OpInitActorCode1F.h"
#include "game/OpSetActorExtraDataFlagBit0x40000000.h"
#include "game/OpSetActorExtraDataRotationMatrix3x3Fields.h"
#include "game/OpSetActorExtraDataVec3AndAngleField0x1C.h"
#include "game/OpSetActorFieldBitsAndRegisterActor.h"
#include "game/OpSetScenePositionFromRotatedOffset.h"
#include "game/OpSetSceneRotationFromEulerAngles.h"
#include "game/OpSetSceneSlotAndMaskField0x10.h"
#include "game/OpSetSkyDomePosition.h"
#include "game/OpSetMotionTracks.h"
#include "game/OpSetLevelTransitionByte.h"
#include "game/OpSetMessageTexCacheSlotField0x8.h"
#include "game/OpSetTaskAngleField0x78AndCallbackField0x14.h"
#include "game/OpSetTrailBufferPairKindsAndMode.h"
#include "game/OpSpawnActorFromDirectionVector.h"
#include "game/OpStoreQuantizedColorByFlag.h"
#include "game/OpTestBitFlagInRecordArray1.h"
#include "game/OpTestBottleCapUnlocked.h"
#include "game/OpConvertActorColorPairToHsv.h"
#include "game/OpTrySpendClampedCounterField0x13D8.h"
#include "game/ForwardVoidCallToRecordPlayerTurn.h"
#include "game/OpCloseEventMessageWidget.h"
#include "game/OpClearActorCode35Set.h"
#include "game/ForwardVoidCallToResetTimedEventLog.h"
#include "game/ForwardVoidCallToResetSpawnParamRecordCluster.h"
#include "game/OpResetTimedEventLogSet.h"
#include "game/OpResetTimedEventPhaseLogs.h"
#include "game/OpSetScreenFadeOverlayColors.h"
#include "game/OpNop.h"
#include "game/OpDispatchLevelDataField.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/OpSetPlayerField88.h"
#include "game/OpClearTaskFlags.h"
#include "game/OpResumeTaskEmission.h"
#include "game/OpAppendTimedEventLog2.h"
#include "game/OpAppendTimedEventLog1.h"
#include "game/OpAppendTimedEventLog0.h"
#include "game/OpAppendTimedEventPhase2.h"
#include "game/OpAppendTimedEventPhase1.h"
#include "game/OpAppendTimedEventPhase0.h"
#include "game/OpAppendTimedEventPhase3.h"
#include "game/OpAppendMotionTrailActor.h"
#include "game/OpSetTaskFlags.h"
#include "game/OpIntToFloat.h"
#include "game/OpEmpty374.h"
#include "game/OpEmpty373.h"
#include "game/OpEmpty368.h"
#include "game/OpEmpty471.h"
#include "game/OpEmpty261.h"
#include "game/OpEmpty260.h"
#include "game/OpAddStatePositionOffsetToTarget.h"
#include "game/OpAddToLevelTally.h"
#include "game/OpAllocRenderSlotEntry.h"
#include "game/OpApplyUnlockMask.h"
#include "game/OpCheckMusicEnabled.h"
#include "game/OpCheckOwnerArrayElementFieldZero.h"
#include "game/OpCheckSoundEngineKeyCache.h"
#include "game/OpClearBitFlagInRecordArray1.h"
#include "game/OpClearActorFlags.h"
#include "game/OpConfigureActorFromCtx.h"
#include "game/OpCopyActorSubStateField0x14.h"
#include "game/OpCopyIndirectFieldOrZero1.h"
#include "game/OpFindNthActorByTypeField0x16.h"
#include "game/OpActorExtraDataPtrEvent.h"
#include "game/OpActorField0x16.h"
#include "game/OpActorField0x17.h"
#include "game/OpActorField0x1ABits.h"
#include "game/OpAssignResultsPlaceScaleRecords.h"
#include "game/OpResetConfigThreshold.h"
#include "game/OpResetConfigStateByte.h"
#include "game/OpPlayUISound.h"
#include "game/OpDecrementActorCounterByte0x1E_2.h"
#include "game/OpIncrementActorCounterByte0x1E_2.h"
#include "game/OpDecrementActorCounterByte0x1D_3.h"
#include "game/OpIncrementActorCounterByte0x1D_3.h"
#include "game/OpDecrementActorCounterByte0x1D_4.h"
#include "game/OpIncrementActorCounterByte0x1D_4.h"
#include "game/OpDecrementActorCounterByte0x1E_1.h"
#include "game/OpShiftAndStoreHistoryByte.h"
#include "game/OpIncrementActorCounterByte0x1E_1.h"
#include "game/OpDecrementActorCounterByte0x1D_2.h"
#include "game/OpIncrementActorCounterByte0x1D_2.h"
#include "game/OpDecrementActorCounterByte0x1D_5.h"
#include "game/OpIncrementActorCounterByte0x1D_5.h"
#include "game/OpAnimateSlimyToSecondPose.h"
#include "game/OpAnimateSlimyToFirstPose.h"
#include "game/OpDecrementActorCounterByte0x1D_1.h"
#include "game/OpIncrementActorCounterByte0x1D_1.h"
#include "game/OpDecrementActorCounterByte0x32.h"
#include "game/OpPlayWorldHubMovie.h"
#include "game/OpIncrementActorCounterByte0x32.h"
#include "game/OpInitActorCode35.h"
#include "game/OpStartTurningActor.h"
#include "game/OpResetTurningActor.h"
#include "game/OpInitTurningActor.h"
#include "game/OpApplyActorInitValue35.h"
#include "game/OpKeyOffSfxVoice.h"
#include "game/OpReleasePoolNodeFromScene.h"
#include "game/OpReleaseActorPoolNode.h"
#include "game/OpSetStrokePlayRampGate.h"
#include "game/OpSetStrokePlayThrowKind.h"
#include "game/OpSetActorExtraDataByteFlag0x10.h"
#include "game/OpPreloadMusicTrack.h"
#include "game/OpStopTimingCountdown.h"
#include "game/OpStartTimingCountdown.h"
#include "game/OpSetResultsWidgetText.h"
#include "game/OpFreeResultsWidget.h"
#include "game/OpActivateView.h"
#include "game/OpNotifyActorSoundEvent.h"
#include "game/OpAllocActor.h"
#include "game/OpAmbientSoundChannelIfEnabled.h"
#include "game/OpArraySlotField0x94.h"
#include "game/OpAspectRatio.h"
#include "game/OpAxisAngleToSceneRotation.h"
#include "game/OpClearActorFlag0xC0Field0x16.h"
#include "game/OpClearCollisionTreeFlags.h"
#include "game/OpSetCollisionTreeFlags.h"
#include "game/OpStartCloseOrbitCamera.h"
#include "game/OpSettleYOnGround.h"
#include "game/OpConditionalExtraDataField0x78.h"
#include "game/OpInitActorCode41.h"
#include "game/OpCounterByte0x141.h"
#include "game/OpGetActivePlayer.h"
#include "game/OpGetEndingStateByte.h"
#include "game/OpExtraDataClearFlags0x6.h"
#include "game/OpExtraDataField0x0.h"
#include "game/OpExtraDataField0x4WithFallback.h"
#include "game/OpExtraDataField0x6Bit.h"
#include "game/OpExtraDataField0x8.h"
#include "game/OpExtraDataFloatField0x2C.h"
#include "game/OpExtraDataSetFlags0x6.h"
#include "game/OpExtraDataStateByte0x7A.h"
#include "game/OpFloatAdd.h"
#include "game/OpFloatDiv.h"
#include "game/OpSetSharedFloatField0x8.h"
#include "game/OpSetSharedFloatField0x4.h"
#include "game/OpFloatMul.h"
#include "game/OpGetActorExtraDataFloatField0x2C.h"
#include "game/OpFloatSub.h"
#include "game/OpFloatToIntCast.h"
#include "game/OpAppendTimedEventLogEntry.h"
#include "game/OpAppendTimedEventPhaseLogEntry.h"
#include "game/OpCreateResultsWidget.h"
#include "game/OpAppendActorCode40Record.h"
#include "game/OpHandOverSceneView.h"
#include "game/OpStartSceneView.h"
#include "game/OpCopySceneSlotView.h"
#include "game/OpSetActorExtraDataFlag0x2At0x21.h"
#include "game/OpIntAdd.h"
#include "game/OpIntDiv.h"
#include "game/OpSetCornerShotBase.h"
#include "game/OpSetCornerShotCorner.h"
#include "game/OpResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete.h"
#include "game/OpTriggerBubbleGhostEffect.h"
#include "game/OpPlaceActorsAtRandomCandidates.h"
#include "game/OpPushCandidateActor.h"
#include "game/OpInitActorSubStateType3.h"
#include "game/OpStoreIndexedRingEntryAndField.h"
#include "game/OpIntMul.h"
#include "game/OpIntSub.h"
#include "game/OpSetActorSubStateAnglesAt0x6C.h"
#include "game/OpSetActorSubStateAnglesAt0x44.h"
#include "game/OpSetActorSubStateAnglesAt0x80.h"
#include "game/OpSetActorSubStateAnglesAt0x58.h"
#include "game/OpSetLilyPadLaunch.h"
#include "game/OpSetProjectileVelocity.h"
#include "game/OpScatterTreeTextureOffsets.h"
#include "game/OpInitScrollMotion.h"
#include "game/OpStartTableSearch.h"
#include "game/OpNextTableSearchHit.h"
#include "game/OpReadSearchTableWord.h"
#include "game/OpLevelTransitionFields0x94.h"
#include "game/OpLevelTransitionFlagBits0x96.h"
#include "game/OpGetSelectScreenPhase.h"
#include "game/OpIsSelectScreenPhase9.h"
#include "game/OpHitSnake.h"
#include "game/OpHitLilyPad.h"
#include "game/OpNewWidgetTextLine.h"
#include "game/OpLinkRenderSlot.h"
#include "game/OpSetActorExtraDataIntField0xA4.h"
#include "game/OpSetActorExtraDataFields0x22And0x60.h"
#include "game/OpSetActorPosFromExtraData.h"
#include "game/OpSetActorExtraDataFields0x34And0x38.h"
#include "game/OpAddCannonPart.h"
#include "game/OpRestoreSceneLightColor.h"
#include "game/OpReleaseActor.h"
#include "game/OpReleaseActorTree.h"
#include "game/OpSpawnMarkerDecalSlot.h"
#include "game/OpSetVecXYZ.h"
#include "game/OpSetSceneLightEnabled.h"
#include "game/OpRenderSlotMotionFromSlot.h"
#include "game/OpInitSmushy.h"
#include "game/OpInitSlimy.h"
#include "game/OpInitBlizzardMonster.h"
#include "game/OpSpawnScaledActorCopy.h"
#include "game/OpSpawnActorCode0FWithTextures.h"
#include "game/OpSetActorExtraDataFloatFields0x3CAnd0x40.h"
#include "game/OpSetActorFlag0x40Field0x16.h"
#include "game/OpSetExtraDataFlagBits0x1F.h"
#include "game/OpSlotGroundPosition.h"
#include "game/OpSpawnSfxEmitterActor.h"
#include "game/OpSpawnPositionedSfxEmitterActor.h"
#include "game/OpSoundParams3.h"
#include "game/OpSoundParams4.h"
#include "game/OpSpawnPositionedEmitter.h"
#include "game/OpSpawnSmushyEmitter.h"
#include "game/OpSwappedToInvokeSoundFnWithCriticalSection.h"
#include "game/OpGetSceneLight.h"
#include "game/OpAddActorCode1CLaunch.h"
#include "game/OpSetActorSubStateDirAndAngleAt0x48.h"
#include "game/OpSetSlimyLaunchParams.h"
#include "game/OpInitSnake.h"
#include "game/OpSpawnActorCode0F.h"
#include "game/OpSpawnNumberPopup.h"
#include "game/OpSpawnMeshParticleBurstActor.h"
#include "game/OpInitLilyPad.h"
#include "game/OpSetNumberPopupMode.h"
#include "game/OpInitActorCode3A.h"
#include "game/OpAppendActorCode2ABox.h"
#include "game/OpInitCloud.h"
#include "game/OpStartNewGameSetup.h"
#include "game/OpStartNewGameSetupWithSeed.h"
#include "game/OpInitMysterySpace.h"
#include "game/OpAppendTimedEventLog3.h"
#include "game/OpInitClod.h"
#include "game/OpSetVec3State0xCC.h"
#include "game/OpFillBurstPoolFromShape.h"
#include "game/OpAddWeightedRollOutcome.h"
#include "game/OpSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.h"
#include "game/OpSpawnActorCopy.h"
#include "game/OpStartScript.h"
#include "game/OpAppendToFieldArray.h"
#include "game/OpSetSfxPitchBend.h"
#include "game/OpSetSfxModulation.h"
#include "game/OpSetSfxReverb.h"
#include "game/OpSetSfxChorus.h"
#include "game/OpSetActorExtraDataIntField0x74.h"
#include "game/OpInitActorLink.h"
#include "game/OpSetParticleRotateHook.h"
#include "game/OpLinkAlphaFollower.h"
#include "game/OpAddFrozoComboTarget.h"
#include "game/OpResetConfigState.h"
#include "game/OpSetActorExtraDataShortField0x28.h"
#include "game/OpSetConfigStateWord.h"
#include "game/OpSetBubbleGhostPointTier.h"
#include "game/OpSetTimingCountdownStep.h"
#include "game/OpRequestCourseSelectTransitionOut.h"
#include "game/OpLookupAndStoreFieldPair.h"
#include "game/OpSetActorExtraDataByteField0x25.h"
#include "game/OpSetActorCode41Catcher.h"
#include "game/OpAppendS32RingBufferEntry.h"
#include "game/OpAppendActorExtraDataIntArray0x22C.h"
#include "game/OpLoadPickedActors.h"
#include "game/OpInitCtxSubtypeAndAllocExtraData.h"
#include "game/OpSetActorExtraDataByteField0x23AndSubState.h"
#include "game/OpSetActorExtraDataShortField0x1C.h"
#include "game/OpInitActorCode37Link.h"
#include "game/OpSetActorExtraDataByteField0x27.h"
#include "game/OpInitTargetLockState.h"
#include "game/OpSetMusicStreamVolumeRamp.h"
#include "game/OpFireActorMovementEvent.h"
#include "game/OpTryPickUpItem.h"
#include "game/OpSetAndAppendActorExtraDataByte0x25And0x28.h"
#include "game/OpStartSfx.h"
#include "game/OpPlaySfxPanned.h"
#include "game/OpSetSfxVolume.h"
#include "game/OpSetSfxPanning.h"
#include "game/OpSetSfxSurroundPanning.h"
#include "game/OpSetLilyPadTextures.h"
#include "game/OpGetLevelDataValue.h"
#include "game/OpAttachType8ControllerActor.h"
#include "game/OpUnlockByte0x156.h"
#include "game/OpAllocChildActorWithShapeRecordBuffer.h"
#include "game/OpSpawnCharacterActor.h"
#include "game/OpInitActorCode40.h"
#include "game/OpRollWeightedTable.h"
#include "game/OpIsSlimyInSecondPose.h"
#include "game/OpGetActorSubStateFlagByte.h"
#include "game/OpGetActorExtraDataShortField0x2E.h"
#include "game/OpGetActorExtraDataIntField0x24.h"
#include "game/OpGetResultsValue.h"
#include "game/OpCountActorChainLength.h"
#include "game/OpGetLevelEffectActor.h"
#include "game/OpAllocActorType8Kind12.h"
#include "game/OpGetStrokePlayGrade.h"
#include "game/OpGetStrokePlayThrowKind.h"
#include "game/OpSpawnSalamanderController.h"
#include "game/OpGetActorExtraDataIntField0x28.h"
#include "game/OpClassifySlotHeight.h"
#include "game/OpGetFlyKind.h"
#include "game/OpGetConfigStateWord0x4.h"
#include "game/OpGetConfigStateWord.h"
#include "game/OpGetTimingPressError.h"
#include "game/OpSetAmbientSoundChannelVolume.h"
#include "game/OpGetActorExtraDataField.h"
#include "game/OpGetActorExtraDataField2.h"
#include "game/OpGetIndirectU16ArrayField0x46.h"
#include "game/OpGetGimmickSeenBits.h"
#include "game/OpGetSlotByteField0x84.h"
#include "game/OpIncrementCounterByte0x141.h"
#include "game/OpInitActorExtraDataPositionFields.h"
#include "game/OpInstallEasedValueInterpolator.h"
#include "game/OpQueueActorSpawnA.h"
#include "game/OpQueueActorSpawnB.h"
#include "game/OpRelinkActorPoolNode.h"
#include "game/OpResetCounterByte0x141.h"
#include "game/OpSetActorExtraDataBitFlag0x1F.h"
#include "game/OpSetActorExtraDataFloatField0xC.h"
#include "game/OpSetActorExtraDataFourFloatField0x10.h"
#include "game/OpSetActorExtraDataFourFloatField0x20.h"
#include "game/OpSetActorExtraDataIntFieldWithSignFlag0xC0.h"
#include "game/OpSetActorExtraDataNegatedXYAndWord0x10.h"
#include "game/OpSetActorExtraDataShortTriple0x10.h"
#include "game/OpSetActorExtraDataVec3Field0x18.h"
#include "game/OpSetActorFieldsIfType2.h"
#include "game/OpWait.h"
#include "game/OpSetActorMessageTexCacheSlot.h"
#include "game/OpSetActorResultFromGameStateThunk.h"
#include "game/OpSetActorSubStateByte0x4.h"
#include "game/OpSetActorSubStateByte0x5.h"
#include "game/OpSetActorSubStateVec2AndClearFlags.h"
#include "game/OpSetActorSubStateWord0x0.h"
#include "game/OpSetBitFlagInRecordArray1.h"
#include "game/OpSetActorFlags.h"
#include "game/OpSetChannelBitField0x102.h"
#include "game/OpSetTaskSpeedSpread.h"
#include "game/OpSetTaskRadius.h"
#include "game/OpSetTaskCone.h"
#include "game/OpSetTaskLifeSpread.h"
#include "game/OpSetTaskGravitySpread.h"
#include "game/OpSetTaskSizeSpread.h"
#include "game/OpSetTaskColorSpread.h"
#include "game/OpSetTaskField0C.h"
#include "game/OpSetCameraMode.h"
#include "game/OpSetGameContextByte0x38D.h"
#include "game/OpSetGlobalStateFlagByte.h"
#include "game/OpSetIndexedTaskRadius.h"
#include "game/OpSetLevelDataField0x85F8.h"
#include "game/OpSetLevelDataFlagByte.h"
#include "game/OpSetLevelDataFloatField0x8600.h"
#include "game/OpSetLevelSubState4.h"
#include "game/OpSetLevelSubState6.h"
#include "game/OpSetSlotByteField0x70.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x10.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x1C.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x30.h"
#include "game/OpSetActorPos.h"
#include "game/OpSetSelectScreenPhase1.h"
#include "game/OpSetNodeSceneLight.h"
#include "game/OpSpawnActorWithColor1.h"
#include "game/OpSpawnTaskWithResolvedOffset.h"
#include "game/OpStoreEventStateByte.h"
#include "game/OpSetActorSubtype.h"
#include "game/OpToggleGameSystemFlag0x400.h"
#include "game/OpUnlockBottleCap.h"
#include "game/RequestBottleCapTransition.h"
#include "game/RequestGashaponTransition.h"
#include "game/RequestPicwickTransition.h"
#include "game/RequestScorecardTransition.h"
#include "game/RequestShopTransition.h"
#include "game/RequestSoundTestTransition.h"
#include "game/RequestVsSetupTransition.h"
#include "game/SetIndirectFloatField0x28.h"
#include "game/SetIndirectFloatField0x2C.h"
#include "game/SetIndirectFloatField0x38.h"
#include "game/SetIndirectFloatField0x3C.h"
#include "game/SetIndirectFloatField0x40.h"
#include "game/SetResultToCurrentLanguage.h"
#include "game/SetResultToGameStateIndex.h"
#include "game/SetResultToPrevGameStateIndex.h"
#include "game/OpRandom.h"
#include "game/SetResultToUnlockMask.h"
#include "game/AlsoForwardToSetDebugFlagByte0x4.h"
#include "game/OpApplyCustomizationEntry.h"
#include "game/OpRemoveSoundListener.h"
#include "game/OpSpawnGimmickModels.h"
#include "game/OpEmpty348.h"
#include "game/OpClearWeightedRollTables.h"


ActorEventHandler g_actorEventOpcodeTable[ACTOR_OP_COUNT] = {
    OpInitOwnerHandleAndForwardResolvedOffset, /* 0x100 */
    OpRandom, /* 0x101 */
    OpTestBitFlagInRecordArray1, /* 0x102 */
    OpSetBitFlagInRecordArray1, /* 0x103 */
    OpEmpty260, /* 0x104 */
    OpEmpty261, /* 0x105 */
    OpClearBitFlagInRecordArray1, /* 0x106 */
    OpWait, /* 0x107 */
    OpSetScreenFadeOverlayColors, /* 0x108 */
    OpCloseEventMessageWidget, /* 0x109 */
    OpNewWidgetTextLine, /* 0x10A */
    OpSetActorFlag0x40Field0x16, /* 0x10B */
    OpClearActorFlag0xC0Field0x16, /* 0x10C */
    OpGetMappedPressedButtonValue, /* 0x10D */
    OpGetMappedHeldButtonValue, /* 0x10E */
    OpStartScript, /* 0x10F */
    OpCheckOwnerArrayElementFieldZero, /* 0x110 */
    OpGetActor, /* 0x111 */
    OpCopyIndirectFieldOrZero1, /* 0x112 */
    OpSetActorFlags, /* 0x113 */
    OpClearActorFlags, /* 0x114 */
    OpSetActorPos, /* 0x115 */
    SetIndirectFloatField0x38, /* 0x116 */
    SetIndirectFloatField0x3C, /* 0x117 */
    SetIndirectFloatField0x40, /* 0x118 */
    OpAllocActor, /* 0x119 */
    OpReleaseActor, /* 0x11A */
    OpSetActorFieldBitsAndRegisterActor, /* 0x11B */
    OpActorField0x1ABits, /* 0x11C */
    OpSetActorSubStateByte0x4, /* 0x11D */
    OpSetMotionTracks, /* 0x11E */
    OpSetActorSubStateWord0x0, /* 0x11F */
    OpSetActorExtraDataScaledPositionFields0x10, /* 0x120 */
    OpRelinkActorPoolNode, /* 0x121 */
    OpInitActorExtraDataPositionFields, /* 0x122 */
    OpRotateAndSetActorExtraDataOrientationFields, /* 0x123 */
    OpSetActorExtraDataOrientationVectorFields, /* 0x124 */
    OpSetActorExtraDataShortTriple0x10, /* 0x125 */
    OpExtraDataField0x0, /* 0x126 */
    OpSetActorExtraDataVec3Field0x18, /* 0x127 */
    OpSetActorSubStateByte0x5, /* 0x128 */
    OpExtraDataSetFlags0x6, /* 0x129 */
    OpExtraDataClearFlags0x6, /* 0x12A */
    OpSetActorExtraDataFourFloatField0x10, /* 0x12B */
    OpSetActorExtraDataFourFloatField0x20, /* 0x12C */
    OpConvertActorColorPairToHsv, /* 0x12D */
    OpSetActorMessageTexCacheSlot, /* 0x12E */
    OpSetNodeSceneLight, /* 0x12F */
    OpSetActorExtraDataFloatField0xC, /* 0x130 */
    OpSetActorExtraDataRotationMatrix3x3Fields, /* 0x131 */
    OpCopySceneLookupFieldsToExtraData, /* 0x132 */
    OpExtraDataField0x6Bit, /* 0x133 */
    OpLoadCurveChannel, /* 0x134 */
    OpSetSceneLightEnabled, /* 0x135 */
    OpAddSceneLight, /* 0x136 */
    OpStoreQuantizedColorByFlag, /* 0x137 */
    OpSetVec3FieldViaIndirectPtr0x30, /* 0x138 */
    SetIndirectFloatField0x28, /* 0x139 */
    SetIndirectFloatField0x2C, /* 0x13A */
    OpSetVec3FieldViaIndirectPtr0x10, /* 0x13B */
    OpSetVec3FieldViaIndirectPtr0x1C, /* 0x13C */
    OpGetSceneLight, /* 0x13D */
    OpIntAdd, /* 0x13E */
    OpIntSub, /* 0x13F */
    OpFloatAdd, /* 0x140 */
    OpFloatSub, /* 0x141 */
    OpIntMul, /* 0x142 */
    OpIntDiv, /* 0x143 */
    OpFloatMul, /* 0x144 */
    OpFloatDiv, /* 0x145 */
    OpIntToFloat, /* 0x146 */
    OpFloatToIntCast, /* 0x147 */
    OpAllocRenderSlotEntry, /* 0x148 */
    OpInitFly, /* 0x149 */
    OpAppendToFieldArray, /* 0x14A */
    OpInitActorCollisionShapeAndLevelExitCallback, /* 0x14B */
    OpRenderSlotMotionFromSlot, /* 0x14C */
    OpInitFrogLauncher, /* 0x14D */
    OpInitActorCode33, /* 0x14E */
    OpAppendTrailBufferEntry, /* 0x14F */
    OpSetTrailBufferPairKindsAndMode, /* 0x150 */
    OpAppendMotionTrailHistoryEntries, /* 0x151 */
    OpResetTrailBufferAndComputeScale, /* 0x152 */
    OpAddStatePositionOffsetToTarget, /* 0x153 */
    OpGetLevelDataValue, /* 0x154 */
    OpGetIndirectU16ArrayField0x46, /* 0x155 */
    OpStepTrailPool, /* 0x156 */
    OpAllocTaskAndApplySpawnTemplateInline1, /* 0x157 */
    OpSetTaskFlags, /* 0x158 */
    OpClearTaskFlags, /* 0x159 */
    OpResumeTaskEmission, /* 0x15A */
    OpSetTaskRadius, /* 0x15B */
    OpSetTaskGravitySpread, /* 0x15C */
    OpSetTaskColorSpread, /* 0x15D */
    OpSetTaskSizeSpread, /* 0x15E */
    OpSetTaskSpeedSpread, /* 0x15F */
    OpSetTaskLifeSpread, /* 0x160 */
    OpSetActorFieldsIfType2, /* 0x161 */
    OpAllocChildActorWithShapeRecordBuffer, /* 0x162 */
    OpReleaseActorPoolNode, /* 0x163 */
    OpAppendMotionFrame, /* 0x164 */
    OpSetActorExtraDataShortField0x28, /* 0x165 */
    OpAllocActorType8Kind12, /* 0x166 */
    OpReleasePoolNodeFromScene, /* 0x167 */
    OpSetTaskField0C, /* 0x168 */
    OpInitTinyTee, /* 0x169 */
    OpInitSmushy, /* 0x16A */
    OpInitSlimy, /* 0x16B */
    OpInitCloud, /* 0x16C */
    OpAnimateSlimyToFirstPose, /* 0x16D */
    OpAnimateSlimyToSecondPose, /* 0x16E */
    OpSpawnActorCopy, /* 0x16F */
    OpEmpty368, /* 0x170 */
    OpInitSnake, /* 0x171 */
    OpSpawnActorCode0F, /* 0x172 */
    OpInitDinoBird, /* 0x173 */
    OpAppendDinoBirdPathPoint, /* 0x174 */
    OpEmpty373, /* 0x175 */
    OpEmpty374, /* 0x176 */
    OpSpawnNumberPopup, /* 0x177 */
    OpSpawnMeshParticleBurstActor, /* 0x178 */
    OpInitCtxSubtypeAndAllocExtraData, /* 0x179 */
    OpCopyActorSubStateField0x14, /* 0x17A */
    OpActorExtraDataAngle0x14FromDegrees, /* 0x17B */
    OpIncrementActorCounterByte0x1D_4, /* 0x17C */
    OpDecrementActorCounterByte0x1D_4, /* 0x17D */
    OpIncrementActorCounterByte0x1D_3, /* 0x17E */
    OpDecrementActorCounterByte0x1D_3, /* 0x17F */
    OpShowFormattedEventMessage, /* 0x180 */
    OpConfigurePadRepeatOrClear, /* 0x181 */
    OpBuildCenteredResolvedArrayDisplayObject, /* 0x182 */
    OpIncrementActorCounterByte0x32, /* 0x183 */
    OpDecrementActorCounterByte0x32, /* 0x184 */
    OpExtraDataField0x8, /* 0x185 */
    OpExtraDataField0x4WithFallback, /* 0x186 */
    OpSetAnimChannelNodeFlag, /* 0x187 */
    OpRequestGameStateTransition, /* 0x188 */
    OpIncrementActorCounterByte0x1E_1, /* 0x189 */
    OpDecrementActorCounterByte0x1E_1, /* 0x18A */
    ForwardVoidCallToRecordPlayerTurn, /* 0x18B */
    OpAllocTaskAndApplySpawnTemplate, /* 0x18C */
    OpGetResolvedOffsetArrayElementPlusOne, /* 0x18D */
    OpReleaseActorTree, /* 0x18E */
    OpInitLilyPad, /* 0x18F */
    OpIncrementActorCounterByte0x1E_2, /* 0x190 */
    OpDecrementActorCounterByte0x1E_2, /* 0x191 */
    OpRemoveSoundListener, /* 0x192 */
    OpAppendDinoBirdSecondPathPoint, /* 0x193 */
    OpSetAndAppendActorExtraDataByte0x25And0x28, /* 0x194 */
    OpStartSceneLightFade, /* 0x195 */
    OpRestoreSceneLightColor, /* 0x196 */
    OpThreeLookupsOneFloatClampNegative2, /* 0x197 */
    OpInitActorCode11Config, /* 0x198 */
    OpSetActorExtraDataFloatFields0x3CAnd0x40, /* 0x199 */
    OpSpawnSalamanderController, /* 0x19A */
    OpSettleYOnGround, /* 0x19B */
    OpNop, /* 0x19C */
    OpKeyOffSfxVoice, /* 0x19D */
    OpPlayUISound, /* 0x19E */
    OpStartSfx, /* 0x19F */
    OpPlaySfxPanned, /* 0x1A0 */
    OpSwappedToInvokeSoundFnWithCriticalSection, /* 0x1A1 */
    OpSetSfxVolume, /* 0x1A2 */
    OpSetSfxPanning, /* 0x1A3 */
    OpSetSfxSurroundPanning, /* 0x1A4 */
    OpSetSfxPitchBend, /* 0x1A5 */
    OpSetSfxModulation, /* 0x1A6 */
    OpSetSfxReverb, /* 0x1A7 */
    OpSetSfxChorus, /* 0x1A8 */
    OpSetActorField0x17AndExtraDataShortField0x56, /* 0x1A9 */
    OpNop, /* 0x1AA */
    OpAllocTaskAndApplyExtendedSpawnFields2, /* 0x1AB */
    OpAllocTaskAndApplyExtendedSpawnFields1, /* 0x1AC */
    OpSetChannelBitField0x102, /* 0x1AD */
    OpAddToLevelTally, /* 0x1AE */
    OpSetTaskCone, /* 0x1AF */
    OpSetActorExtraDataIntField0x74, /* 0x1B0 */
    OpSetCameraMode, /* 0x1B1 */
    OpAxisAngleToSceneRotation, /* 0x1B2 */
    OpSetVecXYZ, /* 0x1B3 */
    OpSetSceneCameraLookAt, /* 0x1B4 */
    OpRefreshCameraLookAt, /* 0x1B5 */
    OpSetCameraFollowTarget, /* 0x1B6 */
    OpAspectRatio, /* 0x1B7 */
    OpSetCameraFov, /* 0x1B8 */
    OpActivateView, /* 0x1B9 */
    OpCopySceneSlotView, /* 0x1BA */
    OpPlaceFollowViewEye, /* 0x1BB */
    OpClearActorExtraDataFlagBit0x40000000, /* 0x1BC */
    OpSetActorExtraDataIntFieldWithSignFlag0xC0, /* 0x1BD */
    OpGetActorExtraDataField2, /* 0x1BE */
    OpGetActorExtraDataField, /* 0x1BF */
    OpFaceToward, /* 0x1C0 */
    OpSetActorSubtype, /* 0x1C1 */
    OpSetNumberPopupMode, /* 0x1C2 */
    OpInitActorCode3A, /* 0x1C3 */
    OpAppendPositionHistory, /* 0x1C4 */
    OpClearActorCode35Set, /* 0x1C5 */
    OpFindNthActorByTypeField0x16, /* 0x1C6 */
    OpHitLilyPad, /* 0x1C7 */
    OpHitSnake, /* 0x1C8 */
    OpAttachType8ControllerActor, /* 0x1C9 */
    OpAllocTaskAndApplySpawnTemplateInlineQuantized1, /* 0x1CA */
    OpSpawnTaskWithResolvedOffset, /* 0x1CB */
    OpFillBurstPoolFromShape, /* 0x1CC */
    OpSetIndexedTaskRadius, /* 0x1CD */
    OpSetActorExtraDataVec3AndAngleField0x1C, /* 0x1CE */
    OpSetCollisionTreeFlags, /* 0x1CF */
    OpClearCollisionTreeFlags, /* 0x1D0 */
    OpSetLevelSubState6, /* 0x1D1 */
    OpSetLevelSubState4, /* 0x1D2 */
    OpSpawnMarkerDecalSlot, /* 0x1D3 */
    OpGetActorExtraDataIntField0x28, /* 0x1D4 */
    OpSetLevelDataFlagByte, /* 0x1D5 */
    OpGetGrowStateProgressComplete, /* 0x1D6 */
    OpEmpty471, /* 0x1D7 */
    OpPlaySfxAtActorB, /* 0x1D8 */
    OpPlaySfxAtActorA, /* 0x1D9 */
    OpSpawnSfxEmitterActor, /* 0x1DA */
    OpSpawnSfxActor, /* 0x1DB */
    OpInitScrollMotion, /* 0x1DC */
    OpSetActorSubStateVec2AndClearFlags, /* 0x1DD */
    OpScatterTreeTextureOffsets, /* 0x1DE */
    OpSetActorExtraDataNegatedXYAndWord0x10, /* 0x1DF */
    OpActorExtraDataPtrEvent, /* 0x1E0 */
    OpThreeLookupsOneFloatClampNegative1, /* 0x1E1 */
    OpClassifySlotHeight, /* 0x1E2 */
    OpInitActorLink, /* 0x1E3 */
    OpLinkRenderSlot, /* 0x1E4 */
    OpIncrementActorCounterByte0x1D_1, /* 0x1E5 */
    OpDecrementActorCounterByte0x1D_1, /* 0x1E6 */
    OpIncrementActorCounterByte0x1D_2, /* 0x1E7 */
    OpDecrementActorCounterByte0x1D_2, /* 0x1E8 */
    OpInitBlizzardMonster, /* 0x1E9 */
    OpIncrementActorCounterByte0x1D_5, /* 0x1EA */
    OpDecrementActorCounterByte0x1D_5, /* 0x1EB */
    OpSpawnScaledActorCopy, /* 0x1EC */
    OpSpawnActorCode0FWithTextures, /* 0x1ED */
    OpApplyActorFlagAndSetExtraDataShortField0x1C, /* 0x1EE */
    OpSetActorExtraDataFlag0x2At0x21, /* 0x1EF */
    OpToggleGameSystemFlag0x400, /* 0x1F0 */
    OpAllocTaskWithRateBlockAndSpawnTemplate, /* 0x1F1 */
    OpNop, /* 0x1F2 */
    OpAddActorCode1CLaunch, /* 0x1F3 */
    OpSetParticleRotateHook, /* 0x1F4 */
    OpInitBomb, /* 0x1F5 */
    OpResetTimedEventPhaseLogs, /* 0x1F6 */
    OpAppendTimedEventPhase3, /* 0x1F7 */
    OpAppendTimedEventPhase0, /* 0x1F8 */
    OpInitChomp, /* 0x1F9 */
    OpSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50, /* 0x1FA */
    OpSetScenePositionFromRotatedOffset, /* 0x1FB */
    OpInitClod, /* 0x1FC */
    OpSetActorExtraDataIntField0xA4, /* 0x1FD */
    RequestPicwickTransition, /* 0x1FE */
    OpQueueActorSpawnB, /* 0x1FF */
    OpInitActorCode1F, /* 0x200 */
    OpResetTimedEventLogSet, /* 0x201 */
    OpAppendTimedEventLog0, /* 0x202 */
    OpAppendTimedEventLog1, /* 0x203 */
    OpAppendTimedEventLog2, /* 0x204 */
    OpAppendTimedEventLog3, /* 0x205 */
    OpInitBubbleGhost, /* 0x206 */
    OpLevelTransitionFields0x94, /* 0x207 */
    OpSetActorSubStateDirAndAngleAt0x48, /* 0x208 */
    OpSetLilyPadLaunch, /* 0x209 */
    OpSetActorSubStateAnglesAt0x58, /* 0x20A */
    OpLinkAlphaFollower, /* 0x20B */
    OpSetSlotByteField0x70, /* 0x20C */
    OpSetActorExtraDataFields0x22And0x60, /* 0x20D */
    OpUpdateLevelTallySoundAndCounter, /* 0x20E */
    OpSetVec3State0xCC, /* 0x20F */
    OpSetSubFieldsAndClampGap, /* 0x210 */
    OpTriggerBubbleGhostEffect, /* 0x211 */
    OpSetGameContextByte0x38D, /* 0x212 */
    RequestShopTransition, /* 0x213 */
    OpAppendMotionTrailActor, /* 0x214 */
    OpInitBubbleTower, /* 0x215 */
    OpSetFiveFloatGlobalFields, /* 0x216 */
    OpSpawnFrozo, /* 0x217 */
    OpAddFrozoComboTarget, /* 0x218 */
    OpGetFlyKind, /* 0x219 */
    OpResetConfigState, /* 0x21A */
    OpGetConfigStateWord0x4, /* 0x21B */
    OpResetConfigStateByte, /* 0x21C */
    OpGetConfigStateWord, /* 0x21D */
    OpSetConfigStateWord, /* 0x21E */
    RequestSoundTestTransition, /* 0x21F */
    OpSetBubbleGhostPointTier, /* 0x220 */
    OpSetExtraDataFlagBits0x1F, /* 0x221 */
    OpAppendTimedEventPhaseLogEntry, /* 0x222 */
    OpAppendTimedEventPhase1, /* 0x223 */
    OpAppendTimedEventPhase2, /* 0x224 */
    OpApplyCustomizationEntry, /* 0x225 */
    OpAppendTimedEventLogEntry, /* 0x226 */
    OpSetSharedFloatField0x4, /* 0x227 */
    OpSetSharedFloatField0x8, /* 0x228 */
    OpSetCornerShotCorner, /* 0x229 */
    OpSetCornerShotBase, /* 0x22A */
    OpStartTimingCountdown, /* 0x22B */
    OpSetTimingCountdownStep, /* 0x22C */
    OpStopTimingCountdown, /* 0x22D */
    OpGetTimingPressError, /* 0x22E */
    OpSpawnCharacterActor, /* 0x22F */
    OpRecordLevelTransitionValueSlot, /* 0x230 */
    OpInitActorCode40, /* 0x231 */
    OpTwoLookupsWithOffsetAndResult1, /* 0x232 */
    OpAppendTimedPoint, /* 0x233 */
    OpAppendSecondTimedPoint, /* 0x234 */
    OpSetActorExtraDataFloatField0x68, /* 0x235 */
    OpPlaySfxAtActorOffsetB, /* 0x236 */
    OpPlaySfxAtActorOffsetA, /* 0x237 */
    OpSpawnPositionedSfxEmitterActor, /* 0x238 */
    OpSpawnPositionedSfxActor, /* 0x239 */
    OpSoundParams3, /* 0x23A */
    OpSpawnActorWithColor1, /* 0x23B */
    OpSoundParams4, /* 0x23C */
    OpSpawnActorExtended1, /* 0x23D */
    RotateAndNormalizeBaseVectorsAndSetFlag1, /* 0x23E */
    OpNop, /* 0x23F */
    OpStoreIndexedRingEntryAndField, /* 0x240 */
    RequestGashaponTransition, /* 0x241 */
    OpNotifyActorSoundEvent, /* 0x242 */
    OpTwoValuesSwitch1, /* 0x243 */
    ForwardVoidCallToResetSpawnParamRecordCluster, /* 0x244 */
    OpLookupToSetCurrentActorContext, /* 0x245 */
    OpDispatchActorExtraDataField0x1C, /* 0x246 */
    OpSlotGroundPosition, /* 0x247 */
    OpNop, /* 0x248 */
    OpDispatchOneArgByFlag1, /* 0x249 */
    AlsoForwardToSetDebugFlagByte0x4, /* 0x24A */
    OpInitSwitch, /* 0x24B */
    OpAdvanceStateByteAndStorePayload0x150, /* 0x24C */
    OpArraySlotField0x94, /* 0x24D */
    OpIncrementSoundCategoryCounter, /* 0x24E */
    OpInitBlackHolePair, /* 0x24F */
    ForwardVoidCallToResetTimedEventLog, /* 0x250 */
    OpAppendPairedTimedEvent0, /* 0x251 */
    OpAppendPairedTimedEvent1, /* 0x252 */
    OpSetLilyPadTextures, /* 0x253 */
    OpInitActorCode2D, /* 0x254 */
    OpAppendActorCode40Record, /* 0x255 */
    OpStartTimedSequence, /* 0x256 */
    OpRequestCourseSelectTransitionOut, /* 0x257 */
    RequestScorecardTransition, /* 0x258 */
    OpRequestScorecardTransition, /* 0x259 */
    OpClearWeightedRollTables, /* 0x25A */
    OpAddWeightedRollOutcome, /* 0x25B */
    OpEmpty348, /* 0x25C */
    OpRollWeightedTable, /* 0x25D */
    OpIsSlimyInSecondPose, /* 0x25E */
    OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter, /* 0x25F */
    OpSpawnGimmickModels, /* 0x260 */
    OpInitMysterySpace, /* 0x261 */
    OpLookupAndStoreFieldPair, /* 0x262 */
    OpSetActorExtraDataByteField0x25, /* 0x263 */
    OpSetActorPosFromExtraData, /* 0x264 */
    OpInitTurningActor, /* 0x265 */
    OpResetTurningActor, /* 0x266 */
    OpStartTurningActor, /* 0x267 */
    OpGetActorSubStateFlagByte, /* 0x268 */
    OpSetActorExtraDataFields0x34And0x38, /* 0x269 */
    OpNop, /* 0x26A */
    OpStartSceneViewShake, /* 0x26B */
    OpGetSceneElementField0x70Component, /* 0x26C */
    OpPlayWorldHubMovie, /* 0x26D */
    OpInitActorCode3B, /* 0x26E */
    OpAddCannonPart, /* 0x26F */
    OpSetCannonRange, /* 0x270 */
    RequestVsSetupTransition, /* 0x271 */
    OpGetActivePlayer, /* 0x272 */
    OpGetActorExtraDataFloatField0x2C, /* 0x273 */
    OpInitActorCode41, /* 0x274 */
    OpIsInLocalRadius, /* 0x275 */
    OpIsInLocalBox, /* 0x276 */
    OpSetActorCode41Catcher, /* 0x277 */
    OpAppendS32RingBufferEntry, /* 0x278 */
    OpAppendActorExtraDataIntArray0x22C, /* 0x279 */
    OpSetSlimyLaunchParams, /* 0x27A */
    OpStartCameraTransition, /* 0x27B */
    OpSetLevelDataField0x85F8, /* 0x27C */
    OpSetSceneSlotAndMaskField0x10, /* 0x27D */
    OpLoadPickedActors, /* 0x27E */
    OpPushCandidateActor, /* 0x27F */
    OpPlaceActorsAtRandomCandidates, /* 0x280 */
    OpGetActorExtraDataShortField0x2E, /* 0x281 */
    OpGetSlotByteField0x84, /* 0x282 */
    OpSetActorExtraDataByteField0x23AndSubState, /* 0x283 */
    OpInitActorCode35, /* 0x284 */
    OpConfigureActorFromCtx, /* 0x285 */
    OpSetActorExtraDataFloatField0x78, /* 0x286 */
    OpSpawnPositionedEmitter, /* 0x287 */
    OpSetActorExtraDataByteFlag0x10, /* 0x288 */
    OpApplyActorInitValue35, /* 0x289 */
    OpInitActorSubStateType3, /* 0x28A */
    OpSpawnSmushyEmitter, /* 0x28B */
    OpSetActorExtraDataShortField0x1C, /* 0x28C */
    OpResetLinkedActorList, /* 0x28D */
    OpInitActorCode37Link, /* 0x28E */
    OpInitUvRotateMotion, /* 0x28F */
    OpSetTaskAngleField0x78AndCallbackField0x14, /* 0x290 */
    OpApplyAxisAngleRotationToTaskSlots, /* 0x291 */
    OpSetBlackHoleLaunchSpeed, /* 0x292 */
    OpSetActorExtraDataBitFlag0x1F, /* 0x293 */
    OpResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete, /* 0x294 */
    OpSetActorSubStateAnglesAt0x6C, /* 0x295 */
    OpInstallEasedValueInterpolator, /* 0x296 */
    OpQueueActorSpawnA, /* 0x297 */
    OpSetActorExtraDataByteField0x27, /* 0x298 */
    OpStartCameraBlendBetweenEyes, /* 0x299 */
    OpStartSceneViewDuel, /* 0x29A */
    OpExtraDataFloatField0x2C, /* 0x29B */
    OpSetSceneViewLookAt, /* 0x29C */
    OpGetActorExtraDataIntField0x24, /* 0x29D */
    OpValueAndShowMessage, /* 0x29E */
    OpGetResultsValue, /* 0x29F */
    OpShiftAndStoreHistoryByte, /* 0x2A0 */
    OpLevelTransitionFlagBits0x96, /* 0x2A1 */
    OpSetActorResultFromGameStateThunk, /* 0x2A2 */
    OpAppendActorCode2ABox, /* 0x2A3 */
    OpCountActorChainLength, /* 0x2A4 */
    OpReadTableField, /* 0x2A5 */
    OpConditionalExtraDataField0x78, /* 0x2A6 */
    OpSetActorExtraDataFlagBit0x40000000, /* 0x2A7 */
    OpStartSceneView, /* 0x2A8 */
    OpHandOverSceneView, /* 0x2A9 */
    OpNop, /* 0x2AA */
    OpUnlockBottleCap, /* 0x2AB */
    OpClearBottleCapUnlocked, /* 0x2AC */
    OpTestBottleCapUnlocked, /* 0x2AD */
    OpSetGimmickSeenBits, /* 0x2AE */
    OpGetGimmickSeenBits, /* 0x2AF */
    OpSetMessageTexCacheSlotField0x8, /* 0x2B0 */
    OpSetProjectileVelocity, /* 0x2B1 */
    OpSetActorSubStateAnglesAt0x44, /* 0x2B2 */
    OpNop, /* 0x2B3 */
    OpGetLevelEffectActor, /* 0x2B4 */
    OpCreateResultsWidget, /* 0x2B5 */
    OpFreeResultsWidget, /* 0x2B6 */
    OpSetResultsWidgetText, /* 0x2B7 */
    OpInitSecondGrowState, /* 0x2B8 */
    OpSetSceneRotationFromEulerAngles, /* 0x2B9 */
    OpOrActorExtraDataFlagBits, /* 0x2BA */
    OpAndcActorExtraDataFlagBits, /* 0x2BB */
    OpSetGlobalStateFlagByte, /* 0x2BC */
    OpStartCloseOrbitCamera, /* 0x2BD */
    OpTrySpendClampedCounterField0x13D8, /* 0x2BE */
    OpAssignResultsPlaceScaleRecords, /* 0x2BF */
    RequestBottleCapTransition, /* 0x2C0 */
    OpOrChainElementFieldAlt, /* 0x2C1 */
    OpOrChainElementField, /* 0x2C2 */
    OpFlagsToChain, /* 0x2C3 */
    OpAccumulateVec3Field0x38, /* 0x2C4 */
    OpCheckMusicEnabled, /* 0x2C5 */
    OpInitTargetLockState, /* 0x2C6 */
    OpSetFrogGrowth1, /* 0x2C7 */
    OpSetFrogGrowth3, /* 0x2C8 */
    OpGrowFrogs, /* 0x2C9 */
    OpStartNewGameSetupWithSeed, /* 0x2CA */
    OpStartChampionOrStrokePlayPreset, /* 0x2CB */
    OpStartNewGameSetup, /* 0x2CC */
    OpUnlockByte0x156, /* 0x2CD */
    OpSetStrokePlayThrowKind, /* 0x2CE */
    OpGetStrokePlayThrowKind, /* 0x2CF */
    OpGetStrokePlayGrade, /* 0x2D0 */
    OpStoreEventStateByte, /* 0x2D1 */
    OpResetConfigThreshold, /* 0x2D2 */
    OpResetCounterByte0x141, /* 0x2D3 */
    OpIncrementCounterByte0x141, /* 0x2D4 */
    OpCounterByte0x141, /* 0x2D5 */
    OpSetPlayerField88, /* 0x2D6 */
    OpAimAt, /* 0x2D7 */
    OpDispatchLevelDataField, /* 0x2D8 */
    OpStartTableSearch, /* 0x2D9 */
    OpNextTableSearchHit, /* 0x2DA */
    OpReadSearchTableWord, /* 0x2DB */
    OpAimAtAimTarget, /* 0x2DC */
    OpSetLevelTransitionByte, /* 0x2DD */
    OpActorField0x16, /* 0x2DE */
    OpActorField0x17, /* 0x2DF */
    OpSetStrokePlayRampGate, /* 0x2E0 */
    OpAmbientSoundChannelIfEnabled, /* 0x2E1 */
    OpSelectLevelTransitionCandidates, /* 0x2E2 */
    OpReadSoundEngineField, /* 0x2E3 */
    OpCheckSoundEngineKeyCache, /* 0x2E4 */
    OpSetSkyDomePosition, /* 0x2E5 */
    OpSetActorSubStateAnglesAt0x80, /* 0x2E6 */
    OpSetAmbientSoundChannelVolume, /* 0x2E7 */
    OpApplyUnlockMask, /* 0x2E8 */
    SetResultToUnlockMask, /* 0x2E9 */
    OpSetSelectScreenPhase1, /* 0x2EA */
    OpPreloadMusicTrack, /* 0x2EB */
    OpIsSelectScreenPhase9, /* 0x2EC */
    OpSetLevelDataFloatField0x8600, /* 0x2ED */
    OpSetMusicStreamVolumeRamp, /* 0x2EE */
    OpGetSelectScreenPhase, /* 0x2EF */
    OpRequestEndingTransition, /* 0x2F0 */
    SetResultToGameStateIndex, /* 0x2F1 */
    OpGetEndingStateByte, /* 0x2F2 */
    SetResultToPrevGameStateIndex, /* 0x2F3 */
    OpSetActorAnimChannelNodeFlag, /* 0x2F4 */
    OpSpawnActorFromDirectionVector, /* 0x2F5 */
    OpFireActorMovementEvent, /* 0x2F6 */
    OpExtraDataStateByte0x7A, /* 0x2F7 */
    OpTryPickUpItem, /* 0x2F8 */
    OpValueAndShowLocalizedMessage, /* 0x2F9 */
    OpPlayUISoundAndShowLocalizedMessage, /* 0x2FA */
    SetResultToCurrentLanguage, /* 0x2FB */
};
