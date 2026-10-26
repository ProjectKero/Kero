#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/AllocExtraBuffer.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8012A2EC
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * (Re)allocates the actor's extra data: frees the old buffer unless it is
 * borrowed (ACTOR_FLAG_EXTRA_BORROWED), allocates and zeroes `size`
 * bytes, and ORs `flags` into the actor's flags with the borrowed flag
 * cleared. Returns the new buffer.
 */
void *AllocExtraBuffer(void *ctx, s32 size, s32 flags) {
    void *old = ((Actor *) ctx)->extraData;

    if (old != NULL && (((Actor *) ctx)->flags & ACTOR_FLAG_EXTRA_BORROWED) == 0) {
        Z_Free(old);
    }

    ((Actor *) ctx)->extraData = Z_Malloc(size);
    memset(((Actor *) ctx)->extraData, 0, size);

    ((Actor *) ctx)->flags = (((Actor *) ctx)->flags & ~ACTOR_FLAG_EXTRA_BORROWED) | flags;

    return ((Actor *) ctx)->extraData;
}
