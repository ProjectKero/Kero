#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode11ExtraData.h"
#include "game/ActorTick.h"
#include "game/BuildRotationMatrices.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RotatePoint.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode11.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8004EA90.h"
#include "game/fn_80032C58.h"

/**
 * @note Address: 0x8004F024
 * @note Size: 0x454
 *
 * Per-frame update of a code 0x11 actor, the main half of the pair
 * LinkActorPair makes (the code 0x16 partner is what a mover hits to start
 * it; what the pair is in the game is not identified yet). `state` runs
 * 0 idle, 1 the actor turns about Y by its swing angle while sinking and
 * carries the player that hit it round with it, 2 a short pause, 3 it rises
 * back while the player is launched along its own facing (a walker launch)
 * and 4 it turns back to its starting basis. The durations come from
 * lbl_80263AF0 and the actor's event is started at the end of each phase.
 */
void TickActorCode11(ActorTick *tick, Actor *actor) {
    Mtx44 turnOut;
    Mtx44 turnHome;
    Vec point;
    ActorCode11ExtraData *extra = (ActorCode11ExtraData *) actor->extraData;
    u8 *markerExtra = (u8 *) extra->partner->child->extraData;

    if (*(s16 *) (markerExtra + 0x36) == 0) {
        *(f32 *) (markerExtra + 0x10) = *(f32 *) (markerExtra + 0x14);
    }
    switch (extra->state) {
    case 1: {
        Actor *hitter = extra->hitter;
        f32 t;
        f32 ease;

        extra->timer = extra->timer + tick->dt;
        t = extra->timer / lbl_80263AF0.unk10;
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 2);
            }
            extra->timer = 0.0f;
            extra->state = 2;
            return;
        }
        ease = EvaluateEasingCurve(3, extra->timer, lbl_80263AF0.unk10);
        actor->pos.y = -(lbl_80263AF0.unk00[3] * ease - extra->unk2C);
        hitter->pos.y = -(lbl_80263AF0.unk00[3] * ease - extra->unk2C);
        RotYToMtx44(turnOut, extra->unk28 * ease);
        RotateVectors(turnOut, actor->rot, extra->basis, 3);
        actor->pos.y = -(lbl_80263AF0.unk00[3] * ease - extra->unk2C);
        SubVec(&point, &extra->hitPos, &actor->pos);
        RotatePoint(&point, &point, turnOut);
        AddVec(&point, &point, &actor->pos);
        hitter->pos = point;
        RotateVectors(turnOut, hitter->rot, extra->hitBasis, 3);
        hitter->pos.y = -(lbl_80263AF0.unk00[3] * ease - extra->unk2C);
        return;
    }
    case 2:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= 0.3f) {
            extra->timer = 0.0f;
            extra->state = 3;
        }
        break;
    case 0:
        break;
    case 3: {
        Actor *hitter;
        f32 t;
        f32 ease;

        extra->timer = extra->timer + tick->dt;
        t = extra->timer / lbl_80263AF0.unk14;
        hitter = g_levelData->player;
        if (t > 0.6 && hitter != NULL) {
            u8 *record = *(u8 **) ((u8 *) hitter->extraData + 0x110);

            *(f32 *) (record + 0x24) = hitter->rot[2].x;
            *(f32 *) (record + 0x28) = 0.0f;
            *(f32 *) (record + 0x2C) = hitter->rot[2].z;
            NormalizeVec3(record + 0x24);
            ResetWalkerForLaunch(hitter, 0, extra->unk88, -1.2217306f);
        }
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 3);
            }
            actor->pos.y = extra->unk2C;
            extra->timer = 0.0f;
            extra->state = 4;
            return;
        }
        ease = 1.0f - EvaluateEasingCurve(2, extra->timer, lbl_80263AF0.unk14);
        actor->pos.y = -(lbl_80263AF0.unk00[3] * ease - extra->unk2C);
        hitter->pos.y = -(lbl_80263AF0.unk00[3] * ease - extra->unk2C);
        return;
    }
    case 4: {
        f32 t;

        extra->timer = extra->timer + tick->dt;
        t = extra->timer / lbl_80263AF0.unk18;
        if (t >= 1.0f) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent((s32) g_scene->eventRecords, actor->eventIndex, actor, 4);
            }
            fn_80032C58(extra->markerB, 1);
            fn_80032C58(extra->markerC, 1);
            actor->rot[0] = extra->basis[0];
            actor->rot[1] = extra->basis[1];
            actor->rot[2] = extra->basis[2];
            extra->timer = 0.0f;
            extra->state = 0;
            return;
        }
        t = EvaluateEasingCurve(1, extra->timer, lbl_80263AF0.unk18);
        t = 1.0f - t;
        RotYToMtx44(turnHome, extra->unk28 * t);
        RotateVectors(turnHome, actor->rot, extra->basis, 3);
        break;
    }
    }
}
