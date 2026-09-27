#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GetLanguage.h"
#include <game/GameState.h>
#include <dolphin/mtx.h>
#include "game/ResolveRelOffsetEntry.h"
#include <dolphin/mtx.h>
#include "game/ActorCounterByte0x32.h"
#include "game/AllocTask.h"
#include "game/ApplySpawnTemplateToTask.h"
#include "game/CopyArrayElementField0x48.h"
#include "game/InterpolateEasedValue.h"
#include "game/RenderSlotFlags.h"
#include "game/BuildRotationMatrices.h"
#include "game/MtxRowConcat.h"
#include "game/ReleasePoolNodeFromScene.h"
#include "game/fn_80010C58.h"

#include "game/GetActorExtraDataIntField0x24.h"
#include "game/MaybeAppendActorHistoryEntry.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/SetActorExtraDataIntField0x28.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/fn_8002F4D0.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/fn_80037AC4.h"
#include "game/fn_80038044.h"
#include "game/fn_80038910.h"
#include "game/fn_80038DF8.h"
#include "game/fn_8008319C.h"
#include "game/fn_80083540.h"
#include "game/fn_80083B50.h"
#include "game/fn_800879C0.h"
#include "game/fn_80087FC0.h"
#include "game/fn_80088098.h"
#include "game/fn_8008A7D0.h"
#include "game/fn_8008A8B4.h"
#include "game/fn_8008C890.h"
#include "game/fn_8008CA48.h"
#include "game/fn_8008CAB0.h"
#include "game/fn_8008E9C0.h"
#include "game/fn_8008EA04.h"
#include "game/fn_8008EA6C.h"
#include "game/fn_8008F338.h"
#include "game/fn_8008F370.h"
#include "game/fn_80099744.h"
#include "game/fn_8009987C.h"
#include "game/fn_800A60C0.h"
#include "game/fn_800ABE98.h"
#include "game/fn_800ABF1C.h"
#include "game/fn_800BCBF8.h"
#include "game/Scene.h"
#include "game/OpForwardActorInitValue29.h"
#include "game/OpForwardActorInitValue30.h"
#include "game/OpForwardActorInitValue37.h"
#include "game/OpForwardActorInitValue38.h"
#include "game/OpForwardConditionalCall3.h"
#include "game/OpForwardConditionalCall4.h"
#include "game/OpForwardConfigureRenderSlot.h"
#include "game/OpForwardExtraDataFloatField0x2C.h"
#include "game/OpForwardFourValues2.h"
#include "game/OpForwardGlobalThreeValues1.h"
#include "game/OpForwardGlobalThreeValues2.h"
#include "game/OpForwardParams3_6.h"
#include "game/OpForwardPoolFieldToArrayCopy.h"
#include "game/OpForwardPtrIntFloat1.h"
#include "game/OpForwardSpawnParams7.h"
#include "game/OpForwardTwoValues2.h"
#include "game/OpForwardTwoValues26.h"
#include "game/OpForwardTwoValues32.h"
#include "game/OpForwardTwoValues37.h"
#include "game/OpForwardValueToDestField0x10_1.h"
#include "game/OpForwardValueToDestField0x10_11.h"
#include "game/OpForwardValueToDestField0x10_16.h"
#include "game/OpForwardValueToDestField0x10_19.h"
#include "game/OpForwardValueToDestField0x10_2.h"
#include "game/OpInstallEasedValueInterpolator.h"
#include "game/OpSetChannelBitField0x102.h"
#include "game/OpSetChannelFloatField0x50Conditional.h"
#include "game/OpSetChannelShortField0xC.h"
#include "game/OpToggleGameSystemFlag0x400.h"
#include "game/SetResultToCurrentLanguage.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"

typedef struct {
    void *primary;
    void *secondary;
} ChannelPair;

typedef struct {
    u8 pad_0x0[0x1F];
    u8 hi7 : 7;
    u8 lo1 : 1;
} ExtraDataTail0x1F;

typedef struct {
    s32 words[12];
} Block0x30;


  /* real signature (see game/
                           ReleasePoolNodeFromScene.c) differs, but this
                           generic wrapper still forwards a value the same way
                           as its unnamed-target siblings */
  /* real signature is
                           MaybeReleaseActorPoolNode(void **nodeRef) (game/
                           ReleaseActorPoolNode.c) - declared s32 here since
                           this generic wrapper forwards a raw value the same
                           way as its unnamed-target siblings */
#include "game/MaybeSpawnMarkerDecalSlot.h"
#include "game/ActorEventRecord.h"
#include "game/fn_800869F8.h"
#include "game/fn_8008699C.h"
#include "game/OpForwardActorInitValue31.h"
#include "game/OpForwardCurrentPlayerIndex.h"
#include "game/OpSetGameContextByte0x38D.h"
#include "game/ClassifySlotHeight.h"
#include "game/Nop_8007D640.h"
#include "game/GetActorExtraDataFloatField0x2C.h"
#include "game/GetActorSubStateFlagByte.h"
#include "game/GetActorExtraDataIntField0x28.h"
#include "game/fn_8007764C.h"
#include "game/fn_8007767C.h"
#include "game/fn_80077EBC.h"
#include "game/fn_80077F6C.h"
#include "game/fn_80078628.h"
#include "game/fn_8007CABC.h"
#include "game/fn_8007CB70.h"
#include "game/fn_8007CBF0.h"
#include "game/fn_8007D2A0.h"
#include "game/fn_8007D300.h"
#include "game/LookupAndStoreFieldPair.h"
#include "game/fn_8007D358.h"
#include "game/fn_8007D40C.h"
#include "game/fn_8007D4F0.h"
#include "game/WeightedRollTable.h"
#include "game/fn_80083E58.h"
#include "game/OpForwardActorInitValue32.h"
#include "game/OpForwardActorInitValue33.h"
#include "game/OpForwardActorInitValue34.h"
#include "game/OpForwardFloatResult1.h"
#include "game/OpForwardParams3_4.h"
#include "game/OpForwardParams3_5.h"
#include "game/OpForwardTableLookupByCode.h"
#include "game/OpAddWeightedRollOutcome.h"
#include "game/OpForwardTwoValues17.h"
#include "game/OpForwardTwoValues24.h"
#include "game/OpForwardTwoValues30.h"
#include "game/OpRollWeightedTable.h"
#include "game/OpForwardValueToDestField0x10_14.h"
#include "game/OpForwardValueToDestField0x10_4.h"
#include "game/OpForwardValueToDestField0x10_5.h"
#include "game/ForwardToFn8007D358.h"
#include "game/ForwardToNop8007D640.h"
#include "game/OpClearWeightedRollTables.h"
#include "game/DolphinRuntimeState.h"
#include "game/ResetTimedEventLog.h"
#include "game/fn_800776E8.h"
#include "game/fn_800798E0.h"
#include "game/sweep_800776DC.h"
#include "game/SetActorExtraDataIntField0x74.h"
#include "game/SetActorExtraDataFlag0x2At0x21.h"
#include "game/SetActorExtraDataByteField0x27.h"
#include "game/SetCurrentActorContext.h"
#include "game/OpForwardIndexToHelper.h"
#include "game/OpForwardParams3_3.h"
#include "game/OpForwardTwoValues14.h"
#include "game/OpForwardTwoValues33.h"
#include "game/ResetSpawnParamRecordCluster.h"
#include "game/NotifyActorSoundEvent.h"
#include "game/SetSharedFloatField0x4.h"
#include "game/SetSharedFloatField0x8.h"
#include "game/SetVec3State0xCC.h"
#include "game/fn_800603FC.h"
#include "game/fn_80060B64.h"
#include "game/fn_80060BEC.h"
#include "game/fn_80060DE8.h"
#include "game/fn_80060E20.h"
#include "game/fn_80060E58.h"
#include "game/fn_80060E90.h"
#include "game/fn_80060EC8.h"
#include "game/fn_80067514.h"
#include "game/fn_800675CC.h"
#include "game/SetFiveFloatGlobalFields.h"
#include "game/fn_80068DC0.h"
#include "game/fn_800748C0.h"
#include "game/fn_800748F0.h"
#include "game/fn_80074920.h"
#include "game/SetSharedBlobFieldTriple.h"
#include "game/fn_800830CC.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/sweep_80060BAC.h"
#include "game/OpForwardTableLookupScaledFloat2.h"
#include "game/OpForwardTableLookupScaledFloat3.h"
#include "game/OpForwardTableLookupScaledFloat4.h"
#include "game/OpForwardActorSoundEventFromSlot.h"
#include "game/OpForwardFloatEvent1.h"
#include "game/OpForwardFloatEvent2.h"
#include "game/OpForwardFloatTwoValues1.h"
#include "game/OpForwardIntEvent1.h"
#include "game/OpForwardIntEvent2.h"
#include "game/OpForwardIntEvent3.h"
#include "game/OpForwardIntEvent4.h"
#include "game/OpForwardSetExtraDataFlagBits0x1F.h"
#include "game/OpForwardSpawnParams8.h"
#include "game/OpForwardTableLookupScaledFloat1.h"
#include "game/OpForwardThreeFloats1.h"
#include "game/OpForwardTwoValues18.h"
#include "game/OpForwardTwoValues21.h"
#include "game/OpForwardTwoValues31.h"
#include "game/OpSetActorExtraDataBitFlag0x1F.h"
#include "game/fn_80060EFC.h"
#include "game/fn_8005AC24.h"
#include "game/fn_8005ACE4.h"
#include "game/fn_8005AD1C.h"
#include "game/fn_8005AD54.h"
#include "game/fn_8005AD8C.h"
#include "game/fn_8005ADF4.h"
#include "game/fn_8006312C.h"
#include "game/SetActorExtraDataByteField0x25.h"
#include "game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.h"
#include "game/OpForwardTableLookupScaledFloat5.h"
#include "game/OpForwardTableLookupScaledFloat6.h"
#include "game/OpForwardTableLookupScaledFloat7.h"
#include "game/OpForwardTableLookupScaledFloat8.h"
#include "game/OpForwardFloatTwoValues2.h"
#include "game/OpForwardParams3_2.h"
#include "game/OpForwardTableLookupThreeVectors.h"
#include "game/OpForwardThreeValuesOneFloat1.h"
#include "game/OpForwardTwoValues25.h"
#include "game/fn_8005ADB8.h"
#include "game/RenderSlotLink.h"
#include "game/fn_80057210.h"
#include "game/fn_8005B3BC.h"
#include "game/OpForwardParams3_1.h"
#include "game/OpForwardTwoValues15.h"
#include "game/Nop_8002E668.h"
#include "game/fn_8002E708.h"
#include "game/fn_80039784.h"
#include "game/fn_80039BAC.h"
#include "game/OpSpawnTaskWithResolvedOffset.h"
#include "game/OpFindNthActorByTypeField0x16.h"
#include <string.h>
#include "game/RenderSlotMotion.h"
#include "game/MaybeSpawnLinkedChildActor.h"
#include "game/SetSlotVec3Field.h"
#include "game/AppendActorExtraDataFields.h"
#include "game/fn_80049DC0.h"
#include "game/fn_80049E48.h"
#include "game/fn_80049ED0.h"
#include "game/fn_8004CF58.h"
#include "game/fn_8004D254.h"
#include "game/fn_8004EA90.h"
#include "game/fn_8004F478.h"
#include "game/SetActorField0x17AndExtraDataShortField0x56.h"
#include "game/AppendS32RingBufferEntry.h"
#include "game/StoreIndexedRingEntryAndField.h"
#include "game/fn_80074188.h"
#include "game/fn_800741E8.h"
#include "game/fn_80074248.h"
#include "game/AppendToFieldArray.h"
#include "game/fn_80140690.h"
#include "game/MotionTrailBuffer.h"
#include "game/SetActorExtraDataVec3Field0x54.h"
#include "game/GetActorExtraDataShortField0x2E.h"
#include "game/SinPoly.h"
#include "game/OpForwardTableLookupScaledFloat9.h"
#include "game/OpForwardIntIntFloatInt1.h"
#include "game/OpForwardRenderSlotMotionFromSlot.h"
#include "game/OpForwardSlotGroundPosition.h"
#include "game/OpForwardTwoValues1.h"
#include "game/OpForwardTwoValues27.h"
#include "game/OpForwardTwoValues28.h"
#include "game/OpForwardTwoValues4.h"
#include "game/OpForwardValueToDestField0x10_15.h"
#include "game/OpForwardValueToDestField0x10_3.h"

/**
 * @note Address: 0x8002C040
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to MaybeDecrementActorCounterByte0x32 (game/ActorCounterByte0x32.c, formerly fn_80037A9C) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue29(ActorEventRecord *unused, void *ctx) {
    MaybeDecrementActorCounterByte0x32(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C064
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to MaybeIncrementActorCounterByte0x32 (game/ActorCounterByte0x32.c, formerly fn_80037AB0) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue30(ActorEventRecord *unused, void *ctx) {
    MaybeIncrementActorCounterByte0x32(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C088
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * stack[-11..-8] raw (4 int args), then each of stack[-7..-4] and
 * stack[-3..-1]'s own +0x14 u16 field (7 more args, 11 total) to
 * fn_80037AC4 (target not independently landed - signature a working
 * guess from this call site), and stores the returned value into
 * record->result.
 */
void OpForwardFourIntsAndSevenShortFields1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) fn_80037AC4(
        argStack[-11], argStack[-10], argStack[-9], argStack[-8],
        *(u16 *) ((u8 *) argStack[-7] + 0x14), *(u16 *) ((u8 *) argStack[-6] + 0x14),
        *(u16 *) ((u8 *) argStack[-5] + 0x14), *(u16 *) ((u8 *) argStack[-4] + 0x14),
        *(u16 *) ((u8 *) argStack[-3] + 0x14), *(u16 *) ((u8 *) argStack[-2] + 0x14),
        *(u16 *) ((u8 *) argStack[-1] + 0x14));
}

