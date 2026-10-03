#ifndef _GAME_ACTORPROBETAIL
#define _GAME_ACTORPROBETAIL

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/EnsureProbeOffset.h"
#include "game/RenderSlotExtraData.h"
#include "game/PsVec.h"
#include "game/FireActorMovementEvent.h"
#include "game/TouchActorCode0AChild.h"
#include "game/DispatchActorHit.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/FindNodeHitBySweep.h"

/* The shared end of the corridor movement states: sweeps the actor's probe
 * box against the world (FindNodeHitBySweep); when it hits a track node that is
 * not excluded, the node becomes the extra data's supportNode, the
 * box is swept once more (PushSweepEndOutOfNode) and the actor gets event 0x17.
 * MWCC only inlines a function this large when the including file raises
 * `#pragma inline_max_size` / `inline_max_total_size` after the include. */
static inline void ActorProbeTail(Actor *actor, RenderSlotExtraData *obj) {
    Actor *hitNode;
    f32 vecB[3];
    Actor *hit;
    Vec sweepEnd;
    Vec sweepStart;
    Vec pushEnd;
    Vec pushStart;

    EnsureProbeOffset(actor, obj);

    AddVec(&sweepEnd, &obj->probeOffset, &actor->pos);
    AddVec(&sweepStart, &obj->unkEC, &obj->probeOffset);
    vecB[0] = sweepStart.x;
    vecB[1] = sweepStart.y;
    vecB[2] = sweepStart.z;

    if (FindNodeHitBySweep(actor, &hit, &sweepStart, &sweepEnd, obj->modelScale) != 0) {
        u8 kind = hit->type;

        switch (kind) {
        case 12: {
            s32 r = DispatchActorHit(hit, actor, &actor->pos);
            u8 sub = hit->subtype;
            if ((sub == 2 || sub == 0x13) && r == 2) {
                hitNode = NULL;
            } else {
                hitNode = hit;
            }
            break;
        }
        case 4:
            TouchActorCode0AChild(hit, actor, &actor->pos);
            hitNode = hit;
            break;
        default:
            hitNode = hit;
            break;
        }
    } else {
        hitNode = NULL;
    }

    if (hitNode != NULL) {
        u8 state = obj->pose;
        s32 skip = 0;

        if (state == 8 || state == 7) {
            skip = 1;
        }

        if (!skip && ((hitNode->flags & 0x200104) == 4)) {
            obj->supportNode = hitNode;

            EnsureProbeOffset(actor, obj);

            AddVec(&pushEnd, &obj->probeOffset, &actor->pos);
            AddVec(&pushStart, &obj->unkEC, &obj->probeOffset);
            {
                f32 vecC[3];
                vecC[0] = pushStart.x;
                vecC[1] = pushStart.y;
                vecC[2] = pushStart.z;

                if (PushSweepEndOutOfNode(hitNode, actor, &pushStart, &pushEnd, obj->modelScale) != 0) {
                    SubVec(&actor->pos, &pushEnd, &obj->probeOffset);
                }
            }

            FireActorMovementEvent(actor, 0x17);
        }
    }
}



#endif
