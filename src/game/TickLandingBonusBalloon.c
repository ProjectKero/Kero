#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorEventRecord.h"
#include "game/ActorTick.h"
#include "game/BuildRotationMatrices.h"
#include "game/CarryExtraData.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/GameState.h"
#include "game/GimmickModelExtraData.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PlainMtx44.h"
#include "game/PsVec.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/TickLandingBonusBalloon.h"
#include "game/AbandonGroundMovement.h"
#include "game/GetLevelEffectActor.h"
#include "perlin/noise.h"

extern const f32 lbl_8029E378;
extern const f32 lbl_8029E38C;
extern const f32 lbl_8029E398;
extern const f32 lbl_8029E39C;
extern const f32 lbl_8029E3A4;
extern const f32 lbl_8029E3A8;
extern const f32 lbl_8029E3AC;
extern const f32 lbl_8029E3B0;
extern const f32 lbl_8029E3B4;
extern const f32 lbl_8029E3B8;
extern const f32 lbl_8029E3BC;

/**
 * @note Address: 0x8007CD00
 * @note Size: 0x5A0
 * @note Match: 99.39% (fuzzy)
 *
 * Tick of a code 0x31 actor, the landing bonus balloon (InitGimmickModel).
 * 0: armed and the level's player (a kind-6 carriable the level lets act)
 * lands inside its radius: runs event 0 with a sound, takes hold of the
 * player and goes to 1. 1: waits for that event, runs event 1 and goes to 2.
 * 2: waits lbl_8029E38C seconds. 3: event 2 with a sound, the balloon hides
 * and its gimmick model is shown at its place (moved by the row of
 * kGimmickModelOffsets for its kind), with a burst actor set in front of the
 * balloon towards the camera. 4: the model turns about the vertical for
 * lbl_8029E3B0 seconds, a sound playing partway. 5-7 step on (the model is
 * hidden again at 6, with event 3). 8: event 4, lets the player go
 * (AbandonGroundMovement) and stops ticking (flag 0x20000000). 9 un-hides the balloon
 * once the level has no player; 10 puts it back to its start. Except while
 * popped, in modes 1 and 2 the balloon bobs about its home on perlin noise
 * during states 0-2.
 *
 * NonMatching: the same instructions as retail; the float registers of the
 * landing test and the jump table (this compile's own copy) differ.
 */
void TickLandingBonusBalloon(ActorTick *tick, Actor *actor) {
    GimmickModelExtraData *extra = actor->extraData;
    Actor *player;
    Actor *burst;
    Actor *model;

    switch (extra->state) {
    case 0:
        player = g_levelData->player;
        if ((extra->flags & 1) && player != NULL) {
            CarriedExtraData *playerExtra = (CarriedExtraData *) player->extraData;

            if (!(playerExtra->flags & 0x80) && !(g_levelData->flags & 0x820) && playerExtra->kind == 6) {
                Vec probe;
                f32 radiusSq;

                probe.x = extra->home.x;
                probe.y = extra->groundY;
                probe.z = extra->home.z;
                radiusSq = extra->radius * extra->radius;
                if (SquareDistVec(&player->pos, &probe) <= lbl_8029E398 * radiusSq) {
                    f32 dx = player->pos.x - actor->pos.x;
                    f32 dz = player->pos.z - actor->pos.z;

                    if (dz * dz + dx * dx <= radiusSq) {
                        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                            extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 0);
                        }
                        PlaySfxAtPositionB(0x176, &actor->pos, lbl_8029E3A4);
                        SetActorStateAndForward(player, -1, 1);
                        extra->target = player;
                        extra->state = 1;
                    }
                }
            }
        }
        break;
    case 1:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 1);
            }
            extra->state = 2;
        }
        break;
    case 2:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E38C) {
            extra->timer = lbl_8029E378;
            extra->state = 3;
        }
        break;
    case 3:
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
        }
        PlaySfxAtPositionB(0x15D, &actor->pos, lbl_8029E39C);
        actor->flags |= 0x40;
        extra->model->flags &= ~0x40;
        AddVec(&extra->model->pos, &actor->pos, &kGimmickModelOffsets[extra->kind - 1]);
        burst = GetLevelEffectActor(0);
        if (burst != NULL) {
            Vec offset;
            Vec delta;

            offset.x = lbl_8029E378;
            offset.y = lbl_8029E3A8;
            offset.z = lbl_8029E378;
            ComputeNormalizedDelta(&delta, &g_scene->activeView->camera.eye, &actor->pos);
            ScaleAddVec(&offset, &delta, lbl_8029E3AC, &offset);
            AddVec(&burst->pos, &actor->pos, &offset);
            burst->flags |= 0x08000000;
        }
        extra->timer = lbl_8029E378;
        extra->state = 4;
        break;
    case 4:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= lbl_8029E3B0) {
            extra->timer = lbl_8029E378;
            extra->state = 5;
        } else {
            PlainMtx44 turn;

            if (extra->timer >= lbl_8029E3B4 && !(extra->flags & 2)) {
                PlaySfxAtPositionB(0x18C, &actor->pos, lbl_8029E39C);
                extra->flags |= 2;
            }
            RotYToMtx44(turn.m, lbl_8029E3B8 * tick->dt);
            RotateVectors(turn.m, &extra->model->rot[0], &extra->model->rot[0], 3);
        }
        break;
    case 5:
        extra->timer = lbl_8029E378;
        extra->state = 6;
        break;
    case 6:
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
        }
        extra->timer = lbl_8029E378;
        extra->model->flags |= 0x40;
        extra->state = 7;
        break;
    case 7:
        extra->timer = lbl_8029E378;
        extra->state = 8;
        break;
    case 8:
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 4);
        }
        AbandonGroundMovement(extra->target, extra->target->extraData);
        extra->target = NULL;
        actor->flags |= 0x20000000;
        break;
    case 9:
        if (g_levelData->player == NULL) {
            actor->flags &= ~0x40;
        }
        break;
    case 10:
        if (g_levelData->player == NULL) {
            extra->timer = lbl_8029E378;
            extra->model = NULL;
            extra->kind = -1;
            extra->unk30 = lbl_8029E378;
            extra->state = 0;
        }
        break;
    }
    if (!(actor->flags & 0x20000000) && !(actor->flags & 0x40) && (extra->mode == 1 || extra->mode == 2)
        && (extra->state == 0 || extra->state == 1 || extra->state == 2)) {
        actor->pos.x = lbl_8029E38C * noise2(extra->home.x, tick->time * lbl_8029E38C) + extra->home.x;
        actor->pos.y = lbl_8029E3BC * noise2(extra->home.y, tick->time * lbl_8029E38C) + extra->home.y;
        actor->pos.z = lbl_8029E38C * noise2(extra->home.z, tick->time * lbl_8029E38C) + extra->home.z;
    }
}
