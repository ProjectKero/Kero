#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode11ExtraData.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/HitActorCode16.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/StartActorEvent.h"
#include "game/fn_8004EA90.h"

/**
 * @note Address: 0x8004EAE8
 * @note Size: 0x26C
 *
 * Hit handler of code 0x16, the partner LinkActorPair makes for a code 0x11
 * actor (its parent). A mover in state 14 within 2.2 units of the pair
 * sets it off: the mover gets movement event 8, the pair remembers the
 * level's player and the mover's position and basis, notes on which side
 * (flag 1 or 2, by the sign of the mover's offset along the pair's own
 * first basis row) it was hit, picks a random swing size from
 * lbl_80263AF0.unk00 (negated for the second side), starts the pair's event
 * and switches the two markers' flag 1 off. Returns 1 when it triggered.
 */
s32 HitActorCode16(Actor *target, Actor *mover, void *moverPos) {
    u8 moverState = ((u8 *) mover->extraData)[0x7A];
    ActorCode11ExtraData *extra;
    Actor *owner;

    if (moverState == 0xE) {
        owner = target->parent;
        extra = (ActorCode11ExtraData *) owner->extraData;
        if (g_levelData->flags & 0x820) {
            return 0;
        }
        if (moverState == 0xE) {
            f32 dx = owner->pos.x - mover->pos.x;
            f32 dz = owner->pos.z - mover->pos.z;
            f32 distSq = dz * dz + dx * dx;

            if (distSq < 4.84f) {
                Vec heading;

                FireActorMovementEvent(mover, 8);
                extra->hitter = g_levelData->player;
                extra->timer = 0.0f;
                heading.x = owner->rot[0].x;
                heading.y = owner->rot[0].y;
                heading.z = owner->rot[0].z;
                if (-DotVec(&heading, &owner->pos) + DotVec(&heading, &extra->hitter->pos) < 0.0f) {
                    extra->flags |= 1;
                    extra->unk28 = lbl_80263AF0.unk00[MTRandomSmall() & 3];
                } else {
                    extra->flags |= 2;
                    extra->unk28 = -lbl_80263AF0.unk00[MTRandomSmall() & 3];
                }
                if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent((s32) g_scene->eventRecords, owner->eventIndex, owner, 1);
                }
                extra->state = 1;
                *(u16 *) ((u8 *) extra->markerB->extraData + 0x2E) &= 0xFFFE;
                *(u16 *) ((u8 *) extra->markerC->extraData + 0x2E) &= 0xFFFE;
                extra->hitPos.x = mover->pos.x;
                extra->hitPos.y = mover->pos.y;
                extra->hitPos.z = mover->pos.z;
                if (owner->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent((s32) g_scene->eventRecords, owner->eventIndex, owner, 1);
                }
                PlaySfxAtPositionB(0x109, &owner->pos, 40.0f);
                extra->hitBasis[0] = mover->rot[0];
                extra->hitBasis[1] = mover->rot[1];
                extra->hitBasis[2] = mover->rot[2];
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
