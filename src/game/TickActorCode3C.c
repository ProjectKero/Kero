#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode3CExtraData.h"
#include "game/ActorTick.h"
#include "game/AllocActor.h"
#include "game/LevelPlayerProximity.h"
#include "game/GameState.h"
#include "game/InitActorSubStateType3.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/SharedConstants.h"
#include "game/TickActorCode3C.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/AllocParticleTask.h"
#include "game/fn_8008F994.h"

/**
 * @note Address: 0x8008FA00
 * @note Size: 0x3F4
 *
 * Tick callback of a code 0x3C actor, a gadget that reacts to the level
 * player coming near. State 0 waits for a level player and picks state 2 if
 * it is near, else 1. State 1 returns to 0 when the player is gone; when it
 * comes near the gadget spawns a sound-emitter actor at the origin of its
 * space (SpawnPositionedEmitter) with a type-5 actor carrying a task (AllocParticleTask, table
 * entry 6, or 8 when `kind` is not -1) whose callbacks fn_8008F9CC and
 * fn_8008F994 are registered by InitActorSubStateType3, plays a sound and
 * goes to 2. State 2 returns to 0 when the player is gone and to 1 when it
 * moves away. Returns 0.
 *
 * NonMatching: register numbering only (retail keeps the extra data in r4 and the level player in r3; ours the other way round).
 */
s32 TickActorCode3C(ActorTick *tick, Actor *actor) {
    ActorCode3CExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0:
        if (g_levelData->player != NULL) {
            if (IsLevelPlayerNear(actor, lbl_8029E890, lbl_8029E880)) {
                extra->state = 2;
            } else {
                extra->state = 1;
            }
        }
        break;
    case 1:
        if (g_levelData->player == NULL) {
            extra->state = 0;
        } else if (IsLevelPlayerNear(actor, lbl_8029E890, lbl_8029E880)) {
            ActorCode3CExtraData *self;
            Actor *emitter;
            Actor *carrier;

            extra->state = 2;
            self = actor->extraData;
            emitter = SpawnPositionedEmitter(actor, lbl_8029E878, lbl_8029E880, lbl_8029E878);
            emitter->flags &= ~0x20000040;
            emitter->flags |= 0x100000;
            carrier = AllocActor(5, (u32) emitter, -1);
            if (self->kind == -1) {
                carrier->particleItems[0] = AllocParticleTask(carrier, 6, 6, &emitter->pos, emitter);
            } else {
                carrier->particleItems[0] = AllocParticleTask(carrier, 8, 6, &emitter->pos, emitter);
            }
            carrier->flags &= ~0x20000040;
            carrier->flags |= 0x100000;
            InitActorSubStateType3(emitter, lbl_8029E87C, fn_8008F9CC, fn_8008F994);
            PlaySfxAtPositionB(0x129, &actor->pos, lbl_8029E894);
        }
        break;
    case 2:
        if (g_levelData->player == NULL) {
            extra->state = 0;
        } else if (!IsLevelPlayerNear(actor, lbl_8029E890, lbl_8029E880)) {
            extra->state = 1;
        }
        break;
    }
    return 0;
}
