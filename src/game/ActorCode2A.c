#include <dolphin/types.h>
#include "game/RenderSlotExtraData.h"
#include "game/Actor.h"
#include "game/ActorCode1FExtraData.h"
#include "game/ActorCode2AExtraData.h"
#include "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.h"
#include "game/EvaluateEasingCurve.h"
#include "game/SetMovementPose.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/Scene.h"
#include "game/SetCurrentActorContext.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode2A.h"
#include "game/AbandonGroundMovement.h"
#include "game/HitComboTarget.h"



/**
 * @note Address: 0x800742EC
 * @note Size: 0x25C
 *
 * Per-frame update of a code 0x2A actor: a zone that catches the player.
 * State 0 waits for it (TickActorCode2AIdle), 1 pulls the carried actor
 * towards the zone while a timer runs, 2 lets the player go and starts the
 * actor's event, 3 waits for that event and for the player to be gone and 4
 * puts the carried actor back.
 */
void TickActorCode2A(Scene *scene, Actor *actor) {
    ActorCode2AExtraData *extra = (ActorCode2AExtraData *) actor->extraData;

    switch (extra->state) {
    case 0:
        TickActorCode2AIdle(scene, actor, extra);
        break;
    case 1: {
        f32 ease;
        f32 height;
        f32 lift;
        Vec point;

        if (!(extra->flags & 2)) {
            extra->state = 2;
            break;
        }
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 2.5f) {
            extra->timer = 0.0f;
            extra->state = 2;
            break;
        }
        g_currentActor->flags &= ~0x40;
        ease = EvaluateEasingCurve(2, extra->timer, 2.5f);
        height = g_currentActor->vecB.y;
        lift = height * g_currentActor->scale.y;
        point = actor->pos;
        point.y = point.y - lift;
        point.y = (2.0f * height + 0.3f) * ease + point.y;
        ((ActorCode1FExtraData *) g_currentActorExtra)->base = point;
        break;
    }
    case 2: {
        Actor *caught = extra->caught;
        RenderSlotExtraData *caughtExtra = caught->extraData;

        caughtExtra->velocity.z = 0.0f;
        caughtExtra->velocity.y = 0.0f;
        caughtExtra->velocity.x = 0.0f;
        if (extra->flags & 2) {
            HitComboTarget(g_currentActor, extra->caught, &extra->caught->pos);
        }
        AbandonGroundMovement(caught, caughtExtra);
        extra->caught = NULL;
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 0);
        }
        extra->timer = 0.0f;
        extra->state = 3;
        break;
    }
    case 3:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->flags |= 1;
            }
        } else {
            extra->flags |= 1;
        }
        if ((extra->flags & 1) && g_levelData->player == NULL) {
            extra->flags &= 0xFC;
            extra->state = 0;
        }
        break;
    case 4:
        extra->timer = 0.0f;
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(g_currentActor);
        g_currentActor->flags |= 0x40;
        extra->state = 0;
        break;
    }
}

/**
 * @note Address: 0x80074548
 * @note Size: 0x2B4
 *
 * State 0 of a code 0x2A actor: with the level's player on the ground (state
 * 6), not locked out and not flagged 0x80, finds the innermost ring or box of
 * the actor's zone set (`table`: a ring set when it is not negative, a box
 * set when it is) that holds the player. If one does, the actor's event is
 * started twice (0 and ring number + 1), the carried actor is moved to the
 * actor, the player gets movement event 8 and the actor goes to state 1.
 */
s32 TickActorCode2AIdle(Scene *scene, Actor *actor, ActorCode2AExtraData *extra) {
    s32 found;
    Actor *player = g_levelData->player;

    if (player != NULL) {
        if (g_levelData->flags & 0x820) {
            return 0;
        }
        if (*(u32 *) player->extraData & 0x80) {
            return 0;
        }
        if (((u8 *) player->extraData)[0x7A] == 6) {
            found = -1;
            if (extra->table >= 0) {
                ActorCode2ARings *rings = &g_actorCode2ARings.sets[extra->table];
                s32 i;

                for (i = 0; i < rings->count; i++) {
                    f32 dx = actor->pos.x - player->pos.x;
                    f32 dz = actor->pos.z - player->pos.z;

                    if (!(dz * dz + dx * dx < rings->radiusSq[i])) {
                        break;
                    }
                    found = i;
                }
            } else {
                ActorCode2ABoxes *boxes = &g_actorCode2ABoxes[extra->table];
                s32 i;

                for (i = 0; i < boxes->count; i++) {
                    f32 hx = boxes->halfX[i] * 0.5f;
                    f32 hz = boxes->halfZ[i] * 0.5f;
                    f32 maxX = actor->pos.x + hx;
                    f32 maxZ = actor->pos.z + hz;
                    f32 minX = actor->pos.x - hx;
                    f32 minZ = actor->pos.z - hz;
                    s32 inside;

                    if (player->pos.x <= maxX && player->pos.z <= maxZ && player->pos.x > minX
                        && player->pos.z > minZ) {
                        inside = 1;
                    } else {
                        inside = 0;
                    }
                    if (!inside) {
                        break;
                    }
                    found = i;
                }
            }
            if (found >= 0) {
                Vec point;
                f32 lift;

                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 0);
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, found + 1);
                }
                lift = g_currentActor->vecB.y * g_currentActor->scale.y;
                point = actor->pos;
                point.y = point.y - lift;
                ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(g_currentActor);
                g_currentActor->pos = point;
                g_currentActor->flags |= 0x40;
                ((ActorCode1FExtraData *) g_currentActorExtra)->base = point;
                SetMovementPose(player, 8);
                extra->caught = player;
                extra->zoneIndex = found;
                extra->timer = 0.0f;
                extra->state = 1;
                PlaySfxAtPositionB(0xEF, &actor->pos, 50.0f);
                return 1;
            }
        }
    }
    return 0;
}
