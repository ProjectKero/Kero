#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/Actor.h"
#include "game/ReleaseActorPoolNode.h"

extern const f32 lbl_8029D010;
extern const f32 lbl_8029D014;
#include "game/PoolNodeList.h" /* real canonical signature is 3-arg
                                         (s32, void*, void*) - the 3rd
                                         param is genuinely unread by
                                         the callee, matching this real
                                         historical call shape exactly. */

/**
 * @note Address: 0x8002F588
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Initializes a record pointed to by arg0's own +0x74 field: clears
 * its +5 byte, sets +8/+0xC f32 fields from 2 shared constants (and
 * +0x14 to the same value as +8), sets +6 s16 to 0x2000, and clears
 * +0x28 s16/+0x25/+0x24 bytes. The lbl_8029D014 load needs its own
 * named local (`value2`) declared before `record`/`value`, with the
 * load itself positioned right after the +5 byte clear, to match
 * retail's real instruction order.
 */
void fn_8002F588(void *arg0) {
    f32 value2;
    void *record = ((Actor *) arg0)->extraData;
    f32 value = lbl_8029D010;

    *((s8 *)record + 5) = 0;
    value2 = lbl_8029D014;
    *(f32 *)((u8 *)record + 8) = value;
    *(f32 *)((u8 *)record + 0xC) = value2;
    *(s16 *)((u8 *)record + 6) = 0x2000;
    *(s16 *)((u8 *)record + 0x28) = 0;
    *((s8 *)record + 0x25) = 0;
    *((s8 *)record + 0x24) = 0;
    *(f32 *)((u8 *)record + 0x14) = value;
}

/**
 * @note Address: 0x8002F5C0
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Per-actor pool-node teardown: `*nodeRef` is the actor object itself
 * (`+0x74` is the extra-data buffer pointer, `+0x10`'s bit
 * 0x80000000 is the "borrowed, don't free" flag). If the actor's own
 * type byte (`+0x16`, real `s8`) is exactly 0xC, only clears flag bit
 * 0x04000000; otherwise also clears `+0x74` to 0 (without freeing
 * whatever it pointed to) and clears both 0x04000000 and 0x80000000.
 * Always finishes by calling MaybeReleasePoolNode via g_actorManager's
 * own pool, passing its `+0x48` allocator context.
 */
void MaybeReleaseActorPoolNode(void **nodeRef) {
    Actor *actor = *(Actor **) nodeRef;

    if ((s8) actor->type == 0xC) {
        actor->flags &= 0xFBFFFFFF;
    } else {
        actor->extraData = NULL;
        actor->flags &= 0x7BFFFFFF;
    }

    MaybeReleasePoolNode((s32) g_actorManager->actorPool, nodeRef, g_actorManager);
}
