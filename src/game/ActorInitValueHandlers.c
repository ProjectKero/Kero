/* Real definition of g_actorInitValueHandlers[508] - the actor-event
 * bytecode dispatcher's real 508-entry "code >= 0x100" handler table (see
 * include/game/ActorEventRecord.h for the full dispatcher mechanism this
 * table drives, and game/UpdateActorEventRecords.c for the dispatch call
 * site: g_actorInitValueHandlers[code-0x100](record,
 * &record->argSlots[argSlotIndex])). Confirmed real address .data:0x80166C58
 * per that header's own disasm writeup. Every one of these 508 entries is a
 * CONFIRMED real R_PPC_ADDR32 relocation, extracted directly from
 * decomp-toolkit's own auto-generated reference object for this span (see
 * tools/elfutil.py's read_relocations()) - nothing here is guessed. Index N
 * (0-based) is real event/opcode value 0x100+N, matching configure.py's own
 * "Entry N of g_actorInitValueHandlers" comments and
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
 * MaybeSetBitFlagInRecordArray1(ActorEventRecord*, s32*) - see
 * kero_dispatch_table_signature_consistency memory), this file's own local
 * placeholder declaration doesn't conflict with it - each .c file's
 * declarations are scoped to itself. IMPORTANT: this does NOT mean those
 * functions' REAL signatures genuinely take fewer args - an unread trailing
 * register argument costs zero instructions under the real PowerPC EABI
 * calling convention, so a function that ignores `list` compiles byte-
 * identically whether its true prototype has 1 arg or 2; the declared
 * parameter count in each case is whatever that function's own decompiler
 * chose to write, not something provable from its own disasm alone (same
 * class of trap as Nop_80087868 - see kero_no_kr_functions/empty-body
 * memory). */

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

