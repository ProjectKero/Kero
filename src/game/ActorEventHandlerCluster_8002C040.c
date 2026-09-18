#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GetLanguage.h"
#include <game/GameState.h>
#include <dolphin/vec.h>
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
#include "game/ReleasePoolNodeFromActorManager.h"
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
#include "game/ActorManager.h"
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

typedef struct {
    void *ptr;
    u8 pad_0x4[4];
} ManagerArrayEntry;

  /* real signature (see game/
                           ReleasePoolNodeFromActorManager.c) differs, but this
                           generic wrapper still forwards a value the same way
                           as its unnamed-target siblings */
  /* real signature is
                           MaybeReleaseActorPoolNode(void **nodeRef) (game/
                           ReleaseActorPoolNode.c) - declared s32 here since
                           this generic wrapper forwards a raw value the same
                           way as its unnamed-target siblings */
extern f32 lbl_8029CFE0;
/* MaybeSpawnMarkerDecalSlot (formerly fn_800C6F68 - now landed, see
 * game/MaybeSpawnMarkerDecalSlot.c) only ever reads r3 (poolCtx), r4 (a
 * struct pointer) and f1 (a float) - a 4th int/pointer arg would land in
 * r5, which the body never touches. This call site's own compiled bytes
 * genuinely set up only those same 3 registers, one word narrower than
 * game/NotifyActorSoundEvent.c's 4-arg declaration (its extra
 * `extraData` pointer arg is equally dead inside the callee, just still
 * set up by that call site) - same "historical prototype had more/fewer
 * params than the callee's real minimal behavior needs" pattern as
 * game/ReleasePoolNode.c's callers. Both independently verified
 * raw_bytes_match-identical; not reconciled onto one shared header
 * since doing so would change register setup at one site or the
 * other. */
extern void MaybeSpawnMarkerDecalSlot(s32 a, s32 b, f32 c);
extern f32 lbl_8029CFE4;
extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;

/**
 * @note Address: 0x8002C040
 * @note Size: 0x24
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 96.56%
 *
 * Same "channels" family as game/ActorEventHandlerCluster_8002772C.c (see that
 * file's header comment for the shared shape and the documented
 * one-instruction `-1` broadcast-path plateau). Plain-store variant:
 * writes `stack[-1]` (truncated to u16) into each selected channel's
 * `+0xC` field. NOT byte-matched, same known gap (missing the 2nd
 * pair's real runtime `addi r3, r3, 8`).
 */
void OpSetChannelShortField0xC(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) stack[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0xC) = (u16) stack[-1];
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0xC) = (u16) stack[-1];
        }
        target = pair1->primary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0xC) = (u16) stack[-1];
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0xC) = (u16) stack[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(u16 *) ((u8 *) target + 0xC) = (u16) stack[-1];
        }
    }
}

/**
 * @note Address: 0x8002C198
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to Thunk_8002F4A4 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue37(ActorEventRecord *unused, void *ctx) {
    Thunk_8002F4A4(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C1BC
 * @note Size: 0x34
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 70%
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
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Event-forwarder: same "dest+0x10" result-buffer convention as the
 * MaybeForwardValueToDestField0x10_N cluster, but calls
 * GetLanguage(dest) directly instead of going through stack[-1].
 * Reached only through g_actorEventOpcodeTable.
 */
void SetResultToCurrentLanguage(ActorEventRecord *dest, void *stack) {
    dest->result = GetLanguage((s32) dest);
}

/**
 * @note Address: 0x8002C2D8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. If stack[-1] is non-zero (an unsigned compare
 * in retail, so the real 1st param is a pointer, not s32), calls
 * fn_80010C58((void *) stack[-1], (u8 *) stack[-1] + 0x38) - the 2nd argument is
 * an address derived from the 1st, not an independent value.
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
 * @note Match: 100%
 *
 * Batch-mined from g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. Sets or clears bit 0x400 of g_levelData's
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
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If stack[-2] (actor) is non-NULL, calls fn_8003E6B8(actor, 0x42)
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

    fn_8003E6B8(actor, 0x42);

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
 * @note Match: 100%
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
 * @note Match: 89.77%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3
 * {stack[-7], lbl_8029CFE0 (a constant), stack[-6]} and forwards it plus
 * stack[-8] (int), stack[-5..-2] (4 floats), and stack[-1] (int) to
 * fn_80099744 (target not independently landed - signature a working
 * guess from this call site), storing the returned value into
 * record->result.
 *
 * NOT byte-matched (4/27 words differ): retail loads the lbl_8029CFE0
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
    pos.y = lbl_8029CFE0;
    pos.z = *(f32 *) &argStack[-6];

    record->result = (s32) fn_80099744(argStack[-8], &pos, b, c, d, e, argStack[-1]);
}

/**
 * @note Address: 0x8002C454
 * @note Size: 0x5C
 * @note Match: 91.30%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3
 * {stack[-4], lbl_8029CFE0 (a constant), stack[-3]} and forwards it plus
 * stack[-5] (int), stack[-2] (float), and stack[-1] (int) to fn_8009987C
 * (target not independently landed - signature a working guess from
 * this call site), storing the returned value into record->result.
 *
 * NOT byte-matched (7/24 words differ): retail loads the lbl_8029CFE0
 * constant one instruction earlier than this compile - a pure MWCC
 * -O4 load-scheduling tie-break, not a logic difference; every other
 * instruction matches byte-for-byte.
 */
