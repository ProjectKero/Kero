#include <dolphin/types.h>
#include "game/AllocActor.h"
#include "game/MTRandom.h"
#include "game/AllocActorWithBytes.h"

/**
 * @note Address: 0x80042A88
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Allocates an actor of type 8 with the given initData and param2=-1,
 * then - on success - writes `a`/`b` into its own +0x74 sub-struct's
 * bytes 4/5. Returns the actor pointer.
 */
u32 AllocActorWithBytes(s32 initData, s8 a, s8 b) {
    void *actor = AllocActor(8, initData, -1);

    if (actor != NULL) {
        *(s8 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 4) = a;
        *(s8 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 5) = b;
    }

    return (u32) actor;
}

/**
 * @note Address: 0x80042AE8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Returns -1 or 1 based on MTRandomSmall's low bit - a random sign.
 */
s32 fn_80042AE8(void) {
    return (MTRandomSmall() & 1) ? 1 : -1;
}
