#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/fn_80042F1C.h"
#include "game/fn_8004A3CC.h"

extern const f32 lbl_8029D354; /* 1.0f */
extern const f32 lbl_8029D358;

/**
 * @note Address: 0x80042F1C
 * @note Size: 0xE4
 * @note Match: 95.96% (fuzzy)
 *
 * Makes the actor fn_8004A3CC(2, ...) builds for `owner` and reads three
 * render-slot handles from `handles` (their shape indices, +0x14) into its
 * extra data as texture ids (+0x30, +0x32, +0x34), plus a random 0 to 2 at
 * +0x38; the actor takes the first handle's shape index as its own +0x14.
 * Plays sound 0x163 at the owner's position and returns the actor. Real
 * struct names past the offsets used here are unconfirmed - kept as raw
 * offset casts.
 *
 * NonMatching: instruction order of the call setup only (retail moves `handles`
 * to its saved register before loading the call's arguments).
 */
Actor *fn_80042F1C(Actor *owner, s32 *handles) {
    s32 *table;
    s32 ownerRef = (s32) owner;
    Actor *actor = fn_8004A3CC(2, ownerRef, ownerRef, lbl_8029D354);
    u8 *extra;

    table = g_renderSlotHandleTable - 1;
    extra = (u8 *) actor->extraData;
    *(s16 *) (extra + 0x30) = GetSceneTextureId(((Actor *) table[handles[0]])->param2);
    *(s16 *) (extra + 0x32) = GetSceneTextureId(((Actor *) table[handles[1]])->param2);
    *(s16 *) (extra + 0x34) = GetSceneTextureId(((Actor *) table[handles[2]])->param2);
    extra[0x38] = (u8) (MTRandom() % 3);
    actor->param2 = ((Actor *) table[handles[0]])->param2;
    PlaySfxAtPositionB(0x163, &owner->pos, lbl_8029D358);
    return actor;
}
