#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Scene.h"
#include "game/DispatchActorHit.h"
#include "game/Target.h"
#include "game/PortHooks.h"
#include "game/Actor.h"
#include "game/TargetExtraData.h"
#include "game/CourseMeshCollision.h"
#include <string.h>
#include "game/BonusBubble.h"
#include <stddef.h>
#include "game/ModelExtraData.h"
#include "game/BonusBubbleExtraData.h"
#include "game/EasingAndBasis.h"
#include "game/FrogMovement.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/KeroVM.h"
#include <dolphin/mtx.h>
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/PsVec.h"

/**
 * @note Address: 0x80074958
 * @note Size: 0x58
 *
 * Makes `ctx` an ACTOR_CODE_TARGET actor (InitCtxSubtypeAndAllocExtraData),
 * sets its extra data's `state` to 4 and `table` to 0, then projects its
 * decal onto the course mesh at `ctx`'s X scale (ProjectActorDecal).
 * Sole caller: the script native OpInitTarget.
 */
void InitTarget(Actor *ctx) {
        TargetExtraData *extraData;
    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_TARGET);
    extraData = ctx->extraData;
    extraData->state = TARGET_STATE_RESET;
    extraData->table = 0;
    ProjectActorDecal(g_scene->courseMesh, ctx, ctx->scale.x);
}

/**
 * @note Address: 0x8007494C
 * @note Size: 0xC
 *
 * Sets the target's `table` byte. Called by the script native
 * OpSetTargetTable.
 */
void SetTargetTable(Actor *actor, s32 value) {
        TargetExtraData *extraData = actor->extraData;
    extraData->table = value;
}

/**
 * @note Address: 0x80074920
 * @note Size: 0x2C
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
 *
 * Empties the target zone sets: the ring sets (g_targetRings) and the box
 * sets (g_targetBoxes) defined in game/Target.c. On the GameCube the box
 * clear runs 4 bytes past g_targetBoxes into g_targetRings, which was
 * just cleared anyway.
 */
void ResetTargetZoneSets(void) {
    memset(g_targetRings.sets, 0, sizeof(g_targetRings.sets));
    memset(g_targetBoxes, 0, KERO_PAST_END(0x28, sizeof(g_targetBoxes)));
}

Actor *g_currentActor;
void *g_currentActorExtra;

/**
 * @note Address: 0x80074860
 * @note Size: 0x1C
 *
 * Makes `actor` the current bonus bubble, the one a Target raises for the
 * frog it catches, and hides it until then.
 */
void SetCurrentBonusBubble(Actor *actor) {

    g_currentActor = actor;
    g_currentActorExtra = actor->extraData;
    actor->flags |= ACTOR_FLAG_HIDDEN;
}

/**
 * @note Address: 0x80074838
 * @note Size: 0x28
 *
 * Sets the points of the current bonus bubble (SetCurrentBonusBubble).
 */
void SetCurrentBonusBubblePoints(s32 value) {

    SetBonusBubblePoints(g_currentActor, value);
}

/**
 * @note Address: 0x800747FC
 * @note Size: 0x3C
 *
 * Sets the current bonus bubble's points (SetCurrentBonusBubble) and marks
 * `dest`, the Target holding it, as armed (TargetExtraData.flags bit 1).
 */
void ArmCurrentBonusBubble(Actor *dest, s32 value) {
    TargetExtraData *extra = dest->extraData;

    SetBonusBubblePoints(g_currentActor, value);
    extra->flags |= TARGET_FLAG_ARMED;
}

TargetRingSets g_targetRings;
TargetBoxes g_targetBoxes[1];

/* Whether `player` is inside the `sizeX` by `sizeZ` box centred on `actor`
 * (the box's near z edge is taken from the x position). */
static inline s32 IsInTargetBox(Actor *actor, Actor *player, f32 sizeX, f32 sizeZ) {
    f32 hx = sizeX / 2.0f;
    f32 hz = sizeZ / 2.0f;
    f32 maxX = actor->pos.x + hx;
    f32 maxZ = actor->pos.z + hz;
    f32 minX = actor->pos.x - hx;
    f32 minZ = actor->pos.x - hz;
    s32 inside;

    if (player->pos.x <= maxX && player->pos.z <= maxZ && player->pos.x > minX && player->pos.z > minZ) {
        inside = 1;
    } else {
        inside = 0;
    }
    return inside;
}

/**
 * @note Address: 0x80074548
 * @note Size: 0x2B4
 *
 * TARGET_STATE_WAITING of a Target: with the level's player on the ground
 * (MOVEMENT_POSE_RESTING), not locked out and not MODEL_REWOUND, finds the innermost ring or box of
 * the actor's zone set (`table`: a ring set when it is not negative, a box
 * set when it is) that holds the player. If one does, the actor's event is
 * started twice (TARGET_EVENT_CATCH_OR_RELEASE and TARGET_EVENT_BOX_FIRST +
 * the ring number), the carried actor is moved to the
 * actor, the player goes to MOVEMENT_POSE_CARRIED and the actor goes to TARGET_STATE_PULL_IN.
 *
 * The box test is an inline that halves the box's sizes itself.
 */