/**
 * @note Address: 0x8002C110
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the selected tasks' unk0C to argSlots[-1] (index -1: all four).
 */
void OpSetChannelShortField0xC(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk0C = stack[-1];
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk0C = stack[-1];
    }
}

/**
 * @note Address: 0x8002C198
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to ReleasePoolNodeFromScene (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue37(ActorEventRecord *unused, void *ctx) {
    ReleasePoolNodeFromScene(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C1BC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls fn_8002F4D0(stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8002F4D0(stack[-1]);
}

/**
 * @note Address: 0x8002C1F0
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target now landed as
 * game/SetActorExtraDataShortField0x28.c's
 * MaybeSetActorExtraDataShortField0x28 (formerly fn_8002F538).
 */
void OpForwardTwoValues2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataShortField0x28((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C218
 * @note Size: 0x38
 * @note Match: 70.36% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards stack[-4] (actor), stack[-3]'s own +0x14 u16 field, stack[-1],
 * and stack[-2] (float) to MaybeAppendActorHistoryEntry (game/
 * MaybeAppendActorHistoryEntry.c, formerly fn_8002F544) - real 4-arg
 * order confirmed via ground-truth disasm.
 *
 * 5 real word diffs (raw_bytes_match) - MaybeAppendActor
 * HistoryEntry's own shared header needed its real, natural-width
 * parameter types (`u16`/`s32`, not `s16`/`s8` - a narrower prototype
 * forces a real, extra sign-extension instruction at this call site
 * retail doesn't have; fixed, was the bulk of an earlier regression).
 * Remaining diff is a plain register-allocation tie: retail evaluates
 * `c` (the float) before the field/`b` reads despite `c` being the LAST
 * formal parameter. Tried both a named `c`-only local and all 4 args as
 * separate named locals declared in retail's own exact evaluation order
 * (actor, c, a, b) - byte-identical output either way, still reordered:
 * MWCC's -O4 schedules these side-effect-free reads by its own dataflow
 * heuristic regardless of source statement order. Not chased further.
 */
void OpForwardIntShortFieldFloatAndInt1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    MaybeAppendActorHistoryEntry((void *) argStack[-4], *(u16 *) ((u8 *) argStack[-3] + 0x14), argStack[-1], *(f32 *) &argStack[-2]);
}

/**
 * @note Address: 0x8002C250
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to MaybeReleaseActorPoolNode (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue38(ActorEventRecord *unused, void *ctx) {
    MaybeReleaseActorPoolNode((void **) *(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C274
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AllocChildActorWithShapeRecordBuffer(stack[-1]) and stores the
 * result into dest->result (same "dest+0x10" result-buffer convention
 * as game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocChildActorWithShapeRecordBuffer(stack[-1]);
}

/**
 * @note Address: 0x8002C2A8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: same "dest+0x10" result-buffer convention as the
 * MaybeForwardValueToDestField0x10_N cluster, but calls
 * GetLanguage() directly instead of going through stack[-1].
 * Reached only through g_actorEventOpcodeTable.
 */
void SetResultToCurrentLanguage(ActorEventRecord *dest, void *stack) {
    dest->result = GetLanguage();
}

/**
 * @note Address: 0x8002C2D8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Target not independently landed. If stack[-1] is non-zero (an unsigned
 * compare in retail, so the real 1st param is a pointer, not s32), calls
 * fn_80010C58((void *) stack[-1], (u8 *) stack[-1] + 0x38) - the 2nd argument
 * is an address derived from the 1st, not an independent value.
 */
void OpForwardConditionalCall4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *ctx = (void *) stack[-1];

    if (ctx != NULL) {
        fn_80010C58(ctx, (u8 *) ctx + 0x38);
    }
}

/**
 * @note Address: 0x8002C308
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Sets or clears bit 0x400 of g_levelData's
 * own `+4` flags word, based on whether `stack[-1]` is non-zero.
 */
void OpToggleGameSystemFlag0x400(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-1] != 0) {
        *(u32 *) ((u8 *) g_levelData + 4) |= 0x400;
    } else {
        *(u32 *) ((u8 *) g_levelData + 4) &= ~0x400;
    }
}

/**
 * @note Address: 0x8002C33C
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If stack[-2] (actor) is non-NULL, calls InitCtxSubtypeAndAllocExtraData(actor, 0x42)
 * (target not independently landed - signature a working guess), then
 * if stack[-1] is nonzero writes it into actor's extra-data buffer
 * (+0x74) own +0x1C u16 field: if bit 0x8000 is set, only the low 15
 * bits are stored and extra-data +0x1F's bit 0 is also set; otherwise
 * the full value is stored as-is.
 */
void OpApplyActorFlagAndSetExtraDataShortField0x1C(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *actor = (void *) argStack[-2];
    s32 flags;

    if (actor == NULL) {
        return;
    }

    InitCtxSubtypeAndAllocExtraData(actor, 0x42);

    flags = argStack[-1];
    if (flags != 0) {
        if (flags & 0x8000) {
            *(u16 *) (*(u8 **) ((u8 *) actor + 0x74) + 0x1C) = flags & 0x7FFF;
            ((ExtraDataTail0x1F *) *(u8 **) ((u8 *) actor + 0x74))->lo1 = 1;
        } else {
            *(u16 *) (*(u8 **) ((u8 *) actor + 0x74) + 0x1C) = (u16) flags;
        }
    }
}

/**
 * @note Address: 0x8002C3C4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataIntField0x28.c's MaybeSetActorExtraDataIntField0x28.
 */
