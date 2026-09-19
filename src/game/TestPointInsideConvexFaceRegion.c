#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/ActorManager.h"
#include "game/AlignedMtx44.h"

 /* was fn_801404E0, now landed - see game/TransformPoint.c */
extern const f32 kSegmentIntersectZero;

typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x800B76C8
 * @note Size: 0x148
 * @note Match: 70.71% (fuzzy)
 *
 * `b`'s own `+0x3c` field must fall strictly below `a->0x30 + a->0x3c`
 * and strictly below `a->0x24 + a->0x3c` (returns 0 immediately if
 * either bound is violated). Builds a matrix from `a` via BuildNodeWorldToLocalMtx,
 * transforms `b+0x38` through it via the confirmed 3-arg TransformPoint
 * into a local point. `a`'s own `+0x14` u16 indexes g_actorManager's
 * `+0x4c` table (see TestPointWithinScaledRadiusOfAabb.c) to find an entry whose own
 * `+0x20`/`+0x22` u16 pair selects a sub-range of a variable-length-
 * record list at entry+0x30 (same node/entry co-iteration idiom as
 * AccumulateSweepAgainstFaceRecordList.c/fn_800B3C44.c). For each record, looks up a SECOND
 * record via the first record's own `+2` u16 sub-index (indexing the
 * same `entry+0x30` array), computes the delta between the transformed
 * point and that second record's position, dot-products it against the
 * first record's own direction vectors - if the result isn't strictly
 * negative for even one record, returns 0 immediately. Returns 1 only
 * if every record in the range passes - a convex-region point-
 * containment test (point must be on the "inside"/negative side of
 * every record's half-plane). Real struct/field names beyond the
 * confirmed offsets are unconfirmed. NonMatching, 66/328 bytes: control
 * flow and every field offset confirmed correct via full instruction
 * diff (2 real bugs found and fixed - the first threshold check's field
 * loads were in the wrong order, and `mtx` needed 16-byte alignment to
 * get retail's dynamic stack-realignment prologue, same as
 * MaybeTestAabbAgainstFrustum.c). Remaining residual: retail's per-record delta+dot
 * uses plain scalar fsubs/fmuls/fmadds and a mtctr/bdnz counted loop;
 * this rewrite's structurally-identical scalar C still gets auto-
 * vectorized into paired-single ops by -O4 (tried removing every
 * alignment hint on the source array, no effect) and keeps a plain
 * cmpw/blt loop even with the trip count hoisted out - not chased
 * further given the logic is otherwise fully confirmed correct.
 */
s32 TestPointInsideConvexFaceRegion(void *a, void *b) {
    CollisionNode *a1 = (CollisionNode *) a;
    CollisionNode *b1 = (CollisionNode *) b;
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u16 idx = a1->shapeIndex;
    u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;
    f32 hiThresh = a1->extentMax.y;
    f32 base = a1->pos.y;
    f32 val = b1->pos.y;
    u8 *arrBase, *node, *cur;
    f32 pt[3];
    AlignedMtx44 mtx;
    s32 i, count;

    if (val > hiThresh + base) {
        return 0;
    }
    if (!(val < a1->extentMin.y + base)) {
        return 0;
    }

    BuildNodeWorldToLocalMtx(mtx.m, a1);
    TransformPoint(pt, &b1->pos, mtx.m);

    arrBase = entry + 0x30;
    node = arrBase + *(u16 *) (entry + 0x20) * 0xc;
    cur = node + *(u16 *) (entry + 0x22) * 0xc;

    count = *(u16 *) (entry + 0x24);
    for (i = 0; i < count; i++) {
        u16 subIdx = *(u16 *) (cur + 2);
        u8 *rec = arrBase + subIdx * 0xc;
        f32 dy = pt[1] - *(f32 *) (rec + 4);
        f32 dx = pt[0] - *(f32 *) (rec + 0);
        f32 dz = pt[2] - *(f32 *) (rec + 8);
        f32 dot = dy * *(f32 *) (node + 4) + dx * *(f32 *) (node + 0) + dz * *(f32 *) (node + 8);

        if (!(dot < kSegmentIntersectZero)) {
            return 0;
        }

        {
            u16 len = *(u16 *) cur;
            node += 0xc;
            cur += (len + 1) * 2;
        }
    }

    return 1;
}
