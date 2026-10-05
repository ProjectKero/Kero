#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AppendS32RingBufferEntry.h"
#include "game/ProximityGadgetContext.h"
#include "game/StoreIndexedRingEntryAndField.h"



/**
 * @note Address: 0x80074144
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Appends `b` to the actor's `colliders` (indexed by the byte counter
 * `colliderCount`), then advances the counter.
 *
 * The extra data is the code 0x29 gadget's (ProximityGadgetContext); its
 * counter is only a byte, so the index wraps at 256 although `colliders`
 * holds 6.
 */
void AppendS32RingBufferEntry(s32 a, s32 b) {
    s32 index;
    ProximityGadgetContext *sub = ((Actor *) a)->extraData;

    index = sub->colliderCount;
    sub->colliderCount = index + 1;
    sub->colliders[index & 0xFF] = (Actor *) b;
}

/**
 * @note Address: 0x80074164
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Stores `c`
 * into the shared g_proximityTierRadii float table at index `b`, and stores
 * `d+1` (truncated to a byte) into the extra data's tierValues[b]. Part of a large batch-mined "forward 4 values to a 4-arg target"
 * opcode cluster (see this file's sole real caller, game/
 * ActorEventHandlerCluster_8002E934.c) whose targets are mostly not
 * independently landed/verified.
 *
 * The extra data is the code 0x29 gadget's (ProximityGadgetContext).
 */
void StoreIndexedRingEntryAndField(s32 a, s32 b, f32 c, s32 d) {
    ProximityGadgetContext *obj = ((Actor *) a)->extraData;
    g_proximityTierRadii[b] = c;
    obj->tierValues[b] = (u8) (d + 1);
}

#include "game/AppendSecondTimedPoint.h"

/**
 * @note Address: 0x80074188
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Appends point `b` to the gadget's pathB, and `c` as the time of the
 * segment that ends at it (retail stores it one slot before the point's
 * index).
 */
void AppendSecondTimedPoint(s32 a, Vec *b, f32 c) {
    ProximityGadgetContext *sub = ((Actor *) a)->extraData;

    sub->pathB[sub->countB].x = b->x;
    sub->pathB[sub->countB].y = b->y;
    sub->pathB[sub->countB].z = b->z;
    sub->timesB[sub->countB - 1] = c; /* retail: 0x1D4 + countB * 4, the time of the segment ending at this point */

    sub->countB = sub->countB + 1;
}

#include "game/AppendTimedPoint.h"

/**
 * @note Address: 0x800741E8
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Appends point `b` to the gadget's pathA, with time `c`.
 */
void AppendTimedPoint(s32 a, Vec *b, f32 c) {
    ProximityGadgetContext *sub = ((Actor *) a)->extraData;

    sub->pathA[sub->countA].x = b->x;
    sub->pathA[sub->countA].y = b->y;
    sub->pathA[sub->countA].z = b->z;
    sub->timesA[sub->countA] = c;

    sub->countA = sub->countA + 1;
}
