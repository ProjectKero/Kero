#include <dolphin/types.h>
#include "game/MaybeReleasePoolNodeChain.h"
#include "game/PoolNodeList.h"

/**
 * @note Address: 0x800699F0
 * @note Size: 0x130
 * @note Match: 88.16% (fuzzy)
 *
 * Recursively releases `node`'s entire subtree of the pool node tree
 * (owner/next-sibling/child-head intrusive links: +0 owner, +4 next
 * sibling, +8 first child). While `node` still has a first child (+8
 * non-NULL), recurses into that child first; MaybeReleasePoolNode's
 * own UnlinkPoolNode call splices each released child out of
 * `node`'s own child list as a side effect, so re-reading `node`'s
 * own +8 after each recursive call naturally advances to the next
 * surviving sibling, or NULL once every child has been released -
 * only then is `node` itself released via MaybeReleasePoolNode. A
 * leaf node (no children to begin with) is released immediately.
 * `unused` matches MaybeReleasePoolNode's own confirmed-dead first
 * parameter; the 3rd arg passed to it here is also confirmed dead, so
 * `n` is reused as a convenient placeholder value rather than
 * introducing a new dependency. The `void *n = (node = node);` self-assignment is a
 * required, semantically-inert register-allocator perturbation - a
 * plain `void *n = node;` regresses the match; do not simplify it.
 */
void MaybeReleasePoolNodeChain(s32 unused, void *node) {
    void *child;
    void *n;

    n = (node = node);
    while ((child = *(void **) ((u8 *) n + 8)) != NULL) {
        MaybeReleasePoolNodeChain(unused, child);
    }
    MaybeReleasePoolNode(unused, n, n);
}
