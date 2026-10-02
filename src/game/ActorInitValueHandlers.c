/* Real definition of g_actorEventOpcodeTable[508] - the actor-event
 * bytecode dispatcher's real 508-entry "code >= 0x100" handler table (see
 * include/game/ActorEventRecord.h for the full dispatcher mechanism this
 * table drives, and game/UpdateActorEventRecords.c for the dispatch call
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
 * 2-arg ABI shape, e.g. Nop_80135218(void) or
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
 * class of trap as Nop_80087868 - see kero_no_kr_functions/empty-body
 * memory). */

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/OpApplyVec3AndFixedAxisToBaseFields1.h"
#include "game/OpDispatchOneArgByFlag1.h"
#include "game/OpForwardActorExtraDataAngle0x14FromDegrees.h"
#include "game/OpForwardSceneFieldValueAndVec3_1.h"
#include "game/OpInitUvRotateMotion.h"
#include "game/OpForwardIntFloatPair1.h"
#include "game/OpForwardResolvedOffsetToHelper0x10.h"
#include "game/OpSetAnimChannelNodeFlag.h"
#include "game/OpInitActorExtraDataDefaults.h"
#include "game/OpForwardThreeValuesAndResolvedOffset1.h"
#include "game/OpForwardTwoValuesOffsetAndVec3WithResult1.h"
#include "game/OpGetGrowStateProgressComplete.h"
#include "game/OpInitOwnerHandleAndForwardResolvedOffset.h"
#include "game/OpInitSecondGrowState.h"
#include "game/RotateAndNormalizeBaseVectorsAndSetFlag1.h"
#include "game/OpRotateAndSetActorExtraDataOrientationFields.h"
#include "game/OpSetActorExtraDataOrientationVectorFields.h"
#include "game/OpSetActorExtraDataScaledPositionFields0x10.h"
#include "game/OpSpawnActorExtended1.h"
#include "game/OpSpawnActorExtended2.h"
#include "game/OpSpawnActorWithColor2.h"
#include "game/OpUpdateLevelTallySoundAndCounter.h"
#include "game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1.h"
#include "game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2.h"
#include "game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB1.h"
#include "game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB2.h"
#include "game/OpAccumulateVec3Field0x38.h"
#include "game/OpAdvanceSoundEngineByteCountersAndNotify.h"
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
#include "game/OpCopyArgsAndInvokeHandler.h"
#include "game/OpDispatchActorExtraDataField0x1C.h"
#include "game/OpForwardActorExtraDataFloatField0x68.h"
#include "game/OpForwardActorExtraDataFloatField0x78.h"
#include "game/OpForwardActorField0x17AndExtraDataShortField0x56.h"
#include "game/OpForwardActorPair.h"
#include "game/OpSetSceneCameraLookAt.h"
#include "game/OpInitActorVec6AndAngleFields.h"
#include "game/OpForwardActorTwoScaledFloatsOneFloat1.h"
#include "game/OpForwardActorVecAndFloatToField0x300Group.h"
#include "game/OpSetFiveFloatGlobalFields.h"
#include "game/OpForwardFiveLookupsTwoFloats1.h"
#include "game/OpForwardFlagsToChain.h"
#include "game/OpForwardFourIntsAndSevenShortFields1.h"
#include "game/OpForwardFourLookupsWithResult1.h"
#include "game/OpForwardFourValues3.h"
#include "game/OpAppendActorHistoryEntry.h"
#include "game/OpForwardIntVec3Float1.h"
#include "game/OpForwardIntVec3Float2.h"
#include "game/OpForwardIntVec3Float3.h"
#include "game/OpForwardIntVec3Float4.h"
#include "game/OpForwardLookupPairResultToActorExtraDataVec3Field0x54.h"
#include "game/OpForwardLookupToSetCurrentActorContext.h"
#include "game/OpForwardOneLookupWithResult1.h"
#include "game/OpStartSceneLightFade.h"
#include "game/OpForwardPtrFloat1.h"
#include "game/OpInitActorCollisionShapeAndLevelExitCallback.h"
#include "game/OpForwardRenderSlotAndTwoValues1.h"
#include "game/OpInitOrbitRing.h"
#include "game/OpForwardSixLookups1.h"
#include "game/OpForwardThreeLookupsOneFloatClampNegative1.h"
#include "game/OpForwardThreeLookupsOneFloatClampNegative2.h"
#include "game/OpForwardThreeValues.h"
#include "game/OpSetSubFieldsAndClampGap.h"
#include "game/OpForwardTwoLookupsScaledFloat1.h"
#include "game/OpForwardTwoLookupsScaledFloat2.h"
#include "game/OpForwardTwoLookupsScaledFloatWithResult1.h"
#include "game/OpForwardTwoLookupsWithOffsetAndResult1.h"
#include "game/OpForwardTwoLookupsWithResult1.h"
#include "game/OpForwardTwoLookupsWithResult2.h"
#include "game/OpForwardTwoValuesAndThreeFloats1.h"
#include "game/OpStartSceneViewDuel.h"
#include "game/OpForwardTwoValuesSwitch1.h"
#include "game/OpForwardTwoVec3sAndTwoValues1.h"
#include "game/OpForwardValueAndFloat1.h"
#include "game/OpForwardValueAndShowLocalizedMessage.h"
#include "game/OpForwardValueAndShowMessage.h"
#include "game/OpForwardValueFloatAndTwoValues1.h"
#include "game/OpForwardVec3.h"
#include "game/OpForwardVec3AndFourFloats1.h"
#include "game/OpForwardVec3AndOneFloat1.h"
#include "game/OpAppendPositionHistory.h"
#include "game/OpForwardVec3AndTwoValues1.h"
#include "game/OpForwardVec3FromLevelData.h"
#include "game/OpGetSceneElementField0x70Component.h"
#include "game/OpGetMappedHeldButtonValue.h"
#include "game/OpGetMappedPressedButtonValue.h"
#include "game/OpGetActor.h"
#include "game/OpGetResolvedOffsetArrayElementPlusOne.h"
#include "game/OpIncrementSoundCategoryCounter.h"
#include "game/OpOrActorExtraDataFlagBits.h"
#include "game/OpOrChainElementField.h"
#include "game/OpOrChainElementFieldAlt.h"
#include "game/OpOrSoundEngineField.h"
#include "game/OpPlayUISoundAndShowLocalizedMessage.h"
#include "game/OpReadSoundEngineField.h"
#include "game/OpReadTableField.h"
#include "game/OpRecordLevelTransitionValueSlot.h"
#include "game/OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter.h"
#include "game/OpRequestEndingTransition.h"
#include "game/OpRequestGameStateTransition.h"
#include "game/OpRequestScorecardTransition.h"
#include "game/OpResetTrailBufferAndComputeScale.h"
#include "game/OpScaleActorField0x160IntoField0x164.h"
#include "game/OpSelectLevelTransitionCandidates.h"
#include "game/OpSetActorExtraDataField0x1CPacked.h"
#include "game/OpSetActorExtraDataFlagBit0x40000000.h"
#include "game/OpSetActorExtraDataRotationMatrix3x3Fields.h"
#include "game/OpSetActorExtraDataVec3AndAngleField0x1C.h"
#include "game/OpSetActorFieldBitsAndRegisterActor.h"
#include "game/OpSetScenePositionFromRotatedOffset.h"
#include "game/OpSetSceneRotationFromEulerAngles.h"
#include "game/OpSetSceneSlotAndMaskField0x10.h"
#include "game/OpSetSkyDomePosition.h"
#include "game/OpSetInnerRecordCallbacksAndClearField0x8.h"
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
#include "game/ForwardOwnerPtrToFn80134AE8.h"
#include "game/ForwardVoidCallToFn800869F8.h"
#include "game/ForwardVoidCallToResetTimedEventLog.h"
#include "game/ForwardVoidCallToResetSpawnParamRecordCluster.h"
#include "game/ForwardVoidCallToFn80060EFC.h"
#include "game/ForwardVoidCallToFn8005ADB8.h"
#include "game/OpSetScreenFadeOverlayColors.h"
#include "game/OpNop.h"
#include "game/OpDispatchLevelDataField.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/ForwardArraySlotField0x9C.h"
#include "game/OpClearChannelBitField0x18.h"
#include "game/OpClearChannelFlagAndResetFloat0x48.h"
#include "game/OpForwardTableLookupScaledFloat2.h"
#include "game/OpForwardTableLookupScaledFloat3.h"
#include "game/OpForwardTableLookupScaledFloat4.h"
#include "game/OpForwardTableLookupScaledFloat5.h"
#include "game/OpForwardTableLookupScaledFloat6.h"
#include "game/OpForwardTableLookupScaledFloat7.h"
#include "game/OpForwardTableLookupScaledFloat8.h"
#include "game/OpAppendMotionTrailActor.h"
#include "game/OpSetChannelBitField0x18.h"
#include "game/SetSlotScaleFromIndex.h"
#include "game/Nop_8002B98C.h"
#include "game/Nop_8002B990.h"
#include "game/Nop_8002B994.h"
#include "game/Nop_8002E668.h"
#include "game/Nop_80135218.h"
#include "game/Nop_8013521C.h"
#include "game/OpAddStatePositionOffsetToTarget.h"
#include "game/OpAddToLevelTally.h"
#include "game/OpAllocRenderSlotEntry.h"
#include "game/OpApplyUnlockMask.h"
#include "game/OpCheckMusicEnabled.h"
#include "game/OpCheckOwnerArrayElementFieldZero.h"
#include "game/OpCheckSoundEngineKeyCache.h"
#include "game/OpClearBitFlagInRecordArray1.h"
#include "game/OpClearBitFlagOnIndirectPtr1.h"
#include "game/OpConfigureRenderSlotFromCtx.h"
#include "game/OpCopyActorSubStateField0x14.h"
#include "game/OpCopyIndirectFieldOrZero1.h"
#include "game/OpFindNthActorByTypeField0x16.h"
#include "game/OpForwardActorExtraDataPtrEvent.h"
#include "game/OpForwardActorField0x16.h"
#include "game/OpForwardActorField0x17.h"
#include "game/OpForwardActorField0x1ABits.h"
#include "game/OpForwardActorInitValue.h"
#include "game/OpForwardActorInitValue10.h"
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
#include "game/OpForwardActorInitValue25.h"
#include "game/OpForwardActorInitValue26.h"
#include "game/OpDecrementActorCounterByte0x1D_1.h"
#include "game/OpIncrementActorCounterByte0x1D_1.h"
#include "game/OpDecrementActorCounterByte0x32.h"
#include "game/OpPlayWorldHubMovie.h"
#include "game/OpIncrementActorCounterByte0x32.h"
#include "game/OpForwardActorInitValue31.h"
#include "game/OpStartTurningActor.h"
#include "game/OpResetTurningActor.h"
#include "game/OpInitTurningActor.h"
#include "game/OpForwardActorInitValue35.h"
#include "game/OpForwardActorInitValue36.h"
#include "game/OpReleasePoolNodeFromScene.h"
#include "game/OpReleaseActorPoolNode.h"
#include "game/OpForwardActorInitValue4.h"
#include "game/OpForwardActorInitValue5.h"
#include "game/OpSetActorExtraDataByteFlag0x10.h"
#include "game/OpForwardActorInitValue7.h"
#include "game/OpResetConfigStateByte2.h"
#include "game/OpForwardActorInitValue9.h"
#include "game/OpForwardActorInitValueWithResolvedOffset.h"
#include "game/OpForwardActorInitValueWithResolvedOffsetAlt.h"
#include "game/OpForwardActorPoolValue.h"
#include "game/OpForwardActorSoundEventFromSlot.h"
#include "game/OpForwardAllocActor.h"
#include "game/OpForwardAmbientSoundChannelIfEnabled.h"
#include "game/OpForwardArraySlotField0x94.h"
#include "game/OpForwardAspectRatio.h"
#include "game/OpForwardAxisAngleToSceneRotation.h"
#include "game/OpForwardClearActorFlag0xC0Field0x16.h"
#include "game/OpClearCollisionTreeFlags.h"
#include "game/OpSetCollisionTreeFlags.h"
#include "game/OpForwardConditionalCall3.h"
#include "game/OpForwardConditionalCall4.h"
#include "game/OpForwardConditionalExtraDataField0x78.h"
#include "game/OpForwardConfigureRenderSlot.h"
#include "game/OpForwardCounterByte0x141.h"
#include "game/OpForwardCurrentPlayerIndex.h"
#include "game/OpForwardEndingStateByte.h"
#include "game/OpForwardExtraDataClearFlags0x6.h"
#include "game/OpForwardExtraDataField0x0.h"
#include "game/OpForwardExtraDataField0x4WithFallback.h"
#include "game/OpForwardExtraDataField0x6Bit.h"
#include "game/OpForwardExtraDataField0x8.h"
#include "game/OpForwardExtraDataFloatField0x2C.h"
#include "game/OpForwardExtraDataSetFlags0x6.h"
#include "game/OpForwardExtraDataStateByte0x7A.h"
#include "game/OpForwardFloatAdd.h"
#include "game/OpForwardFloatDiv.h"
#include "game/OpSetSharedFloatField0x8.h"
#include "game/OpSetSharedFloatField0x4.h"
#include "game/OpForwardFloatMul.h"
#include "game/OpGetActorExtraDataFloatField0x2C.h"
#include "game/OpForwardFloatSub.h"
#include "game/OpForwardFloatToIntCast.h"
#include "game/OpForwardFloatTwoValues1.h"
#include "game/OpForwardFloatTwoValues2.h"
#include "game/OpForwardFourValues1.h"
#include "game/OpForwardFourValues2.h"
#include "game/OpForwardGlobalThreeValues1.h"
#include "game/OpStartSceneView.h"
#include "game/OpCopySceneSlotView.h"
#include "game/OpForwardIndexToHelper.h"
#include "game/OpForwardIntAdd.h"
#include "game/OpForwardIntDiv.h"
#include "game/OpSetSharedBlobFieldTriple.h"
#include "game/OpForwardIntEvent2.h"
#include "game/OpResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete.h"
#include "game/OpForwardIntEvent4.h"
#include "game/OpPlaceActorsAtRandomCandidates.h"
#include "game/OpForwardIntEvent6.h"
#include "game/OpInitActorSubStateType3.h"
#include "game/OpStoreIndexedRingEntryAndField.h"
#include "game/OpForwardIntMul.h"
#include "game/OpForwardIntSub.h"
#include "game/OpSetActorSubStateAnglesAt0x6C.h"
#include "game/OpSetActorSubStateAnglesAt0x44.h"
#include "game/OpSetActorSubStateAnglesAt0x80.h"
#include "game/OpSetActorSubStateAnglesAt0x58.h"
#include "game/OpForwardIntTwoFloats1.h"
#include "game/OpSetProjectileVelocity.h"
#include "game/OpScatterTreeTextureOffsets.h"
#include "game/OpForwardIntTwoFloats4.h"
#include "game/OpForwardLevelDataParams1.h"
#include "game/OpForwardLevelDataParams2.h"
#include "game/OpForwardLevelDataParams3.h"
#include "game/OpForwardLevelTransitionFields0x94.h"
#include "game/OpForwardLevelTransitionFlagBits0x96.h"
#include "game/OpGetSelectScreenPhase.h"
#include "game/OpIsSelectScreenPhase9.h"
#include "game/OpCheckAndMarkSlotFlag.h"
#include "game/OpSetLevelSlotStateByteAndFlag.h"
#include "game/OpNewWidgetTextLine.h"
#include "game/OpForwardParams3_1.h"
#include "game/OpForwardParams3_2.h"
#include "game/OpForwardParams3_3.h"
#include "game/OpForwardParams3_4.h"
#include "game/OpForwardParams3_5.h"
#include "game/OpForwardParams3_6.h"
#include "game/OpRestoreSceneLightColor.h"
#include "game/OpForwardPoolFieldToReleaseNode.h"
#include "game/OpForwardPoolFieldToReleaseNodeChain.h"
#include "game/OpSpawnMarkerDecalSlot.h"
#include "game/OpSetVecXYZ.h"
#include "game/OpSetSceneLightEnabled.h"
#include "game/OpForwardRenderSlotMotionFromSlot.h"
#include "game/OpForwardResolvedOffsetCall1.h"
#include "game/OpInitActorCode6.h"
#include "game/OpForwardResolvedOffsetCall3.h"
#include "game/OpForwardResolvedOffsetCall4.h"
#include "game/OpSpawnActorCode0FWithTextures.h"
#include "game/OpSetActorExtraDataFloatFields0x3CAnd0x40.h"
#include "game/OpForwardSetActorFlag0x40Field0x16.h"
#include "game/OpForwardSetExtraDataFlagBits0x1F.h"
#include "game/OpForwardSlotGroundPosition.h"
#include "game/OpSpawnSfxEmitterActor.h"
#include "game/OpForwardSoundParams2.h"
#include "game/OpForwardSoundParams3.h"
#include "game/OpForwardSoundParams4.h"
#include "game/OpForwardSoundParams5.h"
#include "game/OpForwardSoundParams6.h"
#include "game/OpForwardSwappedToInvokeSoundFnWithCriticalSection.h"
#include "game/OpGetSceneLight.h"
#include "game/OpForwardSpawnEffectParams.h"
#include "game/OpForwardSpawnEffectParams2.h"
#include "game/OpForwardSpawnParams.h"
#include "game/OpForwardSpawnParams1.h"
#include "game/OpSpawnActorCode0F.h"
#include "game/OpForwardSpawnParams3.h"
#include "game/OpSpawnMeshParticleBurstActor.h"
#include "game/OpForwardSpawnParams5.h"
#include "game/OpForwardSpawnParams6.h"
#include "game/OpForwardSpawnParams7.h"
#include "game/OpForwardSpawnParams8.h"
#include "game/OpForwardSpawnParamsWithChannels.h"
#include "game/OpForwardStartNewGameSetup.h"
#include "game/OpForwardStartNewGameSetupWithSeed.h"
#include "game/OpForwardTableLookupByCode.h"
#include "game/OpForwardTableLookupScaledFloat1.h"
#include "game/OpForwardTableLookupThreeVectors.h"
#include "game/OpSetVec3State0xCC.h"
#include "game/OpForwardThreeValues1.h"
#include "game/OpAddWeightedRollOutcome.h"
#include "game/OpSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.h"
#include "game/OpForwardThreeValuesResult1.h"
#include "game/OpForwardThreeValuesWithSelf.h"
#include "game/OpAppendToFieldArray.h"
#include "game/OpSetSfxPitchBend.h"
#include "game/OpSetSfxModulation.h"
#include "game/OpSetSfxReverb.h"
#include "game/OpSetSfxChorus.h"
#include "game/OpSetActorExtraDataIntField0x74.h"
#include "game/OpForwardTwoValues15.h"
#include "game/OpSetPositionVelocityRotateCallbackField.h"
#include "game/OpLinkAlphaFollower.h"
#include "game/OpForwardTwoValues18.h"
#include "game/OpForwardTwoValues19.h"
#include "game/OpSetActorExtraDataShortField0x28.h"
#include "game/OpSetConfigStateWord.h"
#include "game/OpSetGadgetPointTier.h"
#include "game/OpForwardTwoValues22.h"
#include "game/OpRequestCourseSelectTransitionOut.h"
#include "game/OpLookupAndStoreFieldPair.h"
#include "game/OpSetActorExtraDataByteField0x25.h"
#include "game/OpSetActorExtraDataIntField0x28.h"
#include "game/OpAppendS32RingBufferEntry.h"
#include "game/OpAppendActorExtraDataIntArray0x22C.h"
#include "game/OpLoadPickedActors.h"
#include "game/OpInitCtxSubtypeAndAllocExtraData.h"
#include "game/OpSetActorExtraDataByteField0x23AndSubState.h"
#include "game/OpSetActorExtraDataShortField0x1C.h"
#include "game/OpForwardTwoValues32.h"
#include "game/OpSetActorExtraDataByteField0x27.h"
#include "game/OpInitTargetLockState.h"
#include "game/OpForwardTwoValues35.h"
#include "game/OpForwardTwoValues36.h"
#include "game/OpForwardTwoValues37.h"
#include "game/OpSetAndAppendActorExtraDataByte0x25And0x28.h"
#include "game/OpForwardTwoValues5.h"
#include "game/OpPlaySfxPanned.h"
#include "game/OpSetSfxVolume.h"
#include "game/OpSetSfxPanning.h"
#include "game/OpSetSfxSurroundPanning.h"
#include "game/OpForwardTwoValuesAndArrayPtr.h"
#include "game/OpForwardTwoValuesResult1.h"
#include "game/OpForwardTwoValuesResult2.h"
#include "game/OpForwardUnlockByte0x156.h"
#include "game/OpForwardValueToDestField0x10_1.h"
#include "game/OpSpawnCharacterActor.h"
#include "game/OpForwardValueToDestField0x10_11.h"
#include "game/OpRollWeightedTable.h"
#include "game/OpForwardValueToDestField0x10_13.h"
#include "game/OpForwardValueToDestField0x10_14.h"
#include "game/OpForwardValueToDestField0x10_15.h"
#include "game/OpForwardValueToDestField0x10_16.h"
#include "game/OpForwardValueToDestField0x10_17.h"
#include "game/OpForwardValueToDestField0x10_18.h"
#include "game/OpForwardValueToDestField0x10_19.h"
#include "game/OpForwardValueToDestField0x10_2.h"
#include "game/OpForwardValueToDestField0x10_20.h"
#include "game/OpForwardValueToDestField0x10_21.h"
#include "game/OpForwardValueToDestField0x10_3.h"
#include "game/OpForwardValueToDestField0x10_4.h"
#include "game/OpForwardValueToDestField0x10_5.h"
#include "game/OpForwardValueToDestField0x10_6.h"
#include "game/OpForwardValueToDestField0x10_7.h"
#include "game/OpForwardValueToDestField0x10_8.h"
#include "game/OpForwardValueToDestField0x10_9.h"
#include "game/OpSetAmbientSoundChannelVolume.h"
#include "game/OpGetActorExtraDataField.h"
#include "game/OpGetActorExtraDataField2.h"
#include "game/OpGetIndirectU16ArrayField0x46.h"
#include "game/OpGetIndirectU16ArrayField0x94.h"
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
#include "game/OpSetActorFlagsAndField0x18.h"
#include "game/OpSetActorMessageTexCacheSlot.h"
#include "game/OpSetActorResultFromGameStateThunk.h"
#include "game/OpSetActorSubStateByte0x4.h"
#include "game/OpSetActorSubStateByte0x5.h"
#include "game/OpSetActorSubStateVec2AndClearFlags.h"
#include "game/OpSetActorSubStateWord0x0.h"
#include "game/OpSetBitFlagInRecordArray1.h"
#include "game/OpSetBitFlagOnIndirectPtr1.h"
#include "game/OpSetChannelBitField0x102.h"
#include "game/OpSetChannelFloatField0x40.h"
#include "game/OpSetChannelFloatField0x4C.h"
#include "game/OpSetChannelFloatField0x50Conditional.h"
#include "game/OpSetChannelFloatField0x58.h"
#include "game/OpSetChannelFloatField0x60.h"
#include "game/OpSetChannelFloatField0x6C.h"
#include "game/OpSetChannelFourFloatField0xF0.h"
#include "game/OpSetChannelShortField0xC.h"
#include "game/OpSetGameContextByte0x2F0.h"
#include "game/OpSetGameContextByte0x38D.h"
#include "game/OpSetGlobalStateFlagByte.h"
#include "game/OpSetIndexedChannelFloatField0x4C.h"
#include "game/OpSetLevelDataField0x85F8.h"
#include "game/OpSetLevelDataFlagByte.h"
#include "game/OpSetLevelDataFloatField0x8600.h"
#include "game/OpSetLevelSubState4.h"
#include "game/OpSetLevelSubState6.h"
#include "game/OpSetSlotByteField0x70.h"
#include "game/OpSetUnlockRecordFlag1.h"
#include "game/OpSetUnlockRecordFlag3.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x10.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x1C.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x30.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x38.h"
#include "game/OpSetSelectScreenPhase1.h"
#include "game/OpSetNodeSceneLight.h"
#include "game/OpSpawnActorWithColor1.h"
#include "game/OpSpawnTaskWithResolvedOffset.h"
#include "game/OpStoreEventStateByte.h"
#include "game/OpSwapActorField0x17.h"
#include "game/OpToggleGameSystemFlag0x400.h"
#include "game/OpUnlockBottleCapAndAdvanceMilestone.h"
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
#include "game/SetResultToSmallRandom.h"
#include "game/SetResultToUnlockMask.h"
#include "game/AlsoForwardToSetDebugFlagByte0x4.h"
#include "game/Thunk_8002AD0C.h"
#include "game/ForwardVoidCallToFn800CD028.h"
#include "game/ForwardToFn8007D358.h"
#include "game/ForwardToNop8007D640.h"
#include "game/OpClearWeightedRollTables.h"


