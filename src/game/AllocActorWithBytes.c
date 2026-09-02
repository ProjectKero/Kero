#include <dolphin/types.h>
#include "game/AllocActor.h"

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
 * NonMatching: 2/24 words differ - retail reuses the same register
 * (r4) for both re-fetches of ctx+0x74, this compile picks r3 for the
 * 2nd one. Tried caching the re-fetch into a named local reassigned
 * between stores (matching the project's usual re-fetch idiom) with
 * no change, so this is a pure register-scheduling artifact, not
 * chased further.
 */
void MaybeAllocActorWithBytes(s32 initData, s8 a, s8 b) {
    void *actor = AllocActor(8, initData, -1);

    if (actor != NULL) {
        *(s8 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 4) = a;
        *(s8 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 5) = b;
    }
}
