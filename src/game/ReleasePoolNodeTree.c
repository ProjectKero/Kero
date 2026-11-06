#include <stddef.h>

#include "game/ReleasePoolNodeTree.h"
#include "game/ActorPool.h"
#include "game/Actor.h"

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
