#include <dolphin/types.h>
#include "game/ReleasePoolNodeTree.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/Actor.h"

/**
 * @note Address: 0x800699F0
 * @note Size: 0x130
 * @note Match: 100.00% (fuzzy)
 *
 * Recursively releases `node`'s entire subtree of the pool node tree
 * (owner/next-sibling/child-head intrusive links: +0 owner, +4 next
 * sibling, +8 first child). While `node` still has a first child (+8
 * non-NULL), recurses into that child first; ReleasePoolNode's
 * own UnlinkPoolNode call splices each released child out of
 * `node`'s own child list as a side effect, so re-reading `node`'s
 * own +8 after each recursive call naturally advances to the next
 * surviving sibling, or NULL once every child has been released -
 * only then is `node` itself released via ReleasePoolNode. A
 * leaf node (no children to begin with) is released immediately.
 * The `n = (node = node);` self-assignment is a semantically inert
 * register-allocator perturbation; `node` or a plain `void *n = node;`
 * does not match.
 */
void ReleasePoolNodeTree(void *pool, void *node) {
    void *child;
    void *n;

    n = (node = node);
    while ((child = ((Actor *) n)->child) != NULL) {
        ReleasePoolNodeTree(pool, child);
    }
    ReleasePoolNode(pool, n);
}
