#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/ActorManager.h"

extern ActorManager *g_actorManager;
extern const f32 kSegmentIntersectZero;

/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a given
 * index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick as OpCopyActorManagerLookupFieldsToExtraData.c/GetArrayElementField0xC.c,
 * avoiding the indexed_load_store_plateau codegen. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x800B5B54
 * @note Size: 0x10C
 *
 * `a`'s own `+0x14` u16 indexes g_actorManager's `+0x4c` table (see
 * OpCopyActorManagerLookupFieldsToExtraData.c for the same table/indexing trick) to find an actor
 * whose own `+0x1c` float scales `a->0x68` into a radius. Computes a
 * world position via `TransformPoint(&pos, a+0x38, c)` (`c` forwarded
 * straight through - dead here otherwise, per DrawItemListSetup.c/
 * RenderSlotItems.c's confirmed 3-arg TransformPoint signature), then for
 * each of pos.x/y/z clamps against `b`'s min corner (+0x0/+0x4/+0x8) and
 * max corner (+0xc/+0x10/+0x14) - classic point-to-AABB clamped squared
 * distance - and returns whether the accumulated squared distance is
 * within radius^2. Sibling of MaybeSegmentIntersect2D (same previously-
 * unclaimed 33-function cluster, same kSegmentIntersectZero constant, here reused
 * by retail as both the axis-clamp threshold and the sum accumulator's
 * initial value - kept as the same extern rather than a literal to stay
 * byte-faithful regardless of its exact value). NonMatching: prologue/
 * frame shape and overall control flow are exact (confirmed via full
 * instruction diff), but the running-sum accumulator lands in a
 * different register than retail chose for the axis-2/3 fmadds target,
 * needing an extra `fmr` retail doesn't have - a register-allocation
 * tie-break, not a logic gap. Tried a short decomp-permuter search
 * (best score 1585 vs base 2105, ~5 min unattended); every "improved"
 * candidate it found actually drops or duplicates a real `sum +=` update
 * (a correctness-breaking mutation the difflib-based scorer can't see -
 * see kero_permuter_setup memory's AcquireResourceSlot precedent for the
 * same false-positive mechanism), so none are safe to port back. Real
 * logic/operand roles fully confirmed via disasm cross-check. Re-ran
 * longer (~3200 iterations, -j 8, GC/2.7 + `-use_lmw_stmw on`) after the
 * CollisionNode struct conversion - same pattern held, best score 1855
 * vs base 2140, still no zero-score/safe candidate found.
 */
s32 TestPointWithinScaledRadiusOfAabb(void *a, void *b, void *c) {
    CollisionNode *a1 = (CollisionNode *) a;
    f32 *box = (f32 *) b;
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u16 idx = a1->shapeIndex;
    u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;
    f32 radius = *(f32 *) (entry + 0x1c) * a1->scale.x;
    f32 pos[3];
    f32 sum;
    f32 d;

    TransformPoint(pos, &a1->pos, c);

    sum = kSegmentIntersectZero;
    d = pos[0] - box[0];
    if (d < sum) {
        sum = d * d + sum;
    } else {
        d = pos[0] - box[3];
        if (d > sum) {
            sum = d * d + sum;
        }
    }

    d = pos[1] - box[1];
    if (d < kSegmentIntersectZero) {
        sum = d * d + sum;
    } else {
        d = pos[1] - box[4];
        if (d > kSegmentIntersectZero) {
            sum = d * d + sum;
        }
    }

    d = pos[2] - box[2];
    if (d < kSegmentIntersectZero) {
        sum = d * d + sum;
    } else {
        d = pos[2] - box[5];
        if (d > kSegmentIntersectZero) {
            sum = d * d + sum;
        }
    }

    if (sum < radius * radius) {
        return 1;
    }
    return 0;
}
