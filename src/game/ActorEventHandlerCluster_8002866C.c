#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/fn_80030964.h"
#include "game/SetActorSpawnRecordFlagBit0x8000.h"
#include "game/AllocNextZeroedTableEntry.h"
#include "game/ActorManager.h"
#include "game/OpForwardPtrTwoValues1.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x30.h"

extern f32 g_colorQuantizeScale255[2];
extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */

/**
 * @note Address: 0x8002866C
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read; instead uses its own target pointer from
 * `stack[-4]`, cached in one local (unlike sibling
 * OpSetVec3FieldViaIndirectPtr0x38, which re-reads stack[-4] fresh
 * before each store - a real difference between these two "identical-
 * looking" siblings, not a copy-paste oversight). Sibling to
 * OpSetVec3FieldViaIndirectPtr0x10/0x1C/0x38 (same shape, different
 * target offset). Writes 3 consecutive f32 fields (+0x30/+0x34/+0x38,
 * likely a Vec3) from stack[-3]/stack[-2]/stack[-1]. Reached only
 * through g_actorEventOpcodeTable, entry 56 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpSetVec3FieldViaIndirectPtr0x30(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *p = (u8 *) stack[-4];

    *(f32 *) (p + 0x30) = *(f32 *) &stack[-3];
    *(f32 *) (p + 0x34) = *(f32 *) &stack[-2];
    *(f32 *) (p + 0x38) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x8002868C
 * @note Size: 0x190
 * @note Match: 100%
 *
 * Entry 55 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL and ground-truth disasm.
 *
 * `record` (the dispatcher's first arg) is dead here; the real
 * destination is `dst = stack[-5]`, a pointer stashed 5 slots back in
 * argSlots. `stack[-4]` is a 3-bit flags word, re-read FRESH from
 * memory for each of the 3 independent bit tests below (not cached -
 * matches this cluster's other "re-read rather than cache" siblings).
 * The same 3 floats (stack[-3]/stack[-2]/stack[-1], presumably an RGB
 * triple) are quantized to bytes (multiplied by g_colorQuantizeScale255
 * = {255,255}, alpha slot padded with the shared 0.0f constant, then
 * packed via GQR2 - real Gekko paired-single math m2c cannot decode,
 * hand-transcribed as an asm island per the kero_ps_math_asm_blocks
 * pattern already used in LevelStateUpdate.c) and conditionally stored
 * to one of 3 dst fields (+0xc/+0x4/+0x8) selected by which flag bit is
 * set; each store also updates bit 0/1/2 of dst->unk44 based on whether
 * the packed word came out zero (compared unsigned - real `cmplwi`).
 * True 100%. Needed `__attribute__((aligned(16)))` on each `in4` local
 * to reproduce retail's dynamic 8-byte stack-realignment prologue
 * (`clrlwi`/`subfic`/`stwux`) - without it MWCC emits a plain `stwu`
 * and the whole function's stack layout shifts.
 */
void OpStoreQuantizedColorByFlag(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *dst = (u8 *) argStack[-5];

    if (argStack[-4] & 1) {
        f32 in4[4] __attribute__((aligned(16)));
        s32 packed;

        in4[0] = *(f32 *) &argStack[-3];
        in4[1] = *(f32 *) &argStack[-2];
        in4[2] = *(f32 *) &argStack[-1];
        in4[3] = kActorEventFloatZero;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0xc) = packed;
        if (*(u32 *) (dst + 0xc) == 0) {
            *(u32 *) (dst + 0x44) &= ~1;
        } else {
            *(u32 *) (dst + 0x44) |= 1;
        }
    }
    if (argStack[-4] & 2) {
        f32 in4[4] __attribute__((aligned(16)));
        s32 packed;

        in4[0] = *(f32 *) &argStack[-3];
        in4[1] = *(f32 *) &argStack[-2];
        in4[2] = *(f32 *) &argStack[-1];
        in4[3] = kActorEventFloatZero;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0x4) = packed;
        if (*(u32 *) (dst + 0x4) == 0) {
            *(u32 *) (dst + 0x44) &= ~2;
        } else {
            *(u32 *) (dst + 0x44) |= 2;
        }
    }
    if (argStack[-4] & 4) {
        f32 in4[4] __attribute__((aligned(16)));
        s32 packed;

        in4[0] = *(f32 *) &argStack[-3];
        in4[1] = *(f32 *) &argStack[-2];
        in4[2] = *(f32 *) &argStack[-1];
        in4[3] = kActorEventFloatZero;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0x8) = packed;
        if (*(u32 *) (dst + 0x8) == 0) {
            *(u32 *) (dst + 0x44) &= ~4;
        } else {
            *(u32 *) (dst + 0x44) |= 4;
        }
    }
}

