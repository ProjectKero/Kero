#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorType13ExtraData.h"
#include "game/AddEmitterWithParams.h"
#include "game/AllocActor.h"
#include "game/PsVec.h"
#include "game/SpawnPositionedSfxActor.h"


/**
 * @note Address: 0x800CBDD4
 * @note Size: 0x160
 * @note Match: 100% (fuzzy)
 *
 * SpawnSfxActor with a position: spawns a type 0xD actor for `parent`, puts it
 * at (x, y, z) and plays sound effect `fxid` from it at volume `maxVol`,
 * with `range` as the maximum distance and `tag` recorded in the extra data.
 * The emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(0xD, (u32) parent, -1);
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
    marker->volume = (u8) maxVol;
    marker->tag = (s16) tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}