s32 TickTargetIdle(Scene *scene, Actor *actor, TargetExtraData *extra) {
    s32 found;
    s32 i;
    Actor *player = g_levelData->player;

    if (player != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        if (((ModelExtraData *) player->extraData)->flags & MODEL_REWOUND) {
            return 0;
        }
        if (((ModelExtraData *) player->extraData)->pose == MOVEMENT_POSE_RESTING) {
            found = -1;
            if (extra->table >= 0) {
                for (i = 0; i < g_targetRings.sets[extra->table].count; i++) {
                    if (!(SquareDistXZ(&actor->pos, &player->pos) < g_targetRings.sets[extra->table].radiusSq[i])) {
                        break;
                    }
                    found = i;
                }
            } else {
                for (i = 0; i < g_targetBoxes[extra->table].count; i++) {
                    if (!IsInTargetBox(actor, player, g_targetBoxes[extra->table].halfX[i], g_targetBoxes[extra->table].halfZ[i])) {
                        break;
                    }
                    found = i;
                }
            }
            if (found >= 0) {
                Vec point;
                f32 lift;

                if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_TO_OFFSET(actor), TARGET_EVENT_CATCH_OR_RELEASE);
                    StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_TO_OFFSET(actor), found + TARGET_EVENT_BOX_FIRST);
                }
                lift = g_currentActor->extentMax.y * g_currentActor->scale.y;
                point = actor->pos;
                point.y -= lift;
                ResetBonusBubble(g_currentActor);
                g_currentActor->pos = point;
                g_currentActor->flags |= ACTOR_FLAG_HIDDEN;
                ((BonusBubbleExtraData *) g_currentActorExtra)->base = point;
                SetMovementPose(player, MOVEMENT_POSE_CARRIED);
                extra->caught = player;
                extra->zoneIndex = found;
                extra->timer = 0.0f;
                extra->state = TARGET_STATE_PULL_IN;
                PlaySfxAtPositionB(SFX_TARGET_CATCH, &actor->pos, 50.0f);
                return 1;
            }
        }
    }
    return 0;
}

/* TickTarget, TARGET_STATE_PULL_IN. */
static inline void TickTargetPullIn(Scene *scene, Actor *actor, TargetExtraData *extra) {
    f32 ease;
    f32 height;
    f32 lift;
    Vec point;

    if (!(extra->flags & TARGET_FLAG_ARMED)) {
        extra->state = TARGET_STATE_LET_GO;
        return;
    }
    extra->timer += scene->frameDt;
    if (extra->timer >= 2.5f) {
        extra->timer = 0.0f;
        extra->state = TARGET_STATE_LET_GO;
        return;
    }
    g_currentActor->flags &= ~ACTOR_FLAG_HIDDEN;
    ease = EvaluateEasingCurve(2, extra->timer, 2.5f);
    height = g_currentActor->extentMax.y;
    lift = height * g_currentActor->scale.y;
    point = actor->pos;
    point.y -= lift;
    point.y = (2.0f * height + 0.3f) * ease + point.y;
    ((BonusBubbleExtraData *) g_currentActorExtra)->base = point;
}

/* TickTarget, TARGET_STATE_LET_GO. */
static inline void TickTargetLetGo(Scene *scene, Actor *actor, TargetExtraData *extra) {
    ModelExtraData *caughtExtra;
    Actor *caught;

    caught = extra->caught;
    caughtExtra = caught->extraData;

    caughtExtra->velocity.z = 0.0f;
    caughtExtra->velocity.y = 0.0f;
    caughtExtra->velocity.x = 0.0f;
    if (extra->flags & TARGET_FLAG_ARMED) {
        HitBonusBubble(g_currentActor, extra->caught, &extra->caught->pos);
    }
    ChooseGroundPose(caught, caughtExtra);
    extra->caught = NULL;
    StartActorEventFiber(actor, TARGET_EVENT_CATCH_OR_RELEASE, &extra->event);
    extra->timer = 0.0f;
    extra->state = TARGET_STATE_WAIT_EVENT;
}

/* TickTarget, TARGET_STATE_WAIT_EVENT. */
static inline void TickTargetWaitEvent(Scene *scene, Actor *actor, TargetExtraData *extra) {
    if (extra->event != NULL) {
        if (extra->event->waitFlags & KERO_WAIT_ENDED) {
            extra->flags |= TARGET_FLAG_EVENT_OVER;
        }
    } else {
        extra->flags |= TARGET_FLAG_EVENT_OVER;
    }
    if ((extra->flags & TARGET_FLAG_EVENT_OVER) && g_levelData->player == NULL) {
        extra->flags &= 0xFC;
        extra->state = TARGET_STATE_WAITING;
    }
}

/* TickTarget, TARGET_STATE_RESET. */
static inline void TickTargetReset(Scene *scene, Actor *actor, TargetExtraData *extra) {
    extra->timer = 0.0f;
    ResetBonusBubble(g_currentActor);
    g_currentActor->flags |= ACTOR_FLAG_HIDDEN;
    extra->state = TARGET_STATE_WAITING;
}

/**
 * @note Address: 0x800742EC
 * @note Size: 0x25C
 *
 * Per-frame update of a Target (ACTOR_CODE_TARGET), one helper per state.
 * TARGET_STATE_WAITING waits for a frog to land in it (TickTargetIdle),
 * PULL_IN pulls the carried actor in while a timer runs, LET_GO lets the
 * player go and starts the actor's event, WAIT_EVENT waits for that event and
 * for the player to be gone and RESET puts the carried actor back.
 */
void TickTarget(Scene *scene, Actor *actor) {
    TargetExtraData *extra = actor->extraData;

    switch (extra->state) {
    case TARGET_STATE_WAITING:
        TickTargetIdle(scene, actor, extra);
        break;
    case TARGET_STATE_PULL_IN:
        TickTargetPullIn(scene, actor, extra);
        break;
    case TARGET_STATE_LET_GO:
        TickTargetLetGo(scene, actor, extra);
        break;
    case TARGET_STATE_WAIT_EVENT:
        TickTargetWaitEvent(scene, actor, extra);
        break;
    case TARGET_STATE_RESET:
        TickTargetReset(scene, actor, extra);
        break;
    }
}
