#include <dolphin/types.h>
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
#include "game/fn_800A62EC.h"
#include "game/fn_801396C0.h"
#include "game/fn_80140DE4.h"
#include "game/fn_80141890.h"

extern void *g_actorManager;
typedef struct BitFlagByte0x1F {
    u8 rest : 7;
    u8 bit0 : 1;
} BitFlagByte0x1F;
extern const f32 kPi; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern const f32 kHalfCircleDegrees;
extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */
typedef struct {
    f32 x, y, z;
} Vec3Table;
extern Vec3Table lbl_80166450[];
extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x80028B24
 * @note Size: 0x34
 *
 * Entry 381 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Stores `list[-1]` (an actor
 * pointer) into `g_actorManager`'s own pointer array at `+0x2c`,
 * indexed by `list[-2]`, then masks that same actor's `+0x10` flags
 * word down to just 2 bits (0x20000040). `list[-1]` is re-read fresh
 * from memory for the second use rather than cached. True 100%.
 */
void OpSetActorManagerSlotAndMaskField0x10(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    ((void **) ((u8 *) g_actorManager + 0x2c))[args[-2]] = (void *) args[-1];
    *(u32 *) ((u8 *) (void *) args[-1] + 0x10) &= 0x20000040;
}

/**
 * @note Address: 0x80028B58
 * @note Size: 0x88
 *
 * Entry 256 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `actor = list[-2]`; if
 * non-NULL, calls `fn_8003E6B8(actor, 0x1F)` then reads `val =
 * list[-1]` (re-read fresh from memory, not cached). If `val` has bit
 * 0x8000 set, stores the low 15 bits into `actor->unk74->unk1C` (a u16)
 * and sets bit 0 of `actor->unk74->unk1F` (a real single-bit bitfield -
 * confirmed via the exact `rlwimi` MWCC emits for it); otherwise stores
 * `val` verbatim (truncated to u16) into `actor->unk74->unk1C`.
 * `actor->unk74` is re-read fresh from memory for each use, never
 * cached. True 100%.
 */
void OpSetActorExtraDataField0x1CPacked(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *actor = (void *) args[-2];

    if (actor != NULL) {
        fn_8003E6B8(actor, 0x1f);

        if (args[-1] != 0) {
            if (args[-1] & 0x8000) {
                u8 *p = (u8 *) *(void **) ((u8 *) actor + 0x74);

                *(u16 *) (p + 0x1c) = (u16) (args[-1] & 0x7fff);
                p = (u8 *) *(void **) ((u8 *) actor + 0x74);
                ((BitFlagByte0x1F *) (p + 0x1f))->bit0 = 1;
            } else {
                u8 *p = (u8 *) *(void **) ((u8 *) actor + 0x74);

                *(u16 *) (p + 0x1c) = (u16) args[-1];
            }
        }
    }
}

/**
 * @note Address: 0x80028BE0
 * @note Size: 0x80
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002860C_text.s).
 * Reached through g_actorInitValueHandlers (see game/ActorEventRecord.h) -
 * `dest`/`list` are the real record/argSlots pair, not independent
 * pointers (`list[-2]` is a node pointer, `list[-1]` is the relative
 * offset forwarded to ResolveRelOffsetEntry(dest->ownerPtr, ...), same
 * idiom as the sweep_8002*.c cluster's own `ResolveRelOffsetEntry((s32)
 * dest->ownerPtr, ...)` calls). Pushes `list[-2]`'s node onto the front of
 * g_actorManager's own list at +0x24, after first unlinking it from
 * wherever it currently lives. Sibling of MaybeQueueActorSpawnB just
 * below, identical but for g_actorManager's +0x20 list instead. True 100%.
 */
void MaybeQueueActorSpawnA(ActorEventRecord *dest, s32 *list) {
    u8 *node = (u8 *) list[-2];

    if (node != NULL) {
        MaybeUnlinkPoolNode(node);
        *(void **) (node + 4) = *(void **) ((u8 *) g_actorManager + 0x24);
        *(void **) ((u8 *) g_actorManager + 0x24) = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028C60
 * @note Size: 0x80
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002860C_text.s).
 * Identical to MaybeQueueActorSpawnA immediately above but pushes onto
 * g_actorManager's +0x20 list instead of +0x24. True 100%.
 */
void MaybeQueueActorSpawnB(ActorEventRecord *dest, s32 *list) {
    u8 *node = (u8 *) list[-2];

    if (node != NULL) {
        MaybeUnlinkPoolNode(node);
        *(void **) (node + 4) = *(void **) ((u8 *) g_actorManager + 0x20);
        *(void **) ((u8 *) g_actorManager + 0x20) = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4));
    }
}

