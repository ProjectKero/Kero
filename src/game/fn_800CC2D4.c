#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/ActorType13ExtraData.h"
#include "game/ForwardToGetMarkerStateBit.h"
#include "game/PoolNodeList.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/fn_800CD54C.h"
#include "game/sweep_data/fn_800CC2D4.h"

extern const f32 lbl_8029F144; /* 1.0f */
extern const f32 lbl_8029F148; /* 0.0f */

/**
 * @note Address: 0x800CC2D4
 * @note Size: 0x144
 * @note Match: 99.63% (fuzzy)
 *
 * Tick callback of a positioned sound effect actor (the kind
 * fn_800CC04C makes). Works out the emitter's world position (the actor's
 * position plus those of the linked nodes it hangs off), derives its
 * velocity from the last tick's position, and updates the playing
 * emitter with both while it is still alive. Counts the timer down and
 * releases the actor when it runs out; a timer of exactly 0 never expires.
 *
 * NonMatching: register numbering only (f1/f2 swapped around the timer
 * test).
 */
void fn_800CC2D4(ActorTick *tick, Actor *actor) {
    ActorType13ExtraData *extra = (ActorType13ExtraData *) actor->extraData;
    Vec pos;
    Actor *node;

    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    for (node = (Actor *) actor->next; node != NULL; node = (Actor *) node->next) {
        AddVecInPlace(&pos, &node->pos);
    }
    SubVec(&extra->velocity, &pos, &extra->lastPos);
    extra->lastPos.x = pos.x;
    extra->lastPos.y = pos.y;
    extra->lastPos.z = pos.z;
    ScaleVec(&extra->velocity, &extra->velocity, lbl_8029F144 / tick->dt);
    if (ForwardToGetMarkerStateBit(&extra->emitter)) {
        fn_800CD54C(&extra->emitter, &pos.x, &extra->velocity.x, extra->volume);
    }
    if (lbl_8029F148 != extra->timer) {
        extra->timer = extra->timer - tick->dt;
        if (extra->timer < lbl_8029F148) {
            ReleasePoolNode(g_scene->actorPool, actor);
        }
    }
}
