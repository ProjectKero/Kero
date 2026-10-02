#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode1DExtraData.h"
#include "game/ActorEventRecord.h"
#include "game/ActorStateContext.h"
#include "game/ActorTick.h"
#include "game/CarryExtraData.h"
#include "game/EvaluateEasingCurve.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PsVec.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/SharedConstants.h"
#include "game/StartActorEvent.h"
#include "game/TickActorCode1D.h"
#include "game/Vec3NormalizeH.h"

extern const f32 lbl_8029DB58;
extern const f32 lbl_8029DB60;
extern const f32 lbl_8029DB64;
extern const f32 lbl_8029DB68;
extern const f32 lbl_8029DB6C;
extern const f32 lbl_8029DB70;
extern const f32 lbl_8029DB74;
extern const f32 lbl_8029DB78;
extern const f32 lbl_8029DB7C;
extern const f32 lbl_8029DB80;

/* Whether the level's player is close enough for the actor to take hold of
 * it: allowed by the level flags, a kind-6 carriable, within lbl_8029DB58
 * squared of the actor, and the actor ready (flag 2). */
static inline BOOL IsPlayerReadyToBeHeld(Actor *player, Actor *actor, ActorCode1DExtraData *extra) {
    CarriedExtraData *playerExtra;

    if (player != NULL) {
        if (g_levelData->flags & 0x820) {
            return FALSE;
        }
        playerExtra = (CarriedExtraData *) player->extraData;
        if (playerExtra->flags & 0x80) {
            return FALSE;
        }
        if (playerExtra->kind == 6 && SquareDistVec(&actor->pos, &player->pos) < lbl_8029DB58 && (extra->flags & 2)) {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8005AEE8
 * @note Size: 0x458
 * @note Match: 99.84% (fuzzy)
 *
 * Tick of a code 0x1D actor (fn_8005B3BC): it takes hold of the level's player
 * when the player gets close (state 0: runs event 1, shows its linked actor,
 * state 1), waits for that event (1) and runs event 2 (2), swells and flashes
 * for lbl_8029DB60 seconds, easing from its rest scale (running events 3, 4
 * and 5 on the way, and 6 with a sound at the end) and then waits for the
 * hold flag (3: runs event 7, hides itself, state 4). State 4 lets the player
 * go, aimed away from the actor at `launchSpeed` (state 5). The byte at +0x3E
 * is cleared on the way out of every state but 5.
 *
 * NonMatching: the swell's three constants are loaded in a different order and
 * float registers.
 */
void TickActorCode1D(ActorTick *tick, Actor *actor) {
    ActorCode1DExtraData *extra = actor->extraData;
    Actor *player;

    switch (extra->state) {
    case 0:
        player = g_levelData->player;
        if (player != NULL) {
            if (IsPlayerReadyToBeHeld(player, actor, extra)) {
                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 1);
                }
                extra->target = player;
                SetActorStateAndForward(player, -1, 1);
                extra->flags |= 1;
                if (extra->linked != NULL) {
                    extra->linked->flags |= 0x20000000 | 0x40;
                }
                extra->timer = kHitReactionTimerZero;
                extra->state = 1;
            }
        }
        break;
    case 1:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            extra->event = StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
            extra->flags &= ~4;
            extra->state = 2;
            extra->timer = kHitReactionTimerZero;
        }
        break;
    case 2:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            extra->timer = extra->timer + tick->dt;
            if (extra->timer >= lbl_8029DB60) {
                extra->state = 3;
                extra->timer = kHitReactionTimerZero;
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 6);
                PlaySfxAtPositionB(0x15E, &actor->pos, lbl_8029DB64);
            } else {
                f32 swell = EvaluateEasingCurve(0, extra->timer, lbl_8029DB68);
                f32 grow;

                grow = lbl_8029DB70 * swell;
                extra->tevColor = (u8) (lbl_8029DB6C * swell);
                actor->scale.x = extra->baseScale.x + grow;
                actor->scale.y = lbl_8029DB74 * swell + extra->baseScale.y;
                actor->scale.z = extra->baseScale.z + grow;
                actor->flags |= 0x10000000;
                if (!(extra->flags & 8)) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
                    extra->flags |= 8;
                }
                if (extra->timer >= lbl_8029DB78 && !(extra->flags & 0x10)) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 4);
                    extra->flags |= 0x10;
                }
                if (extra->timer >= lbl_8029DB7C && !(extra->flags & 0x20)) {
                    StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 5);
                    extra->flags |= 0x20;
                }
            }
        }
        break;
    case 3:
        if (extra->flags & 1) {
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 7);
            }
            actor->flags |= 0x40;
            extra->state = 4;
            extra->timer = kHitReactionTimerZero;
        }
        break;
    case 4: {
        CarriedPart *part = ((CarriedExtraData0x110 *) extra->target->extraData)->part;

        SubVecXZ(&part->dropPoint, &extra->target->pos, &actor->pos);
        NormalizeVec3(&part->dropPoint);
        ResetWalkerForLaunch(extra->target, 0, extra->launchSpeed, lbl_8029DB80);
        extra->target = NULL;
        actor->flags |= 0x20000000;
        extra->flags &= ~1;
        extra->state = 5;
        break;
    }
    case 5:
        return;
    }
    extra->unk3E = 0;
}
