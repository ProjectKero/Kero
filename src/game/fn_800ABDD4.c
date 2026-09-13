#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/fn_800ABDD4.h"

extern ActorManager *g_actorManager;

/**
 * @note Address: 0x800ABDD4
 * @note Size: 0x38
 * @note Match: 97%
 *
 * First-time decompile of a previously fully-unclaimed gap. Getter
 * counterpart to game/OpSetActorManagerVec3Field.c's own setter: if
 * `g_actorManager`'s own +0x40 pointer field is non-NULL, copies that
 * object's own +0x78/+0x7C/+0x80 Vec3 into `out`, returning 1;
 * otherwise leaves `out` untouched and returns 0. Copied via `s32`
 * (not `f32`) casts to match retail's own real `lwz`/`stw` instruction
 * widths for this copy - a plain float-to-float assignment here would
 * compile to `lfs`/`stfs` instead.
 *
 * Residual (2 instructions): a pure register-choice/scheduling tie -
 * retail keeps `g_actorManager`'s own loaded value and `obj` in 2
 * separate registers where this compile reuses one, and swaps which of
 * the first 2 words loads first. No logic difference; unaffected by
 * swapping the 2 locals' declaration order.
 */
s32 fn_800ABDD4(void *out) {
    ActorManager *mgr = g_actorManager;
    u8 *obj = (u8 *) mgr->trackedVec3Obj;

    if (obj != NULL) {
        s32 x = *(s32 *) (obj + 0x78);
        s32 y = *(s32 *) (obj + 0x7C);

        *(s32 *) out = x;
        *(s32 *) ((u8 *) out + 4) = y;
        *(s32 *) ((u8 *) out + 8) = *(s32 *) (obj + 0x80);
        return 1;
    }
    return 0;
}
