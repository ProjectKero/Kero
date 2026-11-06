#include <dolphin/types.h>
#include <stddef.h>
#include <dolphin/mtx.h>

#include "game/FindChildActorByType.h"
#include "game/AnimationNodeState.h"
#include "game/Actor.h"
#include "game/ApproachValue.h"
#include "game/ActorPool.h"

/**
 * @note Address: 0x80069B6C
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Expands a rotation-only 3x3 matrix (Actor.rot) into a 4x4 transform: the
 * rows go in as Vec copies, the fourth column and row are the identity's.
 * The inverse of Mtx44ToMtx33. Not the function Mtx33ToMtx44 at 0x80042724,
 * which has its own padding constants.
 */
void Mtx33ToMtx44Alt(Mtx44 dst, Mtx33 src) {
    *(Vec *) dst[0] = *(Vec *) src[0];
    *(Vec *) dst[1] = *(Vec *) src[1];
    *(Vec *) dst[2] = *(Vec *) src[2];

    dst[0][3] = dst[1][3] = dst[2][3] = dst[3][0] = dst[3][1] = dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
}

/**
 * @note Address: 0x80069B20
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Extracts the rotation-only 3x3 submatrix from a 4x4 matrix: the first
 * three columns of its first three rows, as three Vec copies. The inverse
 * of Mtx33ToMtx44Alt below. Actors keep their orientation this way
 * (Actor.rot).
 */
void Mtx44ToMtx33(Mtx44 src, Mtx33 dst) {
    *(Vec *) dst[0] = *(Vec *) src[0];
    *(Vec *) dst[1] = *(Vec *) src[1];
    *(Vec *) dst[2] = *(Vec *) src[2];
}

/**
 * @note Address: 0x800699F0
 * @note Size: 0x130
 * @note Match: 100%
 *
 * Recursively releases `node`'s entire subtree of the pool node tree
 * (owner/next-sibling/child-head intrusive links: +0 owner, +4 next
 * sibling, +8 first child). While `node` still has a first child (+8
 * non-NULL), recurses into that child first; ReleaseActor's
 * own UnpoolActor call splices each released child out of
 * `node`'s own child list as a side effect, so re-reading `node`'s
 * own +8 after each recursive call naturally advances to the next
 * surviving sibling, or NULL once every child has been released -
 * only then is `node` itself released via ReleaseActor. A
 * leaf node (no children to begin with) is released immediately.
 */
void ReleasePoolNodeTree(ActorPool *pool, void *node) {
    while (((Actor *) node)->child != NULL) {
        ReleasePoolNodeTree(pool, ((Actor *) node)->child);
    }
    ReleaseActor(pool, node);
}

/**
 * @note Address: 0x800699A8
 * @note Size: 0x48
 * @note Match: 100%
 *
 * A 4-float "approach" integrator: current@0, target@4, rate@8,
 * threshold@0xC. If `target-current` is still past the threshold in
 * either direction, moves current toward target by `rate` of the
 * remaining distance and returns TRUE; otherwise snaps current to target
 * and returns FALSE. Used by TickLevelPicwickMenuApproachValues.
 */
s32 TickApproachIntegratorWidget(ApproachValue *approach) {
    f32 delta = approach->target - approach->current;

    if (delta < approach->threshold && delta > -approach->threshold) {
        approach->current = approach->target;
        return 0;
    }

    approach->current += delta * approach->rate;
    return 1;
}

/**
 * @note Address: 0x80069974
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Walks a singly-linked list starting at `owner`'s own +0x8 field (next link
 * at each node's own +0x4), searching for a node whose own +0x16 byte equals
 * 8 AND whose own +0x74 sub-object's +0x4 byte equals `kind`; returns the
 * first matching node, or NULL if none match. Already called (as
 * `FindChildActorByType(arg1, 0x15)`) from SetFrogTeleporterTextures (game/FrogTeleporter.c). No other
 * caller found yet.
 */
Actor *FindChildActorByType(Actor *owner, s32 kind) {
    Actor *node = owner->child;

    while (node != NULL) {
        if (node->type == ACTOR_TYPE_ANIMATION) {
            AnimationNodeState *sub = node->extraData;
            if (sub->kind == kind) {
                return node;
            }
        }
        node = node->next;
    }

    return node;
}