void OpForwardVec3AndOneFloat1(ActorEventRecord *record, void *stack) {
    f32 y = lbl_8029CFE0;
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
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x58 field (a different field than the +0x48/+0x74 ones read by
 * game/FinishHitReaction.c and game/CheckAndMarkSlotFlag.c) as the
 * array base, forwards it plus 1 argSlots value to the already-named
 * MaybeCopyArrayElementField0x48 (game/CopyArrayElementField0x48.c),
 * no result stored.
 */
void OpForwardPoolFieldToArrayCopy(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeCopyArrayElementField0x48(g_actorManager->spawnRecordTable, stack[-1]);
}

/**
 * @note Address: 0x8002C5C0
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_actorManager's own +0x58 field, stack[-4], and
 * stack[-3..-1] (3 floats) to fn_800A60C0 (target not independently
 * landed - signature a working guess from this call site).
 */
void OpForwardPoolFieldValueAndThreeFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_800A60C0((s32) g_actorManager->spawnRecordTable, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002C5FC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x1C field and forwards it plus 2 argSlots values (1 int, 1
 * float) to a 3-arg target, no result stored. Target not
 * independently landed.
 */
void OpForwardPtrIntFloat1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSpawnMarkerDecalSlot((s32) g_actorManager->field0x1C, stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002C630
 * @note Size: 0x13C
 * @note Match: 83.15%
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
 * plus a constant (lbl_8029CFE4) into the task's own +0x7C/+0x80/+0x84
 * fields, then raw-copies a 0x30-byte (12-word) block from the source
 * struct's own +0x38 into `base`'s own +0x38.
 *
 * NOT byte-matched (24/85 words differ, complex function): the
 * AllocTask/ResolveRelOffsetEntry/ApplySpawnTemplateToTask setup and
 * most of the 12-word struct copy (0x38-0x64) already match retail
 * byte-for-byte. The remaining diff is (a) the 2 rate-of-change float
 * computations get scheduled differently around the lbl_8029CFE4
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
        f32 c = lbl_8029CFE4;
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
 * @note Match: 91%
 *
 * Same "channels" family as game/ActorEventHandlerCluster_8002772C.c (see that
 * file's header comment for the shared shape and the documented
 * one-instruction `-1` broadcast-path plateau). Conditional-float
 * variant: writes `stack[-1]` (as f32, loaded once and reused) into
 * each selected channel's `+0x50` field, but only when `stack[-4]`
 * (re-read fresh for every channel, not cached) is non-zero - an
 * extra gate beyond the channel-pointer NULL check. NOT byte-matched,
 * same known gap (missing the 2nd pair's real runtime
 * `addi r3, r3, 8`).
 */
void OpSetChannelFloatField0x50Conditional(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *base = (u8 *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) stack[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            if (stack[-4] != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
        target = pair0->secondary;
        if (target != NULL) {
            if (stack[-4] != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
        target = pair1->primary;
        if (target != NULL) {
            if (stack[-4] != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
        target = pair1->secondary;
        if (target != NULL) {
            if (stack[-4] != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            if (stack[-4] != 0) {
                *(f32 *) ((u8 *) target + 0x50) = value;
            }
        }
    }
}

/**
 * @note Address: 0x8002C82C
 * @note Size: 0x164
 * @note Match: 97.75%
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
 * offsets (2 of them scaled by lbl_8029CFE8/lbl_8029CFEC), stores
 * `base` into the task's own +0x0, looks up a u16 via
 * g_actorManager's own +0x4C array (indexed by actor's own +0x14,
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
            k1 = lbl_8029CFE8;
            k2 = lbl_8029CFEC;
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
                ManagerArrayEntry *arr = (ManagerArrayEntry *) g_actorManager->shapeTable;
                void *ptr = arr[idx + 1].ptr;

                *(u16 *) (task + 8) = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            *(u16 *) (task + 0xC) = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002C990
 * @note Size: 0xB8
 * @note Match: 97.87%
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
 * @note Match: 97.65%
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
 * lbl_8029CFE8/lbl_8029CFEC), stores `base` into the task's own +0x0,
 * looks up a u16 via g_actorManager's own +0x4C array (indexed by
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
            k1 = lbl_8029CFE8;
            k2 = lbl_8029CFEC;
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
                ManagerArrayEntry *arr = (ManagerArrayEntry *) g_actorManager->shapeTable;
                void *ptr = arr[idx + 1].ptr;

                *(u16 *) (task + 8) = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            *(u16 *) (task + 0xC) = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002CB9C
 * @note Size: 0xBC
 * @note Match: 100%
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
 * zero, looks up a u16 via g_actorManager's own +0x4C array (indexed
 * by actor's own +0x14, stride 8) into the task's own +0x8. Finally
 * sets +0xC to a fixed 0xF constant.
 */
void OpAllocTaskAndApplySpawnTemplate(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-5];
    s32 index = argStack[-4];
    u8 *actor = (u8 *) argStack[-1];

    if (actor != NULL) {
        u8 *task = (u8 *) AllocTask(argStack[-3], base + 0x38, NULL, 0, 0x70);

        *(void **) (base + 0x68 + index * 4) = task;

        if (task != NULL) {
            ApplySpawnTemplateToTask(task, (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-2]));
            *(void **) task = base;

            if (*(u16 *) (task + 0xA) == 0) {
                u16 idx = *(u16 *) (actor + 0x14);
                ManagerArrayEntry *arr = (ManagerArrayEntry *) g_actorManager->shapeTable;
                void *ptr = arr[idx + 1].ptr;

                *(u16 *) (task + 8) = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            *(u16 *) (task + 0xC) = 0xF;
        }
    }
}

/**
 * @note Address: 0x8002CC58
 * @note Size: 0x4C
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 4 argSlots values (2 int, 2 float)
 * to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-6.c. Reached only through
 * g_actorEventOpcodeTable, entry 195 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardSpawnParams7(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8008F370(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CD18
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Indexes into
 * g_actorManager's own array (stride 0x3A0) at stack[-2], reading a
 * 3-word block at that element's own +0x70, and selects one word by
 * stack[-1] (0/1/2) into record->result; any other selector value is a
 * no-op.
 */
void OpGetActorManagerElementField0x70Component(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 index = argStack[-2];
    s32 code = argStack[-1];
    u8 *base = (u8 *) &g_actorManager->widgets[index];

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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target not independently landed. Reached only through
 * g_actorEventOpcodeTable, entry 367 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardParams3_6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8008EA04(stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CDD0
 * @note Size: 0x44
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. If stack[-1] is non-zero, calls
 * fn_800BCBF8(g_actorManager's own +0xC field, stack[-1]).
 */
void OpForwardConditionalCall3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-1] != 0) {
        fn_800BCBF8((s32) g_actorManager->primaryWidget, stack[-1]);
    }
}

/**
 * @note Address: 0x8002CE48
 * @note Size: 0x34
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards g_actorManager
 * itself (the raw pointer, not a dereferenced field) plus 3 argSlots
 * values to a 4-arg target, no result stored. Target not independently
 * landed.
 */
void OpForwardGlobalThreeValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800ABE98(g_actorManager, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CEB0
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Forwards to fn_800ABF1C (same shape as
 * game/ForwardGlobalThreeValues1.c).
 */
void OpForwardGlobalThreeValues2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800ABF1C(g_actorManager, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CEE4
 * @note Size: 0x34
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Builds 2 Vec3s (v1 from stack[-6..-4], v2 from stack[-3..-1]) and
 * forwards them plus g_actorManager's own +0xC field, stack[-8], and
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

    fn_8008319C((s32) g_actorManager->primaryWidget, argStack[-8], argStack[-7], &v1, &v2);
}

/**
 * @note Address: 0x8002CF84
 * @note Size: 0x24
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_actorManager's own +0xC field, stack[-8], stack[-7],
 * stack[-6..-2] (5 floats), and stack[-1] to fn_80083540 (target not
 * independently landed - signature a working guess from this call
 * site).
 */
void OpForwardTwoValuesFiveFloatsAndValue1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80083540((s32) g_actorManager->primaryWidget, argStack[-8], argStack[-7], *(f32 *) &argStack[-6],
                *(f32 *) &argStack[-5], *(f32 *) &argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002CFF4
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards g_actorManager's own +0xC field, stack[-5], stack[-4], and
 * stack[-3..-1] (3 floats) to fn_80083B50 (target not independently
 * landed - signature a working guess from this call site).
 */
void OpForwardTwoValuesAndThreeFloats1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_80083B50((s32) g_actorManager->primaryWidget, argStack[-5], argStack[-4], *(f32 *) &argStack[-3],
                *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D034
 * @note Size: 0x2F8
 * @note Match: 97.55%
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
 * via lbl_8029CFE8/lbl_8029CFEC) and concatenates each into the task's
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
 *    `Mtx44`. Adding `__attribute__((aligned(16)))` to the local `mtx`
 *    (the established project trick for a local matrix passed to a
 *    matrix-building helper - see kero_cluster_codegen_techniques
 *    memory) reproduces this exactly, instead of the plain 0x60-byte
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
    Mtx44 mtx __attribute__((aligned(16)));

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
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x44), lbl_8029CFE8 * *(f32 *) &argStack[-3] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x50), lbl_8029CFE8 * *(f32 *) &argStack[-2] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x5C), lbl_8029CFE8 * *(f32 *) &argStack[-1] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    *(u16 *) (task + 0x18) |= 0x10;
                }
                iter += 4;
            }
        } else {
            iter = iterBase;
            for (i = 0; i < 4; i++) {
                u8 *task = *(u8 **) (iter + 0x68);

                if (task != NULL) {
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x44), lbl_8029CFE8 * *(f32 *) &argStack[-3] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x50), lbl_8029CFE8 * *(f32 *) &argStack[-2] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x5C), lbl_8029CFE8 * *(f32 *) &argStack[-1] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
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
            fn_80142170(mtx, lbl_8029CFE8 * *(f32 *) &argStack[-3] / lbl_8029CFEC);
            fn_801420F8(mtx, lbl_8029CFE8 * *(f32 *) &argStack[-2] / lbl_8029CFEC);
            fn_80142080(mtx, lbl_8029CFE8 * *(f32 *) &argStack[-1] / lbl_8029CFEC);
            fn_801402A8(task + 0xA0, task + 0xA0, mtx);
            *(u16 *) (task + 0x18) |= 0x10;
        }
    } else {
        u8 **tasks = (u8 **) iterBase;
        u8 *task = tasks[selector + 0x1A];

        if (task != NULL) {
            fn_80142170(mtx, lbl_8029CFE8 * *(f32 *) &argStack[-3] / lbl_8029CFEC);
            fn_801420F8(mtx, lbl_8029CFE8 * *(f32 *) &argStack[-2] / lbl_8029CFEC);
            fn_80142080(mtx, lbl_8029CFE8 * *(f32 *) &argStack[-1] / lbl_8029CFEC);
            fn_801402A8(task + 0xA0, task + 0xA0, mtx);
            *(u16 *) (task + 0x18) |= 0x10;
        }
    }
}

/**
 * @note Address: 0x8002D32C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Batch-mined from g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. `stack[-2]`'s own `+0x68` is a flat pointer
 * array (same "channels" shape as game/ActorEventHandlerCluster_8002772C.c, though
 * this handler never broadcasts - only ever installs into a single
 * indexed slot); `stack[-1]` selects which entry. Installs
 * MaybeInterpolateEasedValue's own address (game/InterpolateEasedValue.c
 * - previously noted there as "likely referenced only through a
 * function-pointer table", now confirmed to be exactly this table)
 * into the selected channel's own `+0x14` field, with no NULL check on
 * the channel pointer before writing. TRUE 100%, confirmed via
 * raw_bytes_match.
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
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If stack[-3] is NULL, no-op. Otherwise looks up a task pointer at
 * stack[-3]'s own +0x68 array (indexed by stack[-2]); if that's NULL,
 * no-op. Otherwise stores stack[-1] (degrees, DEG2RAD-converted via
 * lbl_8029CFE8/lbl_8029CFEC) into the task's own +0x78 float field,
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

    *(f32 *) (task + 0x78) = lbl_8029CFE8 * *(f32 *) &argStack[-1] / lbl_8029CFEC;
    *(void **) (task + 0x14) = (void *) fn_8008A8B4;
}

/**
 * @note Address: 0x8002D39C
 * @note Size: 0x28
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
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
