#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/QueryCollisionTreeRange.h"

extern void *g_actorManager;

extern f32 lbl_8029ED5C;
extern f32 lbl_8029ED84; /* extra Y-axis query padding (step-height-ish) */

/**
 * @note Address: 0x800B504C
 * @note Size: 0x21C
 *
 * Adjacent to the previously-unclaimed 33-function cluster. Queries
 * game/QueryCollisionTreeRange.c's octree AABB range search around `pos` (a `radius`-
 * sized box, with extra `lbl_8029ED84` padding on the Y axis only) against
 * `g_actorManager`'s own root node (`*(g_actorManager+0x10)`) with type
 * mask 0x104, then walks the returned singly-linked node list (each via
 * its own `+0x1C` field) looking for the node whose Y-axis "value"
 * (`node->0x30 + node->0x3c`) is closest to `pos`'s own Y (`arg1[1]`) -
 * same "same-sign: subtract abs, opposite-sign: add abs" idiom already
 * documented in game/fn_800B44E8.c. Only considers nodes with flag bit
 * 0x100 set; the 2-bit type field masked from that same flags word
 * (`flags & 3`) is always in [0, 4) by construction, so the `type >= 4`
 * branch retail keeps is dead code (kept here anyway to mirror the real
 * control-flow shape). On success, writes the winning node's Y-value to
 * `*outValue`, the node itself to `*outNode`, and returns 1; returns 0 if
 * QueryCollisionTreeRange found nothing or no candidate had the required flag.
 *
 * `node` is now a real `CollisionNode *` (see include/game/CollisionNode.h)
 * rather than a raw offset-cast pointer.
 * NonMatching (raw_bytes_match: retail 540 bytes vs our 468): QueryCollisionTreeRange
 * (itself depending on the unlanded fn_8012C5C4) is not byte-matched, so
 * no byte-match attempted here either. Real logic and control flow
 * confirmed correct via full instruction cross-check against ground-
 * truth disasm, including the exact same-sign/opposite-sign branch
 * structure and the always-true dead branch.
 */
s32 FindNearestSteppableNodeY(void *arg1, f32 *outValue, void **outNode, f32 radius) {
    f32 *pos = (f32 *) arg1;
    f32 qMin[3], qMax[3];
    void *list;
    f32 best;
    f32 bestValue = 0.0f;

    qMin[0] = pos[0] - radius;
    qMax[0] = pos[0] + radius;
    qMin[1] = (pos[1] - radius) - lbl_8029ED84;
    qMax[1] = lbl_8029ED84 + (pos[1] + radius);
    qMin[2] = pos[2] - radius;
    qMax[2] = pos[2] + radius;

    list = QueryCollisionTreeRange(*(void **) ((u8 *) g_actorManager + 0x10), qMin, qMax, 0x104);
    if (list == NULL) {
        return 0;
    }

    best = lbl_8029ED5C;
    *outNode = NULL;

    for (; list != NULL; list = (void *) ((CollisionNode *) list)->next) {
        CollisionNode *node = (CollisionNode *) list;
        s32 flags = node->flags;
        s32 valid = 0;
        f32 value = 0.0f;

        if (!(flags & 0x100)) {
            continue;
        }

        {
            s32 type = flags & 3;
            if (type < 4) {
                if (type >= 0) {
                    valid = 1;
                    value = node->extentMax.y + node->pos.y;
                }
            }
        }

        if (valid) {
            f32 d;
            f32 absPosY = (pos[1] < 0.0f) ? -pos[1] : pos[1];
            f32 absValue = (value < 0.0f) ? -value : value;

            if ((value >= 0.0f) == (pos[1] >= 0.0f)) {
                d = absPosY - absValue;
            } else {
                d = absPosY + absValue;
            }
            d = (d < 0.0f) ? -d : d;

            if (d < best) {
                best = d;
                *outNode = node;
                bestValue = value;
            }
        }
    }

    if (*outNode != NULL) {
        *outValue = bestValue;
        return 1;
    }

    return 0;
}
