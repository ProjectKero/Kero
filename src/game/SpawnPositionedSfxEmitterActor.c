#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/ActorType13ExtraData.h"
#include "game/AllocActor.h"
#include "game/PsVec.h"
#include "game/SpawnPositionedSfxEmitterActor.h"
#include "game/fn_800CD290.h"


/**
 * @note Address: 0x800CC04C
 * @note Size: 0x10C
 * @note Match: 100% (fuzzy)
 *
 * SpawnSfxEmitterActor with a position: allocates a type 0xD actor for
 * `parent`, puts it at (x, y, z) and starts sound effect `fxid` on its
 * emitter at full volume with `range` as the maximum distance. The
 * emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxEmitterActor(s32 fxid, s32 parent, f32 x, f32 y, f32 z, f32 range) {
    Actor *temp = AllocActor(0xD, parent, -1);
    Actor *actor;
    Actor *node;
    ActorType13ExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * range);
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = 0x7F;
    StartSfxEmitter(fxid, &marker->emitter, &pos.x, 0x7F, range);
    return actor;
}