/**
 * @note Address: 0x80028CE0
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm. Reached through
 * g_actorInitValueHandlers (see game/ActorEventRecord.h) - `dest` (never
 * read here) and `list` are the real record/argSlots pair, same
 * "actor = list[-1]" convention as game/GetActorExtraDataField.c.
 * Directly installs a new extra-data buffer pointer (`list[-2]`) into
 * actor+0x74 (same field game/AllocExtraBuffer.c manages) and sets
 * actor+0x10's top bit (same 0x80000000 flag AllocExtraBuffer.c
 * documents).
 */
void MaybeForwardActorExtraDataPtrEvent(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];

    *(void **) ((u8 *) actor + 0x74) = (void *) list[-2];
    *(u32 *) ((u8 *) actor + 0x10) |= 0x80000000;
}

/**
 * @note Address: 0x80028CFC
 * @note Size: 0x2C
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-4]` is an "actor" pointer; its own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages and game/GetActorExtraDataField.c reads, no NULL check here)
 * gets `-list[-3]` and `-list[-2]` (negated f32) written to
 * `+0x10`/`+0x14`, then `list[-1]` unmodified (plain s32, not negated)
 * to `+0x18`. The negation on only the first 2 of 3 consecutive fields
 * is a genuine asymmetry in retail's own code, not a transcription
 * choice here. TRUE 100%, confirmed via raw_bytes_match.
 */
void OpSetActorExtraDataNegatedXYAndWord0x10(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 4) + 0x74);

    *(f32 *) ((u8 *) extraData + 0x10) = -(list[-3]);
    *(f32 *) ((u8 *) extraData + 0x14) = -(list[-2]);
    *(s32 *) ((u8 *) extraData + 0x18) = list[-1];
}

/**
 * @note Address: 0x80028D28
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ActorEventHandlerCluster_8002B608.c/2.c, forwarding to fn_80031980
 * instead. Target not independently landed.
 */
