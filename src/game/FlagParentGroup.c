#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FlagParentGroup.h"
#include "game/FlagAncestorGroups.h"

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * If the parent of `actor` is a group node (tree state 2 or 9), flags it
 * with 0x01000000.
 */
void FlagParentGroup(Actor *actor) {
    Actor *node = actor->parent;

    if (node != NULL) {
        s32 state = node->treeState;
        if (state == 2 || state == 9) {
            node->flags |= 0x01000000;
        }
    }
}

/**
 * @note Address: 0x800B0A2C
 * @note Size: 0x44
 * @note Match: 97.06% (fuzzy)
 *
 * Flags the chain of group nodes (tree state 2 or 9) above `actor` with
 * `mask`, nearest first. It stops at the first ancestor that is not a group
 * node or that already has every bit of `mask`.
 *
 * NonMatching: pure register-allocation tiebreak (retail keeps `node` in r5
 * across the loop and the flags temp in r3, this swaps them) after matching
 * retail's branch senses and unsigned mask compare.
 */
void FlagAncestorGroups(Actor *actor, u32 mask) {
    Actor *node = actor->parent;

    while (node != NULL) {
        s32 state = node->treeState;

        if (state != 2) {
            if (state != 9) {
                return;
            }
        }

        {
            u32 flags = node->flags;

            if ((flags & mask) == mask) {
                return;
            }

            node->flags = flags | mask;
        }

        node = node->parent;
    }
}
