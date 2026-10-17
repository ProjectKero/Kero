#include <dolphin/types.h>
#include "game/RenderSlotExtraData.h"
#include "game/Actor.h"
#include "game/BonusBubbleExtraData.h"
#include "game/TargetExtraData.h"
#include "game/BillboardNumberActor.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/ActorMovement.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/SfxEmitters.h"
#include "game/Scene.h"
#include "game/SetCurrentActorContext.h"
#include "game/KeroVM.h"
#include "game/Target.h"

TargetRingSets g_targetRings;
TargetBoxes g_targetBoxes[1];

/**
 * @note Address: 0x80074548
 * @note Size: 0x2B4
 * @note Match: 96.45% (fuzzy) 16 (objcmp) 16 (rawdiff)
 *
 * State 0 of a Target: with the level's player on the ground (state
 * 6), not locked out and not flagged 0x80, finds the innermost ring or box of
 * the actor's zone set (`table`: a ring set when it is not negative, a box
 * set when it is) that holds the player. If one does, the actor's event is
 * started twice (0 and ring number + 1), the carried actor is moved to the
 * actor, the player gets movement event 8 and the actor goes to state 1.
 *
 * NonMatching: float register numbering, and the box loop's offset counter
 * starts as a copy of the index in retail.
 */
s32 TickTargetIdle(Scene *scene, Actor *actor, TargetExtraData *extra) {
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
                s32 i;

                for (i = 0; i < g_targetRings.sets[extra->table].count; i++) {
                    f32 dz = actor->pos.z;
                    f32 dx = actor->pos.x;

                    dx -= player->pos.x;
                    dz -= player->pos.z;
                    dx *= dx;
                    dx += dz * dz;
                    if (!(dx < g_targetRings.sets[extra->table].radiusSq[i])) {
                        break;
                    }
                    found = i;
                }
            } else {
                s32 i;

                for (i = 0; i < g_targetBoxes[extra->table].count; i++) {
                    f32 hx = g_targetBoxes[extra->table].halfX[i] / 2.0f;
                    f32 hz = g_targetBoxes[extra->table].halfZ[i] / 2.0f;
                    f32 maxX = actor->pos.x + hx;
                    f32 maxZ = actor->pos.z + hz;
                    f32 minX = actor->pos.x - hx;
                    /* Retail takes the box's near z edge from the x position. */
                    f32 minZ = actor->pos.x - hz;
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
                    StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 0);
                    StartKeroEvent(g_scene->vm, actor->eventIndex, actor, found + 1);
                }
                lift = g_currentActor->extentMax.y * g_currentActor->scale.y;
                point = actor->pos;
                point.y -= lift;
                ResetBonusBubble(g_currentActor);
                g_currentActor->pos = point;
                g_currentActor->flags |= 0x40;
                ((BonusBubbleExtraData *) g_currentActorExtra)->base = point;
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

/**
 * @note Address: 0x800742EC
 * @note Size: 0x25C
 *
 * Per-frame update of a Target (code 0x2A). State 0 waits for a frog to
 * land in it (TickTargetIdle), 1 pulls the carried actor in while a timer runs, 2 lets the player go and starts the
 * actor's event, 3 waits for that event and for the player to be gone and 4
 * puts the carried actor back.
 * @note Match: 100%
 */
void TickTarget(Scene *scene, Actor *actor) {
    TargetExtraData *extra = (TargetExtraData *) actor->extraData;

    switch (extra->state) {
    case 0:
        TickTargetIdle(scene, actor, extra);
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
        extra->timer += scene->frameDt;
        if (extra->timer >= 2.5f) {
            extra->timer = 0.0f;
            extra->state = 2;
            break;
        }
        g_currentActor->flags &= ~0x40;
        ease = EvaluateEasingCurve(2, extra->timer, 2.5f);
        height = g_currentActor->extentMax.y;
        lift = height * g_currentActor->scale.y;
        point = actor->pos;
        point.y -= lift;
        point.y = (2.0f * height + 0.3f) * ease + point.y;
        ((BonusBubbleExtraData *) g_currentActorExtra)->base = point;
        break;
    }
    case 2: {
        Actor *caught = extra->caught;
        RenderSlotExtraData *caughtExtra = caught->extraData;

        caughtExtra->velocity.z = 0.0f;
        caughtExtra->velocity.y = 0.0f;
        caughtExtra->velocity.x = 0.0f;
        if (extra->flags & 2) {
            HitBonusBubble(g_currentActor, extra->caught, &extra->caught->pos);
        }
        AbandonGroundMovement(caught, caughtExtra);
        extra->caught = NULL;
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            extra->event = StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 0);
        }
        extra->timer = 0.0f;
        extra->state = 3;
        break;
    }
    case 3:
        if (extra->event != NULL) {
            if (extra->event->waitFlags & 0x80) {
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
        ResetBonusBubble(g_currentActor);
        g_currentActor->flags |= 0x40;
        extra->state = 0;
        break;
    }
}
