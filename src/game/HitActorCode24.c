#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode22ExtraData.h"
#include "game/GameState.h"
#include "game/HitActorCode24.h"
#include "game/NormalizeVec3Into.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/Vec3NormalizeH.h"
#include "game/UnitAxes.h"

/* How far apart a and b are on the ground, squared. */
static inline f32 GroundDistanceSquared(Vec *a, Vec *b) {
    f32 dx = a->x - b->x;
    f32 dz = a->z - b->z;

    return dz * dz + dx * dx;
}

/**
 * @note Address: 0x800676A8
 * @note Size: 0x3EC
 *
 * Hit handler of the actors that make up an orbit ring (code 0x24, see
 * ActorCode22ExtraData.h): `target` is the hub, a ring member or the top
 * actor and `mover` whatever touched it. Does nothing while `mover` is in
 * the state flagged 0x80, the level is in a state that stops input (0x820)
 * or the ring is neither idle (0) nor turning up (2), and only a mover in
 * the frog states 6, 14 or 9-21 counts. It has to be above the hub's
 * height and within the ring's reach of the centre and of the hub or of
 * one of the ring members; otherwise the ring's idle timer and the top
 * actor's 0x100 flag are cleared and 0 is returned. When it does touch, the
 * ring goes to state 2 holding `mover` (centre event 1), `mover` is put
 * just above the hub, turned to face along the ground towards it and
 * handed to SetActorStateAndForward, and the centre's event 7 runs (and
 * flag 4 is set) unless it is already close to a ring member, when event 6
 * runs instead. Returns 1.
 *
 * NonMatching: retail keeps the centre point on the stack and unrolls the ring
 * member loop three at a time with a count register.
 */
s32 HitActorCode24(Actor *target, Actor *mover, void *moverPos) {
    RenderSlotExtraData *moverExtra = mover->extraData;
    ActorCode22ExtraData *ring = ((ActorCode24ExtraData *) target->extraData)->ring;
    s32 closeToRing;
    s32 hit;
    Actor *center;
    Vec point;
    s32 i;

    if (moverExtra->flags & 0x80) {
        return 0;
    }
    if (g_levelData->flags & 0x820) {
        return 0;
    }
    if (ring->unkDA == 0 || ring->unkDA == 2) {
        u8 pose = moverExtra->pose;
        s32 eligible = 1;

        closeToRing = 0;
        if (pose != 0xE && pose != 6) {
            if (mover != NULL) {
                eligible = 0;
                if ((s32) pose >= 9 && (s32) pose <= 0x15) {
                    eligible = 1;
                }
            } else {
                eligible = 0;
            }
        }
        if (eligible) {
            center = ring->center;
            point.x = center->pos.x;
            point.y = lbl_8029DDFC + center->pos.y;
            point.z = center->pos.z;
            if (mover->pos.y <= point.y) {
                hit = 0;
            } else if (GroundDistanceSquared(&point, &mover->pos) < lbl_8029DE00) {
                if (GroundDistanceSquared(&ring->hub->pos, &mover->pos) < lbl_8029DE04) {
                    hit = 1;
                } else {
                    hit = 0;
                    for (i = 0; i < 6; i++) {
                        if (GroundDistanceSquared(&ring->ring[i]->pos, &mover->pos) < lbl_8029DE08) {
                            hit = 1;
                            break;
                        }
                    }
                }
            } else {
                hit = 0;
            }
            if (!hit) {
                ring->delay = lbl_8029DE0C;
                *(u32 *) ((u8 *) moverExtra + 4) = 0;
                ring->top->flags &= ~0x100;
                return 0;
            }
            if (center->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, center->eventIndex, center, 1);
            }
            ring->flags |= 1;
            ring->unkDA = 2;
            mover->pos.y = lbl_8029DE10 + ring->hub->pos.y;
            mover->rot[2].z = lbl_8029DE0C;
            NormalizeVec3Into(&mover->rot[2], ring->hub);
            mover->rot[1] = g_unitAxes[1];
            CrossVec(&mover->rot[1], &mover->rot[2], &mover->rot[0]);
            NormalizeVec3(&mover->rot[0]);
            SetActorStateAndForward(mover, 0, 1);
            ring->held = mover;
            for (i = 0; i < 6 && closeToRing == 0; i++) {
                if (GroundDistanceSquared(&ring->ring[i]->pos, &mover->pos) < lbl_8029DE08) {
                    closeToRing = 1;
                }
            }
            if (closeToRing == 0) {
                ring->flags |= 4;
                if (ring->center->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, ring->center->eventIndex, ring->center, 7);
                }
            } else {
                if (ring->center->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, ring->center->eventIndex, ring->center, 6);
                }
            }
            return 1;
        }
    }
    return 0;
}