void OpForwardIntTwoFloats3(ActorEventRecord *dest, s32 *list) {
    fn_80031980(ARG(s32, 3), ARG(f32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x80028D54
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Uses list[-3] as a raw
 * actor pointer (not going through `dest`): writes 2 float argSlots
 * values into its own +0x74 sub-struct's +0x10/+0x14 fields, then
 * zeroes 4 u16 fields at +0x1C/+0x1E/+0x18/+0x1A (in that order, to
 * match retail's exact instruction order). Real struct/field names
 * unconfirmed.
 */
void OpSetActorSubStateVec2AndClearFlags(ActorEventRecord *dest, s32 *list) {
    u8 *sub = *(u8 **) ((u8 *) ARG(s32, 3) + 0x74);

    *(f32 *) (sub + 0x10) = list[-2];
    *(f32 *) (sub + 0x14) = list[-1];
    *(u16 *) (sub + 0x1C) = 0;
    *(u16 *) (sub + 0x1E) = 0;
    *(u16 *) (sub + 0x18) = 0;
    *(u16 *) (sub + 0x1A) = 0;
}

/**
 * @note Address: 0x80028D84
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ActorEventHandlerCluster_8002B608.c/2.c/3.c, forwarding to
 * fn_80032148 instead. Target not independently landed.
 */
void OpForwardIntTwoFloats4(ActorEventRecord *dest, s32 *list) {
    fn_80032148(ARG(s32, 3), ARG(f32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x80028DB0
 * @note Size: 0x74
 *
 * Entry 206 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-5])->
 * unk74`; forwards `{list[-4],list[-3],list[-2]}` as a Vec3 to
 * `fn_80140DE4(inner+0x10, vec3)`, then writes `(kPi *
 * list[-1]) / kHalfCircleDegrees` into `inner->unk1c` - the same
 * angle/scale-ratio formula used by ForwardLevelDataParams.c. True 100%.
 */
void OpSetActorExtraDataVec3AndAngleField0x1C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *outer = (void *) args[-5];
    u8 *inner = (u8 *) *(void **) ((u8 *) outer + 0x74);
    f32 vec3[3];

    vec3[0] = *(f32 *) &args[-4];
    vec3[1] = *(f32 *) &args[-3];
    vec3[2] = *(f32 *) &args[-2];
    fn_80140DE4(inner + 0x10, vec3);

    *(f32 *) (inner + 0x1c) = (kPi * *(f32 *) &args[-1]) / kHalfCircleDegrees;
}

/**
 * @note Address: 0x80028E24
 * @note Size: 0x60
 *
 * Entry 52 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `inner = ((void*)list[-2])->unk74`. If
 * `list[-1] > 0`, resolves `ResolveRelOffsetEntry(record->ownerPtr,
 * list[-1]) + 4` as the second argument to `fn_801396C0(inner+0x10,
 * arg2)`, else passes NULL. Finally zeroes `inner->unk8`. True 100%.
 */
void MaybeForwardResolvedOffsetToHelper0x10(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-2] + 0x74);
    void *arg2;

    if (args[-1] > 0) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-1]);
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
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Reads
 * `list[-1]`'s own extra-data buffer (+0x74) and extracts bit 0xD of its
 * +6 u16 flags field into dest->result - the same +6 flags word other
 * confirmed handlers in this cluster clear/set (see
 * game/SetActorExtraDataFloatField0xC.c's 0x2000 bit, one bit higher).
 * Graduated out of the sweep pile.
 */
void MaybeForwardExtraDataField0x6Bit(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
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
 *
 * Entry 50 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-3])->
 * unk74`. Looks up `g_actorManager->unk4c`'s table by `list[-2]->unk14`
 * and `list[-1]->unk14` (both u16 indices) and stores each looked-up
 * entry's field into `inner->unk10`/`inner->unk14`. True 100%.
 */
void OpCopyActorManagerLookupFieldsToExtraData(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4c);
    u16 idx1 = *(u16 *) ((u8 *) (void *) args[-2] + 0x14);
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-3] + 0x74);

    *(s32 *) (inner + 0x10) = table[idx1 + 1].field0;

    {
        u16 idx2 = *(u16 *) ((u8 *) (void *) args[-1] + 0x14);

        *(s32 *) (inner + 0x14) = table[idx2 + 1].field0;
    }
}

/**
 * @note Address: 0x80028EE0
 * @note Size: 0xB4
 *
 * Entry 49 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-3])->
 * unk74`. Builds a rotation matrix via AxisAngleToMtx44 from a fixed
 * axis table (`lbl_80166450`, indexed by `list[-2]`) and an angle
 * `(kPi * list[-1]) / kHalfCircleDegrees` (the same ratio formula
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
void OpSetActorExtraDataRotationMatrix3x3Fields(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    f32 *axis = (f32 *) &lbl_80166450[args[-2]];
    f32 angle = (kPi * *(f32 *) &args[-1]) / kHalfCircleDegrees;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-3] + 0x74);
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
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Writes `list[-1]` into `list[-2]`'s own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages) at `+0xC`, resets its `+8` field to 0.0f, and clears bit
 * 0x2000 of its `+6` u16 flags word.
 */
void OpSetActorExtraDataFloatField0xC(ActorEventRecord *dest, s32 *list) {
    f32 value = ARG(f32, 1);
    void *extraData = *(void **) ((u8 *) ARG(s32, 2) + 0x74);

    *(f32 *) ((u8 *) extraData + 0xC) = value;
    *(f32 *) ((u8 *) extraData + 8) = kActorEventFloatZero;
    *(u16 *) ((u8 *) extraData + 6) &= ~0x2000;
}

/**
 * @note Address: 0x80028FBC
 * @note Size: 0x50
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80028E9C_text.s).
 * Reached through g_actorInitValueHandlers (see game/ActorEventRecord.h),
 * same "list[-2] is a node pointer" convention as MaybeQueueActorSpawnA/B
 * (game/ActorSpawnQueue.c): `node+0x74` is its render-slot/extra-data
 * sub-struct (the SAME ctx+0x74 field AllocExtraBuffer.c manages -
 * genuinely polymorphic across actor types, not modeled as one shared
 * struct here, see AllocExtraBuffer.c/RenderSlotLink.c's own comments).
 * Spawns via fn_800A62EC(g_actorManager+0x58, list[-1], node), stores the
 * result at slot+0, then sets bit 0x4000 (and clears bit 0x200) on a u16
 * at slot+6. `dest` (r3) is a real argument at the call site but is never
 * read here - confirmed via disasm, `list` (the useful argument) arrives
 * in r4, not r3, exactly like MaybeQueueActorSpawnA/B's own (dest, list)
 * signature.
 */
void MaybeSpawnActorFromList(ActorEventRecord *dest, s32 *list) {
    u8 *node = (u8 *) list[-2];
    u8 *slot = *(u8 **) (node + 0x74);

    *(s32 *) slot = fn_800A62EC(*(s32 *) ((u8 *) g_actorManager + 0x58), list[-1], node);
    *(u16 *) (slot + 6) = (*(u16 *) (slot + 6) & ~0x0200) | 0x4000;
}

/**
 * @note Address: 0x8002900C
 * @note Size: 0x50
 *
 * Looks up a message-texture-cache slot via GetMessageTexCacheSlot
 * (the same lbl_8029A810+0x1168 base game/BindTextRenderState.c and
 * game/FlushMessageTextureCacheEntry.c use) keyed by `list[-1]`,
 * stores the resulting slot pointer into `list[-2]`'s (the actor)
 * extra-data buffer (+0x74)'s own first word, and sets bit 0x200 in
 * that buffer's +6 flags field - same extra-data-buffer convention as
 * game/ForwardExtraDataClearFlags0x6.c. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_8002900C_text.s).
 */
void OpSetActorMessageTexCacheSlot(void *owner, void *list) {
    void *actor = ARG(void *, 2);
    s32 index = ARG(s32, 1);
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(void **) extraData = GetMessageTexCacheSlot(((RenderState *) lbl_8029A810)->messageTexCacheBase, index);
    *(u16 *) ((u8 *) extraData + 6) |= 0x200;
}

/**
 * @note Address: 0x8002905C
 * @note Size: 0x84
 *
 * Entry 45 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-1])->
 * unk74`. Calls `fn_80141890` twice into a stack Vec3 temp, once with
 * `inner+0x10` and once with `inner+0x20`, copying each result back
 * into `inner+0x10..0x18` / `inner+0x20..0x28` respectively. True 100%.
 */
void OpTransformActorExtraDataVec3Pair(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-1] + 0x74);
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

/* Both functions batch-mined from g_actorInitValueHandlers. `dest`
 * (K&R dead first param) is never touched. Both target `list[-5]`'s
 * own `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages, no NULL check here) and write 4 consecutive f32 fields
 * from `list[-4]/list[-3]/list[-2]/list[-1]`; they differ only in the
 * target offset. Both TRUE 100%, confirmed via raw_bytes_match. */

/**
 * @note Address: 0x800290E0
 * @note Size: 0x2C
 *
 * Writes to `+0x20/+0x24/+0x28/+0x2C`.
 */
void OpSetActorExtraDataFourFloatField0x20(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 5) + 0x74);

    *(f32 *) ((u8 *) extraData + 0x20) = list[-4];
    *(f32 *) ((u8 *) extraData + 0x24) = list[-3];
    *(f32 *) ((u8 *) extraData + 0x28) = list[-2];
    *(f32 *) ((u8 *) extraData + 0x2C) = list[-1];
}

/**
 * @note Address: 0x8002910C
 * @note Size: 0x2C
 *
 * Sibling of OpSetActorExtraDataFourFloatField0x20 (same shape):
 * writes to `+0x10/+0x14/+0x18/+0x1C`.
 */
void OpSetActorExtraDataFourFloatField0x10(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 5) + 0x74);

    *(f32 *) ((u8 *) extraData + 0x10) = list[-4];
    *(f32 *) ((u8 *) extraData + 0x14) = list[-3];
    *(f32 *) ((u8 *) extraData + 0x18) = list[-2];
    *(f32 *) ((u8 *) extraData + 0x1C) = list[-1];
}
