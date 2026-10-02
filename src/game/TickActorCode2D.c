#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode2DExtraData.h"
#include "game/ActorTick.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode2D.h"
#include "game/UnitAxes.h"

/**
 * @note Address: 0x80078114
 * @note Size: 0x4D0
 *
 * Tick callback of a code 0x2D actor. State 0 waits for the level player,
 * standing (frog state 6), to come within `radius` of `center`: event 0 runs,
 * the marker is hidden, the actor is put at the origin, the player is handed
 * to SetActorStateAndForward and held, and a sound plays. State 1 pulls the
 * marker in: after lbl_8029E2C0 seconds it moves along the way from `from` to
 * `center`, events 1-3 run as the time passes their marks, and at
 * lbl_8029E2B8 seconds event 4 runs, a sound plays and the state goes to 2.
 * State 2 shows the marker again with event 5 and then, once that event is
 * over, launches the held player (at `launchAngle` degrees when that is not
 * -1) by ResetWalkerForLaunch and goes to 3; 3 runs event 6 and 4 resets.
 *
 * NonMatching: the held player is loaded one instruction later than retail, and the frame saves one register fewer.
 */
void TickActorCode2D(ActorTick *tick, Actor *actor) {
    ActorCode2DExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0: {
        Actor *player = g_levelData->player;

        if (player != NULL && !(g_levelData->flags & 0x820)) {
            RenderSlotExtraData *playerExtra = player->extraData;

            if (playerExtra->pose == 6 && !(playerExtra->flags & 0x80)) {
                Actor *center = extra->center;
                f32 radius = extra->radius;
                f32 dx = player->pos.x - center->pos.x;
                f32 dz = player->pos.z - center->pos.z;

                if (dz * dz + dx * dx < radius * radius) {
                    if (actor->flags & 0x800000) {
                        extra->event = (ActorEventRecord *) StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 0);
                    }
                    extra->marker->flags &= ~0x40;
                    actor->pos.x = lbl_8029E2B0;
                    actor->pos.y = lbl_8029E2B0;
                    actor->pos.z = lbl_8029E2B0;
                    SetActorStateAndForward(player, -1, 1);
                    extra->held = player;
                    extra->flags |= 1;
                    extra->timer = lbl_8029E290;
                    extra->state = 1;
                    PlaySfxAtPositionB(0xCB, &extra->center->pos, lbl_8029E2B4);
                }
            }
        }
        break;
    }
    case 1:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E2B8) {
            if (actor->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 4);
            }
            extra->timer = lbl_8029E290;
            extra->state = 2;
            PlaySfxAtPositionB(0x15F, &extra->marker->pos, lbl_8029E2BC);
        } else {
            if (extra->timer > lbl_8029E2C0) {
                f32 ease = EvaluateEasingCurve(0, extra->timer - lbl_8029E2C0, lbl_8029E298);
                Vec dir;
                f32 dist = ComputeNormalizedDelta(&dir, &extra->from, &extra->center->pos);

                ScaleAddVec(&extra->marker->pos, &dir, dist * ease, &extra->from);
            }
            if (lbl_8029E298 < extra->timer && !(extra->flags & 4)) {
                if (actor->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 1);
                }
                extra->flags |= 4;
            } else if (lbl_8029E2C4 < extra->timer && !(extra->flags & 8)) {
                if (actor->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 2);
                }
                extra->flags |= 8;
            } else if (lbl_8029E2C0 < extra->timer && !(extra->flags & 0x10)) {
                if (actor->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 3);
                }
                extra->flags |= 0x10;
            }
        }
        break;
    case 2: {
        Actor *held = extra->held;

        extra->timer = extra->timer + tick->dt;
        if (extra->flags & 2) {
            if (extra->event != NULL) {
                if (extra->event->flags1 & 0x80) {
                    extra->event = NULL;
                }
                return;
            }
            if (extra->launchAngle == -1) {
                ResetWalkerForLaunch(held, 0, lbl_8029E2C0, lbl_8029E2C8);
            } else {
                u8 *walker = held->extraData;
                s32 walkerMtx = *(s32 *) (walker + 0x110);
                Mtx44 rot;

                RotYToMtx44(rot, lbl_8029E29C * (f32) extra->launchAngle / lbl_8029E2CC);
                RotatePoint((void *) (walkerMtx + 0x24), &g_unitAxes[2], rot);
                ResetWalkerForLaunch(held, 0, extra->launchSpeed, lbl_8029E2C8);
            }
            extra->held = NULL;
            extra->state = 3;
        } else if (extra->flags & 1) {
            if (actor->flags & 0x800000) {
                extra->event = (ActorEventRecord *) StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 5);
            }
            extra->marker->flags |= 0x40;
            extra->flags &= ~1;
            extra->flags |= 2;
        }
        break;
    }
    case 3:
        if (actor->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 6);
        }
        extra->timer = lbl_8029E290;
        extra->state = 4;
        break;
    case 4:
        extra->timer = lbl_8029E290;
        extra->state = 0;
        extra->flags = 0;
        break;
    }
}
