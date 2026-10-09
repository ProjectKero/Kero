#include <dolphin/types.h>
#include "game/CountActorChainLength.h"
#include "game/Actor.h"
#include "game/TinyTeeExtraData.h"
#include "game/TinyTee.h"

/**
 * @note Address: 0x80037138
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Counts the tiny tees chained after `actor` through their extra data's
 * body.next (TinyTeeExtraData, which sits just after this in retail). The
 * loop keeps a pointer to the current link (`ptr`) rather than reloading
 * `cur->body.next`, so the "+0x1C then dereference" stays two instructions
 * per site as in retail instead of folding into one indexed load.
 */
s32 CountActorChainLength(void *actor) {
    TinyTeeExtraData *cur = ((Actor *) actor)->extraData;
    s32 count = 0;
    Actor **ptr = &cur->body.next;
    Actor *node;

    while ((node = *ptr) != NULL) {
        cur = node->extraData;
        count++;
        ptr = &cur->body.next;
    }

    return count;
}