ActorEventHandler g_actorEventOpcodeTable[ACTOR_OP_COUNT] = {
    OpInitOwnerHandleAndForwardResolvedOffset, /* 0x100 */
    SetResultToSmallRandom, /* 0x101 */
    OpTestBitFlagInRecordArray1, /* 0x102 */
    OpSetBitFlagInRecordArray1, /* 0x103 */
    Nop_8013521C, /* 0x104 */
    Nop_80135218, /* 0x105 */
    OpClearBitFlagInRecordArray1, /* 0x106 */
    OpSetActorFlagsAndField0x18, /* 0x107 */
    OpSetScreenFadeOverlayColors, /* 0x108 */
    ForwardOwnerPtrToFn80134AE8, /* 0x109 */
    OpNewWidgetTextLine, /* 0x10A */
    OpForwardSetActorFlag0x40Field0x16, /* 0x10B */
    OpForwardClearActorFlag0xC0Field0x16, /* 0x10C */
    OpGetMappedPressedButtonValue, /* 0x10D */
    OpGetMappedHeldButtonValue, /* 0x10E */
    OpForwardThreeValuesWithSelf, /* 0x10F */
    OpCheckOwnerArrayElementFieldZero, /* 0x110 */
    OpGetActor, /* 0x111 */
    OpCopyIndirectFieldOrZero1, /* 0x112 */
    OpSetBitFlagOnIndirectPtr1, /* 0x113 */
    OpClearBitFlagOnIndirectPtr1, /* 0x114 */
    OpSetVec3FieldViaIndirectPtr0x38, /* 0x115 */
    SetIndirectFloatField0x38, /* 0x116 */
    SetIndirectFloatField0x3C, /* 0x117 */
    SetIndirectFloatField0x40, /* 0x118 */
    OpForwardAllocActor, /* 0x119 */
    OpForwardPoolFieldToReleaseNode, /* 0x11A */
    OpSetActorFieldBitsAndRegisterActor, /* 0x11B */
    OpForwardActorField0x1ABits, /* 0x11C */
    OpSetActorSubStateByte0x4, /* 0x11D */
    OpSetInnerRecordCallbacksAndClearField0x8, /* 0x11E */
    OpSetActorSubStateWord0x0, /* 0x11F */
    OpSetActorExtraDataScaledPositionFields0x10, /* 0x120 */
    OpRelinkActorPoolNode, /* 0x121 */
    OpInitActorExtraDataPositionFields, /* 0x122 */
    OpRotateAndSetActorExtraDataOrientationFields, /* 0x123 */
    OpSetActorExtraDataOrientationVectorFields, /* 0x124 */
    OpSetActorExtraDataShortTriple0x10, /* 0x125 */
    OpForwardExtraDataField0x0, /* 0x126 */
    OpSetActorExtraDataVec3Field0x18, /* 0x127 */
    OpSetActorSubStateByte0x5, /* 0x128 */
    OpForwardExtraDataSetFlags0x6, /* 0x129 */
    OpForwardExtraDataClearFlags0x6, /* 0x12A */
    OpSetActorExtraDataFourFloatField0x10, /* 0x12B */
    OpSetActorExtraDataFourFloatField0x20, /* 0x12C */
    OpConvertActorColorPairToHsv, /* 0x12D */
    OpSetActorMessageTexCacheSlot, /* 0x12E */
    OpSetNodeSceneLight, /* 0x12F */
    OpSetActorExtraDataFloatField0xC, /* 0x130 */
    OpSetActorExtraDataRotationMatrix3x3Fields, /* 0x131 */
    OpCopySceneLookupFieldsToExtraData, /* 0x132 */
    OpForwardExtraDataField0x6Bit, /* 0x133 */
    OpForwardResolvedOffsetToHelper0x10, /* 0x134 */
    OpSetSceneLightEnabled, /* 0x135 */
    OpAddSceneLight, /* 0x136 */
    OpStoreQuantizedColorByFlag, /* 0x137 */
    OpSetVec3FieldViaIndirectPtr0x30, /* 0x138 */
    SetIndirectFloatField0x28, /* 0x139 */
    SetIndirectFloatField0x2C, /* 0x13A */
    OpSetVec3FieldViaIndirectPtr0x10, /* 0x13B */
    OpSetVec3FieldViaIndirectPtr0x1C, /* 0x13C */
    OpGetSceneLight, /* 0x13D */
    OpForwardIntAdd, /* 0x13E */
    OpForwardIntSub, /* 0x13F */
    OpForwardFloatAdd, /* 0x140 */
    OpForwardFloatSub, /* 0x141 */
    OpForwardIntMul, /* 0x142 */
    OpForwardIntDiv, /* 0x143 */
    OpForwardFloatMul, /* 0x144 */
    OpForwardFloatDiv, /* 0x145 */
    SetSlotScaleFromIndex, /* 0x146 */
    OpForwardFloatToIntCast, /* 0x147 */
    OpAllocRenderSlotEntry, /* 0x148 */
    OpForwardRenderSlotAndTwoValues1, /* 0x149 */
    OpAppendToFieldArray, /* 0x14A */
    OpInitActorCollisionShapeAndLevelExitCallback, /* 0x14B */
    OpForwardRenderSlotMotionFromSlot, /* 0x14C */
    OpForwardLookupPairResultToActorExtraDataVec3Field0x54, /* 0x14D */
    OpForwardTwoValuesOffsetAndVec3WithResult1, /* 0x14E */
    OpAppendTrailBufferEntry, /* 0x14F */
    OpSetTrailBufferPairKindsAndMode, /* 0x150 */
    OpAppendMotionTrailHistoryEntries, /* 0x151 */
    OpResetTrailBufferAndComputeScale, /* 0x152 */
    OpAddStatePositionOffsetToTarget, /* 0x153 */
    OpForwardTwoValuesResult1, /* 0x154 */
    OpGetIndirectU16ArrayField0x46, /* 0x155 */
    OpForwardThreeValuesAndResolvedOffset1, /* 0x156 */
    OpAllocTaskAndApplySpawnTemplateInline1, /* 0x157 */
    OpSetChannelBitField0x18, /* 0x158 */
    OpClearChannelBitField0x18, /* 0x159 */
    OpClearChannelFlagAndResetFloat0x48, /* 0x15A */
    OpSetChannelFloatField0x4C, /* 0x15B */
    OpSetChannelFloatField0x60, /* 0x15C */
    OpSetChannelFourFloatField0xF0, /* 0x15D */
    OpSetChannelFloatField0x6C, /* 0x15E */
    OpSetChannelFloatField0x40, /* 0x15F */
    OpSetChannelFloatField0x58, /* 0x160 */
    OpSetActorFieldsIfType2, /* 0x161 */
    OpForwardValueToDestField0x10_1, /* 0x162 */
    OpReleaseActorPoolNode, /* 0x163 */
    OpAppendActorHistoryEntry, /* 0x164 */
    OpSetActorExtraDataShortField0x28, /* 0x165 */
    OpForwardValueToDestField0x10_2, /* 0x166 */
    OpReleasePoolNodeFromScene, /* 0x167 */
    OpSetChannelShortField0xC, /* 0x168 */
    OpForwardFourIntsAndSevenShortFields1, /* 0x169 */
    OpForwardResolvedOffsetCall1, /* 0x16A */
    OpInitActorCode6, /* 0x16B */
    OpForwardSpawnParamsWithChannels, /* 0x16C */
    OpForwardActorInitValue26, /* 0x16D */
    OpForwardActorInitValue25, /* 0x16E */
    OpForwardThreeValuesResult1, /* 0x16F */
    Nop_8002B994, /* 0x170 */
    OpForwardSpawnParams1, /* 0x171 */
    OpSpawnActorCode0F, /* 0x172 */
    OpForwardTwoLookupsWithResult1, /* 0x173 */
    OpForwardIntVec3Float4, /* 0x174 */
    Nop_8002B990, /* 0x175 */
    Nop_8002B98C, /* 0x176 */
    OpForwardSpawnParams3, /* 0x177 */
    OpSpawnMeshParticleBurstActor, /* 0x178 */
    OpInitCtxSubtypeAndAllocExtraData, /* 0x179 */
    OpCopyActorSubStateField0x14, /* 0x17A */
    OpForwardActorExtraDataAngle0x14FromDegrees, /* 0x17B */
    OpIncrementActorCounterByte0x1D_4, /* 0x17C */
    OpDecrementActorCounterByte0x1D_4, /* 0x17D */
    OpIncrementActorCounterByte0x1D_3, /* 0x17E */
    OpDecrementActorCounterByte0x1D_3, /* 0x17F */
    OpCopyArgsAndInvokeHandler, /* 0x180 */
    OpConfigurePadRepeatOrClear, /* 0x181 */
    OpBuildCenteredResolvedArrayDisplayObject, /* 0x182 */
    OpIncrementActorCounterByte0x32, /* 0x183 */
    OpDecrementActorCounterByte0x32, /* 0x184 */
    OpForwardExtraDataField0x8, /* 0x185 */
    OpForwardExtraDataField0x4WithFallback, /* 0x186 */
    OpSetAnimChannelNodeFlag, /* 0x187 */
    OpRequestGameStateTransition, /* 0x188 */
    OpIncrementActorCounterByte0x1E_1, /* 0x189 */
    OpDecrementActorCounterByte0x1E_1, /* 0x18A */
    ForwardVoidCallToRecordPlayerTurn, /* 0x18B */
    OpAllocTaskAndApplySpawnTemplate, /* 0x18C */
    OpGetResolvedOffsetArrayElementPlusOne, /* 0x18D */
    OpForwardPoolFieldToReleaseNodeChain, /* 0x18E */
    OpForwardSpawnParams5, /* 0x18F */
    OpIncrementActorCounterByte0x1E_2, /* 0x190 */
    OpDecrementActorCounterByte0x1E_2, /* 0x191 */
    ForwardVoidCallToFn800CD028, /* 0x192 */
    OpForwardIntVec3Float3, /* 0x193 */
    OpSetAndAppendActorExtraDataByte0x25And0x28, /* 0x194 */
    OpStartSceneLightFade, /* 0x195 */
    OpRestoreSceneLightColor, /* 0x196 */
    OpForwardThreeLookupsOneFloatClampNegative2, /* 0x197 */
    OpForwardFiveLookupsTwoFloats1, /* 0x198 */
    OpSetActorExtraDataFloatFields0x3CAnd0x40, /* 0x199 */
    OpForwardValueToDestField0x10_3, /* 0x19A */
    OpForwardConditionalCall4, /* 0x19B */
    OpNop, /* 0x19C */
    OpForwardActorInitValue36, /* 0x19D */
    OpPlayUISound, /* 0x19E */
    OpForwardTwoValues5, /* 0x19F */
    OpPlaySfxPanned, /* 0x1A0 */
    OpForwardSwappedToInvokeSoundFnWithCriticalSection, /* 0x1A1 */
    OpSetSfxVolume, /* 0x1A2 */
    OpSetSfxPanning, /* 0x1A3 */
    OpSetSfxSurroundPanning, /* 0x1A4 */
    OpSetSfxPitchBend, /* 0x1A5 */
    OpSetSfxModulation, /* 0x1A6 */
    OpSetSfxReverb, /* 0x1A7 */
    OpSetSfxChorus, /* 0x1A8 */
    OpForwardActorField0x17AndExtraDataShortField0x56, /* 0x1A9 */
    OpNop, /* 0x1AA */
    OpAllocTaskAndApplyExtendedSpawnFields2, /* 0x1AB */
    OpAllocTaskAndApplyExtendedSpawnFields1, /* 0x1AC */
    OpSetChannelBitField0x102, /* 0x1AD */
    OpAddToLevelTally, /* 0x1AE */
    OpSetChannelFloatField0x50Conditional, /* 0x1AF */
    OpSetActorExtraDataIntField0x74, /* 0x1B0 */
    OpSetGameContextByte0x2F0, /* 0x1B1 */
    OpForwardAxisAngleToSceneRotation, /* 0x1B2 */
    OpSetVecXYZ, /* 0x1B3 */
    OpSetSceneCameraLookAt, /* 0x1B4 */
    OpForwardActorPair, /* 0x1B5 */
    OpForwardActorVecAndFloatToField0x300Group, /* 0x1B6 */
    OpForwardAspectRatio, /* 0x1B7 */
    OpScaleActorField0x160IntoField0x164, /* 0x1B8 */
    OpForwardActorPoolValue, /* 0x1B9 */
    OpCopySceneSlotView, /* 0x1BA */
    OpForwardActorTwoScaledFloatsOneFloat1, /* 0x1BB */
    OpClearActorExtraDataFlagBit0x40000000, /* 0x1BC */
    OpSetActorExtraDataIntFieldWithSignFlag0xC0, /* 0x1BD */
    OpGetActorExtraDataField2, /* 0x1BE */
    OpGetActorExtraDataField, /* 0x1BF */
    OpApplyVec3AndFixedAxisToBaseFields1, /* 0x1C0 */
    OpSwapActorField0x17, /* 0x1C1 */
    OpForwardSpawnParams6, /* 0x1C2 */
    OpForwardSpawnParams7, /* 0x1C3 */
    OpAppendPositionHistory, /* 0x1C4 */
    ForwardVoidCallToFn800869F8, /* 0x1C5 */
    OpFindNthActorByTypeField0x16, /* 0x1C6 */
    OpSetLevelSlotStateByteAndFlag, /* 0x1C7 */
    OpCheckAndMarkSlotFlag, /* 0x1C8 */
    OpForwardTwoValuesResult2, /* 0x1C9 */
    OpAllocTaskAndApplySpawnTemplateInlineQuantized1, /* 0x1CA */
    OpSpawnTaskWithResolvedOffset, /* 0x1CB */
    OpForwardThreeValues1, /* 0x1CC */
    OpSetIndexedChannelFloatField0x4C, /* 0x1CD */
    OpSetActorExtraDataVec3AndAngleField0x1C, /* 0x1CE */
    OpSetCollisionTreeFlags, /* 0x1CF */
    OpClearCollisionTreeFlags, /* 0x1D0 */
    OpSetLevelSubState6, /* 0x1D1 */
    OpSetLevelSubState4, /* 0x1D2 */
    OpSpawnMarkerDecalSlot, /* 0x1D3 */
    OpForwardValueToDestField0x10_4, /* 0x1D4 */
    OpSetLevelDataFlagByte, /* 0x1D5 */
    OpGetGrowStateProgressComplete, /* 0x1D6 */
    Nop_8002E668, /* 0x1D7 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB2, /* 0x1D8 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2, /* 0x1D9 */
    OpSpawnSfxEmitterActor, /* 0x1DA */
    OpSpawnActorWithColor2, /* 0x1DB */
    OpForwardIntTwoFloats4, /* 0x1DC */
    OpSetActorSubStateVec2AndClearFlags, /* 0x1DD */
    OpScatterTreeTextureOffsets, /* 0x1DE */
    OpSetActorExtraDataNegatedXYAndWord0x10, /* 0x1DF */
    OpForwardActorExtraDataPtrEvent, /* 0x1E0 */
    OpForwardThreeLookupsOneFloatClampNegative1, /* 0x1E1 */
    OpForwardValueToDestField0x10_5, /* 0x1E2 */
    OpForwardTwoValues15, /* 0x1E3 */
    OpForwardParams3_1, /* 0x1E4 */
    OpIncrementActorCounterByte0x1D_1, /* 0x1E5 */
    OpDecrementActorCounterByte0x1D_1, /* 0x1E6 */
    OpIncrementActorCounterByte0x1D_2, /* 0x1E7 */
    OpDecrementActorCounterByte0x1D_2, /* 0x1E8 */
    OpForwardResolvedOffsetCall3, /* 0x1E9 */
    OpIncrementActorCounterByte0x1D_5, /* 0x1EA */
    OpDecrementActorCounterByte0x1D_5, /* 0x1EB */
    OpForwardResolvedOffsetCall4, /* 0x1EC */
    OpSpawnActorCode0FWithTextures, /* 0x1ED */
    OpApplyActorFlagAndSetExtraDataShortField0x1C, /* 0x1EE */
    OpForwardIndexToHelper, /* 0x1EF */
    OpToggleGameSystemFlag0x400, /* 0x1F0 */
    OpAllocTaskWithRateBlockAndSpawnTemplate, /* 0x1F1 */
    OpNop, /* 0x1F2 */
    OpForwardSpawnEffectParams, /* 0x1F3 */
    OpSetPositionVelocityRotateCallbackField, /* 0x1F4 */
    OpForwardIntFloatPair1, /* 0x1F5 */
    ForwardVoidCallToFn8005ADB8, /* 0x1F6 */
    OpForwardTableLookupScaledFloat8, /* 0x1F7 */
    OpForwardTableLookupScaledFloat7, /* 0x1F8 */
    OpInitActorExtraDataDefaults, /* 0x1F9 */
    OpSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50, /* 0x1FA */
    OpSetScenePositionFromRotatedOffset, /* 0x1FB */
    OpForwardTableLookupThreeVectors, /* 0x1FC */
    OpForwardParams3_2, /* 0x1FD */
    RequestPicwickTransition, /* 0x1FE */
    OpQueueActorSpawnB, /* 0x1FF */
    OpSetActorExtraDataField0x1CPacked, /* 0x200 */
    ForwardVoidCallToFn80060EFC, /* 0x201 */
    OpForwardTableLookupScaledFloat4, /* 0x202 */
    OpForwardTableLookupScaledFloat3, /* 0x203 */
    OpForwardTableLookupScaledFloat2, /* 0x204 */
    OpForwardTableLookupScaledFloat1, /* 0x205 */
    OpForwardTwoLookupsWithResult2, /* 0x206 */
    OpForwardLevelTransitionFields0x94, /* 0x207 */
    OpForwardSpawnEffectParams2, /* 0x208 */
    OpForwardIntTwoFloats1, /* 0x209 */
    OpSetActorSubStateAnglesAt0x58, /* 0x20A */
    OpLinkAlphaFollower, /* 0x20B */
    OpSetSlotByteField0x70, /* 0x20C */
    OpForwardParams3_3, /* 0x20D */
    OpUpdateLevelTallySoundAndCounter, /* 0x20E */
    OpSetVec3State0xCC, /* 0x20F */
    OpSetSubFieldsAndClampGap, /* 0x210 */
    OpForwardIntEvent4, /* 0x211 */
    OpSetGameContextByte0x38D, /* 0x212 */
    RequestShopTransition, /* 0x213 */
    OpAppendMotionTrailActor, /* 0x214 */
    OpInitOrbitRing, /* 0x215 */
    OpSetFiveFloatGlobalFields, /* 0x216 */
    OpForwardOneLookupWithResult1, /* 0x217 */
    OpForwardTwoValues18, /* 0x218 */
    OpForwardValueToDestField0x10_6, /* 0x219 */
    OpForwardTwoValues19, /* 0x21A */
    OpForwardValueToDestField0x10_7, /* 0x21B */
    OpResetConfigStateByte, /* 0x21C */
    OpForwardValueToDestField0x10_8, /* 0x21D */
    OpSetConfigStateWord, /* 0x21E */
    RequestSoundTestTransition, /* 0x21F */
    OpSetGadgetPointTier, /* 0x220 */
    OpForwardSetExtraDataFlagBits0x1F, /* 0x221 */
    OpForwardFloatTwoValues2, /* 0x222 */
    OpForwardTableLookupScaledFloat6, /* 0x223 */
    OpForwardTableLookupScaledFloat5, /* 0x224 */
    Thunk_8002AD0C, /* 0x225 */
    OpForwardFloatTwoValues1, /* 0x226 */
    OpSetSharedFloatField0x4, /* 0x227 */
    OpSetSharedFloatField0x8, /* 0x228 */
    OpForwardIntEvent2, /* 0x229 */
    OpSetSharedBlobFieldTriple, /* 0x22A */
    OpForwardActorInitValue9, /* 0x22B */
    OpForwardTwoValues22, /* 0x22C */
    OpResetConfigStateByte2, /* 0x22D */
    OpForwardValueToDestField0x10_9, /* 0x22E */
    OpSpawnCharacterActor, /* 0x22F */
    OpRecordLevelTransitionValueSlot, /* 0x230 */
    OpForwardValueToDestField0x10_11, /* 0x231 */
    OpForwardTwoLookupsWithOffsetAndResult1, /* 0x232 */
    OpForwardIntVec3Float2, /* 0x233 */
    OpForwardIntVec3Float1, /* 0x234 */
    OpForwardActorExtraDataFloatField0x68, /* 0x235 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB1, /* 0x236 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1, /* 0x237 */
    OpForwardSoundParams2, /* 0x238 */
    OpSpawnActorExtended2, /* 0x239 */
    OpForwardSoundParams3, /* 0x23A */
    OpSpawnActorWithColor1, /* 0x23B */
    OpForwardSoundParams4, /* 0x23C */
    OpSpawnActorExtended1, /* 0x23D */
    RotateAndNormalizeBaseVectorsAndSetFlag1, /* 0x23E */
    OpNop, /* 0x23F */
    OpStoreIndexedRingEntryAndField, /* 0x240 */
    RequestGashaponTransition, /* 0x241 */
    OpForwardActorSoundEventFromSlot, /* 0x242 */
    OpForwardTwoValuesSwitch1, /* 0x243 */
    ForwardVoidCallToResetSpawnParamRecordCluster, /* 0x244 */
    OpForwardLookupToSetCurrentActorContext, /* 0x245 */
    OpDispatchActorExtraDataField0x1C, /* 0x246 */
    OpForwardSlotGroundPosition, /* 0x247 */
    OpNop, /* 0x248 */
    OpDispatchOneArgByFlag1, /* 0x249 */
    AlsoForwardToSetDebugFlagByte0x4, /* 0x24A */
    OpForwardFourLookupsWithResult1, /* 0x24B */
    OpAdvanceStateByteAndStorePayload0x150, /* 0x24C */
    OpForwardArraySlotField0x94, /* 0x24D */
    OpIncrementSoundCategoryCounter, /* 0x24E */
    OpForwardSixLookups1, /* 0x24F */
    ForwardVoidCallToResetTimedEventLog, /* 0x250 */
    OpForwardTwoLookupsScaledFloat1, /* 0x251 */
    OpForwardTwoLookupsScaledFloat2, /* 0x252 */
    OpForwardTwoValuesAndArrayPtr, /* 0x253 */
    OpForwardTwoLookupsScaledFloatWithResult1, /* 0x254 */
    OpForwardFourValues2, /* 0x255 */
    OpForwardVec3AndTwoValues1, /* 0x256 */
    OpRequestCourseSelectTransitionOut, /* 0x257 */
    RequestScorecardTransition, /* 0x258 */
    OpRequestScorecardTransition, /* 0x259 */
    OpClearWeightedRollTables, /* 0x25A */
    OpAddWeightedRollOutcome, /* 0x25B */
    ForwardToNop8007D640, /* 0x25C */
    OpRollWeightedTable, /* 0x25D */
    OpForwardValueToDestField0x10_13, /* 0x25E */
    OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter, /* 0x25F */
    ForwardToFn8007D358, /* 0x260 */
    OpForwardTableLookupByCode, /* 0x261 */
    OpLookupAndStoreFieldPair, /* 0x262 */
    OpSetActorExtraDataByteField0x25, /* 0x263 */
    OpForwardParams3_4, /* 0x264 */
    OpInitTurningActor, /* 0x265 */
    OpResetTurningActor, /* 0x266 */
    OpStartTurningActor, /* 0x267 */
    OpForwardValueToDestField0x10_14, /* 0x268 */
    OpForwardParams3_5, /* 0x269 */
    OpNop, /* 0x26A */
    OpForwardSceneFieldValueAndVec3_1, /* 0x26B */
    OpGetSceneElementField0x70Component, /* 0x26C */
    OpPlayWorldHubMovie, /* 0x26D */
    OpForwardValueFloatAndTwoValues1, /* 0x26E */
    OpForwardParams3_6, /* 0x26F */
    OpForwardValueAndFloat1, /* 0x270 */
    RequestVsSetupTransition, /* 0x271 */
    OpForwardCurrentPlayerIndex, /* 0x272 */
    OpGetActorExtraDataFloatField0x2C, /* 0x273 */
    OpForwardConfigureRenderSlot, /* 0x274 */
    OpForwardVec3AndOneFloat1, /* 0x275 */
    OpForwardVec3AndFourFloats1, /* 0x276 */
    OpSetActorExtraDataIntField0x28, /* 0x277 */
    OpAppendS32RingBufferEntry, /* 0x278 */
    OpAppendActorExtraDataIntArray0x22C, /* 0x279 */
    OpForwardSpawnParams, /* 0x27A */
    OpInitActorVec6AndAngleFields, /* 0x27B */
    OpSetLevelDataField0x85F8, /* 0x27C */
    OpSetSceneSlotAndMaskField0x10, /* 0x27D */
    OpLoadPickedActors, /* 0x27E */
    OpForwardIntEvent6, /* 0x27F */
    OpPlaceActorsAtRandomCandidates, /* 0x280 */
    OpForwardValueToDestField0x10_15, /* 0x281 */
    OpGetSlotByteField0x84, /* 0x282 */
    OpSetActorExtraDataByteField0x23AndSubState, /* 0x283 */
    OpForwardActorInitValue31, /* 0x284 */
    OpConfigureRenderSlotFromCtx, /* 0x285 */
    OpForwardActorExtraDataFloatField0x78, /* 0x286 */
    OpForwardSoundParams5, /* 0x287 */
    OpSetActorExtraDataByteFlag0x10, /* 0x288 */
    OpForwardActorInitValue35, /* 0x289 */
    OpInitActorSubStateType3, /* 0x28A */
    OpForwardSoundParams6, /* 0x28B */
    OpSetActorExtraDataShortField0x1C, /* 0x28C */
    OpForwardFourValues3, /* 0x28D */
    OpForwardTwoValues32, /* 0x28E */
    OpInitUvRotateMotion, /* 0x28F */
    OpSetTaskAngleField0x78AndCallbackField0x14, /* 0x290 */
    OpApplyAxisAngleRotationToTaskSlots, /* 0x291 */
    OpForwardPtrFloat1, /* 0x292 */
    OpSetActorExtraDataBitFlag0x1F, /* 0x293 */
    OpResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete, /* 0x294 */
    OpSetActorSubStateAnglesAt0x6C, /* 0x295 */
    OpInstallEasedValueInterpolator, /* 0x296 */
    OpQueueActorSpawnA, /* 0x297 */
    OpSetActorExtraDataByteField0x27, /* 0x298 */
    OpForwardTwoValuesAndThreeFloats1, /* 0x299 */
    OpStartSceneViewDuel, /* 0x29A */
    OpForwardExtraDataFloatField0x2C, /* 0x29B */
    OpForwardTwoVec3sAndTwoValues1, /* 0x29C */
    OpForwardValueToDestField0x10_16, /* 0x29D */
    OpForwardValueAndShowMessage, /* 0x29E */
    OpForwardValueToDestField0x10_17, /* 0x29F */
    OpShiftAndStoreHistoryByte, /* 0x2A0 */
    OpForwardLevelTransitionFlagBits0x96, /* 0x2A1 */
    OpSetActorResultFromGameStateThunk, /* 0x2A2 */
    OpForwardSpawnParams8, /* 0x2A3 */
    OpForwardValueToDestField0x10_18, /* 0x2A4 */
    OpReadTableField, /* 0x2A5 */
    OpForwardConditionalExtraDataField0x78, /* 0x2A6 */
    OpSetActorExtraDataFlagBit0x40000000, /* 0x2A7 */
    OpStartSceneView, /* 0x2A8 */
    OpForwardGlobalThreeValues1, /* 0x2A9 */
    OpNop, /* 0x2AA */
    OpUnlockBottleCapAndAdvanceMilestone, /* 0x2AB */
    OpClearBottleCapUnlocked, /* 0x2AC */
    OpTestBottleCapUnlocked, /* 0x2AD */
    OpOrSoundEngineField, /* 0x2AE */
    OpGetIndirectU16ArrayField0x94, /* 0x2AF */
    OpSetMessageTexCacheSlotField0x8, /* 0x2B0 */
    OpSetProjectileVelocity, /* 0x2B1 */
    OpSetActorSubStateAnglesAt0x44, /* 0x2B2 */
    OpNop, /* 0x2B3 */
    OpForwardValueToDestField0x10_19, /* 0x2B4 */
    OpForwardFourValues1, /* 0x2B5 */
    OpForwardActorInitValueWithResolvedOffsetAlt, /* 0x2B6 */
    OpForwardActorInitValueWithResolvedOffset, /* 0x2B7 */
    OpInitSecondGrowState, /* 0x2B8 */
    OpSetSceneRotationFromEulerAngles, /* 0x2B9 */
    OpOrActorExtraDataFlagBits, /* 0x2BA */
    OpAndcActorExtraDataFlagBits, /* 0x2BB */
    OpSetGlobalStateFlagByte, /* 0x2BC */
    OpForwardConditionalCall3, /* 0x2BD */
    OpTrySpendClampedCounterField0x13D8, /* 0x2BE */
    OpForwardActorInitValue, /* 0x2BF */
    RequestBottleCapTransition, /* 0x2C0 */
    OpOrChainElementFieldAlt, /* 0x2C1 */
    OpOrChainElementField, /* 0x2C2 */
    OpForwardFlagsToChain, /* 0x2C3 */
    OpAccumulateVec3Field0x38, /* 0x2C4 */
    OpCheckMusicEnabled, /* 0x2C5 */
    OpInitTargetLockState, /* 0x2C6 */
    OpSetUnlockRecordFlag1, /* 0x2C7 */
    OpSetUnlockRecordFlag3, /* 0x2C8 */
    OpAdvanceSoundEngineByteCountersAndNotify, /* 0x2C9 */
    OpForwardStartNewGameSetupWithSeed, /* 0x2CA */
    OpStartChampionOrStrokePlayPreset, /* 0x2CB */
    OpForwardStartNewGameSetup, /* 0x2CC */
    OpForwardUnlockByte0x156, /* 0x2CD */
    OpForwardActorInitValue5, /* 0x2CE */
    OpForwardValueToDestField0x10_21, /* 0x2CF */
    OpForwardValueToDestField0x10_20, /* 0x2D0 */
    OpStoreEventStateByte, /* 0x2D1 */
    OpForwardActorInitValue10, /* 0x2D2 */
    OpResetCounterByte0x141, /* 0x2D3 */
    OpIncrementCounterByte0x141, /* 0x2D4 */
    OpForwardCounterByte0x141, /* 0x2D5 */
    ForwardArraySlotField0x9C, /* 0x2D6 */
    OpForwardVec3, /* 0x2D7 */
    OpDispatchLevelDataField, /* 0x2D8 */
    OpForwardLevelDataParams1, /* 0x2D9 */
    OpForwardLevelDataParams2, /* 0x2DA */
    OpForwardLevelDataParams3, /* 0x2DB */
    OpForwardVec3FromLevelData, /* 0x2DC */
    OpSetLevelTransitionByte, /* 0x2DD */
    OpForwardActorField0x16, /* 0x2DE */
    OpForwardActorField0x17, /* 0x2DF */
    OpForwardActorInitValue4, /* 0x2E0 */
    OpForwardAmbientSoundChannelIfEnabled, /* 0x2E1 */
    OpSelectLevelTransitionCandidates, /* 0x2E2 */
    OpReadSoundEngineField, /* 0x2E3 */
    OpCheckSoundEngineKeyCache, /* 0x2E4 */
    OpSetSkyDomePosition, /* 0x2E5 */
    OpSetActorSubStateAnglesAt0x80, /* 0x2E6 */
    OpSetAmbientSoundChannelVolume, /* 0x2E7 */
    OpApplyUnlockMask, /* 0x2E8 */
    SetResultToUnlockMask, /* 0x2E9 */
    OpSetSelectScreenPhase1, /* 0x2EA */
    OpForwardActorInitValue7, /* 0x2EB */
    OpIsSelectScreenPhase9, /* 0x2EC */
    OpSetLevelDataFloatField0x8600, /* 0x2ED */
    OpForwardTwoValues35, /* 0x2EE */
    OpGetSelectScreenPhase, /* 0x2EF */
    OpRequestEndingTransition, /* 0x2F0 */
    SetResultToGameStateIndex, /* 0x2F1 */
    OpForwardEndingStateByte, /* 0x2F2 */
    SetResultToPrevGameStateIndex, /* 0x2F3 */
    OpForwardThreeValues, /* 0x2F4 */
    OpSpawnActorFromDirectionVector, /* 0x2F5 */
    OpForwardTwoValues36, /* 0x2F6 */
    OpForwardExtraDataStateByte0x7A, /* 0x2F7 */
    OpForwardTwoValues37, /* 0x2F8 */
    OpForwardValueAndShowLocalizedMessage, /* 0x2F9 */
    OpPlayUISoundAndShowLocalizedMessage, /* 0x2FA */
    SetResultToCurrentLanguage, /* 0x2FB */
};
