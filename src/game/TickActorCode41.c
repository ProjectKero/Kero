#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorCode41ExtraData.h"
#include "game/ActorTick.h"
#include "game/PlainMtx44.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/RenderSlotExtraData.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode41.h"
#include "game/TransformPoint.h"
#include "game/AbandonGroundMovement.h"
#include "game/HitComboTarget.h"

/**
 * @note Address: 0x80099944
 * @note Size: 0x300
 *
 * Tick callback of a code 0x41 actor, a pad that catches the player and
 * hands it to a second actor. State 0 waits for the level player, standing
 * (frog state 6) and not in state 0x80, to be within half a unit of the
 * actor's height and, in the actor's own space, inside its box (`vecA` to
 * `vecB` on x and z): event 0 runs and the player is taken hold of. State 1
 * waits for that event to be over, then, if there is a `catcher` actor, gives
 * the catcher's extra data the player's position (its y lowered by the
 * catcher's height) and goes to 2; with no catcher the player is let go and
 * the state goes to 3. State 2 raises the catcher's y over lbl_8029EAD8
 * seconds and then hits the catcher with the player (HitComboTarget) and lets
 * the player go. State 3 waits for the player to be gone and 4 resets.
 *
 * NonMatching: the box test is scheduled differently and retail calls HitComboTarget with the catcher, the player and its position (the body reads only the first).
 */
void TickActorCode41(ActorTick *tick, Actor *actor) {
    ActorCode41ExtraData *extra = actor->extraData;

    switch (extra->state) {
    case 0: {
        Actor *player = g_levelData->player;

        if (player != NULL) {
            RenderSlotExtraData *playerExtra = player->extraData;

            if (playerExtra->pose == 6 && !(playerExtra->flags & 0x80)) {
                s32 inside = 0;

                if (actor->pos.y - lbl_8029BD98 <= player->pos.y && player->pos.y < actor->pos.y + lbl_8029BD98) {
                    PlainMtx44 toLocal;
                    Vec local;

                    BuildNodeWorldToLocalMtx(toLocal.m, actor);
                    TransformPoint(&local, &player->pos, toLocal.m);
                    if (actor->vecA.x <= local.x && local.x < actor->vecB.x && actor->vecA.z <= local.z && local.z < actor->vecB.z) {
                        inside = 1;
                    }
                }
                if (inside) {
                    if (actor->flags & 0x800000) {
                        extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 0);
                    }
                    extra->state = 1;
                    SetActorStateAndForward(player, -1, 1);
                    extra->held = player;
                }
            }
        }
        break;
    }
    case 1:
        if (extra->event == NULL) {
            AbandonGroundMovement(extra->held, extra->held->extraData);
            extra->held = NULL;
            extra->state = 3;
            return;
        }
        if (extra->event->flags1 & 0x80) {
            if (extra->catcher != NULL) {
                Actor *held = extra->held;
                u8 *catcherExtra = extra->catcher->extraData;

                ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(extra->catcher);
                *(f32 *) (catcherExtra + 0x20) = held->pos.x;
                *(f32 *) (catcherExtra + 0x24) = held->pos.y - extra->catcher->vecB.y * extra->catcher->scale.y;
                *(f32 *) (catcherExtra + 0x28) = held->pos.z;
                extra->state = 2;
                return;
            }
            AbandonGroundMovement(extra->held, extra->held->extraData);
            extra->state = 3;
            return;
        }
        break;
    case 2: {
        Actor *held = extra->held;
        u8 *catcherExtra;

        extra->timer = extra->timer + tick->dt;
        if (extra->timer / lbl_8029EAD8 >= lbl_8029EADC) {
            HitComboTarget(extra->catcher, held, &held->pos);
            AbandonGroundMovement(held, held->extraData);
            extra->state = 3;
            return;
        }
        catcherExtra = extra->catcher->extraData;
        {
            f32 ease = EvaluateEasingCurve(2, extra->timer, lbl_8029EAD8);

            *(f32 *) (catcherExtra + 0x24) = -(extra->catcher->vecB.y * extra->catcher->scale.y - held->pos.y);
            *(f32 *) (catcherExtra + 0x24) = (lbl_8029EAE4 * extra->catcher->vecB.y + lbl_8029EAE0) * ease + *(f32 *) (catcherExtra + 0x24);
        }
        return;
    }
    case 3:
        if (g_levelData->player == NULL) {
            extra->state = 4;
            return;
        }
        break;
    case 4:
        extra->timer = lbl_8029EAE8;
        extra->event = NULL;
        extra->catcher = NULL;
        extra->held = NULL;
        extra->state = 0;
        break;
    }
}
