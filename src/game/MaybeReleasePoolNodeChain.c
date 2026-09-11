#include <dolphin/types.h>
#include "game/MaybeReleasePoolNodeChain.h"
#include "game/PoolNodeList.h"

/**
 * @note Address: 0x800699F0
 * @note Size: 0x130
 *
 * Recursively releases `node`'s entire subtree of the pool node tree
 * (game/PoolNodeList.h's owner/next-sibling/child-head intrusive links:
 * own fields at +0 owner, +4 next sibling, +8 first child). While `node`
 * still has a first child (+8 non-NULL), recurses into that child first;
 * MaybeReleasePoolNode's own MaybeUnlinkPoolNode call splices each
 * released child out of `node`'s own child list as a side effect (it was
 * always `node`'s first child by construction of this walk), so
 * re-reading `node`'s own +8 after each recursive call naturally advances
 * to the next surviving sibling, or NULL once every child has been
 * released - only then is `node` itself released via MaybeReleasePoolNode.
 * A leaf node (no children to begin with) is released immediately.
 *
 * Manually unrolled/inlined 8 levels deep by the compiler (self-recursive
 * tail `bl` back to this function's own address covers depth 9+, taken via
 * `b` not `bl` for the first 8 levels) - real recursive C reproduces this
 * exactly since MWCC performs the same unrolling. `unused` matches
 * MaybeReleasePoolNode's own confirmed-dead first parameter (see
 * game/ReleasePoolNode.c); every real caller passes
 * `g_actorManager`'s own +0x48 field (see game/ActorEventHandlerCluster_8002B608.c's
 * MaybeForwardPoolFieldToReleaseNodeChain), just forwarded through
 * unread at every level.
 *
 * TRUE 100% (raw_bytes_match-confirmed IDENTICAL). The straightforward
 * `while` body alone (using `node` directly, no local alias) reproduces
 * every real instruction/branch/call but leaves a pure register-numbering
 * tie-break across all 9 unrolled levels (retail assigns the incoming
 * `node` param itself to r31 and works downward through r29..r22 for each
 * deeper level; a naive compile assigns `node` to a low register and
 * scrambles the rest). The `void *n = (node = node);` self-assignment-via-
 * local is a permuter-found (decomp-permuter, genetic mode, ~1922
 * iterations), register-allocator-only perturbation - found via the
 * assignment-used-as-an-expression shape specifically: a plain `void *n =
 * node;` init does NOT close the gap (re-regresses to the same 38-word
 * tie-break), only the self-assignment-expression form does. No confirmed
 * basis in retail's real source beyond "closes the register tie-break
 * exactly"; not presented as plausible hand-written C.
 */
void MaybeReleasePoolNodeChain(s32 unused, void *node) {
    void *child;
    void *n;

    n = (node = node);
    while ((child = *(void **) ((u8 *) n + 8)) != NULL) {
        MaybeReleasePoolNodeChain(unused, child);
    }
    MaybeReleasePoolNode(unused, n);
}
