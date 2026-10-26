#include <dolphin/types.h>
#include <stddef.h>

#include "game/CountActorChainLength.h"
#include "game/Actor.h"
#include "game/TinyTeeExtraData.h"

/**
 * @note Address: 0x80037138
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Counts the tiny tees chained after `actor` through their extra data's
 * body.next (TinyTeeExtraData).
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
