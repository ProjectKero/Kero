#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TestSweepVsFacePlaneAndPolygon.h"
#include "game/ActorManager.h"
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

 /* game/TestSweepVsFacePlaneAndPolygon.c, now decompiled */

/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a given
 * index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick as OpCopyActorManagerLookupFieldsToExtraData.c/TestPointWithinScaledRadiusOfAabb.c. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/* record.pos(+0x34..+0x3c) += calleeOutput(record+0x10..+0x18), written
 * both to `out` and refreshed into the record's own pos copy so the next
 * query iteration accumulates against the running total (paired-single,
 * same overread-into-adjacent-memory idiom as elsewhere in this cluster:
 * the second store legitimately writes 4 bytes past `out`'s own 3 floats,
 * matching retail exactly). */
static void MaybeAccumulateRecordOutput(register void *out, register void *record) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0x34(record), 0, 0
        psq_l    f1, 0x10(record), 0, 0
        psq_l    f2, 0x3c(record), 1, 0
        psq_l    f0, 0x18(record), 1, 0
        ps_add   f3, f3, f1
        ps_add   f2, f2, f0
        psq_st   f3, 0(out), 0, 0
        psq_st   f2, 8(out), 1, 0
        lwz      r3, 0(out)
        lwz      r0, 4(out)
        stw      r3, 0x34(record)
        stw      r0, 0x38(record)
        lwz      r0, 8(out)
        stw      r0, 0x3c(record)
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B2F74
 * @note Size: 0x12C
 * @note Match: 86.51% (fuzzy)
 *
 * `a`'s own `+0x14` u16 indexes g_actorManager's `+0x4c` table (see
 * TestPointWithinScaledRadiusOfAabb.c for the same table/indexing trick) to find an entry
 * whose own `+0x20`/`+0x22` u16 pair selects a sub-range of a variable-
 * length-record list at entry+0x30 (same node/entry co-iteration idiom,
 * length-prefixed records, as fn_800B3C44.c - the two are siblings over
 * the same per-level record list). Builds a local query record from `b`
 * (raw-copies its own +0x38/+0x3c/+0x40 fields), `c` (a Vec3, copied as
 * the record's running "position"), and `e` (a float), then for each of
 * entry->0x24 records calls the still-undecompiled TestSweepVsFacePlaneAndPolygon(record,
 * node, arrBase, entry) - if it returns nonzero, accumulates the
 * record's callee-written output fields into `d` (and refreshes the
 * record's own position copy with the running total, so later
 * iterations query against the accumulated result rather than the
 * original `c`). Returns 1 if any record matched, 0 otherwise. Real
 * struct/field names beyond the confirmed offsets are unconfirmed.
 * TestSweepVsFacePlaneAndPolygon (game/TestSweepVsFacePlaneAndPolygon.c) is now decompiled too - a segment-
 * vs-face-plane-band + 2D point-in-polygon test, see its own comment.
 * NonMatching, 71/300 bytes: frame size, control flow,
 * and every field offset confirmed correct via full instruction diff -
 * remaining residual is pure prologue/load-store scheduling noise (one
 * real bug found and fixed while chasing this: `c`'s Vec3 copy uses raw
 * 32-bit word loads/stores, not float loads, matching `b`'s own copy
 * style - same "bulk verbatim copy" idiom). Re-ran longer after the
 * CollisionNode struct conversion (~5800 iterations, -j 8, GC/2.7 +
 * `-use_lmw_stmw on`): best score improved to 2115 vs base 2460, still
 * did not reach 0 - a real, not-yet-closed residual, not confirmed
 * unfixable given the run length.
 */
s32 AccumulateSweepAgainstFaceRecordList(void *a, void *b, void *c, void *d, f32 e) {
    CollisionNode *a1 = (CollisionNode *) a;
    CollisionNode *b1 = (CollisionNode *) b;
    f32 *c1 = (f32 *) c;
    ActorManager *mgr = g_actorManager;
    u8 record[0x160] __attribute__((aligned(8)));
    s32 found = 0;
    s32 i;
    TableEntry8 *table;
    u16 idx, startIdx, spanIdx;
    u8 *entry, *arrBase, *node, *cur;

    *(void **) (record + 0) = b1;
    *(f32 *) (record + 4) = e;
    *(u32 *) (record + 0x28) = *(u32 *) &b1->pos.x;
    *(u32 *) (record + 0x2c) = *(u32 *) &b1->pos.y;
    *(u32 *) (record + 0x30) = *(u32 *) &b1->pos.z;
    *(u32 *) (record + 0x34) = *(u32 *) (c1 + 0);
    *(u32 *) (record + 0x38) = *(u32 *) (c1 + 1);
    *(u32 *) (record + 0x3c) = *(u32 *) (c1 + 2);
    *(f32 *) (record + 0xc) = lbl_8029ED5C;

    table = (TableEntry8 *) mgr->shapeTable;
    idx = a1->shapeIndex;
    entry = (u8 *) (void *) (s32) table[idx + 1].field0;
    arrBase = entry + 0x30;
    startIdx = *(u16 *) (entry + 0x20);
    spanIdx = *(u16 *) (entry + 0x22);
    node = arrBase + startIdx * 0xc;
    cur = node + spanIdx * 0xc;

    for (i = 0; i < *(u16 *) (entry + 0x24); i++) {
        if (TestSweepVsFacePlaneAndPolygon(record, node, arrBase, cur) != 0) {
            found = 1;
            MaybeAccumulateRecordOutput(d, record);
        }

        {
            u16 len = *(u16 *) cur;
            node += 0xc;
            cur += (len + 1) * 2;
        }
    }

    return found;
}
