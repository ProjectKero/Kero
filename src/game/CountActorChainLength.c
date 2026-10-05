#include <dolphin/types.h>
#include "game/CountActorChainLength.h"
#include "game/Actor.h"
#include "game/TinyTeeExtraData.h"

/**
 * @note Address: 0x80037138
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Counts the tiny tees chained after `actor` through their extra data's
 * body.next (TinyTeeExtraData, which sits just after this in retail). Uses an explicit `goto`-based
 * loop-rotation shape (address computation and the pointer load kept in
 * genuinely separate blocks that merge at one shared label) rather than a
 * plain while/for loop, which would collapse the "+0x1C then dereference"
 * into a single indexed load, 2 sites short of retail's
 * 2-instruction-per-site shape.
 */
s32 CountActorChainLength(void *actor) {
    TinyTeeExtraData *cur = ((Actor *) actor)->extraData;
    s32 count = 0;
    Actor **ptr = &cur->body.next;
    Actor *node;

    goto check;

    for (;;) {
        cur = node->extraData;
        count++;
        ptr = &cur->body.next;

    check:
        node = *ptr;
        if (node == NULL) {
            break;
        }
    }

    return count;
}