/**
 * @note Address: 0x8002881C
 * @note Size: 0x238
 * @note Match: 88.15%
 *
 * Entry 54 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm.
 *
 * `res = ResolveRelOffsetEntry(record->ownerPtr, stack[-1])` resolves a
 * source record; `dest = AllocNextZeroedTableEntry(g_actorManager->unk58)` allocates
 * (or fetches) the destination. If `dest` is non-NULL: copies
 * `res->unk4` (an integer "kind" selector) verbatim to `dest->unk0`,
 * then quantizes 3 separate float triples (`res+0x8`/`res+0x14`/
 * `res+0x20`, each padded with the shared 0.0f alpha constant) to bytes
 * via `g_colorQuantizeScale255` (same Gekko paired-single pack as
 * OpStoreQuantizedColorByFlag - undecodable by m2c, hand-transcribed per the
 * kero_ps_math_asm_blocks pattern) into `dest->unk4/unk8/unkc`. Then
 * switches on the (freshly re-read) `res->unk4` kind selector to copy a
 * kind-specific tail of fields from `res+0x2c..` into `dest`'s upper
 * fields (case 1/2/3 each copy a different field layout, case 2's
 * being the widest - 9 floats + 1 word). Finally stores `dest` itself
 * (possibly NULL) into `record->result`.
 *
 * NonMatching: logic/field layout confirmed correct via disasm.
 * Residual is a deep -O4 scheduling artifact: retail loads the
 * invariant scale pair and the 0.0f alpha constant ONCE before all 3
 * quantize blocks (kept live in f3/f4 the whole time) and additionally
 * hoists each block's "stage the alpha constant at sp+0x2c" store into
 * the TAIL of the PREVIOUS block (since it has no dependency blocking
 * an earlier schedule) rather than the head of its own block. Not
 * reproduced by 3 independently-scoped asm islands (each reloads the
 * constant/scale fresh); not chased further given batch size.
 */
