#include <dolphin/types.h>
#include "game/AllocActor.h"
#include "game/MTRandom.h"

/**
 * @note Address: 0x80042A88
 * @note Size: 0x60
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, with
 * the real "don't cache the pointer field" re-fetch of ctx+0x74 before
 * each store). Allocates an actor of type 8 with the given initData
 * and param2=-1, then - on success - writes `a`/`b` into its own
 * +0x74 sub-struct's bytes 4/5. 7 direct `bl` callers found, none yet
 * identified. Real struct/field names unconfirmed.
 *
 * TRUE 100% (was NonMatching: 2/24 words differed - retail reused the
 * same register (r4) for both re-fetches of ctx+0x74, this compile
 * picked r3 for the 2nd one; caching the re-fetch into a named local
 * had no effect). Closed via permuter (~100 iterations, score 10->0):
 * declaring the return type as u32 and returning the actor pointer -
 * matching every real caller's apparent disregard for the result, but
 * still a genuine value so nothing falls off the end without
 * returning - perturbed register allocation enough to make both
 * re-fetches land in r4, at no extra instruction cost (actor is
 * already live in r3 at the return point). Sibling function
 * MaybeAllocRenderSlotEntry (same AllocActor(8,...) shape, 2 params
 * instead of 3) stayed void and matched fine, so this is
 * param-count/register-pressure-specific, not evidence retail's real
 * signature returns anything.
 */
u32 MaybeAllocActorWithBytes(s32 initData, s8 a, s8 b) {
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
 *
 * Returns -1 or 1 based on MTRandomSmall's low bit - a random sign.
 * Address-contiguous with MaybeAllocActorWithBytes above, fused into
 * this file.
 *
 * True 100%.
 */
s32 fn_80042AE8(void) {
    return (MTRandomSmall() & 1) ? 1 : -1;
}
