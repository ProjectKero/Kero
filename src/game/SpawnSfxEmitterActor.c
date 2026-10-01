#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include "game/AllocActor.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/fn_800CD290.h"
#include "game/Actor.h"
#include "game/ActorType13ExtraData.h"


/**
 * @note Address: 0x800CC190
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * Allocates a type-0xD actor (`arg1` is its init data) and starts sound
 * effect `arg0` on its emitter at full volume, with `farg0` as the maximum
 * distance. The emitter sits at the actor's position, offset by its
 * linked node's position when it has one.
 */
Actor *SpawnSfxEmitterActor(s32 arg0, void *arg1, f32 farg0) {
    Actor *temp = AllocActor(0xD, (s32) arg1, -1);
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

    node = (Actor *) actor->next;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * farg0);

    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }

    marker->volume = 0x7F;
    StartSfxEmitter(arg0, &marker->emitter, &pos.x, 0x7F, farg0);

    return actor;
}
