#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/ActorManager.h"

extern ActorManager *g_actorManager;

extern f32 lbl_8029ED5C;
extern f32 lbl_8029ED84; /* extra Y-axis query padding (step-height-ish) */

/* Real disasm uses `ps_abs` (not a ternary/`__fabsf`-as-scalar-`fabs`) for
 * every abs() in this function - same MWCC-intrinsic-vs-real-instruction
 * gap and same fix as game/MaybeDrawActorMarkerGeometry.c's own `PsAbs`. */
static f32 PsAbs(register f32 x) {
    register f32 result;
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs result, x
    }
#endif // clang-format on
    return result;
}

/**
 * @note Address: 0x800B504C
 * @note Size: 0x21C
 * @note Match: 88.5%
 *
 * Adjacent to the previously-unclaimed 33-function cluster. Queries
 * game/QueryCollisionTreeRange.c's octree AABB range search around `pos` (a `radius`-
 * sized box, with extra `lbl_8029ED84` padding on the Y axis only) against
 * `g_actorManager`'s own root node (`g_actorManager->poolNodeListHead`,
 * see include/game/ActorManager.h) with type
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
 *
 * `self` (r3) is a genuinely dead leading parameter - ground-truth disasm
 * confirms the real function never reads it (immediately overwrites r3
 * with `g_actorManager` before ever consulting it); the caller (fn_80010C58,
 * @0x80010D48) passes its own first argument straight through. Confirmed
 * via the real caller's register setup (`mr r3,r26; mr r4,r31(pos);
 * mr r5,...outValue; mr r6,...outNode`) that the true signature has this
 * dead param FIRST, shifting pos/outValue/outNode one register right of
 * what an m2c-inferred 4-argument signature would guess - a live instance
 * of the "dead-first-register K&R shape" pattern.
 *
 * NonMatching, but improved 48.2% -> 88.5% fuzzy this session via 3 register-
 * tiebreak fixes on top of the dead-param signature fix above: (1) every
 * abs() is a real `PsAbs` (`ps_abs`) call, not a ternary - MWCC's `__fabsf`
 * intrinsic compiles to scalar `fabs`, not `ps_abs`, same known gap as
 * game/MaybeDrawActorMarkerGeometry.c; (2) each sign test reads the
 * float's raw bit pattern as `s32` (`*(s32 *) &x < 0`) instead of a
 * floating `>= 0.0f` compare - retail uses a plain integer `cmpwi`, not
 * `fcmpo`, to test sign; (3) `qMax`/`qMin` locals declared in that order
 * (not `qMin`/`qMax`) to match retail's real stack layout (qMin at the
 * LOWER address despite `qMax` textually first in the declaration).
 * UPDATED 2026-09-10: fn_8012C5C4 (QueryCollisionTreeRange's own
 * dependency) is now TRUE 100%, so rawdiffed this function for the first
 * time - found and fixed a real bug: the result-list walk used
 * `node->next` (+0x4, the TREE's own sibling link) instead of
 * `node->resultNext` (+0x1c, the distinct result-list splice link
 * QueryCollisionTreeRange.c actually threads - see
 * include/game/CollisionNode.h's own field comments, which already
 * documented this distinction even though the code here didn't use it).
 * QueryCollisionTreeRange itself is still not byte-matched (own
 * register-scheduling residual, see that file's comment), so this
 * function's remaining ~100 real diffs are downstream of that, not
 * independently chased. Real logic and control flow confirmed correct
 * via full instruction cross-check against ground-truth disasm (also
 * cross-checked via m2c against the real target .s), including the exact
 * same-sign/opposite-sign branch structure and the always-true dead
 * branch.
 */
s32 FindNearestSteppableNodeY(void *self, void *arg1, f32 *outValue, void **outNode, f32 radius) {
    f32 *pos = (f32 *) arg1;
    f32 qMax[3], qMin[3];
    void *list;
    f32 best;
    f32 bestValue = 0.0f;

    qMin[0] = pos[0] - radius;
    qMax[0] = pos[0] + radius;
    qMin[1] = (pos[1] - radius) - lbl_8029ED84;
    qMax[1] = lbl_8029ED84 + (pos[1] + radius);
    qMin[2] = pos[2] - radius;
    qMax[2] = pos[2] + radius;

    list = QueryCollisionTreeRange(g_actorManager->poolNodeListHead, qMin, qMax, 0x104);
    if (list == NULL) {
        return 0;
    }

    *outNode = NULL;
    best = lbl_8029ED5C;

    for (; list != NULL; list = (void *) ((CollisionNode *) list)->resultNext) {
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

            /* Retail tests each float's sign via a raw bit-pattern integer
             * compare (`lwz`+`cmpwi`), not a floating-point `>= 0.0f`
             * (`fcmpo`) - reinterpret each value's stack/memory word as
             * `s32` directly, matching the real cheaper-than-FPU idiom. */
            if ((*(s32 *) &value < 0 && *(s32 *) &pos[1] < 0) ||
                (*(s32 *) &value >= 0 && *(s32 *) &pos[1] >= 0)) {
                d = PsAbs(PsAbs(pos[1]) - PsAbs(value));
            } else {
                d = PsAbs(PsAbs(pos[1]) + PsAbs(value));
            }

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