void OpForwardTwoValues26(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataIntField0x28((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C3EC
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3
 * {stack[-7], 0.0f (a constant), stack[-6]} and forwards it plus
 * stack[-8] (int), stack[-5..-2] (4 floats), and stack[-1] (int) to
 * fn_80099744 (target not independently landed - signature a working
 * guess from this call site), storing the returned value into
 * record->result.
 *
 * NOT byte-matched (4/27 words differ): retail loads the 0.0f
 * constant before the 4 forwarded floats, this compile loads it just
 * after them - a pure MWCC -O4 load-scheduling tie-break, not a logic
 * difference; every other instruction matches byte-for-byte.
 */
void OpForwardVec3AndFourFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;
    f32 b = *(f32 *) &argStack[-5];
    f32 c = *(f32 *) &argStack[-4];
    f32 d = *(f32 *) &argStack[-3];
    f32 e = *(f32 *) &argStack[-2];

    pos.x = *(f32 *) &argStack[-7];
    pos.y = 0.0f;
    pos.z = *(f32 *) &argStack[-6];

    record->result = (s32) fn_80099744(argStack[-8], &pos, b, c, d, e, argStack[-1]);
}

/**
 * @note Address: 0x8002C454
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3
 * {stack[-4], 0.0f (a constant), stack[-3]} and forwards it plus
 * stack[-5] (int), stack[-2] (float), and stack[-1] (int) to fn_8009987C
 * (target not independently landed - signature a working guess from
 * this call site), storing the returned value into record->result.
 *
 * NOT byte-matched (7/24 words differ): retail loads the 0.0f
 * constant one instruction earlier than this compile - a pure MWCC
 * -O4 load-scheduling tie-break, not a logic difference; every other
 * instruction matches byte-for-byte.
 */
void OpForwardVec3AndOneFloat1(ActorEventRecord *record, void *stack) {
    f32 y = 0.0f;
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-4];
    pos.y = y;
    pos.z = *(f32 *) &argStack[-3];

    record->result = (s32) fn_8009987C(argStack[-5], &pos, *(f32 *) &argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002C4B0
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: forwards 2 argSlots (a pointer and a value) into the
 * already-named MaybeConfigureRenderSlot, storing its return in
 * dest->result. Reached only through g_actorEventOpcodeTable. True
 * 100%. Graduated out of the sweep pile.
 */
void OpForwardConfigureRenderSlot(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) MaybeConfigureRenderSlot((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C4E8
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Builds a Vec3 from stack[-3]/stack[-2]/stack[-1] and forwards it plus
 * stack[-5]/stack[-4] to fn_8008C890 (target not independently landed -
 * signature a working guess from this call site).
 */
void OpForwardVec3AndTwoValues1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    fn_8008C890(argStack[-5], argStack[-4], &pos);
}

/**
 * @note Address: 0x8002C52C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to fn_8008CA48 (same shape as game/ForwardFourValues1.c).
 */
void OpForwardFourValues2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8008CA48(stack[-4], stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C560
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls fn_8008CAB0(stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_11(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8008CAB0(stack[-1]);
}

/**
 * @note Address: 0x8002C594
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Reads g_scene's own +0x58 field (a different field than the
 * +0x48/+0x74 ones read by game/FinishHitReaction.c and
 * game/CheckAndMarkSlotFlag.c) as the array base, forwards it plus 1 argSlots
 * value to the already-named MaybeCopyArrayElementField0x48
 * (game/CopyArrayElementField0x48.c), no result stored.
 */
void OpForwardPoolFieldToArrayCopy(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeCopyArrayElementField0x48(g_scene->spawnRecordTable, stack[-1]);
}

/**
 * @note Address: 0x8002C5C0
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_scene's own +0x58 field, stack[-4], and
 * stack[-3..-1] (3 floats) to fn_800A60C0 (target not independently
 * landed - signature a working guess from this call site).
 */
void OpForwardPoolFieldValueAndThreeFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_800A60C0((s32) g_scene->spawnRecordTable, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002C5FC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Reads g_scene's own +0x1C field and forwards it plus 2 argSlots
 * values (1 int, 1 float) to a 3-arg target, no result stored.
 *
 * NonMatching, 12/14 real word diffs, 4 bytes longer than retail (56 vs
 * 52) - a real structural gap, not yet investigated.
 */
void OpForwardPtrIntFloat1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSpawnMarkerDecalSlot((void *) g_scene->field0x1C, (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002C630
 * @note Size: 0x13C
 * @note Match: 89.13% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Confirmed as one of
 * the two real callers of ApplySpawnTemplateToTask (see that file's
 * own doc comment). `base` = stack[-4] is a struct with a pointer array
 * at +0x68 (indexed by stack[-3]) and an "initVec" Vec3 at +0x38.
 * Allocates a task via AllocTask(count=stack[-2], initVec=base+0x38,
 * tick=fn_80038044, userData=0, stride=0x70), stores it into
 * base's own +0x68 array slot, and if allocation succeeded, resolves
 * a spawn template via ResolveRelOffsetEntry(record->ownerPtr,
 * stack[-1]) and applies it to the task (ApplySpawnTemplateToTask),
 * then stores `base` into the task's own +0x0 field.
 *
 * Separately (unconditional on the AllocTask result - runs even if
 * task ended up NULL, matching retail exactly), if stack[-5] (a source
 * struct pointer) is non-NULL: computes 2 rate-of-change floats from
 * its own +0x20/+0x28/+0x2c/+0x34/+0x68/+0x70 fields and writes them
 * plus a constant (1.0f) into the task's own +0x7C/+0x80/+0x84
 * fields, then raw-copies a 0x30-byte (12-word) block from the source
 * struct's own +0x38 into `base`'s own +0x38.
 *
 * NOT byte-matched (24/85 words differ, complex function): the
 * AllocTask/ResolveRelOffsetEntry/ApplySpawnTemplateToTask setup and
 * most of the 12-word struct copy (0x38-0x64) already match retail
 * byte-for-byte. The remaining diff is (a) the 2 rate-of-change float
 * computations get scheduled differently around the 1.0f
 * constant load - a pure MWCC -O4 scheduling tie-break - and (b) the
 * 12-word copy's own load/store pairing groups differently (retail
 * groups words in 3s: pair+single repeating; this compile's `struct
 * { s32 words[12]; }` whole-struct-assignment groups them in plain
 * pairs of 2 instead) - tried a {s32,s32,s32}[4] struct shape too,
 * same result; the real source struct's field layout for this block
 * isn't recoverable from this call site alone.
 */
void OpAllocTaskWithRateBlockAndSpawnTemplate(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-4];
    s32 index = argStack[-3];
    void *task = AllocTask(argStack[-2], base + 0x38, fn_80038044, 0, 0x70);
    void *src;

    *(void **) (base + 0x68 + index * 4) = task;

    if (task != NULL) {
        ApplySpawnTemplateToTask(task, (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-1]));
        *(void **) task = base;
    }

    src = (void *) argStack[-5];
    if (src != NULL) {
        u8 *s = (u8 *) src;
        f32 v2c = *(f32 *) (s + 0x2C);
        f32 v20 = *(f32 *) (s + 0x20);
        f32 v68 = *(f32 *) (s + 0x68);
        f32 diff1 = v2c - v20;
        f32 v34 = *(f32 *) (s + 0x34);
        f32 v28 = *(f32 *) (s + 0x28);
        f32 v70 = *(f32 *) (s + 0x70);
        f32 rate1 = v68 * diff1;
        f32 c = 1.0f;
        f32 diff2 = v34 - v28;

        *(f32 *) ((u8 *) task + 0x7C) = rate1;

        {
            f32 rate2 = v70 * diff2;

            *(f32 *) ((u8 *) task + 0x80) = c;
            *(f32 *) ((u8 *) task + 0x84) = rate2;
        }

        *(Block0x30 *) (base + 0x38) = *(Block0x30 *) (s + 0x38);
    }
}

/**
 * @note Address: 0x8002C76C
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * Unless argSlots[-4] is set, sets the selected tasks' unk50[0] to
 * argSlots[-1] (index -1: all four).
 */
void OpSetChannelFloatField0x50Conditional(ActorEventRecord *dest, void *stackRaw) {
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
                    owner->tasks[i]->unk50[0] = value;
                    break;
                }
            }
        }
    } else if (owner->tasks[index] != NULL) {
        switch (stack[-4]) {
        case 0:
            owner->tasks[index]->unk50[0] = value;
            break;
        }
    }
}

/**
 * @note Address: 0x8002C82C
 * @note Size: 0x164
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same overall family
 * as game/ActorEventHandlerCluster_8002C040.c: if stack[-1] (actor) is non-NULL, allocates a
 * task via AllocTask(count=stack[-3], initVec=base+0x38 where
 * base=stack[-5], tick=fn_80038910, userData=(address of)fn_80038DF8,
 * stride=0x5C), stores it into base's own +0x68 array slot (indexed by
 * stack[-4]). On success, sets fixed +0x100/+0x104/+0x106 u16 constants,
 * resolves a spawn template via ResolveRelOffsetEntry(record->ownerPtr,
 * stack[-2]), copies a run of its fields into the task at various
 * offsets (2 of them scaled by 3.1415927f/180.0f), stores
 * `base` into the task's own +0x0, looks up a u16 via
 * g_scene's own +0x4C array (indexed by actor's own +0x14,
 * stride 8) into the task's own +0x8, and finally sets +0xC to a
 * fixed 0x10 constant.
 *
 * 2026-09 follow-up: applied the same fix a decomp-permuter search
 * found for sibling game/ActorEventHandlerCluster_8002C040.c (identical k1/k2 shape) -
 * hoisting `k2`'s DECLARATION (not its assignment) out one block level
 * to the same scope as `task`, while `k1` stays declared in its
 * original inner scope. This closed the whole f1/f2 register swap,
 * taking the function down to 2/90 raw instruction mismatches.
 *
 * KNOWN RESIDUAL: retail materializes the `*(u16*)(task+0xC)=0x10`
 * statement's constant (`li r0,0x10`) far ahead of its actual use,
 * interleaved between the two k1/k2 sda21 loads; this compile keeps it
 * at its natural position right before the eventual store - see
 * OpAllocTaskAndApplyExtendedSpawnFields2.c's own comment for the fuller writeup of what was tried
 * on this exact residual (same shape, not chased further here either).
 */
void OpAllocTaskAndApplyExtendedSpawnFields1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-5];
    s32 index = argStack[-4];
    u8 *actor = (u8 *) argStack[-1];

    if (actor != NULL) {
        f32 k2;
        u8 *task = (u8 *) AllocTask(argStack[-3], base + 0x38, fn_80038910, (s32) fn_80038DF8, 0x5C);

        *(void **) (base + 0x68 + index * 4) = task;

        if (task != NULL) {
            u8 *tmpl;
            f32 k1;

            *(u16 *) (task + 0x100) = 3;
            *(u16 *) (task + 0x104) = 6;
            *(u16 *) (task + 0x106) = 2;

            tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-2]);

            *(s32 *) (task + 0x34) = *(s32 *) (tmpl + 4);
            k1 = 3.1415927f;
            k2 = 180.0f;
            *(f32 *) (task + 0x5C) = *(f32 *) (tmpl + 8);
            *(f32 *) (task + 0x60) = *(f32 *) (tmpl + 0xC);
            *(f32 *) (task + 0x54) = *(f32 *) (tmpl + 0x10);
            *(f32 *) (task + 0x58) = *(f32 *) (tmpl + 0x14);
            *(f32 *) (task + 0x3C) = *(f32 *) (tmpl + 0x18);
            *(f32 *) (task + 0x44) = *(f32 *) (tmpl + 0x1C);
            *(f32 *) (task + 0x64) = *(f32 *) (tmpl + 0x20);
            *(f32 *) (task + 0x6C) = *(f32 *) (tmpl + 0x24);
            *(f32 *) (task + 0x70) = *(f32 *) (tmpl + 0x28);
            *(f32 *) (task + 0x78) = *(f32 *) (tmpl + 0x2C);
            *(f32 *) (task + 0x84) = k1 * *(f32 *) (tmpl + 0x30) / k2;
            *(f32 *) (task + 0x88) = k1 * *(f32 *) (tmpl + 0x34) / k2;
            *(f32 *) (task + 0xF0) = *(f32 *) (tmpl + 0x40);
            *(f32 *) (task + 0xF4) = *(f32 *) (tmpl + 0x44);
            *(f32 *) (task + 0xF8) = *(f32 *) (tmpl + 0x48);
            *(u16 *) (task + 0xA) = (u16) *(s32 *) (tmpl + 0x4C);
            *(void **) task = base;

            {
                u16 idx = *(u16 *) (actor + 0x14);
                void *ptr = g_scene->shapeTable->entries[idx].shape;

                *(u16 *) (task + 8) = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            *(u16 *) (task + 0xC) = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002C990
 * @note Size: 0xB8
 * @note Match: 97.87% (fuzzy)
 *
 * Same "channels" family as game/ActorEventHandlerCluster_8002772C.c (see that
 * file's header comment for the shared shape) and sibling of
 * game/ActorEventHandlerCluster_8002772C.c's bit-set variant, at a different
 * field (`+0x102` instead of `+0x18`), plus one extra guard: returns
 * immediately if `stack[-3]` itself (the channel-array's owner) is
 * NULL, checked once up front before the usual per-channel NULL
 * checks.
 *
 * NonMatching, 97.35% -> 97.87% fuzzy (2026-09-06, permuter-watcher pass):
 * applied the same fix already used on this file's own siblings (see
 * game/ActorEventHandlerCluster_8002772C.c's header comment) - a single
 * `void **pair` MUTATED in place (`pair = (void **) ((u8 *) pair + 8)`)
 * between the 1st and 2nd channel-pair reads, instead of 2 independently-
 * computed `ChannelPair *` pointers - gets MWCC to finally emit the real
 * runtime `addi` for the 2nd pair's base instead of folding it away,
 * closing the structural byte-length gap. Tried and rejected: computing
 * `pair1` as a single-constant `(ChannelPair *) (base + 0x70)` (folding
 * 0x68+8 by hand) - this reproduces the `addi`'s immediate but regresses
 * the match (95.28%), because retail's real shape reads the 2nd pair's
 * *primary* field through the ORIGINAL base register at a `+0x70`
 * immediate (not through the new pointer) and only uses the new pointer
 * for the *secondary* field's `+4` offset - a scheduling nuance the
 * mutated-`void**` form approximates better than either single-pointer
 * phrasing. Remaining diffs are all register-allocation tie-breaks
 * (DIFF_ARG_MISMATCH only, zero DIFF_DELETE/INSERT - confirmed via
 * objdiff-cli) - the same class already tried via decomp-permuter
 * (~3000 iterations, GC/2.7) on this file's siblings without finding
 * anything better; not independently re-chased here given the same
 * documented plateau class.
 */
void OpSetChannelBitField0x102(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index;
    void *target;

    if (base == NULL) {
        return;
    }

    index = stack[-2];

    if (index == -1) {
        void **pair = (void **) (base + 0x68);

        target = pair[0];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= stack[-1];
        }

        pair = (void **) ((u8 *) pair + 8);

        target = pair[0];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= stack[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0x102) |= stack[-1];
        }
    }
}

/**
 * @note Address: 0x8002CA48
 * @note Size: 0x154
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/ActorEventHandlerCluster_8002C040.c, except only +0x100 is set (fixed value 2, not
 * followed by the +0x104/+0x106 pair): if stack[-1] (actor) is
 * non-NULL, allocates a task via AllocTask(count=stack[-3],
 * initVec=base+0x38 where base=stack[-5], tick=fn_80038910,
 * userData=(address of)fn_80038DF8, stride=0x5C), stores it into
 * base's own +0x68 array slot (indexed by stack[-4]). On success, sets
 * +0x100=2, resolves a spawn template via
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-2]), copies a run of
 * its fields into the task at various offsets (2 of them scaled by
 * 3.1415927f/180.0f), stores `base` into the task's own +0x0,
 * looks up a u16 via g_scene's own +0x4C array (indexed by
 * actor's own +0x14, stride 8) into the task's own +0x8, and finally
 * sets +0xC to a fixed 0x10 constant.
 *
 * 2026-09 follow-up: a decomp-permuter search (tools/permuter_work)
 * found the real fix for what looked like a pure load-scheduling
 * tie-break - hoisting `k2`'s DECLARATION (not its assignment) out one
 * block level, to the same scope as `task`, while `k1` stays declared
 * in its original inner scope. This closed the whole f1/f2 register
 * swap and every downstream instruction it was shifting, taking the
 * function from 8/90 to 2/86 raw instruction mismatches. Same fix
 * ported to sibling game/ActorEventHandlerCluster_8002C040.c.
 *
 * KNOWN RESIDUAL: retail materializes the `*(u16*)(task+0xC)=0x10`
 * statement's constant (`li r0,0x10`) far ahead of its actual use (an
 * opportunistic scheduling hoist of an independent literal with no
 * dependency on anything nearby), interleaved between the two k1/k2
 * sda21 loads; this compile keeps it at its natural position right
 * before the eventual store. Tried moving the `k1`/`*(task+0x34)=...`
 * statement order relative to each other (made it worse, +1
 * instruction) and a fresh ~9800-iteration permuter run targeting just
 * this window (base/floor score 60, no improvement) - genuine
 * scheduler-heuristic plateau, not chased further this pass.
 */
void OpAllocTaskAndApplyExtendedSpawnFields2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-5];
    s32 index = argStack[-4];
    u8 *actor = (u8 *) argStack[-1];

    if (actor != NULL) {
        f32 k2;
        u8 *task = (u8 *) AllocTask(argStack[-3], base + 0x38, fn_80038910, (s32) fn_80038DF8, 0x5C);

        *(void **) (base + 0x68 + index * 4) = task;

        if (task != NULL) {
            u8 *tmpl;
            f32 k1;

            *(u16 *) (task + 0x100) = 2;

            tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-2]);

            *(s32 *) (task + 0x34) = *(s32 *) (tmpl + 4);
            k1 = 3.1415927f;
            k2 = 180.0f;
            *(f32 *) (task + 0x5C) = *(f32 *) (tmpl + 8);
            *(f32 *) (task + 0x60) = *(f32 *) (tmpl + 0xC);
            *(f32 *) (task + 0x54) = *(f32 *) (tmpl + 0x10);
            *(f32 *) (task + 0x58) = *(f32 *) (tmpl + 0x14);
            *(f32 *) (task + 0x3C) = *(f32 *) (tmpl + 0x18);
            *(f32 *) (task + 0x44) = *(f32 *) (tmpl + 0x1C);
            *(f32 *) (task + 0x64) = *(f32 *) (tmpl + 0x20);
            *(f32 *) (task + 0x6C) = *(f32 *) (tmpl + 0x24);
            *(f32 *) (task + 0x70) = *(f32 *) (tmpl + 0x28);
            *(f32 *) (task + 0x78) = *(f32 *) (tmpl + 0x2C);
            *(f32 *) (task + 0x84) = k1 * *(f32 *) (tmpl + 0x30) / k2;
            *(f32 *) (task + 0x88) = k1 * *(f32 *) (tmpl + 0x34) / k2;
            *(f32 *) (task + 0xF0) = *(f32 *) (tmpl + 0x40);
            *(f32 *) (task + 0xF4) = *(f32 *) (tmpl + 0x44);
            *(f32 *) (task + 0xF8) = *(f32 *) (tmpl + 0x48);
            *(u16 *) (task + 0xA) = (u16) *(s32 *) (tmpl + 0x4C);
            *(void **) task = base;

            {
                u16 idx = *(u16 *) (actor + 0x14);
                void *ptr = g_scene->shapeTable->entries[idx].shape;

                *(u16 *) (task + 8) = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            *(u16 *) (task + 0xC) = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002CB9C
 * @note Size: 0xBC
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Confirmed as the
 * other real caller of ApplySpawnTemplateToTask (see that file's own
 * doc comment). If stack[-1] (actor) is non-NULL, allocates a task via
 * AllocTask(count=stack[-3], initVec=base+0x38 where base=stack[-5],
 * tick=NULL, userData=0, stride=0x70), stores it into base's own
 * +0x68 array slot (indexed by stack[-4]). On success, resolves a
 * spawn template via ResolveRelOffsetEntry(record->ownerPtr,
 * stack[-2]), applies it (ApplySpawnTemplateToTask), stores `base`
 * into the task's own +0x0, and if the task's own +0xA field is still
 * zero, looks up a u16 via g_scene's own +0x4C array (indexed
 * by actor's own +0x14, stride 8) into the task's own +0x8. Finally
 * sets +0xC to a fixed 0xF constant.
 */
void OpAllocTaskAndApplySpawnTemplate(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-5];
    s32 index = argStack[-4];
    u8 *actor = (u8 *) argStack[-1];

    if (actor != NULL) {
        Task *task = AllocTask(argStack[-3], base + 0x38, NULL, 0, 0x70);

        *(void **) (base + 0x68 + index * 4) = task;

        if (task != NULL) {
            ApplySpawnTemplateToTask(task, (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-2]));
            task->owner = base;

            if (task->unk0A == 0) {
                u16 idx = *(u16 *) (actor + 0x14);
                void *ptr = g_scene->shapeTable->entries[idx].shape;

                task->unk08 = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            task->unk0C = 0xF;
        }
    }
}

/**
 * @note Address: 0x8002CC58
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If either stack[-4] (src) or stack[-5] (dst) is NULL, returns
 * immediately. Otherwise adds src's own Vec3 at +0x38/+0x3C/+0x40 plus
 * stack[-3..-1] into dst's own +0x38/+0x3C/+0x40.
 */
void OpAccumulateVec3Field0x38(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *src = (u8 *) argStack[-4];
    u8 *dst = (u8 *) argStack[-5];

    if (src == NULL) {
        return;
    }
    if (dst == NULL) {
        return;
    }

    *(f32 *) (dst + 0x38) = *(f32 *) (src + 0x38) + *(f32 *) &argStack[-3];
    *(f32 *) (dst + 0x3C) = *(f32 *) (src + 0x3C) + *(f32 *) &argStack[-2];
    *(f32 *) (dst + 0x40) = *(f32 *) (src + 0x40) + *(f32 *) &argStack[-1];
}

/**
 * @note Address: 0x8002CCA4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Builds a Vec3 from stack[-3]/stack[-2]/stack[-1] and forwards it plus
 * stack[-4] to fn_8008F338 (target not independently landed - signature
 * a working guess from this call site).
 */
void OpForwardVec3AndOneValue1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    fn_8008F338(argStack[-4], &pos);
}

/**
 * @note Address: 0x8002CCE4
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Target not independently landed. Forwards 4 argSlots values (2 int, 2
 * float) to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-6.c.
 */
void OpForwardSpawnParams7(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8008F370(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CD18
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Indexes into
 * g_scene's own array (stride 0x3A0) at stack[-2], reading a
 * 3-word block at that element's own +0x70, and selects one word by
 * stack[-1] (0/1/2) into record->result; any other selector value is a
 * no-op.
 */
void OpGetSceneElementField0x70Component(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 index = argStack[-2];
    s32 code = argStack[-1];
    u8 *base = (u8 *) &g_scene->views[index];

    switch (code) {
        case 0:
            record->result = *(s32 *) (base + 0);
            break;
        case 1:
            record->result = *(s32 *) (base + 4);
            break;
        case 2:
            record->result = *(s32 *) (base + 8);
            break;
    }
}

/**
 * @note Address: 0x8002CD78
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards stack[-2] and stack[-1] (float) to fn_8008E9C0 (target not
 * independently landed - signature a working guess from this call
 * site).
 */
void OpForwardValueAndFloat1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_8008E9C0(argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002CDA0
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards 3 argSlots values (2 int/pointer, 1 float) to a 3-arg target, no
 * result stored. Target not independently landed.
 */
void OpForwardParams3_6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8008EA04(stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CDD0
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * stack[-4] (int), stack[-3] (float), stack[-2] and stack[-1] (int) to
 * fn_8008EA6C (target not independently landed - signature a working
 * guess from this call site) and stores the returned value into
 * record->result.
 */
void OpForwardValueFloatAndTwoValues1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_8008EA6C(argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002CE14
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Target not independently landed. If stack[-1] is non-zero, calls
 * fn_800BCBF8(g_scene's own +0xC field, stack[-1]).
 */
void OpForwardConditionalCall3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-1] != 0) {
        fn_800BCBF8((s32) g_scene->activeView, stack[-1]);
    }
}

/**
 * @note Address: 0x8002CE48
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls fn_8008A7D0(stack[-1]) and stores the result into dest->result
 * (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_19(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_8008A7D0(stack[-1]);
}

/**
 * @note Address: 0x8002CE7C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards g_scene itself (the raw pointer, not a dereferenced field)
 * plus 3 argSlots values to a 4-arg target, no result stored. Target not
 * independently landed.
 */
void OpForwardGlobalThreeValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800ABE98(g_scene, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CEB0
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to fn_800ABF1C (same shape as
 * game/ForwardGlobalThreeValues1.c).
 */
void OpForwardGlobalThreeValues2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800ABF1C(g_scene, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CEE4
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is now landed as
 * game/GetActorExtraDataIntField0x24.c's
 * MaybeGetActorExtraDataIntField0x24 (formerly fn_8004A698).
 */
void OpForwardValueToDestField0x10_16(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeGetActorExtraDataIntField0x24((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002CF18
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Builds 2 Vec3s (v1 from stack[-6..-4], v2 from stack[-3..-1]) and
 * forwards them plus g_scene's own +0xC field, stack[-8], and
 * stack[-7] to fn_8008319C (target not independently landed - signature
 * a working guess from this call site).
 */
void OpForwardTwoVec3sAndTwoValues1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v1, v2;

    v1.x = *(f32 *) &argStack[-6];
    v1.y = *(f32 *) &argStack[-5];
    v1.z = *(f32 *) &argStack[-4];
    v2.x = *(f32 *) &argStack[-3];
    v2.y = *(f32 *) &argStack[-2];
    v2.z = *(f32 *) &argStack[-1];

    fn_8008319C(g_scene->activeView, argStack[-8], argStack[-7], &v1, &v2);
}

/**
 * @note Address: 0x8002CF84
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: reads the actor's own +0x2C float field (stack[-1]
 * is the actor pointer) into dest->result, truncated to s32. Reached
 * only through g_actorEventOpcodeTable.
 */
void OpForwardExtraDataFloatField0x2C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = (s32) *(f32 *) ((u8 *) actor + 0x2C);
}

/**
 * @note Address: 0x8002CFA8
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_scene's own +0xC field, stack[-8], stack[-7],
 * stack[-6..-2] (5 floats), and stack[-1] to fn_80083540 (target not
 * independently landed - signature a working guess from this call
 * site).
 */
void OpForwardTwoValuesFiveFloatsAndValue1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80083540((s32) g_scene->activeView, argStack[-8], argStack[-7], *(f32 *) &argStack[-6],
                *(f32 *) &argStack[-5], *(f32 *) &argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002CFF4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_scene's own +0xC field, stack[-5], stack[-4], and
 * stack[-3..-1] (3 floats) to fn_80083B50 (target not independently
 * landed - signature a working guess from this call site).
 */
void OpForwardTwoValuesAndThreeFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80083B50((s32) g_scene->activeView, argStack[-5], argStack[-4], *(f32 *) &argStack[-3],
                *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D034
 * @note Size: 0x2F8
 * @note Match: 97.55% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `iterBase` =
 * stack[-6] is a pointer-array base (each 4-byte slot's own +0x68 is
 * itself a task pointer, same shape as game/ActorEventHandlerCluster_8002C040.c's `base`).
 * `axisBase` = stack[-5] is a pointer whose +0x44/+0x50/+0x5C hold
 * per-axis Vec3s (used ONLY when stack[-4]==-1 - retail dereferences
 * these offsets from `axisBase` unconditionally there, even when
 * `axisBase` is NULL, a real latent retail bug faithfully preserved).
 * If stack[-6] is NULL, no-op.
 *
 * If stack[-4]==-1: for each of 4 slots in iterBase's own +0x68 array,
 * if the task pointer is non-NULL, builds 3 successive axis-angle
 * rotation matrices (X/Y/Z, from axisBase's own +0x44/+0x50/+0x5C axes
 * and stack[-3]/stack[-2]/stack[-1] angles in degrees, DEG2RAD-converted
 * via 3.1415927f/180.0f) and concatenates each into the task's
 * own +0xA0 matrix (fn_801402A8, applied in-place 3 times), then sets
 * the task's own +0x18 bit 0x10. This whole loop is duplicated
 * byte-for-byte for stack[-5]!=0 and stack[-5]==0 (both branches use
 * stack[-5] identically regardless) - retail's own real code shape, not
 * a simplification here.
 *
 * Otherwise (stack[-4] is a plain index): looks up iterBase's own +0x68
 * array at that index; if non-NULL, builds a combined X*Y*Z rotation
 * (fn_80142170/fn_801420F8/fn_80142080, each a single-axis rotation
 * builder - see game/BuildRotationMatrices.c) from stack[-3]/stack[-2]/
 * stack[-1] (DEG2RAD-converted the same way) and concatenates it into
 * the task's own +0xA0 matrix, then sets +0x18 bit 0x10. Again
 * duplicated byte-for-byte for the stack[-5]!=0/==0 split, with no
 * actual behavioral difference between the two copies.
 *
 * Improved from 748/760 bytes to 46/191 words (huge function, logic
 * and instruction shape confirmed correct via m2c cross-check, which
 * independently derived the identical control flow/field offsets).
 * Two real fixes landed:
 * 1. Retail's prologue uses a dynamic 16-byte stack-realignment idiom
 *    (`clrlwi`/`subfic`/`stwux`) reserving 0x70 bytes for its local
 *    `Mtx44`. Declaring the local `mtx` as an `AlignedMtx44`
 *    reproduces this exactly, instead of the plain 0x60-byte
 *    `stwu` frame this file previously had - this alone took the diff
 *    from "everything after the prologue differs" to "only a handful
 *    of real residuals remain."
 * 2. The `selector`-indexed lookup (`iterBase + selector*4 + 0x68`)
 *    hit the indexed-load-store plateau (OFFSET 0x68 >= STRIDE 4,
 *    remainder 0 since 0x68/4=0x1A exactly) - fixed via the documented
 *    recipe: cast `iterBase` to `u8 **` ONCE into a local, then index
 *    `tasks[selector + 0x1A]`, which restored retail's plain immediate
 *    `lwz ...,0x68(r3)` instead of the indexed `lwzx`.
 * Remaining gap is a register-rotation residual across `axisBase`/
 * `iter`/`task` (retail: r27=axisBase, r28/r29=task in the 2 branches;
 * several declaration-order variants tried, one improved 53->46 but
 * none closed it fully) plus a still-unexplained 4-byte length
 * difference - not chased further this pass.
 */
void OpApplyAxisAngleRotationToTaskSlots(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *iterBase = (u8 *) argStack[-6];
    u8 *axisBase = (u8 *) argStack[-5];
    s32 selector = argStack[-4];
    AlignedMtx44 mtx;

    if (iterBase == NULL) {
        return;
    }

    if (selector == -1) {
        s32 i;
        u8 *iter = iterBase;

        if (axisBase != NULL) {
            for (i = 0; i < 4; i++) {
                u8 *task = *(u8 **) (iter + 0x68);

                if (task != NULL) {
                    AxisAngleToMtx44(mtx.m, (f32 *) (axisBase + 0x44), 3.1415927f * *(f32 *) &argStack[-3] / 180.0f);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
                    AxisAngleToMtx44(mtx.m, (f32 *) (axisBase + 0x50), 3.1415927f * *(f32 *) &argStack[-2] / 180.0f);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
                    AxisAngleToMtx44(mtx.m, (f32 *) (axisBase + 0x5C), 3.1415927f * *(f32 *) &argStack[-1] / 180.0f);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
                    *(u16 *) (task + 0x18) |= 0x10;
                }
                iter += 4;
            }
        } else {
            iter = iterBase;
            for (i = 0; i < 4; i++) {
                u8 *task = *(u8 **) (iter + 0x68);

                if (task != NULL) {
                    AxisAngleToMtx44(mtx.m, (f32 *) (axisBase + 0x44), 3.1415927f * *(f32 *) &argStack[-3] / 180.0f);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
                    AxisAngleToMtx44(mtx.m, (f32 *) (axisBase + 0x50), 3.1415927f * *(f32 *) &argStack[-2] / 180.0f);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
                    AxisAngleToMtx44(mtx.m, (f32 *) (axisBase + 0x5C), 3.1415927f * *(f32 *) &argStack[-1] / 180.0f);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
                    *(u16 *) (task + 0x18) |= 0x10;
                }
                iter += 4;
            }
        }
        return;
    }

    if (axisBase != NULL) {
        u8 **tasks = (u8 **) iterBase;
        u8 *task = tasks[selector + 0x1A];

        if (task != NULL) {
            fn_80142170(mtx.m, 3.1415927f * *(f32 *) &argStack[-3] / 180.0f);
            fn_801420F8(mtx.m, 3.1415927f * *(f32 *) &argStack[-2] / 180.0f);
            fn_80142080(mtx.m, 3.1415927f * *(f32 *) &argStack[-1] / 180.0f);
            fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
            *(u16 *) (task + 0x18) |= 0x10;
        }
    } else {
        u8 **tasks = (u8 **) iterBase;
        u8 *task = tasks[selector + 0x1A];

        if (task != NULL) {
            fn_80142170(mtx.m, 3.1415927f * *(f32 *) &argStack[-3] / 180.0f);
            fn_801420F8(mtx.m, 3.1415927f * *(f32 *) &argStack[-2] / 180.0f);
            fn_80142080(mtx.m, 3.1415927f * *(f32 *) &argStack[-1] / 180.0f);
            fn_801402A8(task + 0xA0, task + 0xA0, mtx.m);
            *(u16 *) (task + 0x18) |= 0x10;
        }
    }
}

/**
 * @note Address: 0x8002D32C
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * `stack[-2]`'s own `+0x68` is a flat pointer array (same "channels" shape as
 * game/ActorEventHandlerCluster_8002772C.c, though this handler never
 * broadcasts - only ever installs into a single indexed slot); `stack[-1]`
 * selects which entry. Installs MaybeInterpolateEasedValue's own address
 * (game/InterpolateEasedValue.c - previously noted there as "likely
 * referenced only through a function-pointer table", now confirmed to be
 * exactly this table) into the selected channel's own `+0x14` field, with no
 * NULL check on the channel pointer before writing.
 */
void OpInstallEasedValueInterpolator(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void **channels = (void **) ((u8 *) stack[-2] + 0x68);
    void *target = channels[stack[-1]];

    *(void **) ((u8 *) target + 0x14) = (void *) MaybeInterpolateEasedValue;
}

/**
 * @note Address: 0x8002D350
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If stack[-3] is NULL, no-op. Otherwise looks up a task pointer at
 * stack[-3]'s own +0x68 array (indexed by stack[-2]); if that's NULL,
 * no-op. Otherwise stores stack[-1] (degrees, DEG2RAD-converted via
 * 3.1415927f/180.0f) into the task's own +0x78 float field,
 * and stores the address of fn_8008A8B4 (not called here, just its
 * address - target not independently landed) into the task's own
 * +0x14 field.
 */
void OpSetTaskAngleField0x78AndCallbackField0x14(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void **iterBase = (void **) argStack[-3];
    u8 *task;

    if (iterBase == NULL) {
        return;
    }

    task = (u8 *) iterBase[argStack[-2] + 0x1A];
    if (task == NULL) {
        return;
    }

    *(f32 *) (task + 0x78) = 3.1415927f * *(f32 *) &argStack[-1] / 180.0f;
    *(void **) (task + 0x14) = (void *) fn_8008A8B4;
}

/**
 * @note Address: 0x8002D39C
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues37(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800879C0(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D3C4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues32(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80087FC0(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D3EC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards stack[-4], stack[-3], stack[-2], stack[-1] to fn_80088098
 * (target not independently landed - signature a working guess from
 * this call site).
 */
void OpForwardFourValues3(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80088098(argStack[-4], argStack[-3], argStack[-2], argStack[-1]);
}

/* real body not yet ported */

/**
 * @note Address: 0x8002D420
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 197 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to still-undecompiled fn_800869F8 - both
 * dispatcher args are dead.
 */
void ForwardVoidCallToFn800869F8(ActorEventRecord *record, void *stack) {
    fn_800869F8();
}

/**
 * @note Address: 0x8002D440
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_8008699C (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue31(ActorEventRecord *unused, void *ctx) {
    fn_8008699C(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D464
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: reads g_levelData's own +0xE byte (the current player
 * index) into dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardCurrentPlayerIndex(ActorEventRecord *dest, void *stack) {
    dest->result = *(u8 *) ((u8 *) g_levelData + 0xE);
}

/**
 * @note Address: 0x8002D474
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpSetGameContextByte0x2F0
 * (game/SetGameContextByte0x2F0.c), offset +0x38D instead. Reached
 * only through g_actorEventOpcodeTable, entry 274 (no direct `bl`
 * callers found anywhere else in the project).
 */
void OpSetGameContextByte0x38D(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(u8 *) ((u8 *) g_scene->activeView + 0x38D) = *(s32 *) (end - 4);
}


/**
 * @note Address: 0x8002D488
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable, entry 363 of the
 * dispatch table (.data:0x80166C58, see game/ActorEventRecord.h) - no
 * direct `bl` callers found anywhere else in the project. `record`
 * unused. Forwards g_scene's own +0xC field, stack[-4], and
 * stack[-3..-1] (3 floats) to fn_80083E58 (target not independently
 * landed - signature a working guess from this call site).
 */
void OpForwardSceneFieldValueAndVec3_1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80083E58((s32) g_scene->activeView, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D4C4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_8007CABC (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue32(ActorEventRecord *unused, void *ctx) {
    fn_8007CABC(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D4E8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_8007CB70 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue33(ActorEventRecord *unused, void *ctx) {
    fn_8007CB70(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D50C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_8007CBF0 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue34(ActorEventRecord *unused, void *ctx) {
    fn_8007CBF0(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D530
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: calls MaybeGetActorExtraDataFloatField0x2C
 * (game/GetActorExtraDataFloatField0x2C.c) with a single argSlot,
 * truncating its result to s32 in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardFloatResult1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) MaybeGetActorExtraDataFloatField0x2C((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D570
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards 3 argSlots values (2 int/pointer, 1 float) to a 3-arg target, no
 * result stored. Target not independently landed.
 */
void OpForwardParams3_4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8007D2A0((void *) stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D5A0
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
void OpForwardTwoValues30(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8007D300(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D5C8
 * @note Size: 0x34
 *
 * Calls GetActorSubStateFlagByte(stack[-1]) and stores the result
 * into dest->result (same "dest+0x10" result-buffer convention as
 * game/GetActorExtraDataField.c). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardValueToDestField0x10_14(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetActorSubStateFlagByte((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D5FC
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
void OpForwardTwoValues24(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LookupAndStoreFieldPair(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D624
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * `dest` unused. Looks up g_renderSlotHandleTable[stack[-2]-1] (a 1-indexed
 * lookup table). If list[0] (not a negative ARG offset - a positive read at
 * the call's own base slot) equals 2, forwards the looked-up value to
 * fn_8007D4F0. Else if list[0] equals 3, looks up a second table entry at
 * g_renderSlotHandleTable[stack[-3]-1] and forwards both values (second,
 * first) to fn_8007D40C. Either target not independently landed - signatures
 * are working guesses from this call site (the trailing float param on both
 * is a genuinely-dead extra argument - retail loads *(f32 *) &stack[-1]
 * unconditionally but its value is never otherwise used).
 *
 * `list[0]` is read inline at both comparisons rather than cached into a
 * named `code` local - caching it flips a register-allocation tie-break
 * (retail keeps the table-minus-4 base pointer in r6 and `code` in r5;
 * caching it here picks the opposite).
 */
void OpForwardTableLookupByCode(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 idx1 = stack[-2];
    f32 dead = *(f32 *) &stack[-1];
    s32 v1 = g_renderSlotHandleTable[idx1 - 1];

    if (stack[0] == 2) {
        fn_8007D4F0(v1, dead);
    } else if (stack[0] == 3) {
        s32 v2 = g_renderSlotHandleTable[stack[-3] - 1];

        fn_8007D40C(v2, v1, dead);
    }
}

/**
 * @note Address: 0x8002D68C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to fn_8007D358 (not independently
 * decompiled).
 */
void ForwardToFn8007D358(ActorEventRecord *record, void *stack) {
    fn_8007D358();
}

/**
 * @note Address: 0x8002D6AC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Rolls weighted table `stack[-1]` into dest->result.
 */
void OpRollWeightedTable(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = RollWeightedTable(stack[-1]);
}

/**
 * @note Address: 0x8002D6E0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to the no-op Nop_8007D640
 * (game/Nop_8007D640.c).
 */
void ForwardToNop8007D640(ActorEventRecord *record, void *stack) {
    Nop_8007D640();
}

/**
 * @note Address: 0x8002D700
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Adds outcome `stack[-2]` with weight `stack[-1]` to weighted table
 * `stack[-3]`.
 */
void OpAddWeightedRollOutcome(ActorEventRecord *dest, void *stackRaw) {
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
void OpClearWeightedRollTables(ActorEventRecord *record, void *stack) {
    ClearWeightedRollTables();
}

/**
 * @note Address: 0x8002D750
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
void OpForwardTwoValues17(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80077EBC(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D778
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Builds a Vec3 from stack[-3]/stack[-2]/stack[-1], resolves a template via
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-4]), and forwards stack[-6],
 * stack[-5], the resolved template, and the Vec3 to fn_80077F6C (target not
 * independently landed - signature a working guess from this call site),
 * storing the returned value into record->result.
 */
void OpForwardTwoValuesOffsetAndVec3WithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    record->result = fn_80077F6C(argStack[-6], argStack[-5],
                                  (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-4]), &pos);
}

/**
 * @note Address: 0x8002D7E8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is the already-named MaybeClassifySlotHeight.
 */
void OpForwardValueToDestField0x10_5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeClassifySlotHeight((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D81C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is now landed as game/GetActorExtraDataIntField0x28.c's
 * MaybeGetActorExtraDataIntField0x28.
 */
void OpForwardValueToDestField0x10_4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeGetActorExtraDataIntField0x28((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D850
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards 3 argSlots values (2 int/pointer, 1 float) to
 * MaybeSetActorExtraDataFields0x34And0x38 (game/ClassifySlotHeight.c), no
 * result stored.
 */
void OpForwardParams3_5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataFields0x34And0x38((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D880
 * @note Size: 0x5C
 * @note Match: 87.96% (fuzzy)
 *
 * Entry 340 of the 508-entry g_actorEventOpcodeTable dispatch table.
 * Looks up g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-3]-1] (same
 * "-1"-adjusted table indexing as game/ForwardTableLookupScaledFloat1.c)
 * and forwards them plus stack[-1] reinterpreted directly as a float
 * (no int->float conversion - a raw bit reinterpret, same idiom as
 * game/ActorEventHandlerCluster_8002DC24.c) to fn_80078628, storing its return
 * into record->result.
 *
 * NOT byte-matched (14 words differ, all register-allocation/scheduling:
 * retail evaluates the stack[-3] table lookup into a scratch register
 * before the stack[-2] one, feeding table's own base register (r6) from
 * a single `lis`; this compile's -O4 register allocator makes the
 * opposite choice regardless of source statement order - tried explicit
 * temp variables in retail's own evaluation order, no change). Real
 * logic/values are correct; not chased further, same class as other
 * -O4 register-scheduling residuals in this project.
 */
void OpForwardTwoLookupsScaledFloatWithResult1(ActorEventRecord *record, void *stack) {

    s32 *argStack = (s32 *) stack;

    record->result = (s32) fn_80078628((Actor *) g_renderSlotHandleTable[argStack[-2] - 1], (Actor *) g_renderSlotHandleTable[argStack[-3] - 1], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D8DC
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Looks up g_renderSlotHandleTable[stack[-3]-1] and g_renderSlotHandleTable[stack[-2]-1] and
 * forwards them plus 0.033333335f * (f32) stack[-1] (same frames-to-
 * seconds scale as game/ForwardTableLookupScaledFloat1.c - the int-to-
 * float bit-trick constants MWCC emits for a plain `(f32) stack[-1]`
 * cast) to fn_8007764C. No result stored.
 *
 * NOT byte-matched (14 words, all instruction-scheduling): retail
 * loads the 2nd sdata2 constant (0.033333335f) right after the 1st,
 * before either table lookup; this compile's -O4 scheduler defers it
 * until just before its first use - same residual class as
 * game/ActorEventHandlerCluster_8002D488.c.
 */
void OpForwardTwoLookupsScaledFloat2(ActorEventRecord *record, void *stack) {

    s32 *argStack = (s32 *) stack;

    fn_8007764C(g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], 0.033333335f * (f32) argStack[-1]);
}

/**
 * @note Address: 0x8002D948
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-for-byte identical shape to game/ActorEventHandlerCluster_8002D488.c, forwarding to
 * fn_8007767C instead. Same NOT-byte-matched scheduling residual as
 * that file.
 */
void OpForwardTwoLookupsScaledFloat1(ActorEventRecord *record, void *stack) {

    s32 *argStack = (s32 *) stack;

    fn_8007767C(g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], 0.033333335f * (f32) argStack[-1]);
}

/* real body not yet ported */

/**
 * @note Address: 0x8002D9B4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 336 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to still-undecompiled ResetTimedEventLog - both
 * dispatcher args are dead.
 */
void ForwardVoidCallToResetTimedEventLog(ActorEventRecord *record, void *stack) {
    ResetTimedEventLog();
}

/* MaybeSetActorExtraDataFields0x22And0x60/MaybeSetActorExtraDataByteField0x27
 * used to be declared with narrower s16/s8 2nd params here (matching an
 * earlier, too-narrow version of their real headers) because switching
 * straight to that narrower type at OpForwardParams3_3/
 * OpForwardTwoValues33's call sites regressed them from 100% to
 * 81.9%/88.8% fuzzy match - a real extra truncate instruction retail's
 * own bytes don't have (independently re-verified 2026-09 by trying the
 * narrow-cast version directly: same exact 81.916664% number). Root
 * cause: both real bodies only ever STORE this argument into a
 * narrower field (`*(s16/s8 *)(extraData+offset) = value`), which
 * truncates identically via `sth`/`stb` no matter how wide the
 * incoming C parameter is declared - so the real fix is widening the
 * HEADER's parameter to s32 (see SetActorExtraDataFlag0x2At0x21.h/
 * SetActorExtraDataByteField0x27.h's own comments), not narrowing this
 * caller. Both ends verified 100%/100% fuzzy-matched with the headers
 * now included directly, no local override needed. */


/**
 * @note Address: 0x8002D9D4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Forwards stack[-2] and stack[-1] reinterpreted directly as a float (no
 * conversion, same idiom as game/ActorEventHandlerCluster_8002DC24.c) to
 * fn_800776DC. No result stored.
 */
void OpForwardPtrFloat1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_800776DC((void *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D9FC
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Looks up 6 consecutive table entries g_renderSlotHandleTable[stack[-N]-1] for
 * N=6..1 and forwards all 6 to fn_800776E8. No result stored.
 */
void OpForwardSixLookups1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_800776E8(g_renderSlotHandleTable[argStack[-6] - 1], g_renderSlotHandleTable[argStack[-5] - 1], g_renderSlotHandleTable[argStack[-4] - 1],
                g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DA70
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to MaybeSetActorExtraDataFlag0x2At0x21
 * (game/SetActorExtraDataFlag0x2At0x21.c).
 */
void OpForwardIndexToHelper(ActorEventRecord *owner, void *stack) {
    MaybeSetActorExtraDataFlag0x2At0x21(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002DA94
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataIntField0x74.c's MaybeSetActorExtraDataIntField0x74.
 */
void OpForwardTwoValues14(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataIntField0x74((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DABC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards 3 argSlots values (2 int/pointer, 1 float) to
 * MaybeSetActorExtraDataFields0x22And0x60
 * (game/SetActorExtraDataFlag0x2At0x21.c, real 3-arg signature (Actor *actor,
 * s32 shortValue, f32 floatValue)), no result stored.
 */
void OpForwardParams3_3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataFields0x22And0x60((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DAEC
 * @note Size: 0x70
 * @note Match: 79.71% (fuzzy)
 *
 * Looks up 4 consecutive table entries g_renderSlotHandleTable[stack[-N]-1] for
 * N=4..1 and forwards all 4 to fn_800798E0, storing its return into
 * record->result.
 *
 * NOT byte-matched (19 words, all register-allocation/scheduling):
 * retail computes the first call argument into a scratch register and
 * `mr`s it into r3 at the end; this compile's -O4 allocator puts it
 * directly into r3 up front instead - same residual class as
 * game/ActorEventHandlerCluster_8002D488.c.
 */
void OpForwardFourLookupsWithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_800798E0(g_renderSlotHandleTable[argStack[-4] - 1], g_renderSlotHandleTable[argStack[-3] - 1],
                                  g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DB5C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataByteField0x27.c's MaybeSetActorExtraDataByteField0x27.
 */
void OpForwardTwoValues33(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataByteField0x27((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DB84
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Tests `list[0]` itself (the forward argSlot right after this call's
 * base, not a `stack[-N]` backward index) - 1 forwards stack[-1] to the
 * already-named MaybeSetCurrentActorExtraDataShortField0x1C (see game/
 * SetCurrentActorContext.h's own comment for why its `value` param is
 * s32, not s16); 2 forwards stack[-2],stack[-1] to the already-named
 * MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26
 * (game/SetCurrentActorContext.c); any other value is a no-op. No
 * result stored. Written as if/else-if (not switch) to match retail's
 * real compare order (tests ==1 before ==2 - a `switch` here compiles
 * the opposite order).
 */
void OpDispatchActorExtraDataField0x1C(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[0] == 1) {
        MaybeSetCurrentActorExtraDataShortField0x1C(argStack[-1]);
    } else if (argStack[0] == 2) {
        MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26((Actor *) argStack[-2], argStack[-1]);
    }
}

/**
 * @note Address: 0x8002DBCC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-1]-1] to MaybeSetCurrentActorContext
 * (game/SetCurrentActorContext.c, real (void *actor) signature). No
 * result stored.
 */
void OpForwardLookupToSetCurrentActorContext(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    MaybeSetCurrentActorContext((Actor *) g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DC04
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 324 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to ResetSpawnParamRecordCluster - both dispatcher args are dead.
 */
void ForwardVoidCallToResetSpawnParamRecordCluster(ActorEventRecord *record, void *stack) {
    ResetSpawnParamRecordCluster();
}

/* Same real bitfield struct as game/ActorEventHandlerCluster_8002DC24.c's own
 * OpForwardSetExtraDataFlagBits0x1F (a 7-bit `field` followed by a
 * 1-bit reserved/flag bit sharing one byte) - reproduced locally here
 * per that file's own convention of keeping the struct file-local
 * since the struct/field names are still unconfirmed. */
typedef struct {
    u8 field : 7;
    u8 bit0 : 1;
} FlagByte;


/**
 * @note Address: 0x8002DC24
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Target not independently landed. Forwards 4 argSlots values (2 int, 2
 * float) to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-7.c.
 */
void OpForwardSpawnParams8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800748C0(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DC58
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Switches on stack[-3]: case 0 forwards stack[-2] and stack[-1]-as-float
 * to fn_80074920; case 1 forwards the same pair to fn_800748F0; any
 * other value is a no-op. No result stored.
 */
void OpForwardTwoValuesSwitch1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    switch (argStack[-3]) {
    case 0:
        fn_80074920(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    case 1:
        fn_800748F0(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    }
}

/**
 * @note Address: 0x8002DCAC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Looks up g_renderSlotHandleTable[stack[-1] - 1] (same render-slot-handle
 * array game/ForwardTableLookupScaledFloat1.c's own comment documents) and
 * forwards it to MaybeNotifyActorSoundEvent.
 */
void OpForwardActorSoundEventFromSlot(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeNotifyActorSoundEvent((Actor *) g_renderSlotHandleTable[stack[-1] - 1]);
}

/**
 * @note Address: 0x8002DCE4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `dest` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to SetSharedBlobFieldTriple.
 */
void OpForwardIntEvent1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetSharedBlobFieldTriple(stack[-1]);
}

/**
 * @note Address: 0x8002DD08
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `dest` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to fn_800830CC.
 */
void OpForwardIntEvent2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800830CC(stack[-1]);
}

/**
 * @note Address: 0x8002DD2C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Same shape as OpForwardIntEvent1 above, but the forwarded field is a
 * float and the target is MaybeSetSharedFloatField0x8.
 */
void OpForwardFloatEvent1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetSharedFloatField0x8(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD50
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Same shape as OpForwardFloatEvent1 above, forwarding to
 * MaybeSetSharedFloatField0x4.
 */
void OpForwardFloatEvent2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetSharedFloatField0x4(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD74
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target now landed as
 * game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c's
 * MaybeSetActorExtraDataShortField0x1C (formerly fn_800627B0).
 */
void OpForwardTwoValues31(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataShortField0x1C((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DD9C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `dest` (K&R dead first param) is never touched. `stack[-1]` is an
 * "actor" pointer; ORs 0x10 into its extra-data buffer's (own
 * `+0x74`, same buffer game/GetActorExtraDataField.c reads) `+0x1F`
 * byte's 7-bit `field` sub-field, leaving the top `bit0` bit
 * untouched. No NULL check on the extra-data pointer.
 */
void OpSetActorExtraDataBitFlag0x1F(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    FlagByte *extraData = *(void **) ((u8 *) stack[-1] + 0x74);

    extraData[0x1F].field |= 0x10;
}

/**
 * @note Address: 0x8002DDBC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to
 * MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete
 * (game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c).
 */
void OpForwardIntEvent3(ActorEventRecord *owner, void *stack) {
    MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002DDE0
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Byte-exact match required reproducing retail's own real bitfield struct
 * layout (a 7-bit `field` followed by a 1-bit reserved/flag bit sharing the
 * same byte), confirming retail's own source really did declare +0x1F this
 * way rather than using raw pointer/mask arithmetic (same class of evidence
 * as kero_indexed_load_store_plateau's struct-array-subscript fix, but for
 * bitfields instead of array strides). Event-forwarder shape (owner, list) -
 * only uses list-4 (the actor), the event's own value is never read (a
 * hardcoded constant is inserted instead). Sets actor's extra-data buffer
 * (+0x74)'s own +0x1F byte's 7-bit `field` sub-field to 1.
 */
void OpForwardSetExtraDataFlagBits0x1F(ActorEventRecord *owner, void *stack) {
    void *actor = ((void **) stack)[-1];
    FlagByte *extraData = *(void **) ((u8 *) actor + 0x74);

    extraData[0x1F].field = 1;
}

/**
 * @note Address: 0x8002DDFC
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
void OpForwardTwoValues18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80067514(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DE24
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-1]-1] to fn_800675CC, storing its return
 * into record->result.
 */
void OpForwardOneLookupWithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_800675CC(g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DE6C
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * `record` is unused (dead K&R first param, never referenced). Forwards
 * (3.1415927f*stack[-5])/180.0f, stack[-4] raw, (3.1415927f*
 * stack[-3])/180.0f, stack[-2] raw, stack[-1] raw - all 5 argSlots
 * reinterpreted directly as floats - to SetFiveFloatGlobalFields.
 *
 * NOT byte-matched (11 words): retail loads both sdata2 constants
 * up-front before either list value; this compile's -O4 scheduler
 * loads the 2nd constant only right before its first use regardless of
 * source statement order (tried hoisting both into named locals first,
 * no change) - same scheduling-residual class as game/ActorEventHandlerCluster_8002D488.c.
 */
void OpForwardFiveFloatsWithScaledPair1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetFiveFloatGlobalFields(3.1415927f * *(f32 *) &argStack[-5] / 180.0f, *(f32 *) &argStack[-4],
                3.1415927f * *(f32 *) &argStack[-3] / 180.0f, *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002DEB8
 * @note Size: 0x124
 * @note Match: 89.90% (fuzzy)
 *
 * Looks up 17 consecutive table entries g_renderSlotHandleTable[stack[-N]-1] and
 * forwards all of them to fn_80068DC0. Note the real argument order is
 * NOT a simple descending N=0x11..1 - retail swaps positions 2 and 3
 * (stack[-0xF] then stack[-0x10], not the other way round) confirmed via
 * ground-truth disasm register assignment (r3=table[stack[-0x11]-1],
 * r4=table[stack[-0xF]-1], r5=table[stack[-0x10]-1], r6..r10 then
 * descending, remaining 9 args passed on the stack). No result stored.
 */
void OpForwardSeventeenTableLookups1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80068DC0(g_renderSlotHandleTable[argStack[-0x11] - 1], g_renderSlotHandleTable[argStack[-0xF] - 1], g_renderSlotHandleTable[argStack[-0x10] - 1],
                g_renderSlotHandleTable[argStack[-0xE] - 1], g_renderSlotHandleTable[argStack[-0xD] - 1], g_renderSlotHandleTable[argStack[-0xC] - 1],
                g_renderSlotHandleTable[argStack[-0xB] - 1], g_renderSlotHandleTable[argStack[-0xA] - 1], g_renderSlotHandleTable[argStack[-9] - 1],
                g_renderSlotHandleTable[argStack[-8] - 1], g_renderSlotHandleTable[argStack[-7] - 1], g_renderSlotHandleTable[argStack[-6] - 1],
                g_renderSlotHandleTable[argStack[-5] - 1], g_renderSlotHandleTable[argStack[-4] - 1], g_renderSlotHandleTable[argStack[-3] - 1],
                g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DFDC
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards 3 argSlots values (1 float, 2 int/pointer) to a 3-arg target, no
 * result stored. Target not independently landed.
 */
void OpForwardFloatTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060EC8(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E008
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
void OpForwardTwoValues21(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetGadgetPointTier((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E030
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `stack`'s own field -4 to fn_800603FC.
 */
void OpForwardIntEvent4(ActorEventRecord *owner, void *stack) {
    fn_800603FC(((s32 *) stack)[-1]);
}

/**
 * @note Address: 0x8002E054
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Forwards stack[-5], stack[-4], stack[-3] (raw) and stack[-2], stack[-1]
 * (reinterpreted as floats) to fn_80060B64. No result stored.
 */
void OpForwardThreeValuesTwoFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80060B64(argStack[-5], argStack[-4], argStack[-3], *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E08C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards 3 argSlots values (all float) directly to the already-named
 * MaybeSetVec3State0xCC (game/SetVec3State0xCC.c), no result stored.
 */
void OpForwardThreeFloats1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetVec3State0xCC(*(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E0B8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-1]-1] to
 * fn_80060BEC, storing its return into record->result.
 */
void OpForwardTwoLookupsWithResult2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_80060BEC(g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E10C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm. Looks up
 * g_renderSlotHandleTable[stack[-2] - 1] (a real .bss array, 0xA00 bytes = 640
 * s32 elements) and forwards it plus stack[-1] converted to float and
 * scaled by 0.033333335f (~1/30, likely a frames-to-seconds
 * conversion at 30fps) to a 2-arg target. The float conversion
 * compiles to MWCC's standard int-to-double bit-trick (Gekko's FPU
 * has no hardware int-to-float instruction) - confirmed this is
 * exactly what a plain `(f32) stack[-1]` cast produces here, not
 * something written out by hand in the original source; register
 * ASSIGNMENT matches retail exactly (needed `0.033333335f * x`, not
 * `x * 0.033333335f`, to get the fmuls operand order right - same
 * finding as game/ForwardScaledAngleParams1.c). Remaining gap has 2
 * independent parts: (1) the int-to-double magic constant resolves to
 * this TU's own anonymous pooled double instead of retail's real named
 * global (lbl_8029CFF8, .sdata2) - the exact same class of gap as
 * game/FloatSplitUtil.c's documented one; re-tried that file's own
 * union-based `hi=0x43300000/lo=x^0x80000000/result=u.d-lbl_8029CFF8`
 * fix here too and it regressed just as badly (9->21 raw diffs, 96->100
 * bytes) for the same reason documented there (MWCC's fp_contract
 * fusion of the double-subtract-then-narrow into one `fsubs` is
 * sensitive to source shape in a way not reverse-engineered), so
 * reverted; (2) retail schedules the array-base `addi` and the scale
 * constant's `lfs` earlier (right after the array base's `lis`) than
 * this compile does (both deferred until closer to their first real
 * use) - a pure list-scheduling tie, same class as the `__GXData`-load-
 * scheduling gap elsewhere in this project. Neither chased further here.
 * Target not independently landed.
 */
void OpForwardTableLookupScaledFloat1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060DE8(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E16C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E20 instead.
 */
void OpForwardTableLookupScaledFloat2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060E20(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E1CC
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E58 instead.
 */
void OpForwardTableLookupScaledFloat3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060E58(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E22C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E90 instead.
 */
void OpForwardTableLookupScaledFloat4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80060E90(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/* real body not yet ported */

/**
 * @note Address: 0x8002E28C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 257 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to still-undecompiled fn_80060EFC - both
 * dispatcher args are dead.
 */
void ForwardVoidCallToFn80060EFC(ActorEventRecord *record, void *stack) {
    fn_80060EFC();
}

/**
 * @note Address: 0x8002E2AC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataByteField0x25.c's MaybeSetActorExtraDataByteField0x25.
 */
void OpForwardTwoValues25(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataByteField0x25((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E2D4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards 3 argSlots values (2 int/pointer, 1 float) to
 * MaybeSetActorExtraDataIntField0xA4 (game/SetActorExtraDataByteField0x25.c,
 * real 2-arg signature (void *actor, s32 value) - this call site's own 3rd,
 * float argument is set up but never read by the callee, a real historical
 * prototype mismatch), no result stored.
 */
void OpForwardParams3_2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    MaybeSetActorExtraDataIntField0xA4((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E304
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-10]-1] plus 3 Vec3 groups built
 * from stack[-9..-7], stack[-6..-4], stack[-3..-1] to fn_8006312C, storing
 * its return into dest->result.
 *
 * The 8-word residual this function used to sit at was a Vec-local stack-slot
 * mismatch, not a fill-order one: v1's slot already matched retail, but v2
 * and v3 were swapped. Fixed by declaring the locals in the order retail's
 * frame layout actually uses (v1, v3, v2) AND filling v3's fields before v2's
 * - matching both the declaration order AND the real fill order was required;
 * either alone left a residual.
 */
void OpForwardTableLookupThreeVectors(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Vec v1, v3, v2;
    s32 tableVal = g_renderSlotHandleTable[stack[-10] - 1];

    v3.x = *(f32 *) &stack[-3];
    v3.y = *(f32 *) &stack[-2];
    v3.z = *(f32 *) &stack[-1];
    v2.x = *(f32 *) &stack[-6];
    v2.y = *(f32 *) &stack[-5];
    v2.z = *(f32 *) &stack[-4];
    v1.x = *(f32 *) &stack[-9];
    v1.y = *(f32 *) &stack[-8];
    v1.z = *(f32 *) &stack[-7];

    dest->result = fn_8006312C(tableVal, &v1, &v2, &v3);
}

/**
 * @note Address: 0x8002E3A0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_8005ADF4 (same shape as
 * game/ActorEventHandlerCluster_8002DC24.c).
 */
void OpForwardFloatTwoValues2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005ADF4(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E3CC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Forwards 4 argSlots values (3 int/pointer, 1 trailing float) to a 4-arg
 * target, no result stored. Target now landed as
 * game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.c's
 * MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50 (formerly
 * fn_8005AC10).
 */
void OpForwardThreeValuesOneFloat1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50((void *) stack[-4], stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E400
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-1]-1] to fn_8005AC24, storing its
 * return into record->result.
 */
void OpForwardTableLookupWithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_8005AC24(g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E448
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005ACE4 instead.
 */
void OpForwardTableLookupScaledFloat5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005ACE4(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E4A8
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD1C instead.
 */
void OpForwardTableLookupScaledFloat6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005AD1C(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E508
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD54 instead.
 */
void OpForwardTableLookupScaledFloat7(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005AD54(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E568
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD8C instead.
 */
void OpForwardTableLookupScaledFloat8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005AD8C(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/* real body not yet ported */

/**
 * @note Address: 0x8002E5C8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Entry 246 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Transparent
 * void(void) forwarder to still-undecompiled fn_8005ADB8 - both
 * dispatcher args are dead.
 */
void ForwardVoidCallToFn8005ADB8(ActorEventRecord *record, void *stack) {
    fn_8005ADB8();
}

/**
 * @note Address: 0x8002E5E8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Forwards stack[-2] and stack[-1]-as-float to fn_8005B3BC. No result
 * stored. Reached only through g_actorEventOpcodeTable, entry 245 (no
 * direct `bl` callers found anywhere else in the project).
 */
void OpForwardIntFloatPair1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_8005B3BC(argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E610
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Forwards 3 argSlots values (2 int/pointer, 1 float) to a 3-arg target, no
 * result stored. Target is the already-named real MaybeLinkRenderSlot.
 */
void OpForwardParams3_1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeLinkRenderSlot((void *) stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E640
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
void OpForwardTwoValues15(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80057210(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E668
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_8002E668(ActorEventRecord *record, void *stack) {
}

/**
 * @note Address: 0x8002E66C
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Allocates a task via AllocTask(count=stack[-2], initVec=stack[-4]
 * +0x38, tick=fn_80039784, userData=(s32)fn_80039BAC, stride=0x70),
 * stores the result into *(stack[-4]+stack[-3]*4+0x68), and if
 * non-NULL resolves an owner-relative offset via
 * ResolveRelOffsetEntry(dest->ownerPtr, stack[-1]) inlined directly
 * as InitTaskFromSpawnTemplate's 2nd argument (not a named local - avoids a
 * register-conflict extra move), then stores stack[-4] into the
 * task's own first field.
 */
void OpSpawnTaskWithResolvedOffset(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *owner = (u8 *) stack[-4];
    s32 idx3 = stack[-3];
    void *task;

    task = AllocTask(stack[-2], owner + 0x38, fn_80039784, (s32) fn_80039BAC, 0x70);
    *(void **) (owner + idx3 * 4 + 0x68) = task;

    if (task != NULL) {
        InitTaskFromSpawnTemplate(task, ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]));
        *(void **) task = owner;
    }
}


/**
 * @note Address: 0x8002E708
 * @note Size: 0x1A8
 * @note Match: 82.12% (fuzzy)
 *
 * Initializes the task OpSpawnTaskWithResolvedOffset just allocated from
 * the resolved spawn template `offset`: copies the template's parameters
 * into the task, converting its three angles (template +0x10/+0x14/+0x18)
 * from degrees to radians, and sets each of the task's `task+0xE`
 * sub-records' +0x110 field to -1.
 */
void InitTaskFromSpawnTemplate(void *task, s32 offset) {
    u8 *t = (u8 *) task;
    u8 *s = (u8 *) offset;
    s32 i;

    *(s16 *) (t + 0xA) = *(s32 *) (s + 0x98);
    *(s16 *) (t + 0xC) = 2;
    *(s16 *) (t + 0x18) = 0;
    *(s16 *) (t + 0x1A) = 0x70;
    *(s32 *) (t + 0x34) = *(s32 *) (s + 0x4);
    *(s32 *) (t + 0x38) = 0;
    *(f32 *) (t + 0x3C) = *(f32 *) (s + 0x1C);
    *(f32 *) (t + 0x40) = *(f32 *) (s + 0x20);
    *(f32 *) (t + 0x44) = 0.0f;
    *(f32 *) (t + 0x48) = 0.0f;
    *(f32 *) (t + 0x4C) = 0.0f;
    *(f32 *) (t + 0x6C) = *(f32 *) (s + 0x94);
    *(f32 *) (t + 0x54) = *(f32 *) (s + 0x8);
    *(f32 *) (t + 0x58) = *(f32 *) (s + 0xC);
    *(f32 *) (t + 0x5C) = *(f32 *) (s + 0x24);
    *(f32 *) (t + 0x60) = *(f32 *) (s + 0x28);
    *(f32 *) (t + 0x64) = *(f32 *) (s + 0x2C);
    *(f32 *) (t + 0x70) = *(f32 *) (s + 0x30);
    *(f32 *) (t + 0x50) = (3.1415927f * *(f32 *) (s + 0x10)) / 180.0f;
    *(f32 *) (t + 0xD0) = (3.1415927f * *(f32 *) (s + 0x14)) / 180.0f;
    *(f32 *) (t + 0x68) = (3.1415927f * *(f32 *) (s + 0x18)) / 180.0f;
    *(f32 *) (t + 0xE0) = *(f32 *) (s + 0x34);
    *(f32 *) (t + 0xE4) = *(f32 *) (s + 0x38);
    *(f32 *) (t + 0xE8) = *(f32 *) (s + 0x3C);
    *(f32 *) (t + 0xEC) = *(f32 *) (s + 0x40);
    *(f32 *) (t + 0xF0) = *(f32 *) (s + 0x44);
    *(f32 *) (t + 0xF4) = *(f32 *) (s + 0x48);
    *(f32 *) (t + 0xF8) = *(f32 *) (s + 0x4C);
    *(f32 *) (t + 0xFC) = *(f32 *) (s + 0x50);
    *(f32 *) (t + 0x100) = *(f32 *) (s + 0x54);
    *(f32 *) (t + 0x104) = *(f32 *) (s + 0x58);
    *(f32 *) (t + 0x108) = *(f32 *) (s + 0x5C);
    *(f32 *) (t + 0x10C) = *(f32 *) (s + 0x60);
    *(f32 *) (t + 0xA0) = *(f32 *) (s + 0x64);
    *(f32 *) (t + 0xA4) = *(f32 *) (s + 0x68);
    *(f32 *) (t + 0xA8) = *(f32 *) (s + 0x6C);
    *(f32 *) (t + 0xAC) = *(f32 *) (s + 0x70);
    *(f32 *) (t + 0xB0) = *(f32 *) (s + 0x74);
    *(f32 *) (t + 0xB4) = *(f32 *) (s + 0x78);
    *(f32 *) (t + 0xB8) = *(f32 *) (s + 0x7C);
    *(f32 *) (t + 0xBC) = *(f32 *) (s + 0x80);
    *(f32 *) (t + 0xC0) = *(f32 *) (s + 0x84);
    *(f32 *) (t + 0xC4) = *(f32 *) (s + 0x88);
    *(f32 *) (t + 0xC8) = *(f32 *) (s + 0x8C);
    *(f32 *) (t + 0xCC) = *(f32 *) (s + 0x90);

    for (i = 0; i < *(s16 *) (t + 0xE); i++) {
        *(f32 *) (t + i * 0x70 + 0x110) = -1.0f;
    }
}

/**
 * @note Address: 0x8002E8B0
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Walks a singly-linked list starting at `stack[-3]`'s own `+8` field
 * (next-pointer at each node's own `+4`), looking for the
 * `stack[-1]`'th (0-indexed) node whose own `+0x16` byte field equals
 * `stack[-2]`. Writes the matching node pointer into `dest->result`,
 * or 0 if the list runs out before that many matches are found. The
 * redundant `if (container && container) {}` guard right before
 * `goto found`, and caching `node` into a `result` local every
 * iteration rather than only at `found:`, are both required to
 * reproduce retail's real branch shape and register allocation - do
 * not simplify them away.
 */
void OpFindNthActorByTypeField0x16(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *container = (void *) stack[-3];
    s32 count = 0;
    s32 typeValue = stack[-2];
    s32 result;
    s32 wantedIndex = stack[-1];
    void *node = *(void **) ((u8 *) container + 8);

    while (node != NULL) {
        result = (s32) node;
        if (*(u8 *) ((u8 *) node + 0x16) == typeValue) {
            if (wantedIndex == count) {
                if (container && container) {
                }
                goto found;
            }
            count++;
        }
        node = *(void **) ((u8 *) node + 4);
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
 * Sibling of game/FindNthActorByTypeField.c's
 * MaybeFindNthActorByTypeField0x16 (immediately follows it in retail, same
 * list-walk logic) but with a plain pointer-return signature instead of the
 * ActorEventRecord/list[-N] one: walks the singly-linked list at
 * `container->8` (next-pointer at each node's own +4), looking for the
 * `wantedIndex`'th (0-indexed) node whose own +0x16 byte field equals
 * `typeValue`. Returns the matching node, or NULL if the list runs out first.
 */
void *fn_8002E8FC(void *container, s32 typeValue, s32 wantedIndex) {
    void *node = *(void **) ((u8 *) container + 8);
    s32 count = 0;

    while (node != NULL) {
        if (*(u8 *) ((u8 *) node + 0x16) == typeValue) {
            if (wantedIndex == count) {
                return node;
            }
            count++;
        }
        node = *(void **) ((u8 *) node + 4);
    }

    return NULL;
}

extern MotionTrailBuffer g_motionTrailBuffer;
/* Unconfirmed scale-factor pair (.sdata2, likely a unit-conversion ratio
 * applied to one of the forwarded motion floats) - not independently
 * identified yet. */

/**
 * @note Address: 0x8002E934
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 */
void OpForwardActorField0x17AndExtraDataShortField0x56(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    MaybeSetActorField0x17AndExtraDataShortField0x56((void *) g_renderSlotHandleTable[argStack[-3] - 1], *(f32 *) &argStack[-2],
                                                      *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E974
 * @note Size: 0x74
 * @note Match: 92.90% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-N]-1] for N=7,6,4,3,2 plus stack[-5] and
 * stack[-1] (both reinterpreted as floats) to fn_8004EA90. No result
 * stored.
 *
 * NOT byte-matched (4 words): retail interleaves the stack[-5] float
 * load between the stack[-6] and stack[-4] table lookups; this compile's
 * -O4 scheduler groups all 5 table lookups before either float load
 * regardless of source statement order (tried explicit temps in
 * retail's own order, no change) - same register/instruction-
 * scheduling residual class as game/ActorEventHandlerCluster_8002D488.c. Also ran the
 * decomp-permuter for ~3500 unattended iterations (multiple sessions,
 * ~5+ real minutes at -j 6/8) - never beat the base score even once,
 * a genuinely stronger negative result than a short run (see
 * kero_permuter_short_run_false_negative memory for why a short run
 * alone isn't sufficient evidence elsewhere in this project); this one
 * is a confirmed real plateau, not just an under-tested one.
 */
void OpForwardFiveLookupsTwoFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_8004EA90(g_renderSlotHandleTable[argStack[-7] - 1], g_renderSlotHandleTable[argStack[-6] - 1], g_renderSlotHandleTable[argStack[-4] - 1],
                g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], *(f32 *) &argStack[-5], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E9E8
 * @note Size: 0x74
 * @note Match: 62.93% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-4]-1] (or 0 if stack[-4]<0),
 * g_renderSlotHandleTable[stack[-3]-1], g_renderSlotHandleTable[stack[-2]-1], and stack[-1]
 * as a float to fn_8004F478. No result stored.
 *
 * NOT byte-matched (22 words): retail's branch polarity for the
 * stack[-4]<0 test and register scheduling for the later table lookups
 * both differ from this compile (tried both a ternary and an explicit
 * if/else - identical codegen either way, so this is -O4's own branch-
 * layout heuristic, not a source-level phrasing issue). Logic/values
 * are correct.
 */
void OpForwardThreeLookupsOneFloatClampNegative1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = (argStack[-4] < 0) ? 0 : g_renderSlotHandleTable[argStack[-4] - 1];

    fn_8004F478(a, g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EA5C
 * @note Size: 0x74
 * @note Match: 62.93% (fuzzy)
 *
 * Byte-for-byte identical shape to game/ActorEventHandlerCluster_8002E934.c, same target
 * fn_8004F478 - a different g_actorEventOpcodeTable slot with the
 * exact same handler logic. Same NOT-byte-matched register/branch-
 * scheduling residual as that file.
 */
void OpForwardThreeLookupsOneFloatClampNegative2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = (argStack[-4] < 0) ? 0 : g_renderSlotHandleTable[argStack[-4] - 1];

    fn_8004F478(a, g_renderSlotHandleTable[argStack[-3] - 1], g_renderSlotHandleTable[argStack[-2] - 1], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EAD0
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
void OpForwardTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendToFieldArray(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EAF8
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Builds a 3-float array {stack[-2],
 * 0.0f (0.0f), stack[-1]} (likely an X/0/Z ground position) and
 * forwards it to MaybeSetSlotVec3Field((Actor *) stack[-4], values,
 * stack[-3]).
 */
void OpForwardSlotGroundPosition(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 values[3];

    values[0] = *(f32 *) &stack[-2];
    values[1] = 0.0f;
    values[2] = *(f32 *) &stack[-1];

    MaybeSetSlotVec3Field((Actor *) stack[-4], values, stack[-3]);
}

/**
 * @note Address: 0x8002EB40
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is game/MaybeSpawnLinkedChildActor.c - spawns a type-3
 * child actor linked to stack[-1] and stores the new actor pointer as
 * the result.
 */
void OpForwardValueToDestField0x10_3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) MaybeSpawnLinkedChildActor((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002EB74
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
void OpForwardTwoValues27(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendS32RingBufferEntry(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EB9C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Forwards 4 argSlots values to a 4-arg target with a float in the 3rd
 * position (stack[-2] read as float, stack[-4]/stack[-3]/stack[-1] as
 * int/pointer), no result stored. Target not independently landed.
 */
void OpForwardIntIntFloatInt1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    StoreIndexedRingEntryAndField(stack[-4], stack[-3], *(f32 *) &stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EBD0
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Forwards stack[-5], a Vec3 built from stack[-4..-2], and stack[-1] as a
 * float to fn_80074188. No result stored.
 */
void OpForwardIntVec3Float1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_80074188(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EC18
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to game/ActorEventHandlerCluster_8002E934.c, forwarding to
 * fn_800741E8 instead.
 */
void OpForwardIntVec3Float2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_800741E8(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EC60
 * @note Size: 0x5C
 * @note Match: 68.91% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-1]-1]+0x38
 * to fn_80074248, storing its return into record->result.
 *
 * NOT byte-matched (19 words, all register-allocation/scheduling) -
 * same residual class as game/ActorEventHandlerCluster_8002D488.c/OpForwardFourLookupsWithResult1.c.
 */
void OpForwardTwoLookupsWithOffsetAndResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_80074248(g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1] + 0x38);
}

/**
 * @note Address: 0x8002ECBC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is game/AppendActorExtraDataIntArray0x22C.c's
 * AppendActorExtraDataIntArray0x22C.
 */
void OpForwardTwoValues28(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendActorExtraDataIntArray0x22C((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ECE4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Shares an identical shape: forwards 2 argSlots values to a 2-arg target.
 * Reached only through g_actorEventOpcodeTable (the 508-entry actor-init
 * dispatch table) - `stack` is confirmed (via fn_80134E70's own disasm, see
 * game/ActorEventRecord.h) to be a pointer into the dispatching
 * ActorEventRecord's own argSlots[] array, not an independent pointer. Target
 * is game/SetAndAppendActorExtraDataByte0x25And0x28.c's
 * MaybeSetAndAppendActorExtraDataByte0x25And0x28, now landed
 */
void OpForwardTwoValues4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetAndAppendActorExtraDataByte0x25And0x28((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ED0C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Same shape as game/ActorEventHandlerCluster_8002E934.c (stack[-5], Vec3 from stack[-4..-2],
 * stack[-1] as float), forwarding to fn_80049DC0 instead.
 */
void OpForwardIntVec3Float3(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_80049DC0(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ED54
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Same shape as game/ActorEventHandlerCluster_8002E934.c, forwarding to fn_80049E48 instead.
 */
void OpForwardIntVec3Float4(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    fn_80049E48(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ED9C
 * @note Size: 0x58
 * @note Match: 72.64% (fuzzy)
 *
 * Forwards g_renderSlotHandleTable[stack[-2]-1] and g_renderSlotHandleTable[stack[-1]-1] to
 * fn_80049ED0, storing its return into record->result.
 *
 * NOT byte-matched (17 words, all register-allocation/scheduling) -
 * same residual class as game/ActorEventHandlerCluster_8002D488.c/OpForwardFourLookupsWithResult1.c.
 */
void OpForwardTwoLookupsWithResult1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = fn_80049ED0(g_renderSlotHandleTable[argStack[-2] - 1], g_renderSlotHandleTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002EDF4
 * @note Size: 0x130
 * @note Match: 65.96% (fuzzy)
 *
 * Two independent, separately-gated blocks writing into
 * g_motionTrailBuffer (see include/game/MotionTrailBuffer.h):
 *
 * Block 1 (only if stack[-3] >= 0): appends to the `ring`/`ringCounter`
 * entry pair. The current entry (at `ringCounter`) gets a packed
 * byte-color word (stack[-6],stack[-5],stack[-4], alpha=0xFF) in
 * `color` and a scaled time value (0.033333335f * (f32) stack[-3]) in
 * `time`; the PREVIOUS entry (clamp(ringCounter-1, 0)) gets the raw
 * (pre-increment) `ringCounter` value stamped into its own
 * `prevCounter`. `ringCounter` is then incremented - with NO
 * mask/wraparound (ground-truth-confirmed; see MotionTrailBuffer.h's
 * own doc comment for why this can outrun the 6-entry `ring`).
 *
 * Block 2 (only if stack[-1] >= 0): appends to the `entryKinds2`/
 * `entryTimes2`/`entryCount2` triple. g_renderSlotHandleTable[stack[-2]-1]'s own
 * +0x14 field (a kind/type id) is written into `entryKinds2` and
 * 0.033333335f * (f32) stack[-1] into the parallel `entryTimes2`, both
 * indexed by `entryCount2`, which is then incremented.
 *
 * NOT byte-matched: the exact clamp(ringCounter-1,0) computation for
 * block 1's "previous entry" pointer uses a specific addc/subfe
 * carry-mask idiom in retail that this plain ternary does not
 * reproduce instruction-for-instruction; logic is believed correct.
 */
void OpAppendMotionTrailHistoryEntries(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-3] >= 0) {
        u16 *counterPtr = &g_motionTrailBuffer.ringCounter;
        u16 counter = *counterPtr;
        s32 prevIdx = (counter == 0) ? 0 : counter - 1;
        MotionTrailBufferEntry *cur = &g_motionTrailBuffer.ring[counter];
        MotionTrailBufferEntry *prev = &g_motionTrailBuffer.ring[prevIdx];
        u32 color = ((argStack[-6] & 0xFF) << 24) | ((argStack[-5] & 0xFF) << 16) | ((argStack[-4] & 0xFF) << 8) | 0xFF;

        cur->color = color;
        cur->time = 0.033333335f * (f32) argStack[-3];
        prev->prevCounter = counter;
        *counterPtr = counter + 1;
    }

    if (argStack[-1] >= 0) {
        u16 *counterPtr = &g_motionTrailBuffer.entryCount2;
        u16 counter2 = *counterPtr;
        u8 *ptr = (u8 *) g_renderSlotHandleTable[argStack[-2] - 1];

        g_motionTrailBuffer.entryKinds2[counter2] = *(u16 *) (ptr + 0x14);
        g_motionTrailBuffer.entryTimes2[counter2] = 0.033333335f * (f32) argStack[-1];
        *counterPtr = counter2 + 1;
    }
}

/**
 * @note Address: 0x8002EF24
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8004D254 instead.
 */
void OpForwardTableLookupScaledFloat9(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8004D254(g_renderSlotHandleTable[stack[-2] - 1], 0.033333335f * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002EF84
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Pure side-effecting write into g_motionTrailBuffer (see include/game/
 * MotionTrailBuffer.h): reads g_renderSlotHandleTable[stack[-2]-1]'s own +0x14
 * field (a kind/type id) and g_renderSlotHandleTable[stack[-1]-1]'s own +0x14
 * field, stores the first into both `pairKindA` and `pairKindADup`, the
 * second into `pairKindB`, and the literal 3 into `mode`. `record` and
 * its own fields are never touched.
 */
void OpSetTrailBufferPairKindsAndMode(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u16 kindA = *(u16 *) ((u8 *) g_renderSlotHandleTable[argStack[-2] - 1] + 0x14);

    g_motionTrailBuffer.pairKindA = kindA;

    {
        u16 kindB = *(u16 *) ((u8 *) g_renderSlotHandleTable[argStack[-1] - 1] + 0x14);

        g_motionTrailBuffer.pairKindB = kindB;
    }

    g_motionTrailBuffer.pairKindADup = kindA;
    g_motionTrailBuffer.mode = 3;
}

/**
 * @note Address: 0x8002EFD0
 * @note Size: 0x80
 * @note Match: 70.28% (fuzzy)
 *
 * Appends to g_motionTrailBuffer's `entryKinds`/`entryTimes`/
 * `entryCount` triple (see include/game/MotionTrailBuffer.h):
 * g_renderSlotHandleTable[stack[-2]-1]'s own +0x14 field is written into
 * `entryKinds`, and 0.033333335f * (f32) stack[-1] into the parallel
 * `entryTimes`, both indexed by `entryCount`, which is then
 * incremented. Retail re-reads the counter fresh at each use rather
 * than caching its value (matches this file's own structure).
 *
 * NOT byte-matched (21 words, down from 27 once the counter was
 * re-read instead of cached): remaining diffs are -O4 instruction
 * scheduling around the two global-base computations, same residual
 * class as game/ActorEventHandlerCluster_8002D488.c.
 */
void OpAppendTrailBufferEntry(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u16 *counterPtr = &g_motionTrailBuffer.entryCount;
    u8 *ptr = (u8 *) g_renderSlotHandleTable[argStack[-2] - 1];

    g_motionTrailBuffer.entryKinds[*counterPtr] = *(u16 *) (ptr + 0x14);
    g_motionTrailBuffer.entryTimes[*counterPtr] = 0.033333335f * (f32) argStack[-1];
    *counterPtr = *counterPtr + 1;
}

/**
 * @note Address: 0x8002F050
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Neither `record` nor `stack` is read. Zeroes the whole
 * g_motionTrailBuffer (see include/game/MotionTrailBuffer.h - this is
 * the "start of a new cycle" reset every counter in that struct relies
 * on) and sets its `distanceScale` to 0.4575 / sin(fn_80140690(0.4575,
 * 3.2)), i.e. the length of the (3.2, 0.4575) vector if fn_80140690 is
 * an atan2.
 */
void OpResetTrailBufferAndComputeScale(ActorEventRecord *record, void *stack) {
    memset(&g_motionTrailBuffer, 0, sizeof(g_motionTrailBuffer));
    g_motionTrailBuffer.distanceScale = 0.4575f / SinPoly(fn_80140690(0.4575f, 3.2f));
}

/**
 * @note Address: 0x8002F0A4
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * `record` is unused. Looks up g_renderSlotHandleTable[stack[-4]-1] and
 * g_renderSlotHandleTable[stack[-3]-1], forwards them to fn_8004CF58, then
 * forwards that return plus a Vec3 (stack[-2], the constant
 * 0.0f, stack[-1]) to MaybeSetActorExtraDataVec3Field0x54
 * (game/SetActorExtraDataVec3Field0x54.c).
 */
void OpForwardLookupPairResultToActorExtraDataVec3Field0x54(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 obj = fn_8004CF58(g_renderSlotHandleTable[argStack[-4] - 1], g_renderSlotHandleTable[argStack[-3] - 1]);
    Vec v;

    v.x = *(f32 *) &argStack[-2];
    v.y = 0.0f;
    v.z = *(f32 *) &argStack[-1];

    MaybeSetActorExtraDataVec3Field0x54((Actor *) obj, (f32 *) &v);
}

/**
 * @note Address: 0x8002F114
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% confirmed via ground-truth disasm. Looks up
 * g_renderSlotHandleTable[stack[-5] - 1] (same render-slot-handle array
 * game/ForwardTableLookupScaledFloat1.c's own comment documents) and
 * forwards it plus 4 already-float argSlots to MaybeInitRenderSlotMotion,
 * scaling the third one (stack[-3]) by 3.1415927f/180.0f first.
 */
void OpForwardRenderSlotMotionFromSlot(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 scaled = (3.1415927f * *(f32 *) &stack[-3]) / 180.0f;

    MaybeInitRenderSlotMotion((void *) g_renderSlotHandleTable[stack[-5] - 1], *(f32 *) &stack[-4], scaled, *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002F16C
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `stack[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorEventOpcodeTable, no direct bl callers. This
 * variant's getter is now landed as game/GetActorExtraDataShortField0x2E.c's
 * MaybeGetActorExtraDataShortField0x2E.
 */
void OpForwardValueToDestField0x10_15(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = MaybeGetActorExtraDataShortField0x2E((Actor *) stack[-1]);
}
