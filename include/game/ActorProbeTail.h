#ifndef _GAME_ACTORPROBETAIL
#define _GAME_ACTORPROBETAIL

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/EnsureProbeOffset.h"
#include "game/PsVec.h"
#include "game/FireActorMovementEvent.h"
#include "game/fn_8003E3D4.h"
#include "game/DispatchActorHit.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/FindNodeHitBySweep.h"

/* The shared end of the corridor movement states: sweeps the actor's probe
 * box against the world (FindNodeHitBySweep); when it hits a track node that is
 * not excluded, the node becomes the record's contact node (obj+4), the
 * box is swept once more (PushSweepEndOutOfNode) and the actor gets event 0x17.
 * MWCC only inlines a function this large when the including file raises
 * `#pragma inline_max_size` / `inline_max_total_size` after the include. */
static inline void ActorProbeTail(Actor *actor, u8 *obj) {
    u8 *self = (u8 *) actor;
    void *hitNode;
    f32 vecB[3];
    u8 st[0x40];

    EnsureProbeOffset(actor, obj);

    AddVec((Vec *) (st + 0xc), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
    AddVec((Vec *) (st + 0x18), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
    vecB[0] = *(f32 *) (st + 0x18);
    vecB[1] = *(f32 *) (st + 0x1c);
    vecB[2] = *(f32 *) (st + 0x20);

    if (FindNodeHitBySweep((Actor *) actor, (Actor **) (st + 0x8), (Vec *) (st + 0x18), (Vec *) (st + 0xc), *(f32 *) (obj + 0x80)) != 0) {
        u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

        switch (kind) {
        case 12: {
            s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
            u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
            if ((sub == 2 || sub == 0x13) && r == 2) {
                hitNode = NULL;
            } else {
                hitNode = *(void **) (st + 0x8);
            }
            break;
        }
        case 4:
            fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
            hitNode = *(void **) (st + 0x8);
            break;
        default:
            hitNode = *(void **) (st + 0x8);
            break;
        }
    } else {
        hitNode = NULL;
    }

    if (hitNode != NULL) {
        u8 state = *(u8 *) (obj + 0x7a);
        s32 skip = 0;

        if (state == 8 || state == 7) {
            skip = 1;
        }

        if (!skip && ((*(u32 *) ((u8 *) hitNode + 0x10) & 0x200104) == 4)) {
            *(void **) (obj + 4) = hitNode;

            EnsureProbeOffset(actor, obj);

            AddVec((Vec *) (st + 0x24), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
            AddVec((Vec *) (st + 0x30), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
            {
                f32 vecC[3];
                vecC[0] = *(f32 *) (st + 0x30);
                vecC[1] = *(f32 *) (st + 0x34);
                vecC[2] = *(f32 *) (st + 0x38);

                if (PushSweepEndOutOfNode(hitNode, actor, (Vec *) (st + 0x30), (Vec *) (st + 0x24), *(f32 *) (obj + 0x80)) != 0) {
                    SubVec((Vec *) (self + 0x38), (Vec *) (st + 0x24), (Vec *) (obj + 0x104));
                }
            }

            FireActorMovementEvent(actor, 0x17);
        }
    }
}


#endif
