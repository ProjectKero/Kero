#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Scene.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/InitTarget.h"
#include "game/Actor.h"
#include "game/TargetExtraData.h"
#include "game/ProjectActorDecal.h"
#include "game/TargetZoneSets.h"
#include "game/Target.h"
#include <string.h>
#include "game/ResetTargetZoneSets.h"
#include "game/SetCurrentActorContext.h"
#include "game/BillboardNumberActor.h"
#include <stddef.h>
#include "game/RenderSlotExtraData.h"
#include "game/BonusBubbleExtraData.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/ActorMovement.h"
#include "game/GameState.h"
#include "game/SfxEmitters.h"
#include "game/KeroVM.h"
#include "dolphin/mtx.h"

/**
 * @note Address: 0x80074958
 * @note Size: 0x58
 * @note Match: 100%
 *
 * Calls InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_TARGET), sets 2
 * fields on ctx's own extra-data buffer (`+0x24` = 4, `+0x27` = 0),
 * then calls ProjectActorDecal with the global actor pool's own
 * `+0x1C` context, `ctx`, the extra-data pointer, and `ctx`'s own scale
 * X field. Sole caller (fn_8002DCD0, itself unnamed) not investigated -
 * real purpose/event meaning not confirmed, hence the Maybe prefix.
 */
void InitTarget(Actor *ctx) {
        TargetExtraData *extraData;
    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_TARGET);
    extraData = ctx->extraData;
    extraData->state = 4;
    extraData->table = 0;
    ProjectActorDecal((void *) g_scene->octree, ctx, ctx->scale.x);
}

/**
 * @note Address: 0x8007494C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores a byte into the actor's own extra-data buffer at +0x27.
 * Confirmed caller is OpSetTargetTable (ForwardTwoValues33),
 * reached only through g_keroNatives.
 */
void SetTargetTable(Actor *actor, s32 value) {
        TargetExtraData *extraData = actor->extraData;
    extraData->table = value;
}

/**
 * @note Address: 0x80074920
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Appends `radius` squared to ring set 0 of g_targetRings. `unused` is unused.
 * Mode 0 of the OpAddTargetRingRadius script op.
 */
void AddTargetRingRadius0(s32 unused, f32 radius) {
    g_targetRings.sets[0].radiusSq[g_targetRings.sets[0].count] = radius * radius;
    g_targetRings.sets[0].count++;
}

/**
 * @note Address: 0x800748F0
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Appends `radius` squared (a ring radius) to ring set 1 of g_targetRings.
 * `unused` is unused. Mode 1 of the OpAddTargetRingRadius script op.
 */
void AddTargetRingRadius1(s32 unused, f32 radius) {
    f32 sq = radius * radius;
    TargetRings *rings = &g_targetRings.sets[1];

    rings->radiusSq[rings->count] = sq;
    rings->count++;
}

/**
 * @note Address: 0x800748C0
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Adds a box of half extents `halfX`/`halfZ` as entry `index` of box set
 * `table` (g_targetBoxes) and counts it. Called by the
 * OpAddTargetBox script op.
 */
void AddTargetBox(s32 table, s32 index, f32 halfX, f32 halfZ) {
    TargetBoxes *boxes = &g_targetBoxes[table];

    boxes->halfX[index] = halfX;
    boxes->halfZ[index] = halfZ;
    boxes->count++;
}

/**
 * @note Address: 0x8007487C
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Empties the target zone sets: the ring sets (g_targetRings) and the box
 * sets (g_targetBoxes) of game/TargetZoneSets.c.
 */
void ResetTargetZoneSets(void) {
    memset(g_targetRings.sets, 0, sizeof(g_targetRings.sets));
    memset(g_targetBoxes, 0, 0x28);
}

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
Actor *g_currentActor;
void *g_currentActorExtra;

/**
 * @note Address: 0x80074860
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Makes `actor` the current bonus bubble, the one a Target raises for the
 * frog it catches, and hides it until then.
 */
void SetCurrentActorContext(Actor *actor) {

    g_currentActor = actor;
    g_currentActorExtra = actor->extraData;
    actor->flags |= ACTOR_FLAG_HIDDEN;
}

/**
 * @note Address: 0x80074838
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Sets the points of the current bonus bubble (SetCurrentActorContext).
 */
void SetCurrentBonusBubblePoints(s32 value) {

    SetBonusBubblePoints(g_currentActor, value);
}

/**
 * @note Address: 0x800747FC
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Sets the current bonus bubble's points (SetCurrentActorContext) and marks
 * `dest`, the Target holding it, as armed (TargetExtraData.flags bit 1).
 */
void ArmCurrentBonusBubble(Actor *dest, s32 value) {

    void *extraData = dest->extraData;

    SetBonusBubblePoints(g_currentActor, value);
    *(u8 *) ((u8 *) extraData + 0x26) = (*(u8 *) ((u8 *) extraData + 0x26) | 2);
}

TargetRingSets g_targetRings;
TargetBoxes g_targetBoxes[1];

/**
 * @note Address: 0x80074548
 * @note Size: 0x2B4
 * @note Match: 99.45% (fuzzy) 12 (objcmp) 12 (rawdiff) equivalent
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
    s32 i;
    Actor *player = g_levelData->player;

    if (player != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        if (*(u32 *) player->extraData & 0x80) {
            return 0;
        }
        if (((u8 *) player->extraData)[0x7A] == 6) {
            found = -1;
            if (extra->table >= 0) {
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
 * @note Match: 100%
 *
 * Per-frame update of a Target (code 0x2A). State 0 waits for a frog to
 * land in it (TickTargetIdle), 1 pulls the carried actor in while a timer runs, 2 lets the player go and starts the
 * actor's event, 3 waits for that event and for the player to be gone and 4
 * puts the carried actor back.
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