extern void MaybeAllocRenderSlotEntry(ActorEventRecord *record, void *list);
extern void MaybeApplyUnlockMask(ActorEventRecord *record, void *list);
extern void MaybeCheckOwnerArrayElementFieldZero(ActorEventRecord *record, void *list);
extern void MaybeClearBitFlagOnIndirectPtr1(ActorEventRecord *record, void *list);
extern void MaybeClearChannelBitField0x18(ActorEventRecord *record, void *list);
extern void MaybeClearChannelFlagAndResetFloat0x48(ActorEventRecord *record, void *list);
extern void MaybeConfigureRenderSlotFromCtx(ActorEventRecord *record, void *list);
extern void MaybeCopyActorSubStateField0x14(ActorEventRecord *record, void *list);
extern void MaybeCopyIndirectFieldOrZero1(ActorEventRecord *record, void *list);
extern void MaybeForwardActorExtraDataPtrEvent(ActorEventRecord *record, void *list);
extern void MaybeForwardActorField0x16(ActorEventRecord *record, void *list);
extern void MaybeForwardActorField0x17(ActorEventRecord *record, void *list);
extern void MaybeForwardActorField0x1ABits(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue10(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue11(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue12(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue13(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue14(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue15(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue16(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue17(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue18(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue19(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue2(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue20(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue21(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue22(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue23(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue24(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue25(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue26(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue27(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue28(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue29(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue3(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue30(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue31(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue32(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue33(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue34(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue35(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue36(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue37(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue38(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue4(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue5(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue6(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue7(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue8(ActorEventRecord *record, void *list);
extern void MaybeForwardActorInitValue9(ActorEventRecord *record, void *list);
extern void MaybeForwardActorPoolValue(ActorEventRecord *record, void *list);
extern void MaybeForwardAllocActor(ActorEventRecord *record, void *list);
extern void MaybeForwardArraySlotField0x94(ActorEventRecord *record, void *list);
extern void MaybeForwardArraySlotField0x9C(ActorEventRecord *record, void *list);
extern void MaybeForwardAspectRatio(ActorEventRecord *record, void *list);
extern void MaybeForwardClearActorFlag0xC0Field0x16(ActorEventRecord *record, void *list);
extern void MaybeForwardConditionalCall1(ActorEventRecord *record, void *list);
extern void MaybeForwardConditionalCall2(ActorEventRecord *record, void *list);
extern void MaybeForwardConditionalExtraDataField0x78(ActorEventRecord *record, void *list);
extern void MaybeForwardConfigureRenderSlot(ActorEventRecord *record, void *list);
extern void MaybeForwardCounterByte0x141(ActorEventRecord *record, void *list);
extern void MaybeForwardCurrentPlayerIndex(ActorEventRecord *record, void *list);
extern void MaybeForwardEndingStateByte(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataClearFlags0x6(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataField0x0(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataField0x4WithFallback(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataField0x6Bit(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataField0x8(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataFloatField0x2C(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataSetFlags0x6(ActorEventRecord *record, void *list);
extern void MaybeForwardExtraDataStateByte0x7A(ActorEventRecord *record, void *list);
extern void MaybeForwardFloatAdd(ActorEventRecord *record, void *list);
extern void MaybeForwardFloatDiv(ActorEventRecord *record, void *list);
extern void MaybeForwardFloatMul(ActorEventRecord *record, void *list);
extern void MaybeForwardFloatResult1(ActorEventRecord *record, void *list);
extern void MaybeForwardFloatSub(ActorEventRecord *record, void *list);
extern void MaybeForwardFloatToIntCast(ActorEventRecord *record, void *list);
extern void MaybeForwardGameStateIndex(ActorEventRecord *record, void *list);
extern void MaybeForwardGlobalThreeValues2(ActorEventRecord *record, void *list);
extern void MaybeForwardIntAdd(ActorEventRecord *record, void *list);
extern void MaybeForwardIntDiv(ActorEventRecord *record, void *list);
extern void MaybeForwardIntEvent5(ActorEventRecord *record, void *list);
extern void MaybeForwardIntEvent6(ActorEventRecord *record, void *list);
extern void MaybeForwardIntMul(ActorEventRecord *record, void *list);
extern void MaybeForwardIntSub(ActorEventRecord *record, void *list);
extern void MaybeForwardIntThreeFloats2(ActorEventRecord *record, void *list);
extern void MaybeForwardIntThreeFloats3(ActorEventRecord *record, void *list);
extern void MaybeForwardIntThreeFloats4(ActorEventRecord *record, void *list);
extern void MaybeForwardIntTwoFloats1(ActorEventRecord *record, void *list);
extern void MaybeForwardLanguageToDestField0x10(ActorEventRecord *record, void *list);
extern void MaybeForwardLevelDataParams1(ActorEventRecord *record, void *list);
extern void MaybeForwardLevelDataParams2(ActorEventRecord *record, void *list);
extern void MaybeForwardLevelDataParams3(ActorEventRecord *record, void *list);
extern void MaybeForwardLevelTransitionFields0x94(ActorEventRecord *record, void *list);
extern void MaybeForwardLevelTransitionFlagBits0x96(ActorEventRecord *record, void *list);
extern void MaybeForwardMessageChannelByte(ActorEventRecord *record, void *list);
extern void MaybeForwardMessageChannelIsNine(ActorEventRecord *record, void *list);
extern void MaybeForwardOneValue2(ActorEventRecord *record, void *list);
extern void MaybeForwardParams3_1(ActorEventRecord *record, void *list);
extern void MaybeForwardParams3_2(ActorEventRecord *record, void *list);
extern void MaybeForwardParams3_4(ActorEventRecord *record, void *list);
extern void MaybeForwardParams3_5(ActorEventRecord *record, void *list);
extern void MaybeForwardParams3_6(ActorEventRecord *record, void *list);
extern void MaybeForwardPoolFieldToReleaseNode(ActorEventRecord *record, void *list);
extern void MaybeForwardPoolFieldToReleaseNodeChain(ActorEventRecord *record, void *list);
extern void MaybeForwardPrevGameStateIndex(ActorEventRecord *record, void *list);
extern void MaybeForwardRandomToDestField0x10(ActorEventRecord *record, void *list);
extern void MaybeForwardResolvedOffsetCall1(ActorEventRecord *record, void *list);
extern void MaybeForwardResolvedOffsetCall2(ActorEventRecord *record, void *list);
extern void MaybeForwardResolvedOffsetCall3(ActorEventRecord *record, void *list);
extern void MaybeForwardResolvedOffsetCall4(ActorEventRecord *record, void *list);
extern void MaybeForwardResolvedOffsetCall5(ActorEventRecord *record, void *list);
extern void MaybeForwardSetActorFlag0x40Field0x16(ActorEventRecord *record, void *list);
extern void MaybeForwardSetActorFlagsAndField0x18(ActorEventRecord *record, void *list);
extern void MaybeForwardSoundParams1(ActorEventRecord *record, void *list);
extern void MaybeForwardSoundParams2(ActorEventRecord *record, void *list);
extern void MaybeForwardSoundParams3(ActorEventRecord *record, void *list);
extern void MaybeForwardSoundParams4(ActorEventRecord *record, void *list);
extern void MaybeForwardSoundParams5(ActorEventRecord *record, void *list);
extern void MaybeForwardSoundParams6(ActorEventRecord *record, void *list);
extern void MaybeForwardSoundParams7(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnActorFromPool(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnEffectParams(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnEffectParams2(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams1(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams2(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams3(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams4(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams5(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams6(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams7(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParams8(ActorEventRecord *record, void *list);
extern void MaybeForwardSpawnParamsWithChannels(ActorEventRecord *record, void *list);
extern void MaybeForwardStartNewGameSetup(ActorEventRecord *record, void *list);
extern void MaybeForwardStartNewGameSetupWithSeed(ActorEventRecord *record, void *list);
extern void MaybeForwardSwapActorField0x17(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat2(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat3(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat4(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat5(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat6(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat7(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat8(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupScaledFloat9(ActorEventRecord *record, void *list);
extern void MaybeForwardThreeValues1(ActorEventRecord *record, void *list);
extern void MaybeForwardThreeValues2(ActorEventRecord *record, void *list);
extern void MaybeForwardThreeValuesResult1(ActorEventRecord *record, void *list);
extern void MaybeForwardThreeValuesWithSelf(ActorEventRecord *record, void *list);
extern void MaybeForwardTwoValuesAndArrayPtr(ActorEventRecord *record, void *list);
extern void MaybeForwardTwoValuesResult1(ActorEventRecord *record, void *list);
extern void MaybeForwardTwoValuesResult2(ActorEventRecord *record, void *list);
extern void MaybeForwardUnlockByte0x156(ActorEventRecord *record, void *list);
extern void MaybeForwardUnlockRecordFlagCheck(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_1(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_10(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_11(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_12(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_13(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_14(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_15(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_16(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_17(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_18(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_19(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_2(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_20(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_21(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_3(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_4(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_5(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_6(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_7(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_8(ActorEventRecord *record, void *list);
extern void MaybeForwardValueToDestField0x10_9(ActorEventRecord *record, void *list);
extern void MaybeGetActorExtraDataField(ActorEventRecord *record, void *list);
extern void MaybeGetActorExtraDataField2(ActorEventRecord *record, void *list);
extern void MaybeGetIndirectU16ArrayField0x94(ActorEventRecord *record, void *list);
extern void MaybeGetSoundEngineField(ActorEventRecord *record, void *list);
extern void MaybeIncrementCounterByte0x141(ActorEventRecord *record, void *list);
extern void MaybeQueueActorSpawnA(ActorEventRecord *record, void *list);
extern void MaybeQueueActorSpawnB(ActorEventRecord *record, void *list);
extern void MaybeRequestBottleCapTransition(ActorEventRecord *record, void *list);
extern void MaybeRequestGashaponTransition(ActorEventRecord *record, void *list);
extern void MaybeRequestPicwickTransition(ActorEventRecord *record, void *list);
extern void MaybeRequestScorecardTransition(ActorEventRecord *record, void *list);
extern void MaybeRequestShopTransition(ActorEventRecord *record, void *list);
extern void MaybeRequestSoundTestTransition(ActorEventRecord *record, void *list);
extern void MaybeRequestVsSetupTransition(ActorEventRecord *record, void *list);
extern void MaybeResetCounterByte0x141(ActorEventRecord *record, void *list);
extern void MaybeSetActorSubStateByte0x4(ActorEventRecord *record, void *list);
extern void MaybeSetActorSubStateByte0x5(ActorEventRecord *record, void *list);
extern void MaybeSetActorSubStateWord0x0(ActorEventRecord *record, void *list);
extern void MaybeSetBitFlagInRecordArray1(ActorEventRecord *record, void *list);
extern void MaybeSetBitFlagOnIndirectPtr1(ActorEventRecord *record, void *list);
extern void MaybeSetChannelBitField0x18(ActorEventRecord *record, void *list);
extern void MaybeSetGameContextByte0x2F0(ActorEventRecord *record, void *list);
extern void MaybeSetGameContextByte0x38D(ActorEventRecord *record, void *list);
extern void MaybeSetGlobalStateFlagByte(ActorEventRecord *record, void *list);
extern void MaybeSetIndirectFloatField0x28(ActorEventRecord *record, void *list);
extern void MaybeSetIndirectFloatField0x2C(ActorEventRecord *record, void *list);
extern void MaybeSetIndirectFloatField0x38(ActorEventRecord *record, void *list);
extern void MaybeSetIndirectFloatField0x3C(ActorEventRecord *record, void *list);
extern void MaybeSetIndirectFloatField0x40(ActorEventRecord *record, void *list);
extern void MaybeSetLevelDataField0x85F8(ActorEventRecord *record, void *list);
extern void MaybeSetLevelDataFlagByte(ActorEventRecord *record, void *list);
extern void MaybeSetLevelDataFloatField0x8600(ActorEventRecord *record, void *list);
extern void MaybeSetSlotScaleFromIndex(ActorEventRecord *record, void *list);
extern void MaybeSetUnlockRecordFlag1(ActorEventRecord *record, void *list);
extern void MaybeSetUnlockRecordFlag3(ActorEventRecord *record, void *list);
extern void MaybeSetVec3FieldViaIndirectPtr0x10(ActorEventRecord *record, void *list);
extern void MaybeSetVec3FieldViaIndirectPtr0x1C(ActorEventRecord *record, void *list);
extern void MaybeSetVec3FieldViaIndirectPtr0x30(ActorEventRecord *record, void *list);
extern void MaybeShiftMessageChannelHistory(ActorEventRecord *record, void *list);
extern void MaybeSpawnActorFromList(ActorEventRecord *record, void *list);
extern void MaybeSpawnActorWithColor(ActorEventRecord *record, void *list);
extern void MaybeStoreEventStateByte(ActorEventRecord *record, void *list);
extern void Nop_8002B98C(ActorEventRecord *record, void *list);
extern void Nop_8002B990(ActorEventRecord *record, void *list);
extern void Nop_8002B994(ActorEventRecord *record, void *list);
extern void Nop_8002E668(ActorEventRecord *record, void *list);
extern void Nop_80135218(ActorEventRecord *record, void *list);
extern void Nop_8013521C(ActorEventRecord *record, void *list);
extern void Nop_8013615C(ActorEventRecord *record, void *list);
extern void OpAddStatePositionOffsetToTarget(ActorEventRecord *record, void *list);
extern void OpAddToLevelTally(ActorEventRecord *record, void *list);
extern void OpBuildQuantizedColorEntry(ActorEventRecord *record, void *list);
extern void OpCheckSoundEngineKeyCache(ActorEventRecord *record, void *list);
extern void OpClearBitFlagInRecordArray1(ActorEventRecord *record, void *list);
extern void OpClearBottleCapUnlocked(ActorEventRecord *record, void *list);
extern void OpCopyArgsAndInvokeHandler(ActorEventRecord *record, void *list);
extern void OpDispatchActorExtraDataField0x1C(ActorEventRecord *record, void *list);
extern void OpDispatchLevelDataField(ActorEventRecord *record, void *list);
extern void OpFindNthActorByTypeField0x16(ActorEventRecord *record, void *list);
extern void OpForwardActorInitValueWithResolvedOffset(ActorEventRecord *record, void *list);
extern void OpForwardActorInitValueWithResolvedOffsetAlt(ActorEventRecord *record, void *list);
extern void OpForwardActorPair(ActorEventRecord *record, void *list);
extern void OpForwardActorSoundEventFromSlot(ActorEventRecord *record, void *list);
extern void OpForwardAmbientSoundChannelIfEnabled(ActorEventRecord *record, void *list);
extern void OpForwardAxisAngleToActorManagerRotation(ActorEventRecord *record, void *list);
extern void OpForwardConditionalCall3(ActorEventRecord *record, void *list);
extern void OpForwardConditionalCall4(ActorEventRecord *record, void *list);
extern void OpForwardFlagsToChain(ActorEventRecord *record, void *list);
extern void OpForwardFloatEvent1(ActorEventRecord *record, void *list);
extern void OpForwardFloatEvent2(ActorEventRecord *record, void *list);
extern void OpForwardFloatTwoValues1(ActorEventRecord *record, void *list);
extern void OpForwardFloatTwoValues2(ActorEventRecord *record, void *list);
extern void OpForwardFourValues1(ActorEventRecord *record, void *list);
extern void OpForwardFourValues2(ActorEventRecord *record, void *list);
extern void OpForwardGlobalThreeValues1(ActorEventRecord *record, void *list);
extern void OpForwardGlobalTwoValues1(ActorEventRecord *record, void *list);
extern void OpForwardIndexToHelper(ActorEventRecord *record, void *list);
extern void OpForwardIntEvent1(ActorEventRecord *record, void *list);
extern void OpForwardIntEvent2(ActorEventRecord *record, void *list);
extern void OpForwardIntEvent3(ActorEventRecord *record, void *list);
extern void OpForwardIntEvent4(ActorEventRecord *record, void *list);
extern void OpForwardIntFloatWithZeros1(ActorEventRecord *record, void *list);
extern void OpForwardIntIntFloatInt1(ActorEventRecord *record, void *list);
extern void OpForwardIntThreeFloats1(ActorEventRecord *record, void *list);
extern void OpForwardIntTwoFloats2(ActorEventRecord *record, void *list);
extern void OpForwardIntTwoFloats3(ActorEventRecord *record, void *list);
extern void OpForwardIntTwoFloats4(ActorEventRecord *record, void *list);
extern void OpForwardOneValue1(ActorEventRecord *record, void *list);
extern void OpForwardOwnerFieldConditionalCall1(ActorEventRecord *record, void *list);
extern void OpForwardParams3_3(ActorEventRecord *record, void *list);
extern void OpForwardPoolFieldToArrayCopy(ActorEventRecord *record, void *list);
extern void OpForwardPtrIntFloat1(ActorEventRecord *record, void *list);
extern void OpForwardPtrThreeFloats1(ActorEventRecord *record, void *list);
extern void OpForwardPtrTwoValues1(ActorEventRecord *record, void *list);
extern void OpForwardRenderSlotMotionFromSlot(ActorEventRecord *record, void *list);
extern void OpForwardScaledAngleParams1(ActorEventRecord *record, void *list);
extern void OpForwardSetExtraDataFlagBits0x1F(ActorEventRecord *record, void *list);
extern void OpForwardSlotGroundPosition(ActorEventRecord *record, void *list);
extern void OpForwardTableLookupByCode(ActorEventRecord *record, void *list);
extern void OpForwardTableLookupScaledFloat1(ActorEventRecord *record, void *list);
extern void OpForwardTableLookupThreeVectors(ActorEventRecord *record, void *list);
extern void OpForwardThreeFloats1(ActorEventRecord *record, void *list);
extern void OpForwardThreeValues(ActorEventRecord *record, void *list);
extern void OpForwardThreeValuesOneFloat1(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues1(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues10(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues11(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues12(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues13(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues14(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues15(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues16(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues17(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues18(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues19(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues2(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues20(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues21(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues22(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues23(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues24(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues25(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues26(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues27(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues28(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues29(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues3(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues30(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues31(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues32(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues33(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues34(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues35(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues36(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues37(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues4(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues5(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues6(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues7(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues8(ActorEventRecord *record, void *list);
extern void OpForwardTwoValues9(ActorEventRecord *record, void *list);
extern void OpForwardVec3(ActorEventRecord *record, void *list);
extern void OpForwardZeroTwoValues1(ActorEventRecord *record, void *list);
extern void OpGetIndirectU16ArrayField0x46(ActorEventRecord *record, void *list);
extern void OpGetSlotByteField0x84(ActorEventRecord *record, void *list);
extern void OpInitActorExtraDataPositionFields(ActorEventRecord *record, void *list);
extern void OpInstallEasedValueInterpolator(ActorEventRecord *record, void *list);
extern void OpUnlockBottleCapAndAdvanceMilestone(ActorEventRecord *record, void *list);
extern void OpOrChainElementField(ActorEventRecord *record, void *list);
extern void OpOrChainElementFieldAlt(ActorEventRecord *record, void *list);
extern void OpOrSoundEngineField(ActorEventRecord *record, void *list);
extern void OpReadSoundEngineField(ActorEventRecord *record, void *list);
extern void OpReadTableField(ActorEventRecord *record, void *list);
extern void OpRelinkActorPoolNode(ActorEventRecord *record, void *list);
extern void OpRequestEndingTransition(ActorEventRecord *record, void *list);
extern void OpRequestGameStateTransition(ActorEventRecord *record, void *list);
extern void OpRequestScorecardTransition(ActorEventRecord *record, void *list);
extern void OpSelectLevelTransitionCandidates(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataBitFlag0x1F(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataFloatField0xC(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataFourFloatField0x10(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataFourFloatField0x20(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataIntFieldWithSignFlag0xC0(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataNegatedXYAndWord0x10(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataShortTriple0x10(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataVec3Field0x18(ActorEventRecord *record, void *list);
extern void OpSetActorFieldsIfType2(ActorEventRecord *record, void *list);
extern void OpSetActorManagerVec3Field(ActorEventRecord *record, void *list);
extern void OpSetActorMessageTexCacheSlot(ActorEventRecord *record, void *list);
extern void OpSetActorResultFromGameStateThunk(ActorEventRecord *record, void *list);
extern void OpSetActorSubStateVec2AndClearFlags(ActorEventRecord *record, void *list);
extern void OpSetChannelBitField0x102(ActorEventRecord *record, void *list);
extern void OpSetChannelFloatField0x40(ActorEventRecord *record, void *list);
extern void OpSetChannelFloatField0x4C(ActorEventRecord *record, void *list);
extern void OpSetChannelFloatField0x50Conditional(ActorEventRecord *record, void *list);
extern void OpSetChannelFloatField0x58(ActorEventRecord *record, void *list);
extern void OpSetChannelFloatField0x60(ActorEventRecord *record, void *list);
extern void OpSetChannelFloatField0x6C(ActorEventRecord *record, void *list);
extern void OpSetChannelFourFloatField0xF0(ActorEventRecord *record, void *list);
extern void OpSetChannelShortField0xC(ActorEventRecord *record, void *list);
extern void OpSetIndexedChannelFloatField0x4C(ActorEventRecord *record, void *list);
extern void OpSetLevelTransitionByte(ActorEventRecord *record, void *list);
extern void OpSetSlotByteField0x70(ActorEventRecord *record, void *list);
extern void OpSetVec3FieldViaIndirectPtr0x38(ActorEventRecord *record, void *list);
extern void OpSpawnTaskWithResolvedOffset(ActorEventRecord *record, void *list);
extern void OpStoreQuantizedColorByFlag(ActorEventRecord *record, void *list);
extern void OpToggleGameSystemFlag0x400(ActorEventRecord *record, void *list);
extern void Thunk_8002764C(ActorEventRecord *record, void *list);
extern void Thunk_80027670(ActorEventRecord *record, void *list);
extern void Thunk_8002770C(ActorEventRecord *record, void *list);
extern void Thunk_80029FD4(ActorEventRecord *record, void *list);
extern void Thunk_8002ABF4(ActorEventRecord *record, void *list);
extern void Thunk_8002AD0C(ActorEventRecord *record, void *list);
extern void Thunk_8002B5E8(ActorEventRecord *record, void *list);
extern void Thunk_8002D420(ActorEventRecord *record, void *list);
extern void Thunk_8002D68C(ActorEventRecord *record, void *list);
extern void Thunk_8002D6E0(ActorEventRecord *record, void *list);
extern void Thunk_8002D730(ActorEventRecord *record, void *list);
extern void Thunk_8002D9B4(ActorEventRecord *record, void *list);
extern void Thunk_8002DC04(ActorEventRecord *record, void *list);
extern void Thunk_8002E28C(ActorEventRecord *record, void *list);
extern void Thunk_8002E5C8(ActorEventRecord *record, void *list);
extern void OpSpawnActorFromDirectionVector(ActorEventRecord *record, void *list);
extern void OpForwardVec3FromLevelData(ActorEventRecord *record, void *list);
extern void OpTrySpendClampedCounterField0x13D8(ActorEventRecord *record, void *list);
extern void OpSetMessageTexCacheSlotField0x8(ActorEventRecord *record, void *list);
extern void OpTestBottleCapUnlocked(ActorEventRecord *record, void *list);
extern void OpPlayUISoundAndRouteLanguageIndexedSoundSource(ActorEventRecord *record, void *list);
extern void OpForwardValueAndRouteLanguageIndexedSoundSource(ActorEventRecord *record, void *list);
extern void OpForwardValueAndRouteResolvedSoundSource(ActorEventRecord *record, void *list);
extern void OpRecordLevelTransitionValueSlot(ActorEventRecord *record, void *list);
extern void OpAdvanceStateByteAndStorePayload0x150(ActorEventRecord *record, void *list);
extern void MaybeForwardTableIndexedPointerAndTwoValues1(ActorEventRecord *record, void *list);
extern void MaybeUpdateLevelTallySoundAndCounter(ActorEventRecord *record, void *list);
extern void MaybeForwardThreeValuesAndResolvedOffset1(ActorEventRecord *record, void *list);
extern void OpAllocTaskAndApplySpawnTemplateInlineQuantized1(ActorEventRecord *record, void *list);
extern void OpAllocTaskAndApplySpawnTemplateInline1(ActorEventRecord *record, void *list);
extern void OpSetActorManagerRotationFromEulerAngles(ActorEventRecord *record, void *list);
extern void OpForwardActorSixFloatArray1(ActorEventRecord *record, void *list);
extern void OpForwardActorTwoScaledFloatsOneFloat1(ActorEventRecord *record, void *list);
extern void OpScaleActorField0x160IntoField0x164(ActorEventRecord *record, void *list);
extern void OpForwardActorVecAndFloatToField0x300Group(ActorEventRecord *record, void *list);
extern void OpForwardActorPairWithBuiltVec3(ActorEventRecord *record, void *list);
extern void MaybeForwardIndirectFieldTwoValuesAndFloat1(ActorEventRecord *record, void *list);
extern void OpSetActorManagerSlotAndMaskField0x10(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataField0x1CPacked(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataVec3AndAngleField0x1C(ActorEventRecord *record, void *list);
extern void MaybeForwardResolvedOffsetToHelper0x10(ActorEventRecord *record, void *list);
extern void OpCopyActorManagerLookupFieldsToExtraData(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataRotationMatrix3x3Fields(ActorEventRecord *record, void *list);
extern void OpTransformActorExtraDataVec3Pair(ActorEventRecord *record, void *list);
extern void MaybeSetActorExtraDataOrientationVectorFields(ActorEventRecord *record, void *list);
extern void MaybeRotateAndSetActorExtraDataOrientationFields(ActorEventRecord *record, void *list);
extern void MaybeSetActorExtraDataScaledPositionFields0x10(ActorEventRecord *record, void *list);
extern void OpSetInnerRecordCallbacksAndClearField0x8(ActorEventRecord *record, void *list);
extern void MaybeRotateAndNormalizeBaseVectorsAndSetFlag1(ActorEventRecord *record, void *list);
extern void MaybeApplyVec3AndFixedAxisToBaseFields1(ActorEventRecord *record, void *list);
extern void OpAndcActorExtraDataFlagBits(ActorEventRecord *record, void *list);
extern void OpOrActorExtraDataFlagBits(ActorEventRecord *record, void *list);
extern void OpSetActorExtraDataFlagBit0x40000000(ActorEventRecord *record, void *list);
extern void OpClearActorExtraDataFlagBit0x40000000(ActorEventRecord *record, void *list);
extern void OpSetActorFieldBitsAndRegisterRenderSlotHandle(ActorEventRecord *record, void *list);
extern void OpGetRenderSlotHandle(ActorEventRecord *record, void *list);
extern void OpGetResolvedOffsetArrayElementPlusOne(ActorEventRecord *record, void *list);
extern void OpConfigurePadRepeatOrClear(ActorEventRecord *record, void *list);
extern void OpBuildCenteredResolvedArrayDisplayObject(ActorEventRecord *record, void *list);
extern void OpGetMappedHeldButtonValue(ActorEventRecord *record, void *list);
extern void OpGetMappedPressedButtonValue(ActorEventRecord *record, void *list);
extern void MaybeGetGrowStateProgressComplete(ActorEventRecord *record, void *list);
extern void MaybeInitSecondGrowState(ActorEventRecord *record, void *list);
extern void fn_8002A110(ActorEventRecord *record, void *list);
extern void OpStartChampionOrStrokePlayPreset(ActorEventRecord *record, void *list);
extern void OpAdvanceSoundEngineByteCountersAndNotify(ActorEventRecord *record, void *list);
extern void OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter(ActorEventRecord *record, void *list);
extern void OpIncrementSoundCategoryCounter(ActorEventRecord *record, void *list);
extern void MaybeDispatchOneArgByFlag1(ActorEventRecord *record, void *list);
extern void OpSetActorManagerPositionFromRotatedOffset(ActorEventRecord *record, void *list);
extern void MaybeSpawnActorExtended1(ActorEventRecord *record, void *list);
extern void MaybeSpawnActorExtended2(ActorEventRecord *record, void *list);
extern void MaybeSpawnActorWithColor2(ActorEventRecord *record, void *list);
extern void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1(ActorEventRecord *record, void *list);
extern void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB1(ActorEventRecord *record, void *list);
extern void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2(ActorEventRecord *record, void *list);
extern void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB2(ActorEventRecord *record, void *list);
extern void OpForwardActorExtraDataFloatField0x68(ActorEventRecord *record, void *list);
extern void OpForwardActorExtraDataFloatField0x78(ActorEventRecord *record, void *list);
extern void OpForwardFourIntsAndSevenShortFields1(ActorEventRecord *record, void *list);
extern void OpForwardIntShortFieldFloatAndInt1(ActorEventRecord *record, void *list);
extern void OpApplyActorFlagAndSetExtraDataShortField0x1C(ActorEventRecord *record, void *list);
extern void OpForwardVec3AndFourFloats1(ActorEventRecord *record, void *list);
extern void OpForwardVec3AndOneFloat1(ActorEventRecord *record, void *list);
extern void OpForwardVec3AndTwoValues1(ActorEventRecord *record, void *list);
extern void OpForwardPoolFieldValueAndThreeFloats1(ActorEventRecord *record, void *list);
extern void OpAllocTaskWithRateBlockAndSpawnTemplate(ActorEventRecord *record, void *list);
extern void OpAllocTaskAndApplyExtendedSpawnFields1(ActorEventRecord *record, void *list);
extern void OpAllocTaskAndApplyExtendedSpawnFields2(ActorEventRecord *record, void *list);
extern void OpAllocTaskAndApplySpawnTemplate(ActorEventRecord *record, void *list);
extern void OpAccumulateVec3Field0x38(ActorEventRecord *record, void *list);
extern void OpForwardVec3AndOneValue1(ActorEventRecord *record, void *list);
extern void OpGetActorManagerElementField0x70Component(ActorEventRecord *record, void *list);
extern void OpForwardValueAndFloat1(ActorEventRecord *record, void *list);
extern void OpForwardValueFloatAndTwoValues1(ActorEventRecord *record, void *list);
extern void OpForwardTwoVec3sAndTwoValues1(ActorEventRecord *record, void *list);
extern void OpForwardTwoValuesFiveFloatsAndValue1(ActorEventRecord *record, void *list);
extern void OpForwardTwoValuesAndThreeFloats1(ActorEventRecord *record, void *list);
extern void OpApplyAxisAngleRotationToTaskSlots(ActorEventRecord *record, void *list);
extern void OpSetTaskAngleField0x78AndCallbackField0x14(ActorEventRecord *record, void *list);
extern void OpForwardFourValues3(ActorEventRecord *record, void *list);
extern void MaybeForwardActorManagerFieldValueAndVec3_1(ActorEventRecord *record, void *list);
extern void MaybeForwardTwoValuesOffsetAndVec3WithResult1(ActorEventRecord *record, void *list);
extern void OpForwardTwoLookupsScaledFloatWithResult1(ActorEventRecord *record, void *list);
extern void OpForwardTwoLookupsScaledFloat2(ActorEventRecord *record, void *list);
extern void OpForwardTwoLookupsScaledFloat1(ActorEventRecord *record, void *list);
extern void OpForwardPtrFloat1(ActorEventRecord *record, void *list);
extern void OpForwardSixLookups1(ActorEventRecord *record, void *list);
extern void OpForwardFourLookupsWithResult1(ActorEventRecord *record, void *list);
extern void OpForwardLookupToSetCurrentActorContext(ActorEventRecord *record, void *list);
extern void OpForwardTwoValuesSwitch1(ActorEventRecord *record, void *list);
extern void OpForwardOneLookupWithResult1(ActorEventRecord *record, void *list);
extern void OpForwardFiveFloatsWithScaledPair1(ActorEventRecord *record, void *list);
extern void OpForwardSeventeenTableLookups1(ActorEventRecord *record, void *list);
extern void OpForwardThreeValuesTwoFloats1(ActorEventRecord *record, void *list);
extern void OpForwardTwoLookupsWithResult2(ActorEventRecord *record, void *list);
extern void MaybeForwardTableLookupWithResult1(ActorEventRecord *record, void *list);
extern void MaybeForwardIntFloatPair1(ActorEventRecord *record, void *list);
extern void OpForwardActorField0x17AndExtraDataShortField0x56(ActorEventRecord *record, void *list);
extern void OpForwardFiveLookupsTwoFloats1(ActorEventRecord *record, void *list);
extern void OpForwardThreeLookupsOneFloatClampNegative1(ActorEventRecord *record, void *list);
extern void OpForwardThreeLookupsOneFloatClampNegative2(ActorEventRecord *record, void *list);
extern void OpForwardIntVec3Float1(ActorEventRecord *record, void *list);
extern void OpForwardIntVec3Float2(ActorEventRecord *record, void *list);
extern void OpForwardTwoLookupsWithOffsetAndResult1(ActorEventRecord *record, void *list);
extern void OpForwardIntVec3Float3(ActorEventRecord *record, void *list);
extern void OpForwardIntVec3Float4(ActorEventRecord *record, void *list);
extern void OpForwardTwoLookupsWithResult1(ActorEventRecord *record, void *list);
extern void OpAppendMotionTrailHistoryEntries(ActorEventRecord *record, void *list);
extern void OpSetTrailBufferPairKindsAndMode(ActorEventRecord *record, void *list);
extern void OpAppendTrailBufferEntry(ActorEventRecord *record, void *list);
extern void OpResetTrailBufferAndComputeScale(ActorEventRecord *record, void *list);
extern void OpForwardLookupPairResultToActorExtraDataVec3Field0x54(ActorEventRecord *record, void *list);
extern void OpForwardRenderSlotAndTwoFloats1(ActorEventRecord *record, void *list);
extern void OpForwardRenderSlotAndTwoValues1(ActorEventRecord *record, void *list);
extern void MaybeForwardActorExtraDataAngle0x14FromDegrees(ActorEventRecord *record, void *list);
extern void OpTestBitFlagInRecordArray1(ActorEventRecord *record, void *list);
extern void MaybeInitOwnerHandleAndForwardResolvedOffset(ActorEventRecord *record, void *list);

void (*g_actorInitValueHandlers[508])(ActorEventRecord *record, void *list) = {
    MaybeInitOwnerHandleAndForwardResolvedOffset, /* 0 */
    MaybeForwardRandomToDestField0x10, /* 1 */
    OpTestBitFlagInRecordArray1, /* 2 */
    MaybeSetBitFlagInRecordArray1, /* 3 */
    Nop_8013521C, /* 4 */
    Nop_80135218, /* 5 */
    OpClearBitFlagInRecordArray1, /* 6 */
    MaybeForwardSetActorFlagsAndField0x18, /* 7 */
    fn_8002A110, /* 8 */
    Thunk_80029FD4, /* 9 */
    OpForwardOwnerFieldConditionalCall1, /* 10 */
    MaybeForwardSetActorFlag0x40Field0x16, /* 11 */
    MaybeForwardClearActorFlag0xC0Field0x16, /* 12 */
    OpGetMappedPressedButtonValue, /* 13 */
    OpGetMappedHeldButtonValue, /* 14 */
    MaybeForwardThreeValuesWithSelf, /* 15 */
    MaybeCheckOwnerArrayElementFieldZero, /* 16 */
    OpGetRenderSlotHandle, /* 17 */
    MaybeCopyIndirectFieldOrZero1, /* 18 */
    MaybeSetBitFlagOnIndirectPtr1, /* 19 */
    MaybeClearBitFlagOnIndirectPtr1, /* 20 */
    OpSetVec3FieldViaIndirectPtr0x38, /* 21 */
    MaybeSetIndirectFloatField0x38, /* 22 */
    MaybeSetIndirectFloatField0x3C, /* 23 */
    MaybeSetIndirectFloatField0x40, /* 24 */
    MaybeForwardAllocActor, /* 25 */
    MaybeForwardPoolFieldToReleaseNode, /* 26 */
    OpSetActorFieldBitsAndRegisterRenderSlotHandle, /* 27 */
    MaybeForwardActorField0x1ABits, /* 28 */
    MaybeSetActorSubStateByte0x4, /* 29 */
    OpSetInnerRecordCallbacksAndClearField0x8, /* 30 */
    MaybeSetActorSubStateWord0x0, /* 31 */
    MaybeSetActorExtraDataScaledPositionFields0x10, /* 32 */
    OpRelinkActorPoolNode, /* 33 */
    OpInitActorExtraDataPositionFields, /* 34 */
    MaybeRotateAndSetActorExtraDataOrientationFields, /* 35 */
    MaybeSetActorExtraDataOrientationVectorFields, /* 36 */
    OpSetActorExtraDataShortTriple0x10, /* 37 */
    MaybeForwardExtraDataField0x0, /* 38 */
    OpSetActorExtraDataVec3Field0x18, /* 39 */
    MaybeSetActorSubStateByte0x5, /* 40 */
    MaybeForwardExtraDataSetFlags0x6, /* 41 */
    MaybeForwardExtraDataClearFlags0x6, /* 42 */
    OpSetActorExtraDataFourFloatField0x10, /* 43 */
    OpSetActorExtraDataFourFloatField0x20, /* 44 */
    OpTransformActorExtraDataVec3Pair, /* 45 */
    OpSetActorMessageTexCacheSlot, /* 46 */
    MaybeSpawnActorFromList, /* 47 */
    OpSetActorExtraDataFloatField0xC, /* 48 */
    OpSetActorExtraDataRotationMatrix3x3Fields, /* 49 */
    OpCopyActorManagerLookupFieldsToExtraData, /* 50 */
    MaybeForwardExtraDataField0x6Bit, /* 51 */
    MaybeForwardResolvedOffsetToHelper0x10, /* 52 */
    OpForwardPtrTwoValues1, /* 53 */
    OpBuildQuantizedColorEntry, /* 54 */
    OpStoreQuantizedColorByFlag, /* 55 */
    MaybeSetVec3FieldViaIndirectPtr0x30, /* 56 */
    MaybeSetIndirectFloatField0x28, /* 57 */
    MaybeSetIndirectFloatField0x2C, /* 58 */
    MaybeSetVec3FieldViaIndirectPtr0x10, /* 59 */
    MaybeSetVec3FieldViaIndirectPtr0x1C, /* 60 */
    MaybeForwardSpawnActorFromPool, /* 61 */
    MaybeForwardIntAdd, /* 62 */
    MaybeForwardIntSub, /* 63 */
    MaybeForwardFloatAdd, /* 64 */
    MaybeForwardFloatSub, /* 65 */
    MaybeForwardIntMul, /* 66 */
    MaybeForwardIntDiv, /* 67 */
    MaybeForwardFloatMul, /* 68 */
    MaybeForwardFloatDiv, /* 69 */
    MaybeSetSlotScaleFromIndex, /* 70 */
    MaybeForwardFloatToIntCast, /* 71 */
    MaybeAllocRenderSlotEntry, /* 72 */
    OpForwardRenderSlotAndTwoValues1, /* 73 */
    OpForwardTwoValues1, /* 74 */
    OpForwardRenderSlotAndTwoFloats1, /* 75 */
    OpForwardRenderSlotMotionFromSlot, /* 76 */
    OpForwardLookupPairResultToActorExtraDataVec3Field0x54, /* 77 */
    MaybeForwardTwoValuesOffsetAndVec3WithResult1, /* 78 */
    OpAppendTrailBufferEntry, /* 79 */
    OpSetTrailBufferPairKindsAndMode, /* 80 */
    OpAppendMotionTrailHistoryEntries, /* 81 */
    OpResetTrailBufferAndComputeScale, /* 82 */
    OpAddStatePositionOffsetToTarget, /* 83 */
    MaybeForwardTwoValuesResult1, /* 84 */
    OpGetIndirectU16ArrayField0x46, /* 85 */
    MaybeForwardThreeValuesAndResolvedOffset1, /* 86 */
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
    MaybeForwardValueToDestField0x10_1, /* 98 */
    MaybeForwardActorInitValue38, /* 99 */
    OpForwardIntShortFieldFloatAndInt1, /* 100 */
    OpForwardTwoValues2, /* 101 */
    MaybeForwardValueToDestField0x10_2, /* 102 */
    MaybeForwardActorInitValue37, /* 103 */
    OpSetChannelShortField0xC, /* 104 */
    OpForwardFourIntsAndSevenShortFields1, /* 105 */
    MaybeForwardResolvedOffsetCall1, /* 106 */
    MaybeForwardResolvedOffsetCall2, /* 107 */
    MaybeForwardSpawnParamsWithChannels, /* 108 */
    MaybeForwardActorInitValue26, /* 109 */
    MaybeForwardActorInitValue25, /* 110 */
    MaybeForwardThreeValuesResult1, /* 111 */
    Nop_8002B994, /* 112 */
    MaybeForwardSpawnParams1, /* 113 */
    MaybeForwardSpawnParams2, /* 114 */
    OpForwardTwoLookupsWithResult1, /* 115 */
    OpForwardIntVec3Float4, /* 116 */
    Nop_8002B990, /* 117 */
    Nop_8002B98C, /* 118 */
    MaybeForwardSpawnParams3, /* 119 */
    MaybeForwardSpawnParams4, /* 120 */
    OpForwardTwoValues3, /* 121 */
    MaybeCopyActorSubStateField0x14, /* 122 */
    MaybeForwardActorExtraDataAngle0x14FromDegrees, /* 123 */
    MaybeForwardActorInitValue18, /* 124 */
    MaybeForwardActorInitValue17, /* 125 */
    MaybeForwardActorInitValue16, /* 126 */
    MaybeForwardActorInitValue15, /* 127 */
    OpCopyArgsAndInvokeHandler, /* 128 */
    OpConfigurePadRepeatOrClear, /* 129 */
    OpBuildCenteredResolvedArrayDisplayObject, /* 130 */
    MaybeForwardActorInitValue30, /* 131 */
    MaybeForwardActorInitValue29, /* 132 */
    MaybeForwardExtraDataField0x8, /* 133 */
    MaybeForwardExtraDataField0x4WithFallback, /* 134 */
    MaybeForwardTableIndexedPointerAndTwoValues1, /* 135 */
    OpRequestGameStateTransition, /* 136 */
    MaybeForwardActorInitValue20, /* 137 */
    MaybeForwardActorInitValue19, /* 138 */
    Thunk_8002770C, /* 139 */
    OpAllocTaskAndApplySpawnTemplate, /* 140 */
    OpGetResolvedOffsetArrayElementPlusOne, /* 141 */
    MaybeForwardPoolFieldToReleaseNodeChain, /* 142 */
    MaybeForwardSpawnParams5, /* 143 */
    MaybeForwardActorInitValue14, /* 144 */
    MaybeForwardActorInitValue13, /* 145 */
    Thunk_8002B5E8, /* 146 */
    OpForwardIntVec3Float3, /* 147 */
    OpForwardTwoValues4, /* 148 */
    OpForwardPoolFieldValueAndThreeFloats1, /* 149 */
    OpForwardPoolFieldToArrayCopy, /* 150 */
    OpForwardThreeLookupsOneFloatClampNegative2, /* 151 */
    OpForwardFiveLookupsTwoFloats1, /* 152 */
    OpForwardScaledAngleParams1, /* 153 */
    MaybeForwardValueToDestField0x10_3, /* 154 */
    OpForwardConditionalCall4, /* 155 */
    Nop_8013615C, /* 156 */
    MaybeForwardActorInitValue36, /* 157 */
    MaybeForwardActorInitValue12, /* 158 */
    OpForwardTwoValues5, /* 159 */
    OpForwardTwoValues6, /* 160 */
    MaybeForwardSoundParams7, /* 161 */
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
    MaybeSetGameContextByte0x2F0, /* 177 */
    OpForwardAxisAngleToActorManagerRotation, /* 178 */
    OpForwardPtrThreeFloats1, /* 179 */
    OpForwardActorPairWithBuiltVec3, /* 180 */
    OpForwardActorPair, /* 181 */
    OpForwardActorVecAndFloatToField0x300Group, /* 182 */
    MaybeForwardAspectRatio, /* 183 */
    OpScaleActorField0x160IntoField0x164, /* 184 */
    MaybeForwardActorPoolValue, /* 185 */
    OpForwardGlobalTwoValues1, /* 186 */
    OpForwardActorTwoScaledFloatsOneFloat1, /* 187 */
    OpClearActorExtraDataFlagBit0x40000000, /* 188 */
    OpSetActorExtraDataIntFieldWithSignFlag0xC0, /* 189 */
    MaybeGetActorExtraDataField2, /* 190 */
    MaybeGetActorExtraDataField, /* 191 */
    MaybeApplyVec3AndFixedAxisToBaseFields1, /* 192 */
    MaybeForwardSwapActorField0x17, /* 193 */
    MaybeForwardSpawnParams6, /* 194 */
    MaybeForwardSpawnParams7, /* 195 */
    OpForwardVec3AndOneValue1, /* 196 */
    Thunk_8002D420, /* 197 */
    OpFindNthActorByTypeField0x16, /* 198 */
    MaybeForwardOneValue2, /* 199 */
    OpForwardOneValue1, /* 200 */
    MaybeForwardTwoValuesResult2, /* 201 */
    OpAllocTaskAndApplySpawnTemplateInlineQuantized1, /* 202 */
    OpSpawnTaskWithResolvedOffset, /* 203 */
    MaybeForwardThreeValues1, /* 204 */
    OpSetIndexedChannelFloatField0x4C, /* 205 */
    OpSetActorExtraDataVec3AndAngleField0x1C, /* 206 */
    MaybeForwardConditionalCall2, /* 207 */
    MaybeForwardConditionalCall1, /* 208 */
    Thunk_80027670, /* 209 */
    Thunk_8002764C, /* 210 */
    OpForwardPtrIntFloat1, /* 211 */
    MaybeForwardValueToDestField0x10_4, /* 212 */
    MaybeSetLevelDataFlagByte, /* 213 */
    MaybeGetGrowStateProgressComplete, /* 214 */
    Nop_8002E668, /* 215 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB2, /* 216 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2, /* 217 */
    MaybeForwardSoundParams1, /* 218 */
    MaybeSpawnActorWithColor2, /* 219 */
    OpForwardIntTwoFloats4, /* 220 */
    OpSetActorSubStateVec2AndClearFlags, /* 221 */
    OpForwardIntTwoFloats3, /* 222 */
    OpSetActorExtraDataNegatedXYAndWord0x10, /* 223 */
    MaybeForwardActorExtraDataPtrEvent, /* 224 */
    OpForwardThreeLookupsOneFloatClampNegative1, /* 225 */
    MaybeForwardValueToDestField0x10_5, /* 226 */
    OpForwardTwoValues15, /* 227 */
    MaybeForwardParams3_1, /* 228 */
    MaybeForwardActorInitValue28, /* 229 */
    MaybeForwardActorInitValue27, /* 230 */
    MaybeForwardActorInitValue22, /* 231 */
    MaybeForwardActorInitValue21, /* 232 */
    MaybeForwardResolvedOffsetCall3, /* 233 */
    MaybeForwardActorInitValue24, /* 234 */
    MaybeForwardActorInitValue23, /* 235 */
    MaybeForwardResolvedOffsetCall4, /* 236 */
    MaybeForwardResolvedOffsetCall5, /* 237 */
    OpApplyActorFlagAndSetExtraDataShortField0x1C, /* 238 */
    OpForwardIndexToHelper, /* 239 */
    OpToggleGameSystemFlag0x400, /* 240 */
    OpAllocTaskWithRateBlockAndSpawnTemplate, /* 241 */
    Nop_8013615C, /* 242 */
    MaybeForwardSpawnEffectParams, /* 243 */
    OpForwardTwoValues16, /* 244 */
    MaybeForwardIntFloatPair1, /* 245 */
    Thunk_8002E5C8, /* 246 */
    MaybeForwardTableLookupScaledFloat8, /* 247 */
    MaybeForwardTableLookupScaledFloat7, /* 248 */
    MaybeForwardTableLookupWithResult1, /* 249 */
    OpForwardThreeValuesOneFloat1, /* 250 */
    OpSetActorManagerPositionFromRotatedOffset, /* 251 */
    OpForwardTableLookupThreeVectors, /* 252 */
    MaybeForwardParams3_2, /* 253 */
    MaybeRequestPicwickTransition, /* 254 */
    MaybeQueueActorSpawnB, /* 255 */
    OpSetActorExtraDataField0x1CPacked, /* 256 */
    Thunk_8002E28C, /* 257 */
    MaybeForwardTableLookupScaledFloat4, /* 258 */
    MaybeForwardTableLookupScaledFloat3, /* 259 */
    MaybeForwardTableLookupScaledFloat2, /* 260 */
    OpForwardTableLookupScaledFloat1, /* 261 */
    OpForwardTwoLookupsWithResult2, /* 262 */
    MaybeForwardLevelTransitionFields0x94, /* 263 */
    MaybeForwardSpawnEffectParams2, /* 264 */
    MaybeForwardIntTwoFloats1, /* 265 */
    MaybeForwardIntThreeFloats4, /* 266 */
    OpForwardTwoValues17, /* 267 */
    OpSetSlotByteField0x70, /* 268 */
    OpForwardParams3_3, /* 269 */
    MaybeUpdateLevelTallySoundAndCounter, /* 270 */
    OpForwardThreeFloats1, /* 271 */
    OpForwardThreeValuesTwoFloats1, /* 272 */
    OpForwardIntEvent4, /* 273 */
    MaybeSetGameContextByte0x38D, /* 274 */
    MaybeRequestShopTransition, /* 275 */
    MaybeForwardTableLookupScaledFloat9, /* 276 */
    OpForwardSeventeenTableLookups1, /* 277 */
    OpForwardFiveFloatsWithScaledPair1, /* 278 */
    OpForwardOneLookupWithResult1, /* 279 */
    OpForwardTwoValues18, /* 280 */
    MaybeForwardValueToDestField0x10_6, /* 281 */
    OpForwardTwoValues19, /* 282 */
    MaybeForwardValueToDestField0x10_7, /* 283 */
    MaybeForwardActorInitValue11, /* 284 */
    MaybeForwardValueToDestField0x10_8, /* 285 */
    OpForwardTwoValues20, /* 286 */
    MaybeRequestSoundTestTransition, /* 287 */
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
    MaybeForwardActorInitValue9, /* 299 */
    OpForwardTwoValues22, /* 300 */
    MaybeForwardActorInitValue8, /* 301 */
    MaybeForwardValueToDestField0x10_9, /* 302 */
    MaybeForwardValueToDestField0x10_10, /* 303 */
    OpRecordLevelTransitionValueSlot, /* 304 */
    MaybeForwardValueToDestField0x10_11, /* 305 */
    OpForwardTwoLookupsWithOffsetAndResult1, /* 306 */
    OpForwardIntVec3Float2, /* 307 */
    OpForwardIntVec3Float1, /* 308 */
    OpForwardActorExtraDataFloatField0x68, /* 309 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB1, /* 310 */
    OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1, /* 311 */
    MaybeForwardSoundParams2, /* 312 */
    MaybeSpawnActorExtended2, /* 313 */
    MaybeForwardSoundParams3, /* 314 */
    MaybeSpawnActorWithColor, /* 315 */
    MaybeForwardSoundParams4, /* 316 */
    MaybeSpawnActorExtended1, /* 317 */
    MaybeRotateAndNormalizeBaseVectorsAndSetFlag1, /* 318 */
    Nop_8013615C, /* 319 */
    OpForwardIntIntFloatInt1, /* 320 */
    MaybeRequestGashaponTransition, /* 321 */
    OpForwardActorSoundEventFromSlot, /* 322 */
    OpForwardTwoValuesSwitch1, /* 323 */
    Thunk_8002DC04, /* 324 */
    OpForwardLookupToSetCurrentActorContext, /* 325 */
    OpDispatchActorExtraDataField0x1C, /* 326 */
    OpForwardSlotGroundPosition, /* 327 */
    Nop_8013615C, /* 328 */
    MaybeDispatchOneArgByFlag1, /* 329 */
    Thunk_8002ABF4, /* 330 */
    OpForwardFourLookupsWithResult1, /* 331 */
    OpAdvanceStateByteAndStorePayload0x150, /* 332 */
    MaybeForwardArraySlotField0x94, /* 333 */
    OpIncrementSoundCategoryCounter, /* 334 */
    OpForwardSixLookups1, /* 335 */
    Thunk_8002D9B4, /* 336 */
    OpForwardTwoLookupsScaledFloat1, /* 337 */
    OpForwardTwoLookupsScaledFloat2, /* 338 */
    MaybeForwardTwoValuesAndArrayPtr, /* 339 */
    OpForwardTwoLookupsScaledFloatWithResult1, /* 340 */
    OpForwardFourValues2, /* 341 */
    OpForwardVec3AndTwoValues1, /* 342 */
    OpForwardTwoValues23, /* 343 */
    MaybeRequestScorecardTransition, /* 344 */
    OpRequestScorecardTransition, /* 345 */
    Thunk_8002D730, /* 346 */
    MaybeForwardThreeValues2, /* 347 */
    Thunk_8002D6E0, /* 348 */
    MaybeForwardValueToDestField0x10_12, /* 349 */
    MaybeForwardValueToDestField0x10_13, /* 350 */
    OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter, /* 351 */
    Thunk_8002D68C, /* 352 */
    OpForwardTableLookupByCode, /* 353 */
    OpForwardTwoValues24, /* 354 */
    OpForwardTwoValues25, /* 355 */
    MaybeForwardParams3_4, /* 356 */
    MaybeForwardActorInitValue34, /* 357 */
    MaybeForwardActorInitValue33, /* 358 */
    MaybeForwardActorInitValue32, /* 359 */
    MaybeForwardValueToDestField0x10_14, /* 360 */
    MaybeForwardParams3_5, /* 361 */
    Nop_8013615C, /* 362 */
    MaybeForwardActorManagerFieldValueAndVec3_1, /* 363 */
    OpGetActorManagerElementField0x70Component, /* 364 */
    MaybeForwardActorInitValue3, /* 365 */
    OpForwardValueFloatAndTwoValues1, /* 366 */
    MaybeForwardParams3_6, /* 367 */
    OpForwardValueAndFloat1, /* 368 */
    MaybeRequestVsSetupTransition, /* 369 */
    MaybeForwardCurrentPlayerIndex, /* 370 */
    MaybeForwardFloatResult1, /* 371 */
    MaybeForwardConfigureRenderSlot, /* 372 */
    OpForwardVec3AndOneFloat1, /* 373 */
    OpForwardVec3AndFourFloats1, /* 374 */
    OpForwardTwoValues26, /* 375 */
    OpForwardTwoValues27, /* 376 */
    OpForwardTwoValues28, /* 377 */
    MaybeForwardSpawnParams, /* 378 */
    OpForwardActorSixFloatArray1, /* 379 */
    MaybeSetLevelDataField0x85F8, /* 380 */
    OpSetActorManagerSlotAndMaskField0x10, /* 381 */
    OpForwardTwoValues29, /* 382 */
    MaybeForwardIntEvent6, /* 383 */
    MaybeForwardIntEvent5, /* 384 */
    MaybeForwardValueToDestField0x10_15, /* 385 */
    OpGetSlotByteField0x84, /* 386 */
    OpForwardTwoValues30, /* 387 */
    MaybeForwardActorInitValue31, /* 388 */
    MaybeConfigureRenderSlotFromCtx, /* 389 */
    OpForwardActorExtraDataFloatField0x78, /* 390 */
    MaybeForwardSoundParams5, /* 391 */
    MaybeForwardActorInitValue6, /* 392 */
    MaybeForwardActorInitValue35, /* 393 */
    OpForwardIntFloatWithZeros1, /* 394 */
    MaybeForwardSoundParams6, /* 395 */
    OpForwardTwoValues31, /* 396 */
    OpForwardFourValues3, /* 397 */
    OpForwardTwoValues32, /* 398 */
    MaybeForwardIndirectFieldTwoValuesAndFloat1, /* 399 */
    OpSetTaskAngleField0x78AndCallbackField0x14, /* 400 */
    OpApplyAxisAngleRotationToTaskSlots, /* 401 */
    OpForwardPtrFloat1, /* 402 */
    OpSetActorExtraDataBitFlag0x1F, /* 403 */
    OpForwardIntEvent3, /* 404 */
    OpForwardIntThreeFloats1, /* 405 */
    OpInstallEasedValueInterpolator, /* 406 */
    MaybeQueueActorSpawnA, /* 407 */
    OpForwardTwoValues33, /* 408 */
    OpForwardTwoValuesAndThreeFloats1, /* 409 */
    OpForwardTwoValuesFiveFloatsAndValue1, /* 410 */
    MaybeForwardExtraDataFloatField0x2C, /* 411 */
    OpForwardTwoVec3sAndTwoValues1, /* 412 */
    MaybeForwardValueToDestField0x10_16, /* 413 */
    OpForwardValueAndRouteResolvedSoundSource, /* 414 */
    MaybeForwardValueToDestField0x10_17, /* 415 */
    MaybeForwardActorInitValue2, /* 416 */
    MaybeForwardLevelTransitionFlagBits0x96, /* 417 */
    OpSetActorResultFromGameStateThunk, /* 418 */
    MaybeForwardSpawnParams8, /* 419 */
    MaybeForwardValueToDestField0x10_18, /* 420 */
    OpReadTableField, /* 421 */
    MaybeForwardConditionalExtraDataField0x78, /* 422 */
    OpSetActorExtraDataFlagBit0x40000000, /* 423 */
    MaybeForwardGlobalThreeValues2, /* 424 */
    OpForwardGlobalThreeValues1, /* 425 */
    Nop_8013615C, /* 426 */
    OpUnlockBottleCapAndAdvanceMilestone, /* 427 */
    OpClearBottleCapUnlocked, /* 428 */
    OpTestBottleCapUnlocked, /* 429 */
    OpOrSoundEngineField, /* 430 */
    MaybeGetIndirectU16ArrayField0x94, /* 431 */
    OpSetMessageTexCacheSlotField0x8, /* 432 */
    OpForwardIntTwoFloats2, /* 433 */
    MaybeForwardIntThreeFloats2, /* 434 */
    Nop_8013615C, /* 435 */
    MaybeForwardValueToDestField0x10_19, /* 436 */
    OpForwardFourValues1, /* 437 */
    OpForwardActorInitValueWithResolvedOffsetAlt, /* 438 */
    OpForwardActorInitValueWithResolvedOffset, /* 439 */
    MaybeInitSecondGrowState, /* 440 */
    OpSetActorManagerRotationFromEulerAngles, /* 441 */
    OpOrActorExtraDataFlagBits, /* 442 */
    OpAndcActorExtraDataFlagBits, /* 443 */
    MaybeSetGlobalStateFlagByte, /* 444 */
    OpForwardConditionalCall3, /* 445 */
    OpTrySpendClampedCounterField0x13D8, /* 446 */
    MaybeForwardActorInitValue, /* 447 */
    MaybeRequestBottleCapTransition, /* 448 */
    OpOrChainElementFieldAlt, /* 449 */
    OpOrChainElementField, /* 450 */
    OpForwardFlagsToChain, /* 451 */
    OpAccumulateVec3Field0x38, /* 452 */
    MaybeForwardUnlockRecordFlagCheck, /* 453 */
    OpForwardTwoValues34, /* 454 */
    MaybeSetUnlockRecordFlag1, /* 455 */
    MaybeSetUnlockRecordFlag3, /* 456 */
    OpAdvanceSoundEngineByteCountersAndNotify, /* 457 */
    MaybeForwardStartNewGameSetupWithSeed, /* 458 */
    OpStartChampionOrStrokePlayPreset, /* 459 */
    MaybeForwardStartNewGameSetup, /* 460 */
    MaybeForwardUnlockByte0x156, /* 461 */
    MaybeForwardActorInitValue5, /* 462 */
    MaybeForwardValueToDestField0x10_21, /* 463 */
    MaybeForwardValueToDestField0x10_20, /* 464 */
    MaybeStoreEventStateByte, /* 465 */
    MaybeForwardActorInitValue10, /* 466 */
    MaybeResetCounterByte0x141, /* 467 */
    MaybeIncrementCounterByte0x141, /* 468 */
    MaybeForwardCounterByte0x141, /* 469 */
    MaybeForwardArraySlotField0x9C, /* 470 */
    OpForwardVec3, /* 471 */
    OpDispatchLevelDataField, /* 472 */
    MaybeForwardLevelDataParams1, /* 473 */
    MaybeForwardLevelDataParams2, /* 474 */
    MaybeForwardLevelDataParams3, /* 475 */
    OpForwardVec3FromLevelData, /* 476 */
    OpSetLevelTransitionByte, /* 477 */
    MaybeForwardActorField0x16, /* 478 */
    MaybeForwardActorField0x17, /* 479 */
    MaybeForwardActorInitValue4, /* 480 */
    OpForwardAmbientSoundChannelIfEnabled, /* 481 */
    OpSelectLevelTransitionCandidates, /* 482 */
    OpReadSoundEngineField, /* 483 */
    OpCheckSoundEngineKeyCache, /* 484 */
    OpSetActorManagerVec3Field, /* 485 */
    MaybeForwardIntThreeFloats3, /* 486 */
    OpForwardZeroTwoValues1, /* 487 */
    MaybeApplyUnlockMask, /* 488 */
    MaybeGetSoundEngineField, /* 489 */
    MaybeShiftMessageChannelHistory, /* 490 */
    MaybeForwardActorInitValue7, /* 491 */
    MaybeForwardMessageChannelIsNine, /* 492 */
    MaybeSetLevelDataFloatField0x8600, /* 493 */
    OpForwardTwoValues35, /* 494 */
    MaybeForwardMessageChannelByte, /* 495 */
    OpRequestEndingTransition, /* 496 */
    MaybeForwardGameStateIndex, /* 497 */
    MaybeForwardEndingStateByte, /* 498 */
    MaybeForwardPrevGameStateIndex, /* 499 */
    OpForwardThreeValues, /* 500 */
    OpSpawnActorFromDirectionVector, /* 501 */
    OpForwardTwoValues36, /* 502 */
    MaybeForwardExtraDataStateByte0x7A, /* 503 */
    OpForwardTwoValues37, /* 504 */
    OpForwardValueAndRouteLanguageIndexedSoundSource, /* 505 */
    OpPlayUISoundAndRouteLanguageIndexedSoundSource, /* 506 */
    MaybeForwardLanguageToDestField0x10, /* 507 */
};
