#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>
#include "game/RenderSlotFlags.h"
#include "game/PoolNodeList.h"
#include "game/AllocSpawnRangesFromTemplate.h"
#include "game/ResolveRelOffsetEntry.h"
#include <dolphin/mtx.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/BuildRotationMatrices.h"
#include "game/fn_80031980.h"
#include "game/fn_80032148.h"
#include "game/GetBoundsCheckedTableEntry.h"
#include "game/fn_801396C0.h"
#include "game/fn_80140DE4.h"
#include "game/fn_80141890.h"
#include "game/ActorManager.h"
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

typedef struct BitFlagByte0x1F {
    u8 rest : 7;
    u8 bit0 : 1;
} BitFlagByte0x1F;
extern const f32 kPi; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern const f32 kHalfCircleDegrees;
extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */
/* Real identity axis/basis table (X/Y/Z unit vectors) - confirmed via
 * direct DOL byte read at 0x80166450: {1,0,0},{0,1,0},{0,0,1}, followed
 * by a 4-byte zero pad before the next real symbol (jumptable_80166478). */
extern Vec lbl_80166450[3];
extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x80028B24
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Entry 381 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * Stores `stack[-1]` (an actor pointer) into `g_actorManager`'s own
 * pointer array at `+0x2c`, indexed by `stack[-2]`, then masks that
 * same actor's `+0x10` flags word down to just 2 bits (0x20000040).
 * `stack[-1]` is re-read fresh from memory for the second use rather
 * than cached.
 */
void OpSetActorManagerSlotAndMaskField0x10(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    g_actorManager->field0x2C[argStack[-2]] = (void *) argStack[-1];
    *(u32 *) ((u8 *) (void *) argStack[-1] + 0x10) &= 0x20000040;
}

/**
 * @note Address: 0x80028B58
 * @note Size: 0x88
 * @note Match: 100%
 *
 * Entry 256 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `actor = stack[-2]`; if non-NULL, calls `fn_8003E6B8(actor, 0x1F)`
 * then reads `val = stack[-1]`. If `val` has bit 0x8000 set, stores the
 * low 15 bits into `actor->unk74->unk1C` (a u16) and sets bit 0 of
 * `actor->unk74->unk1F`; otherwise stores `val` verbatim (truncated to
 * u16) into `actor->unk74->unk1C`.
 */
