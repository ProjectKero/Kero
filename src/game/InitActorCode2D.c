#include <dolphin/types.h>
#include "game/ActorCode.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/RenderSlotFlags.h"
#include "game/InitActorCode2D.h"

extern const f32 lbl_8029E2C0;

/**
 * @note Address: 0x80078628
 * @note Size: 0xA0
 *
 * Makes `actor` a type-0x2D actor tied to `target`: stores itself, the
 * target, `value` and a copy of its own position in its extra data, with
 * the +0x20/+0x34/+0x38 defaults, and returns it.
 */
Actor *InitActorCode2D(Actor *actor, Actor *target, f32 value) {
    u8 *ext;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_2D);
    ext = actor->extraData;
    actor->flags |= 0x20;
    *(Actor **) (ext + 0x24) = actor;
    *(Actor **) (ext + 0x28) = target;
    *(f32 *) (ext + 0x2C) = value;
    *(Vec *) (ext + 0x3C) = actor->pos;
    ext[0x20] = 4;
    *(s16 *) (ext + 0x34) = -1;
    *(f32 *) (ext + 0x38) = lbl_8029E2C0;
    return actor;
}
