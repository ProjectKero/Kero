/* Real definition of g_actorEventOpcodeTable[508] - the actor-event
 * bytecode dispatcher's real 508-entry "code >= 0x100" handler table (see
 * include/game/ActorEventRecord.h for the full dispatcher mechanism this
 * table drives, and game/UpdateActorEventRecords.c for the dispatch call
 * site: g_actorEventOpcodeTable[code-0x100](record,
 * &record->argSlots[argSlotIndex])). Confirmed real address .data:0x80166C58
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
#include "game/OpForwardActorManagerFieldValueAndVec3_1.h"
#include "game/OpForwardIndirectFieldTwoValuesAndFloat1.h"
#include "game/OpForwardIntFloatPair1.h"
#include "game/OpForwardResolvedOffsetToHelper0x10.h"
#include "game/OpForwardTableIndexedPointerAndTwoValues1.h"
#include "game/OpForwardTableLookupWithResult1.h"
#include "game/OpForwardThreeValuesAndResolvedOffset1.h"
#include "game/OpForwardTwoValuesOffsetAndVec3WithResult1.h"
#include "game/OpGetGrowStateProgressComplete.h"
#include "game/OpInitOwnerHandleAndForwardResolvedOffset.h"
#include "game/OpInitSecondGrowState.h"
#include "game/MaybeRotateAndNormalizeBaseVectorsAndSetFlag1.h"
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
#include "game/OpBuildQuantizedColorEntry.h"
#include "game/OpClearActorExtraDataFlagBit0x40000000.h"
#include "game/OpClearBottleCapUnlocked.h"
#include "game/OpConfigurePadRepeatOrClear.h"
#include "game/OpCopyActorManagerLookupFieldsToExtraData.h"
#include "game/OpCopyArgsAndInvokeHandler.h"
#include "game/OpDispatchActorExtraDataField0x1C.h"
#include "game/OpForwardActorExtraDataFloatField0x68.h"
#include "game/OpForwardActorExtraDataFloatField0x78.h"
#include "game/OpForwardActorField0x17AndExtraDataShortField0x56.h"
#include "game/OpForwardActorPair.h"
#include "game/OpForwardActorPairWithBuiltVec3.h"
#include "game/OpForwardActorSixFloatArray1.h"
#include "game/OpForwardActorTwoScaledFloatsOneFloat1.h"
#include "game/OpForwardActorVecAndFloatToField0x300Group.h"
#include "game/OpForwardFiveFloatsWithScaledPair1.h"
#include "game/OpForwardFiveLookupsTwoFloats1.h"
#include "game/OpForwardFlagsToChain.h"
#include "game/OpForwardFourIntsAndSevenShortFields1.h"
#include "game/OpForwardFourLookupsWithResult1.h"
#include "game/OpForwardFourValues3.h"
#include "game/OpForwardIntShortFieldFloatAndInt1.h"
#include "game/OpForwardIntVec3Float1.h"
#include "game/OpForwardIntVec3Float2.h"
#include "game/OpForwardIntVec3Float3.h"
#include "game/OpForwardIntVec3Float4.h"
#include "game/OpForwardLookupPairResultToActorExtraDataVec3Field0x54.h"
#include "game/OpForwardLookupToSetCurrentActorContext.h"
#include "game/OpForwardOneLookupWithResult1.h"
#include "game/OpForwardPoolFieldValueAndThreeFloats1.h"
#include "game/OpForwardPtrFloat1.h"
#include "game/OpForwardRenderSlotAndTwoFloats1.h"
#include "game/OpForwardRenderSlotAndTwoValues1.h"
#include "game/OpForwardSeventeenTableLookups1.h"
#include "game/OpForwardSixLookups1.h"
#include "game/OpForwardThreeLookupsOneFloatClampNegative1.h"
#include "game/OpForwardThreeLookupsOneFloatClampNegative2.h"
#include "game/OpForwardThreeValues.h"
#include "game/OpForwardThreeValuesTwoFloats1.h"
#include "game/OpForwardTwoLookupsScaledFloat1.h"
#include "game/OpForwardTwoLookupsScaledFloat2.h"
#include "game/OpForwardTwoLookupsScaledFloatWithResult1.h"
#include "game/OpForwardTwoLookupsWithOffsetAndResult1.h"
#include "game/OpForwardTwoLookupsWithResult1.h"
#include "game/OpForwardTwoLookupsWithResult2.h"
#include "game/OpForwardTwoValuesAndThreeFloats1.h"
#include "game/OpForwardTwoValuesFiveFloatsAndValue1.h"
#include "game/OpForwardTwoValuesSwitch1.h"
#include "game/OpForwardTwoVec3sAndTwoValues1.h"
#include "game/OpForwardValueAndFloat1.h"
#include "game/OpForwardValueAndRouteLanguageIndexedSoundSource.h"
#include "game/OpForwardValueAndRouteResolvedSoundSource.h"
#include "game/OpForwardValueFloatAndTwoValues1.h"
#include "game/OpForwardVec3.h"
#include "game/OpForwardVec3AndFourFloats1.h"
#include "game/OpForwardVec3AndOneFloat1.h"
#include "game/OpForwardVec3AndOneValue1.h"
#include "game/OpForwardVec3AndTwoValues1.h"
#include "game/OpForwardVec3FromLevelData.h"
#include "game/OpGetActorManagerElementField0x70Component.h"
#include "game/OpGetMappedHeldButtonValue.h"
#include "game/OpGetMappedPressedButtonValue.h"
#include "game/OpGetRenderSlotHandle.h"
#include "game/OpGetResolvedOffsetArrayElementPlusOne.h"
#include "game/OpIncrementSoundCategoryCounter.h"
#include "game/OpOrActorExtraDataFlagBits.h"
#include "game/OpOrChainElementField.h"
#include "game/OpOrChainElementFieldAlt.h"
#include "game/OpOrSoundEngineField.h"
#include "game/OpPlayUISoundAndRouteLanguageIndexedSoundSource.h"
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
#include "game/OpSetActorFieldBitsAndRegisterRenderSlotHandle.h"
#include "game/OpSetActorManagerPositionFromRotatedOffset.h"
#include "game/OpSetActorManagerRotationFromEulerAngles.h"
#include "game/OpSetActorManagerSlotAndMaskField0x10.h"
#include "game/OpSetActorManagerVec3Field.h"
#include "game/OpSetInnerRecordCallbacksAndClearField0x8.h"
#include "game/OpSetLevelTransitionByte.h"
#include "game/OpSetMessageTexCacheSlotField0x8.h"
#include "game/OpSetTaskAngleField0x78AndCallbackField0x14.h"
#include "game/OpSetTrailBufferPairKindsAndMode.h"
#include "game/OpSpawnActorFromDirectionVector.h"
#include "game/OpStoreQuantizedColorByFlag.h"
#include "game/OpTestBitFlagInRecordArray1.h"
#include "game/OpTestBottleCapUnlocked.h"
#include "game/OpTransformActorExtraDataVec3Pair.h"
#include "game/OpTrySpendClampedCounterField0x13D8.h"
#include "game/ForwardVoidCallToRecordPlayerTurn.h"
#include "game/ForwardOwnerPtrToFn80134AE8.h"
#include "game/ForwardVoidCallToFn800869F8.h"
#include "game/ForwardVoidCallToResetTimedEventLog.h"
#include "game/ForwardVoidCallToResetSpawnParamRecordCluster.h"
#include "game/ForwardVoidCallToFn80060EFC.h"
#include "game/ForwardVoidCallToFn8005ADB8.h"
#include "game/OpSetScreenFadeOverlayRects.h"
#include "game/Nop_8013615C.h"
#include "game/OpDispatchLevelDataField.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/ForwardArraySlotField0x9C.h"
#include "game/MaybeClearChannelBitField0x18.h"
#include "game/MaybeClearChannelFlagAndResetFloat0x48.h"
#include "game/MaybeForwardTableLookupScaledFloat2.h"
#include "game/MaybeForwardTableLookupScaledFloat3.h"
#include "game/MaybeForwardTableLookupScaledFloat4.h"
#include "game/MaybeForwardTableLookupScaledFloat5.h"
#include "game/MaybeForwardTableLookupScaledFloat6.h"
#include "game/MaybeForwardTableLookupScaledFloat7.h"
#include "game/MaybeForwardTableLookupScaledFloat8.h"
#include "game/MaybeForwardTableLookupScaledFloat9.h"
#include "game/MaybeSetChannelBitField0x18.h"
#include "game/MaybeSetSlotScaleFromIndex.h"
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
#include "game/OpForwardActorInitValue11.h"
#include "game/OpForwardActorInitValue12.h"
#include "game/OpForwardActorInitValue13.h"
#include "game/OpForwardActorInitValue14.h"
#include "game/OpForwardActorInitValue15.h"
#include "game/OpForwardActorInitValue16.h"
#include "game/OpForwardActorInitValue17.h"
#include "game/OpForwardActorInitValue18.h"
#include "game/OpForwardActorInitValue19.h"
#include "game/OpForwardActorInitValue2.h"
#include "game/OpForwardActorInitValue20.h"
#include "game/OpForwardActorInitValue21.h"
#include "game/OpForwardActorInitValue22.h"
#include "game/OpForwardActorInitValue23.h"
#include "game/OpForwardActorInitValue24.h"
#include "game/OpForwardActorInitValue25.h"
#include "game/OpForwardActorInitValue26.h"
#include "game/OpForwardActorInitValue27.h"
#include "game/OpForwardActorInitValue28.h"
#include "game/OpForwardActorInitValue29.h"
#include "game/OpForwardActorInitValue3.h"
#include "game/OpForwardActorInitValue30.h"
#include "game/OpForwardActorInitValue31.h"
#include "game/OpForwardActorInitValue32.h"
#include "game/OpForwardActorInitValue33.h"
#include "game/OpForwardActorInitValue34.h"
#include "game/OpForwardActorInitValue35.h"
#include "game/OpForwardActorInitValue36.h"
#include "game/OpForwardActorInitValue37.h"
#include "game/OpForwardActorInitValue38.h"
#include "game/OpForwardActorInitValue4.h"
#include "game/OpForwardActorInitValue5.h"
#include "game/OpForwardActorInitValue6.h"
#include "game/OpForwardActorInitValue7.h"
#include "game/OpForwardActorInitValue8.h"
#include "game/OpForwardActorInitValue9.h"
#include "game/OpForwardActorInitValueWithResolvedOffset.h"
#include "game/OpForwardActorInitValueWithResolvedOffsetAlt.h"
#include "game/OpForwardActorPoolValue.h"
#include "game/OpForwardActorSoundEventFromSlot.h"
#include "game/OpForwardAllocActor.h"
#include "game/OpForwardAmbientSoundChannelIfEnabled.h"
#include "game/OpForwardArraySlotField0x94.h"
#include "game/OpForwardAspectRatio.h"
#include "game/OpForwardAxisAngleToActorManagerRotation.h"
#include "game/OpForwardClearActorFlag0xC0Field0x16.h"
#include "game/OpForwardConditionalCall1.h"
#include "game/OpForwardConditionalCall2.h"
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
#include "game/OpForwardFloatEvent1.h"
#include "game/OpForwardFloatEvent2.h"
#include "game/OpForwardFloatMul.h"
#include "game/OpForwardFloatResult1.h"
#include "game/OpForwardFloatSub.h"
#include "game/OpForwardFloatToIntCast.h"
#include "game/OpForwardFloatTwoValues1.h"
#include "game/OpForwardFloatTwoValues2.h"
#include "game/OpForwardFourValues1.h"
#include "game/OpForwardFourValues2.h"
#include "game/OpForwardGlobalThreeValues1.h"
#include "game/OpForwardGlobalThreeValues2.h"
#include "game/OpForwardGlobalTwoValues1.h"
#include "game/OpForwardIndexToHelper.h"
#include "game/OpForwardIntAdd.h"
#include "game/OpForwardIntDiv.h"
#include "game/OpForwardIntEvent1.h"
#include "game/OpForwardIntEvent2.h"
#include "game/OpForwardIntEvent3.h"
#include "game/OpForwardIntEvent4.h"
#include "game/OpForwardIntEvent5.h"
#include "game/OpForwardIntEvent6.h"
#include "game/OpForwardIntFloatWithZeros1.h"
#include "game/OpForwardIntIntFloatInt1.h"
#include "game/OpForwardIntMul.h"
#include "game/OpForwardIntSub.h"
#include "game/OpForwardIntThreeFloats1.h"
#include "game/OpForwardIntThreeFloats2.h"
#include "game/OpForwardIntThreeFloats3.h"
#include "game/OpForwardIntThreeFloats4.h"
#include "game/OpForwardIntTwoFloats1.h"
#include "game/OpForwardIntTwoFloats2.h"
#include "game/OpForwardIntTwoFloats3.h"
#include "game/OpForwardIntTwoFloats4.h"
#include "game/OpForwardLevelDataParams1.h"
#include "game/OpForwardLevelDataParams2.h"
#include "game/OpForwardLevelDataParams3.h"
#include "game/OpForwardLevelTransitionFields0x94.h"
#include "game/OpForwardLevelTransitionFlagBits0x96.h"
#include "game/OpForwardMessageChannelByte.h"
#include "game/OpForwardMessageChannelIsNine.h"
#include "game/OpForwardOneValue1.h"
#include "game/OpForwardOneValue2.h"
#include "game/OpForwardOwnerFieldConditionalCall1.h"
#include "game/OpForwardParams3_1.h"
#include "game/OpForwardParams3_2.h"
#include "game/OpForwardParams3_3.h"
#include "game/OpForwardParams3_4.h"
#include "game/OpForwardParams3_5.h"
#include "game/OpForwardParams3_6.h"
#include "game/OpForwardPoolFieldToArrayCopy.h"
#include "game/OpForwardPoolFieldToReleaseNode.h"
#include "game/OpForwardPoolFieldToReleaseNodeChain.h"
#include "game/OpForwardPtrIntFloat1.h"
#include "game/OpForwardPtrThreeFloats1.h"
#include "game/OpForwardPtrTwoValues1.h"
#include "game/OpForwardRenderSlotMotionFromSlot.h"
#include "game/OpForwardResolvedOffsetCall1.h"
#include "game/OpForwardResolvedOffsetCall2.h"
#include "game/OpForwardResolvedOffsetCall3.h"
#include "game/OpForwardResolvedOffsetCall4.h"
#include "game/OpForwardResolvedOffsetCall5.h"
#include "game/OpForwardScaledAngleParams1.h"
#include "game/OpForwardSetActorFlag0x40Field0x16.h"
#include "game/OpForwardSetExtraDataFlagBits0x1F.h"
#include "game/OpForwardSlotGroundPosition.h"
#include "game/OpForwardSoundParams1.h"
#include "game/OpForwardSoundParams2.h"
#include "game/OpForwardSoundParams3.h"
#include "game/OpForwardSoundParams4.h"
#include "game/OpForwardSoundParams5.h"
#include "game/OpForwardSoundParams6.h"
#include "game/OpForwardSoundParams7.h"
#include "game/OpForwardSpawnActorFromPool.h"
#include "game/OpForwardSpawnEffectParams.h"
#include "game/OpForwardSpawnEffectParams2.h"
#include "game/OpForwardSpawnParams.h"
#include "game/OpForwardSpawnParams1.h"
#include "game/OpForwardSpawnParams2.h"
#include "game/OpForwardSpawnParams3.h"
#include "game/OpForwardSpawnParams4.h"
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
#include "game/OpForwardThreeFloats1.h"
#include "game/OpForwardThreeValues1.h"
#include "game/OpForwardThreeValues2.h"
#include "game/OpForwardThreeValuesOneFloat1.h"
#include "game/OpForwardThreeValuesResult1.h"
#include "game/OpForwardThreeValuesWithSelf.h"
#include "game/OpForwardTwoValues1.h"
#include "game/OpForwardTwoValues10.h"
#include "game/OpForwardTwoValues11.h"
#include "game/OpForwardTwoValues12.h"
#include "game/OpForwardTwoValues13.h"
#include "game/OpForwardTwoValues14.h"
#include "game/OpForwardTwoValues15.h"
#include "game/OpForwardTwoValues16.h"
#include "game/OpForwardTwoValues17.h"
#include "game/OpForwardTwoValues18.h"
#include "game/OpForwardTwoValues19.h"
#include "game/OpForwardTwoValues2.h"
#include "game/OpForwardTwoValues20.h"
#include "game/OpForwardTwoValues21.h"
#include "game/OpForwardTwoValues22.h"
#include "game/OpForwardTwoValues23.h"
#include "game/OpForwardTwoValues24.h"
#include "game/OpForwardTwoValues25.h"
#include "game/OpForwardTwoValues26.h"
#include "game/OpForwardTwoValues27.h"
#include "game/OpForwardTwoValues28.h"
#include "game/OpForwardTwoValues29.h"
#include "game/OpForwardTwoValues3.h"
#include "game/OpForwardTwoValues30.h"
#include "game/OpForwardTwoValues31.h"
#include "game/OpForwardTwoValues32.h"
#include "game/OpForwardTwoValues33.h"
#include "game/OpForwardTwoValues34.h"
#include "game/OpForwardTwoValues35.h"
#include "game/OpForwardTwoValues36.h"
#include "game/OpForwardTwoValues37.h"
#include "game/OpForwardTwoValues4.h"
#include "game/OpForwardTwoValues5.h"
#include "game/OpForwardTwoValues6.h"
#include "game/OpForwardTwoValues7.h"
#include "game/OpForwardTwoValues8.h"
#include "game/OpForwardTwoValues9.h"
#include "game/OpForwardTwoValuesAndArrayPtr.h"
#include "game/OpForwardTwoValuesResult1.h"
#include "game/OpForwardTwoValuesResult2.h"
#include "game/OpForwardUnlockByte0x156.h"
#include "game/OpForwardValueToDestField0x10_1.h"
#include "game/OpForwardValueToDestField0x10_10.h"
#include "game/OpForwardValueToDestField0x10_11.h"
#include "game/OpForwardValueToDestField0x10_12.h"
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
#include "game/OpForwardZeroTwoValues1.h"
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
#include "game/OpShiftMessageChannelHistory.h"
#include "game/OpSpawnActorFromList.h"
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
#include "game/AlsoForwardToMaybeSetDebugFlagByte0x4.h"
#include "game/Thunk_8002AD0C.h"
#include "game/ForwardVoidCallToFn800CD028.h"
#include "game/ForwardToFn8007D358.h"
#include "game/ForwardToNop8007D640.h"
#include "game/ForwardToFn8007D69C.h"


void (*g_actorEventOpcodeTable[508])(ActorEventRecord *record, void *stack) = {
    OpInitOwnerHandleAndForwardResolvedOffset, /* 0 */
    SetResultToSmallRandom, /* 1 */
    OpTestBitFlagInRecordArray1, /* 2 */
    OpSetBitFlagInRecordArray1, /* 3 */
    Nop_8013521C, /* 4 */
    Nop_80135218, /* 5 */
    OpClearBitFlagInRecordArray1, /* 6 */
    OpSetActorFlagsAndField0x18, /* 7 */
    OpSetScreenFadeOverlayRects, /* 8 */
    ForwardOwnerPtrToFn80134AE8, /* 9 */
    OpForwardOwnerFieldConditionalCall1, /* 10 */
    OpForwardSetActorFlag0x40Field0x16, /* 11 */
    OpForwardClearActorFlag0xC0Field0x16, /* 12 */
    OpGetMappedPressedButtonValue, /* 13 */
    OpGetMappedHeldButtonValue, /* 14 */
    OpForwardThreeValuesWithSelf, /* 15 */
    OpCheckOwnerArrayElementFieldZero, /* 16 */
    OpGetRenderSlotHandle, /* 17 */
    OpCopyIndirectFieldOrZero1, /* 18 */
    OpSetBitFlagOnIndirectPtr1, /* 19 */
    OpClearBitFlagOnIndirectPtr1, /* 20 */
    OpSetVec3FieldViaIndirectPtr0x38, /* 21 */
    SetIndirectFloatField0x38, /* 22 */
    SetIndirectFloatField0x3C, /* 23 */
    SetIndirectFloatField0x40, /* 24 */
    OpForwardAllocActor, /* 25 */
    OpForwardPoolFieldToReleaseNode, /* 26 */
    OpSetActorFieldBitsAndRegisterRenderSlotHandle, /* 27 */
    OpForwardActorField0x1ABits, /* 28 */
    OpSetActorSubStateByte0x4, /* 29 */
    OpSetInnerRecordCallbacksAndClearField0x8, /* 30 */
    OpSetActorSubStateWord0x0, /* 31 */
    OpSetActorExtraDataScaledPositionFields0x10, /* 32 */
    OpRelinkActorPoolNode, /* 33 */
    OpInitActorExtraDataPositionFields, /* 34 */
    OpRotateAndSetActorExtraDataOrientationFields, /* 35 */
    OpSetActorExtraDataOrientationVectorFields, /* 36 */
    OpSetActorExtraDataShortTriple0x10, /* 37 */
    OpForwardExtraDataField0x0, /* 38 */
    OpSetActorExtraDataVec3Field0x18, /* 39 */
    OpSetActorSubStateByte0x5, /* 40 */
    OpForwardExtraDataSetFlags0x6, /* 41 */
    OpForwardExtraDataClearFlags0x6, /* 42 */
    OpSetActorExtraDataFourFloatField0x10, /* 43 */
    OpSetActorExtraDataFourFloatField0x20, /* 44 */
    OpTransformActorExtraDataVec3Pair, /* 45 */
    OpSetActorMessageTexCacheSlot, /* 46 */
    OpSpawnActorFromList, /* 47 */
    OpSetActorExtraDataFloatField0xC, /* 48 */
    OpSetActorExtraDataRotationMatrix3x3Fields, /* 49 */
    OpCopyActorManagerLookupFieldsToExtraData, /* 50 */
    OpForwardExtraDataField0x6Bit, /* 51 */
    OpForwardResolvedOffsetToHelper0x10, /* 52 */
    OpForwardPtrTwoValues1, /* 53 */
    OpBuildQuantizedColorEntry, /* 54 */
    OpStoreQuantizedColorByFlag, /* 55 */
    OpSetVec3FieldViaIndirectPtr0x30, /* 56 */
    SetIndirectFloatField0x28, /* 57 */
    SetIndirectFloatField0x2C, /* 58 */
    OpSetVec3FieldViaIndirectPtr0x10, /* 59 */
    OpSetVec3FieldViaIndirectPtr0x1C, /* 60 */
    OpForwardSpawnActorFromPool, /* 61 */
    OpForwardIntAdd, /* 62 */
    OpForwardIntSub, /* 63 */
    OpForwardFloatAdd, /* 64 */
    OpForwardFloatSub, /* 65 */
    OpForwardIntMul, /* 66 */
    OpForwardIntDiv, /* 67 */
    OpForwardFloatMul, /* 68 */
    OpForwardFloatDiv, /* 69 */
    MaybeSetSlotScaleFromIndex, /* 70 */
    OpForwardFloatToIntCast, /* 71 */
    OpAllocRenderSlotEntry, /* 72 */
    OpForwardRenderSlotAndTwoValues1, /* 73 */
    OpForwardTwoValues1, /* 74 */
    OpForwardRenderSlotAndTwoFloats1, /* 75 */
    OpForwardRenderSlotMotionFromSlot, /* 76 */
    OpForwardLookupPairResultToActorExtraDataVec3Field0x54, /* 77 */
    OpForwardTwoValuesOffsetAndVec3WithResult1, /* 78 */
    OpAppendTrailBufferEntry, /* 79 */
    OpSetTrailBufferPairKindsAndMode, /* 80 */
    OpAppendMotionTrailHistoryEntries, /* 81 */
    OpResetTrailBufferAndComputeScale, /* 82 */
    OpAddStatePositionOffsetToTarget, /* 83 */
    OpForwardTwoValuesResult1, /* 84 */
    OpGetIndirectU16ArrayField0x46, /* 85 */
    OpForwardThreeValuesAndResolvedOffset1, /* 86 */
    OpAllocTaskAndApplySpawnTemplateInline1, /* 87 */
    MaybeSetChannelBitField0x18, /* 88 */
    MaybeClearChannelBitField0x18, /* 89 */
    MaybeClearChannelFlagAndResetFloat0x48, /* 90 */
    OpSetChannelFloatField0x4C, /* 91 */
    OpSetChannelFloatField0x60, /* 92 */
    OpSetChannelFourFloatField0xF0, /* 93 */
    OpSetChannelFloatField0x6C, /* 94 */
    OpSetChannelFloatField0x40, /* 95 */
    OpSetChannelFloatField0x58, /* 96 */
    OpSetActorFieldsIfType2, /* 97 */
    OpForwardValueToDestField0x10_1, /* 98 */
    OpForwardActorInitValue38, /* 99 */
    OpForwardIntShortFieldFloatAndInt1, /* 100 */
    OpForwardTwoValues2, /* 101 */
    OpForwardValueToDestField0x10_2, /* 102 */
    OpForwardActorInitValue37, /* 103 */
    OpSetChannelShortField0xC, /* 104 */
    OpForwardFourIntsAndSevenShortFields1, /* 105 */
    OpForwardResolvedOffsetCall1, /* 106 */
    OpForwardResolvedOffsetCall2, /* 107 */
    OpForwardSpawnParamsWithChannels, /* 108 */
    OpForwardActorInitValue26, /* 109 */
    OpForwardActorInitValue25, /* 110 */
    OpForwardThreeValuesResult1, /* 111 */
    Nop_8002B994, /* 112 */
    OpForwardSpawnParams1, /* 113 */
    OpForwardSpawnParams2, /* 114 */
    OpForwardTwoLookupsWithResult1, /* 115 */
    OpForwardIntVec3Float4, /* 116 */
    Nop_8002B990, /* 117 */
    Nop_8002B98C, /* 118 */
    OpForwardSpawnParams3, /* 119 */
    OpForwardSpawnParams4, /* 120 */
    OpForwardTwoValues3, /* 121 */
    OpCopyActorSubStateField0x14, /* 122 */
    OpForwardActorExtraDataAngle0x14FromDegrees, /* 123 */
    OpForwardActorInitValue18, /* 124 */
    OpForwardActorInitValue17, /* 125 */
    OpForwardActorInitValue16, /* 126 */
    OpForwardActorInitValue15, /* 127 */
    OpCopyArgsAndInvokeHandler, /* 128 */
    OpConfigurePadRepeatOrClear, /* 129 */
    OpBuildCenteredResolvedArrayDisplayObject, /* 130 */
    OpForwardActorInitValue30, /* 131 */
    OpForwardActorInitValue29, /* 132 */
    OpForwardExtraDataField0x8, /* 133 */
    OpForwardExtraDataField0x4WithFallback, /* 134 */
    OpForwardTableIndexedPointerAndTwoValues1, /* 135 */
    OpRequestGameStateTransition, /* 136 */
    OpForwardActorInitValue20, /* 137 */
    OpForwardActorInitValue19, /* 138 */
    ForwardVoidCallToRecordPlayerTurn, /* 139 */
    OpAllocTaskAndApplySpawnTemplate, /* 140 */
    OpGetResolvedOffsetArrayElementPlusOne, /* 141 */
    OpForwardPoolFieldToReleaseNodeChain, /* 142 */
    OpForwardSpawnParams5, /* 143 */
    OpForwardActorInitValue14, /* 144 */
    OpForwardActorInitValue13, /* 145 */
    ForwardVoidCallToFn800CD028, /* 146 */
    OpForwardIntVec3Float3, /* 147 */
    OpForwardTwoValues4, /* 148 */
    OpForwardPoolFieldValueAndThreeFloats1, /* 149 */
    OpForwardPoolFieldToArrayCopy, /* 150 */
    OpForwardThreeLookupsOneFloatClampNegative2, /* 151 */
    OpForwardFiveLookupsTwoFloats1, /* 152 */
    OpForwardScaledAngleParams1, /* 153 */
    OpForwardValueToDestField0x10_3, /* 154 */
    OpForwardConditionalCall4, /* 155 */
    Nop_8013615C, /* 156 */
    OpForwardActorInitValue36, /* 157 */
    OpForwardActorInitValue12, /* 158 */
    OpForwardTwoValues5, /* 159 */
    OpForwardTwoValues6, /* 160 */
    OpForwardSoundParams7, /* 161 */
    OpForwardTwoValues7, /* 162 */
    OpForwardTwoValues8, /* 163 */
    OpForwardTwoValues9, /* 164 */
    OpForwardTwoValues10, /* 165 */
    OpForwardTwoValues11, /* 166 */
    OpForwardTwoValues12, /* 167 */
    OpForwardTwoValues13, /* 168 */
    OpForwardActorField0x17AndExtraDataShortField0x56, /* 169 */
    Nop_8013615C, /* 170 */
    OpAllocTaskAndApplyExtendedSpawnFields2, /* 171 */
    OpAllocTaskAndApplyExtendedSpawnFields1, /* 172 */
    OpSetChannelBitField0x102, /* 173 */
    OpAddToLevelTally, /* 174 */
    OpSetChannelFloatField0x50Conditional, /* 175 */
    OpForwardTwoValues14, /* 176 */
    OpSetGameContextByte0x2F0, /* 177 */
    OpForwardAxisAngleToActorManagerRotation, /* 178 */
    OpForwardPtrThreeFloats1, /* 179 */
    OpForwardActorPairWithBuiltVec3, /* 180 */
    OpForwardActorPair, /* 181 */
    OpForwardActorVecAndFloatToField0x300Group, /* 182 */
    OpForwardAspectRatio, /* 183 */
    OpScaleActorField0x160IntoField0x164, /* 184 */
    OpForwardActorPoolValue, /* 185 */
    OpForwardGlobalTwoValues1, /* 186 */
    OpForwardActorTwoScaledFloatsOneFloat1, /* 187 */
    OpClearActorExtraDataFlagBit0x40000000, /* 188 */
    OpSetActorExtraDataIntFieldWithSignFlag0xC0, /* 189 */
    OpGetActorExtraDataField2, /* 190 */
    OpGetActorExtraDataField, /* 191 */
    OpApplyVec3AndFixedAxisToBaseFields1, /* 192 */
    OpSwapActorField0x17, /* 193 */
    OpForwardSpawnParams6, /* 194 */
    OpForwardSpawnParams7, /* 195 */
    OpForwardVec3AndOneValue1, /* 196 */
    ForwardVoidCallToFn800869F8, /* 197 */
    OpFindNthActorByTypeField0x16, /* 198 */
    OpForwardOneValue2, /* 199 */
    OpForwardOneValue1, /* 200 */
    OpForwardTwoValuesResult2, /* 201 */
    OpAllocTaskAndApplySpawnTemplateInlineQuantized1, /* 202 */
    OpSpawnTaskWithResolvedOffset, /* 203 */
    OpForwardThreeValues1, /* 204 */
    OpSetIndexedChannelFloatField0x4C, /* 205 */
    OpSetActorExtraDataVec3AndAngleField0x1C, /* 206 */
    OpForwardConditionalCall2, /* 207 */
    OpForwardConditionalCall1, /* 208 */
    OpSetLevelSubState6, /* 209 */
    OpSetLevelSubState4, /* 210 */
    OpForwardPtrIntFloat1, /* 211 */
    OpForwardValueToDestField0x10_4, /* 212 */
    OpSetLevelDataFlagByte, /* 213 */
    OpGetGrowStateProgressComplete, /* 214 */
    Nop_8002E668, /* 215 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB2, /* 216 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2, /* 217 */
    OpForwardSoundParams1, /* 218 */
    OpSpawnActorWithColor2, /* 219 */
    OpForwardIntTwoFloats4, /* 220 */
    OpSetActorSubStateVec2AndClearFlags, /* 221 */
    OpForwardIntTwoFloats3, /* 222 */
    OpSetActorExtraDataNegatedXYAndWord0x10, /* 223 */
    OpForwardActorExtraDataPtrEvent, /* 224 */
    OpForwardThreeLookupsOneFloatClampNegative1, /* 225 */
    OpForwardValueToDestField0x10_5, /* 226 */
    OpForwardTwoValues15, /* 227 */
    OpForwardParams3_1, /* 228 */
    OpForwardActorInitValue28, /* 229 */
    OpForwardActorInitValue27, /* 230 */
    OpForwardActorInitValue22, /* 231 */
    OpForwardActorInitValue21, /* 232 */
    OpForwardResolvedOffsetCall3, /* 233 */
    OpForwardActorInitValue24, /* 234 */
    OpForwardActorInitValue23, /* 235 */
    OpForwardResolvedOffsetCall4, /* 236 */
    OpForwardResolvedOffsetCall5, /* 237 */
    OpApplyActorFlagAndSetExtraDataShortField0x1C, /* 238 */
    OpForwardIndexToHelper, /* 239 */
    OpToggleGameSystemFlag0x400, /* 240 */
    OpAllocTaskWithRateBlockAndSpawnTemplate, /* 241 */
    Nop_8013615C, /* 242 */
    OpForwardSpawnEffectParams, /* 243 */
    OpForwardTwoValues16, /* 244 */
    OpForwardIntFloatPair1, /* 245 */
    ForwardVoidCallToFn8005ADB8, /* 246 */
    MaybeForwardTableLookupScaledFloat8, /* 247 */
    MaybeForwardTableLookupScaledFloat7, /* 248 */
    OpForwardTableLookupWithResult1, /* 249 */
    OpForwardThreeValuesOneFloat1, /* 250 */
    OpSetActorManagerPositionFromRotatedOffset, /* 251 */
    OpForwardTableLookupThreeVectors, /* 252 */
    OpForwardParams3_2, /* 253 */
    RequestPicwickTransition, /* 254 */
    OpQueueActorSpawnB, /* 255 */
    OpSetActorExtraDataField0x1CPacked, /* 256 */
    ForwardVoidCallToFn80060EFC, /* 257 */
    MaybeForwardTableLookupScaledFloat4, /* 258 */
    MaybeForwardTableLookupScaledFloat3, /* 259 */
    MaybeForwardTableLookupScaledFloat2, /* 260 */
    OpForwardTableLookupScaledFloat1, /* 261 */
    OpForwardTwoLookupsWithResult2, /* 262 */
    OpForwardLevelTransitionFields0x94, /* 263 */
    OpForwardSpawnEffectParams2, /* 264 */
    OpForwardIntTwoFloats1, /* 265 */
    OpForwardIntThreeFloats4, /* 266 */
    OpForwardTwoValues17, /* 267 */
    OpSetSlotByteField0x70, /* 268 */
    OpForwardParams3_3, /* 269 */
    OpUpdateLevelTallySoundAndCounter, /* 270 */
    OpForwardThreeFloats1, /* 271 */
    OpForwardThreeValuesTwoFloats1, /* 272 */
    OpForwardIntEvent4, /* 273 */
    OpSetGameContextByte0x38D, /* 274 */
    RequestShopTransition, /* 275 */
    MaybeForwardTableLookupScaledFloat9, /* 276 */
    OpForwardSeventeenTableLookups1, /* 277 */
    OpForwardFiveFloatsWithScaledPair1, /* 278 */
    OpForwardOneLookupWithResult1, /* 279 */
    OpForwardTwoValues18, /* 280 */
    OpForwardValueToDestField0x10_6, /* 281 */
    OpForwardTwoValues19, /* 282 */
    OpForwardValueToDestField0x10_7, /* 283 */
    OpForwardActorInitValue11, /* 284 */
    OpForwardValueToDestField0x10_8, /* 285 */
    OpForwardTwoValues20, /* 286 */
    RequestSoundTestTransition, /* 287 */
    OpForwardTwoValues21, /* 288 */
    OpForwardSetExtraDataFlagBits0x1F, /* 289 */
    OpForwardFloatTwoValues2, /* 290 */
    MaybeForwardTableLookupScaledFloat6, /* 291 */
    MaybeForwardTableLookupScaledFloat5, /* 292 */
    Thunk_8002AD0C, /* 293 */
    OpForwardFloatTwoValues1, /* 294 */
    OpForwardFloatEvent2, /* 295 */
    OpForwardFloatEvent1, /* 296 */
    OpForwardIntEvent2, /* 297 */
    OpForwardIntEvent1, /* 298 */
    OpForwardActorInitValue9, /* 299 */
    OpForwardTwoValues22, /* 300 */
    OpForwardActorInitValue8, /* 301 */
    OpForwardValueToDestField0x10_9, /* 302 */
    OpForwardValueToDestField0x10_10, /* 303 */
    OpRecordLevelTransitionValueSlot, /* 304 */
    OpForwardValueToDestField0x10_11, /* 305 */
    OpForwardTwoLookupsWithOffsetAndResult1, /* 306 */
    OpForwardIntVec3Float2, /* 307 */
    OpForwardIntVec3Float1, /* 308 */
    OpForwardActorExtraDataFloatField0x68, /* 309 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB1, /* 310 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1, /* 311 */
    OpForwardSoundParams2, /* 312 */
    OpSpawnActorExtended2, /* 313 */
    OpForwardSoundParams3, /* 314 */
    OpSpawnActorWithColor1, /* 315 */
    OpForwardSoundParams4, /* 316 */
    OpSpawnActorExtended1, /* 317 */
    MaybeRotateAndNormalizeBaseVectorsAndSetFlag1, /* 318 */
    Nop_8013615C, /* 319 */
    OpForwardIntIntFloatInt1, /* 320 */
    RequestGashaponTransition, /* 321 */
    OpForwardActorSoundEventFromSlot, /* 322 */
    OpForwardTwoValuesSwitch1, /* 323 */
    ForwardVoidCallToResetSpawnParamRecordCluster, /* 324 */
    OpForwardLookupToSetCurrentActorContext, /* 325 */
    OpDispatchActorExtraDataField0x1C, /* 326 */
    OpForwardSlotGroundPosition, /* 327 */
    Nop_8013615C, /* 328 */
    OpDispatchOneArgByFlag1, /* 329 */
    AlsoForwardToMaybeSetDebugFlagByte0x4, /* 330 */
    OpForwardFourLookupsWithResult1, /* 331 */
    OpAdvanceStateByteAndStorePayload0x150, /* 332 */
    OpForwardArraySlotField0x94, /* 333 */
    OpIncrementSoundCategoryCounter, /* 334 */
    OpForwardSixLookups1, /* 335 */
    ForwardVoidCallToResetTimedEventLog, /* 336 */
    OpForwardTwoLookupsScaledFloat1, /* 337 */
    OpForwardTwoLookupsScaledFloat2, /* 338 */
    OpForwardTwoValuesAndArrayPtr, /* 339 */
    OpForwardTwoLookupsScaledFloatWithResult1, /* 340 */
    OpForwardFourValues2, /* 341 */
    OpForwardVec3AndTwoValues1, /* 342 */
    OpForwardTwoValues23, /* 343 */
    RequestScorecardTransition, /* 344 */
    OpRequestScorecardTransition, /* 345 */
    ForwardToFn8007D69C, /* 346 */
    OpForwardThreeValues2, /* 347 */
    ForwardToNop8007D640, /* 348 */
    OpForwardValueToDestField0x10_12, /* 349 */
    OpForwardValueToDestField0x10_13, /* 350 */
    OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter, /* 351 */
    ForwardToFn8007D358, /* 352 */
    OpForwardTableLookupByCode, /* 353 */
    OpForwardTwoValues24, /* 354 */
    OpForwardTwoValues25, /* 355 */
    OpForwardParams3_4, /* 356 */
    OpForwardActorInitValue34, /* 357 */
    OpForwardActorInitValue33, /* 358 */
    OpForwardActorInitValue32, /* 359 */
    OpForwardValueToDestField0x10_14, /* 360 */
    OpForwardParams3_5, /* 361 */
    Nop_8013615C, /* 362 */
    OpForwardActorManagerFieldValueAndVec3_1, /* 363 */
    OpGetActorManagerElementField0x70Component, /* 364 */
    OpForwardActorInitValue3, /* 365 */
    OpForwardValueFloatAndTwoValues1, /* 366 */
    OpForwardParams3_6, /* 367 */
    OpForwardValueAndFloat1, /* 368 */
    RequestVsSetupTransition, /* 369 */
    OpForwardCurrentPlayerIndex, /* 370 */
    OpForwardFloatResult1, /* 371 */
    OpForwardConfigureRenderSlot, /* 372 */
    OpForwardVec3AndOneFloat1, /* 373 */
    OpForwardVec3AndFourFloats1, /* 374 */
    OpForwardTwoValues26, /* 375 */
    OpForwardTwoValues27, /* 376 */
    OpForwardTwoValues28, /* 377 */
    OpForwardSpawnParams, /* 378 */
    OpForwardActorSixFloatArray1, /* 379 */
    OpSetLevelDataField0x85F8, /* 380 */
    OpSetActorManagerSlotAndMaskField0x10, /* 381 */
    OpForwardTwoValues29, /* 382 */
    OpForwardIntEvent6, /* 383 */
    OpForwardIntEvent5, /* 384 */
    OpForwardValueToDestField0x10_15, /* 385 */
    OpGetSlotByteField0x84, /* 386 */
    OpForwardTwoValues30, /* 387 */
    OpForwardActorInitValue31, /* 388 */
    OpConfigureRenderSlotFromCtx, /* 389 */
    OpForwardActorExtraDataFloatField0x78, /* 390 */
    OpForwardSoundParams5, /* 391 */
    OpForwardActorInitValue6, /* 392 */
    OpForwardActorInitValue35, /* 393 */
    OpForwardIntFloatWithZeros1, /* 394 */
    OpForwardSoundParams6, /* 395 */
    OpForwardTwoValues31, /* 396 */
    OpForwardFourValues3, /* 397 */
    OpForwardTwoValues32, /* 398 */
    OpForwardIndirectFieldTwoValuesAndFloat1, /* 399 */
    OpSetTaskAngleField0x78AndCallbackField0x14, /* 400 */
    OpApplyAxisAngleRotationToTaskSlots, /* 401 */
    OpForwardPtrFloat1, /* 402 */
    OpSetActorExtraDataBitFlag0x1F, /* 403 */
    OpForwardIntEvent3, /* 404 */
    OpForwardIntThreeFloats1, /* 405 */
    OpInstallEasedValueInterpolator, /* 406 */
    OpQueueActorSpawnA, /* 407 */
    OpForwardTwoValues33, /* 408 */
    OpForwardTwoValuesAndThreeFloats1, /* 409 */
    OpForwardTwoValuesFiveFloatsAndValue1, /* 410 */
    OpForwardExtraDataFloatField0x2C, /* 411 */
    OpForwardTwoVec3sAndTwoValues1, /* 412 */
    OpForwardValueToDestField0x10_16, /* 413 */
    OpForwardValueAndRouteResolvedSoundSource, /* 414 */
    OpForwardValueToDestField0x10_17, /* 415 */
    OpForwardActorInitValue2, /* 416 */
    OpForwardLevelTransitionFlagBits0x96, /* 417 */
    OpSetActorResultFromGameStateThunk, /* 418 */
    OpForwardSpawnParams8, /* 419 */
    OpForwardValueToDestField0x10_18, /* 420 */
    OpReadTableField, /* 421 */
    OpForwardConditionalExtraDataField0x78, /* 422 */
    OpSetActorExtraDataFlagBit0x40000000, /* 423 */
    OpForwardGlobalThreeValues2, /* 424 */
    OpForwardGlobalThreeValues1, /* 425 */
    Nop_8013615C, /* 426 */
    OpUnlockBottleCapAndAdvanceMilestone, /* 427 */
    OpClearBottleCapUnlocked, /* 428 */
    OpTestBottleCapUnlocked, /* 429 */
    OpOrSoundEngineField, /* 430 */
    OpGetIndirectU16ArrayField0x94, /* 431 */
    OpSetMessageTexCacheSlotField0x8, /* 432 */
    OpForwardIntTwoFloats2, /* 433 */
    OpForwardIntThreeFloats2, /* 434 */
    Nop_8013615C, /* 435 */
    OpForwardValueToDestField0x10_19, /* 436 */
    OpForwardFourValues1, /* 437 */
    OpForwardActorInitValueWithResolvedOffsetAlt, /* 438 */
    OpForwardActorInitValueWithResolvedOffset, /* 439 */
    OpInitSecondGrowState, /* 440 */
    OpSetActorManagerRotationFromEulerAngles, /* 441 */
    OpOrActorExtraDataFlagBits, /* 442 */
    OpAndcActorExtraDataFlagBits, /* 443 */
    OpSetGlobalStateFlagByte, /* 444 */
    OpForwardConditionalCall3, /* 445 */
    OpTrySpendClampedCounterField0x13D8, /* 446 */
    OpForwardActorInitValue, /* 447 */
    RequestBottleCapTransition, /* 448 */
    OpOrChainElementFieldAlt, /* 449 */
    OpOrChainElementField, /* 450 */
    OpForwardFlagsToChain, /* 451 */
    OpAccumulateVec3Field0x38, /* 452 */
    OpCheckMusicEnabled, /* 453 */
    OpForwardTwoValues34, /* 454 */
    OpSetUnlockRecordFlag1, /* 455 */
    OpSetUnlockRecordFlag3, /* 456 */
    OpAdvanceSoundEngineByteCountersAndNotify, /* 457 */
    OpForwardStartNewGameSetupWithSeed, /* 458 */
    OpStartChampionOrStrokePlayPreset, /* 459 */
    OpForwardStartNewGameSetup, /* 460 */
    OpForwardUnlockByte0x156, /* 461 */
    OpForwardActorInitValue5, /* 462 */
    OpForwardValueToDestField0x10_21, /* 463 */
    OpForwardValueToDestField0x10_20, /* 464 */
    OpStoreEventStateByte, /* 465 */
    OpForwardActorInitValue10, /* 466 */
    OpResetCounterByte0x141, /* 467 */
    OpIncrementCounterByte0x141, /* 468 */
    OpForwardCounterByte0x141, /* 469 */
    ForwardArraySlotField0x9C, /* 470 */
    OpForwardVec3, /* 471 */
    OpDispatchLevelDataField, /* 472 */
    OpForwardLevelDataParams1, /* 473 */
    OpForwardLevelDataParams2, /* 474 */
    OpForwardLevelDataParams3, /* 475 */
    OpForwardVec3FromLevelData, /* 476 */
    OpSetLevelTransitionByte, /* 477 */
    OpForwardActorField0x16, /* 478 */
    OpForwardActorField0x17, /* 479 */
    OpForwardActorInitValue4, /* 480 */
    OpForwardAmbientSoundChannelIfEnabled, /* 481 */
    OpSelectLevelTransitionCandidates, /* 482 */
    OpReadSoundEngineField, /* 483 */
    OpCheckSoundEngineKeyCache, /* 484 */
    OpSetActorManagerVec3Field, /* 485 */
    OpForwardIntThreeFloats3, /* 486 */
    OpForwardZeroTwoValues1, /* 487 */
    OpApplyUnlockMask, /* 488 */
    SetResultToUnlockMask, /* 489 */
    OpShiftMessageChannelHistory, /* 490 */
    OpForwardActorInitValue7, /* 491 */
    OpForwardMessageChannelIsNine, /* 492 */
    OpSetLevelDataFloatField0x8600, /* 493 */
    OpForwardTwoValues35, /* 494 */
    OpForwardMessageChannelByte, /* 495 */
    OpRequestEndingTransition, /* 496 */
    SetResultToGameStateIndex, /* 497 */
    OpForwardEndingStateByte, /* 498 */
    SetResultToPrevGameStateIndex, /* 499 */
    OpForwardThreeValues, /* 500 */
    OpSpawnActorFromDirectionVector, /* 501 */
    OpForwardTwoValues36, /* 502 */
    OpForwardExtraDataStateByte0x7A, /* 503 */
    OpForwardTwoValues37, /* 504 */
    OpForwardValueAndRouteLanguageIndexedSoundSource, /* 505 */
    OpPlayUISoundAndRouteLanguageIndexedSoundSource, /* 506 */
    SetResultToCurrentLanguage, /* 507 */
};