void OpBuildQuantizedColorEntry(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 res = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-1]);
    u8 *dest = (u8 *) AllocNextZeroedTableEntry((s32) g_actorManager->spawnRecordTable);

    if (dest != NULL) {
        u8 *r = (u8 *) res;

        *(s32 *) (dest + 0x0) = *(s32 *) (r + 0x4);

        {
            f32 in4[4] __attribute__((aligned(16)));
            s32 packed;

            in4[0] = *(f32 *) (r + 0x8);
            in4[1] = *(f32 *) (r + 0xc);
            in4[2] = *(f32 *) (r + 0x10);
            in4[3] = kActorEventFloatZero;
            {
                register f32 ps0, ps1, ps2;
                register f32 *outVec = in4;
                register f32 *scale = g_colorQuantizeScale255;
                register u8 *dstBytes = (u8 *) &packed;
                asm {
                    psq_l ps2, 0(outVec), 0, 0
                    psq_l ps0, 0(scale), 0, 0
                    psq_l ps1, 8(outVec), 0, 0
                    ps_mul ps2, ps2, ps0
                    ps_mul ps1, ps1, ps0
                    psq_st ps2, 0(dstBytes), 0, 2
                    psq_st ps1, 2(dstBytes), 0, 2
                }
            }
            *(s32 *) (dest + 0x4) = packed;
        }

        {
            f32 in4[4] __attribute__((aligned(16)));
            s32 packed;

            in4[0] = *(f32 *) (r + 0x14);
            in4[1] = *(f32 *) (r + 0x18);
            in4[2] = *(f32 *) (r + 0x1c);
            in4[3] = kActorEventFloatZero;
            {
                register f32 ps0, ps1, ps2;
                register f32 *outVec = in4;
                register f32 *scale = g_colorQuantizeScale255;
                register u8 *dstBytes = (u8 *) &packed;
                asm {
                    psq_l ps2, 0(outVec), 0, 0
                    psq_l ps0, 0(scale), 0, 0
                    psq_l ps1, 8(outVec), 0, 0
                    ps_mul ps2, ps2, ps0
                    ps_mul ps1, ps1, ps0
                    psq_st ps2, 0(dstBytes), 0, 2
                    psq_st ps1, 2(dstBytes), 0, 2
                }
            }
            *(s32 *) (dest + 0x8) = packed;
        }

        {
            f32 in4[4] __attribute__((aligned(16)));
            s32 packed;

            in4[0] = *(f32 *) (r + 0x20);
            in4[1] = *(f32 *) (r + 0x24);
            in4[2] = *(f32 *) (r + 0x28);
            in4[3] = kActorEventFloatZero;
            {
                register f32 ps0, ps1, ps2;
                register f32 *outVec = in4;
                register f32 *scale = g_colorQuantizeScale255;
                register u8 *dstBytes = (u8 *) &packed;
                asm {
                    psq_l ps2, 0(outVec), 0, 0
                    psq_l ps0, 0(scale), 0, 0
                    psq_l ps1, 8(outVec), 0, 0
                    ps_mul ps2, ps2, ps0
                    ps_mul ps1, ps1, ps0
                    psq_st ps2, 0(dstBytes), 0, 2
                    psq_st ps1, 2(dstBytes), 0, 2
                }
            }
            *(s32 *) (dest + 0xc) = packed;
        }

        switch (*(s32 *) (r + 0x4)) {
        case 1:
            *(f32 *) (dest + 0x10) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x14) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x18) = *(f32 *) (r + 0x34);
            *(f32 *) (dest + 0x28) = *(f32 *) (r + 0x38);
            *(f32 *) (dest + 0x2c) = *(f32 *) (r + 0x3c);
            *(f32 *) (dest + 0x30) = *(f32 *) (r + 0x40);
            *(f32 *) (dest + 0x34) = *(f32 *) (r + 0x44);
            *(s32 *) (dest + 0x44) = *(s32 *) (r + 0x4c);
            break;
        case 2:
            *(f32 *) (dest + 0x10) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x14) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x18) = *(f32 *) (r + 0x34);
            *(f32 *) (dest + 0x1c) = *(f32 *) (r + 0x38);
            *(f32 *) (dest + 0x20) = *(f32 *) (r + 0x3c);
            *(f32 *) (dest + 0x24) = *(f32 *) (r + 0x40);
            *(f32 *) (dest + 0x28) = *(f32 *) (r + 0x44);
            *(f32 *) (dest + 0x2c) = *(f32 *) (r + 0x48);
            *(f32 *) (dest + 0x30) = *(f32 *) (r + 0x4c);
            *(s32 *) (dest + 0x34) = *(s32 *) (r + 0x50);
            break;
        case 3:
            *(f32 *) (dest + 0x1c) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x20) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x24) = *(f32 *) (r + 0x34);
            *(s32 *) (dest + 0x44) = *(s32 *) (r + 0x38);
            break;
        default:
            break;
        }
    }

    record->result = (s32) dest;
}

/**
 * @note Address: 0x80028A54
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x58 field (same field as game/ForwardPoolFieldToArrayCopy.c)
 * and forwards it plus 2 argSlots values to SetActorSpawnRecordFlagBit0x8000
 * (game/SetActorSpawnRecordFlagBit0x8000.c), no result stored.
 */
void OpForwardPtrTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSpawnRecordFlagBit0x8000((s32) g_actorManager->spawnRecordTable, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80028A88
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Entry 399 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record`
 * (dispatcher's first arg) is dead - the classic K&R shape. Forwards
 * `stack[-4]->unk74` (a pointer field one more indirection out),
 * `stack[-3]`, `stack[-2]` and `stack[-1]` (as a float) straight through
 * to fn_80030964.
 */
void OpForwardIndirectFieldTwoValuesAndFloat1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *base = (void *) argStack[-4];

    fn_80030964(*(void **) ((u8 *) base + 0x74), argStack[-3], argStack[-2], *(f32 *) &argStack[-1]);
}