void OpSetActorExtraDataField0x1CPacked(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *actor = (void *) argStack[-2];

    if (actor != NULL) {
        fn_8003E6B8(actor, 0x1f);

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
 * @note Match: 100%
 *
 * Reached through g_actorEventOpcodeTable (see game/ActorEventRecord.h).
 * `stack[-2]` is a node pointer, `stack[-1]` is a relative offset
 * forwarded to ResolveRelOffsetEntry(dest->ownerPtr, ...). Pushes
 * `stack[-2]`'s node onto the front of g_actorManager's own list at
 * +0x24, after first unlinking it from wherever it currently lives.
 */
void OpQueueActorSpawnA(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *node = (u8 *) stack[-2];

    if (node != NULL) {
        UnlinkPoolNode(node);
        *(void **) (node + 4) = g_actorManager->spawnQueueAHead;
        g_actorManager->spawnQueueAHead = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028C60
 * @note Size: 0x80
 * @note Match: 100%
 *
 * Identical to OpQueueActorSpawnA immediately above but pushes onto
 * g_actorManager's +0x20 list instead of +0x24.
 */
void OpQueueActorSpawnB(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *node = (u8 *) stack[-2];

    if (node != NULL) {
        UnlinkPoolNode(node);
        *(void **) (node + 4) = g_actorManager->spawnQueueBHead;
        g_actorManager->spawnQueueBHead = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028CE0
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Reached only through
 * g_actorEventOpcodeTable, entry 224 (see game/ActorEventRecord.h; no
 * direct `bl` callers found anywhere else in the project) - `dest`
 * (never read here) and `stack` are the real record/argSlots pair, same
 * "actor = stack[-1]" convention as game/GetActorExtraDataField.c.
 * Directly installs a new extra-data buffer pointer (`stack[-2]`) into
 * actor+0x74 (same field game/AllocExtraBuffer.c manages) and sets
 * actor+0x10's top bit (same 0x80000000 flag AllocExtraBuffer.c
 * documents).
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
 * @note Match: 100%
 *
 * Reached through g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. `stack[-4]` is an "actor" pointer; its own
 * `+0x74` extra-data buffer gets `-stack[-3]` and `-stack[-2]` (negated
 * f32) written to `+0x10`/`+0x14`, then `stack[-1]` unmodified (plain
 * s32, not negated) to `+0x18`. The negation on only the first 2 of 3
 * consecutive fields is a genuine asymmetry in retail's own code, not a
 * transcription choice here.
 */
void OpSetActorExtraDataNegatedXYAndWord0x10(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-4] + 0x74);

    *(f32 *) ((u8 *) extraData + 0x10) = -(stack[-3]);
    *(f32 *) ((u8 *) extraData + 0x14) = -(stack[-2]);
    *(s32 *) ((u8 *) extraData + 0x18) = stack[-1];
}

/**
 * @note Address: 0x80028D28
 * @note Size: 0x2C
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Entry 206 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-5])->unk74`; forwards
 * `{stack[-4],stack[-3],stack[-2]}` as a Vec3 to
 * `fn_80140DE4(inner+0x10, vec3)`, then writes `(kPi * stack[-1]) /
 * kHalfCircleDegrees` into `inner->unk1c` - the same angle/scale-ratio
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

    *(f32 *) (inner + 0x1c) = (kPi * *(f32 *) &argStack[-1]) / kHalfCircleDegrees;
}

/**
 * @note Address: 0x80028E24
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Entry 52 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `inner =
 * ((void*)stack[-2])->unk74`. If `stack[-1] > 0`, resolves
 * `ResolveRelOffsetEntry(record->ownerPtr, stack[-1]) + 4` as the
 * second argument to `fn_801396C0(inner+0x10, arg2)`, else passes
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

    fn_801396C0(inner + 0x10, arg2);
    *(f32 *) (inner + 0x8) = kActorEventFloatZero;
}

/**
 * @note Address: 0x80028E84
 * @note Size: 0x18
 * @note Match: 100%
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

/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a
 * given index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick as GetArrayElementField0xC.c, avoiding
 * the indexed_load_store_plateau codegen. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x80028E9C
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Entry 50 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-3])->unk74`. Looks up `g_actorManager->unk4c`'s
 * table by `stack[-2]->unk14` and `stack[-1]->unk14` (both u16 indices)
 * and stores each looked-up entry's field into
 * `inner->unk10`/`inner->unk14`.
 */
void OpCopyActorManagerLookupFieldsToExtraData(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u16 idx1 = *(u16 *) ((u8 *) (void *) argStack[-2] + 0x14);
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-3] + 0x74);

    *(s32 *) (inner + 0x10) = table[idx1 + 1].field0;

    {
        u16 idx2 = *(u16 *) ((u8 *) (void *) argStack[-1] + 0x14);

        *(s32 *) (inner + 0x14) = table[idx2 + 1].field0;
    }
}

/**
 * @note Address: 0x80028EE0
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Entry 49 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)stack[-3])->
 * unk74`. Builds a rotation matrix via AxisAngleToMtx44 from a fixed
 * axis table (`lbl_80166450`, indexed by `stack[-2]`) and an angle
 * `(kPi * stack[-1]) / kHalfCircleDegrees` (the same ratio formula
 * used by ForwardLevelDataParams.c/OpSetActorExtraDataVec3AndAngleField0x1C.c), then scatters the
 * 3x3 rotation submatrix into `inner`'s own +0x24 nested struct -
 * identical flattening to ForwardAxisAngleToActorManagerRotation.c.
 *
 * NonMatching, extremely close (only 2 instructions swapped/6 bytes
 * differ out of 0xB4): retail schedules the `kPi` sda21 load
 * before the `lbl_80166450` far-address materialization; MWCC schedules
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
    f32 *axis = (f32 *) &lbl_80166450[argStack[-2]];
    f32 angle = (kPi * *(f32 *) &argStack[-1]) / kHalfCircleDegrees;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-3] + 0x74);
    Mtx44 mtx __attribute__((aligned(16)));

    AxisAngleToMtx44(mtx, axis, angle);

    *(f32 *) (inner + 0x24) = mtx[0][0];
    *(f32 *) (inner + 0x28) = mtx[1][0];
    *(f32 *) (inner + 0x2c) = mtx[2][0];
    *(f32 *) (inner + 0x30) = mtx[0][1];
    *(f32 *) (inner + 0x34) = mtx[1][1];
    *(f32 *) (inner + 0x38) = mtx[2][1];
    *(f32 *) (inner + 0x3c) = mtx[0][2];
    *(f32 *) (inner + 0x40) = mtx[1][2];
    *(f32 *) (inner + 0x44) = mtx[2][2];
}

/**
 * @note Address: 0x80028F94
 * @note Size: 0x28
 * @note Match: 100%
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
    *(f32 *) ((u8 *) extraData + 8) = kActorEventFloatZero;
    *(u16 *) ((u8 *) extraData + 6) &= ~0x2000;
}

/**
 * @note Address: 0x80028FBC
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80028E9C_text.s).
 * Reached only through g_actorEventOpcodeTable, entry 47 (see
 * game/ActorEventRecord.h; no direct `bl` callers found anywhere else
 * in the project), same "stack[-2] is a node pointer" convention as
 * OpQueueActorSpawnA/B
 * (game/ActorSpawnQueue.c): `node+0x74` is its render-slot/extra-data
 * sub-struct (the SAME ctx+0x74 field AllocExtraBuffer.c manages -
 * genuinely polymorphic across actor types, not modeled as one shared
 * struct here, see AllocExtraBuffer.c/RenderSlotLink.c's own comments).
 * Spawns via GetBoundsCheckedTableEntry(g_actorManager+0x58, stack[-1], node), stores the
 * result at slot+0, then sets bit 0x4000 (and clears bit 0x200) on a u16
 * at slot+6. `dest` (r3) is a real argument at the call site but is never
 * read here - confirmed via disasm, `stack` (the useful argument) arrives
 * in r4, not r3, exactly like OpQueueActorSpawnA/B's own (dest, list)
 * signature.
 */
void OpSpawnActorFromList(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *node = (u8 *) stack[-2];
    u8 *slot = *(u8 **) (node + 0x74);

    *(s32 *) slot = GetBoundsCheckedTableEntry((s32) g_actorManager->spawnRecordTable, stack[-1], node);
    *(u16 *) (slot + 6) = (*(u16 *) (slot + 6) & ~0x0200) | 0x4000;
}

/**
 * @note Address: 0x8002900C
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Looks up a message-texture-cache slot via GetMessageTexCacheSlot
 * (the same lbl_8029A810+0x1168 base game/BindTextRenderState.c and
 * game/FlushMessageTextureCacheEntry.c use) keyed by `stack[-1]`,
 * stores the resulting slot pointer into `stack[-2]`'s (the actor)
 * extra-data buffer (+0x74)'s own first word, and sets bit 0x200 in
 * that buffer's +6 flags field.
 */
void OpSetActorMessageTexCacheSlot(ActorEventRecord *owner, void *stack) {
    void *actor = ((void **) stack)[-2];
    s32 index = ((s32 *) stack)[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(void **) extraData = GetMessageTexCacheSlot(((RenderState *) lbl_8029A810)->messageTexCacheBase, index);
    *(u16 *) ((u8 *) extraData + 6) |= 0x200;
}

/**
 * @note Address: 0x8002905C
 * @note Size: 0x84
 * @note Match: 100%
 *
 * Entry 45 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-1])->unk74`. Calls `fn_80141890` twice into
 * a stack Vec3 temp, once with `inner+0x10` and once with
 * `inner+0x20`, copying each result back into `inner+0x10..0x18` /
 * `inner+0x20..0x28` respectively.
 */
void OpTransformActorExtraDataVec3Pair(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-1] + 0x74);
    f32 vec[3] __attribute__((aligned(16)));

    fn_80141890(vec, inner + 0x10);
    *(f32 *) (inner + 0x10) = vec[0];
    *(f32 *) (inner + 0x14) = vec[1];
    *(f32 *) (inner + 0x18) = vec[2];

    fn_80141890(vec, inner + 0x20);
    *(f32 *) (inner + 0x20) = vec[0];
    *(f32 *) (inner + 0x24) = vec[1];
    *(f32 *) (inner + 0x28) = vec[2];
}

/* Both functions below are reached through g_actorEventOpcodeTable.
 * `dest` (K&R dead first param) is never touched. Both target
 * `stack[-5]`'s own `+0x74` extra-data buffer and write 4 consecutive
 * f32 fields from `stack[-4]/stack[-3]/stack[-2]/stack[-1]`; they differ
 * only in the target offset. */

/**
 * @note Address: 0x800290E0
 * @note Size: 0x2C
 * @note Match: 100%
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
 * @note Match: 100%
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
