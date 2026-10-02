#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/AllocActor.h"
#include "game/InitActorSubStateType3.h"
#include "game/fn_80041B44.h"
#include "game/fn_80041C40.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/AllocParticleTask.h"

extern const f32 lbl_8029D2D0; /* 1.0f */

/**
 * @note Address: 0x80041B44
 * @note Size: 0x120
 * @note Match: 100% (fuzzy)
 *
 * Creates the actor SpawnPositionedEmitter makes from `a` at (0, 1, 0), clears its
 * 0x20000040 flags and sets 0x100000, gives it a type 5 actor whose two
 * scale words (+0x68, +0x6C) are the tasks AllocParticleTask makes for kinds 0
 * (size 0x20) and 1 (size 0x40) from the actor's position, marks that
 * actor the same way, and installs fn_80041C88 and fn_80041C40 as the first
 * actor's sub-state callbacks with `value`. Returns the first actor.
 */
#pragma opt_common_subs off
Actor *fn_80041B44(Actor *a, f32 value) {
    f32 zero = lbl_8029D2CC;
    Actor *actor = SpawnPositionedEmitter(a, zero, lbl_8029D2D0, lbl_8029D2CC);
    Actor *shadow;

    actor->flags &= 0xDFFFFFBF;
    actor->flags |= 0x100000;
    shadow = AllocActor(5, (u32) actor, -1);
    *(s32 *) ((u8 *) shadow + 0x68) = (s32) AllocParticleTask(shadow, 0, 0x20, &actor->pos, actor);
    *(s32 *) ((u8 *) shadow + 0x6C) = (s32) AllocParticleTask(shadow, 1, 0x40, &actor->pos, actor);
    shadow->flags &= 0xDFFFFFBF;
    shadow->flags |= 0x100000;
    InitActorSubStateType3(actor, value, fn_80041C88, fn_80041C40);
    return actor;
}
#pragma opt_common_subs reset
