#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ClodExtraData.h"
#include "game/PsVec.h"
#include "game/ShapeSkinning.h"
#include "game/Scene.h"
#include "game/ActorMovement.h"
#include "game/fabsf.h"
#include "game/Clod.h"
#include "game/KeroVM.h"
#include "game/AlignedMtx44.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/ActorTreeOps.h"
#include "game/GimmickNatives.h"
#include "game/Mtx44.h"
#include "game/UnitAxes.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Vec3Math.h"
#include "game/EasingAndBasis.h"
#include "game/ModelExtraData.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

/**
 * @note Address: 0x8006312C
 * @note Size: 0x204
 * @note Match: 100%
 *
 * Makes a coded actor for `source` with extra data code 0x21: it keeps
 * the three vectors `from`, `to` and `toEnd`, a timer setup, and the
 * unit direction from `from` to `toEnd` crossed with Y (its
 * basis is built from that), and lays `source`'s own basis out the same
 * way: rot[0] that direction, rot[1] up, rot[2] their normalized cross
 * product. Returns the new actor.
 */
Actor *InitClod(Actor *source, Vec *from, Vec *to, Vec *toEnd) {
    Actor *actor = AllocActor(ACTOR_TYPE_SHAPE, source, -1);
    ClodExtraData *extra;
    Vec dir;
    Vec delta;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_CLOD);
    extra = actor->extraData;
    extra->trigger = source;
    extra->home = *to;
    extra->endB = *from;
    extra->endA = *toEnd;
    extra->flags = 0;
    extra->stateTimer = 0.0f;
    extra->state = CLOD_STATE_RESET;
    SubVec(&delta, &extra->endA, &extra->endB);
    CrossVec(&delta, &g_unitAxes[1], &dir);
    NormalizeVec3(&dir);
    BuildBasisFromDirection(&dir, extra->basis.m);
    extra->basis.m[3][0] = extra->home.x;
    extra->basis.m[3][1] = extra->home.y;
    extra->basis.m[3][2] = extra->home.z;
    source->rot[0] = dir;
    source->rot[1] = g_unitAxes[1];
    CrossVec(&source->rot[1], &source->rot[0], &source->rot[2]);
    NormalizeVec3(&source->rot[2]);
    extra->unusedA0 = 0;
    extra->linkedActor = 0;
    extra->unusedA8 = 0;
    return actor;
}

/**
 * @note Address: 0x80063120
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores `value` in the Clod's `linkedActor`, which nothing reads.
 */
void SetClodLinkedActor(Actor *actor, s32 value, f32 unused) {
    ClodExtraData *extra = actor->extraData;
    extra->linkedActor = value;
}

/**
 * @note Address: 0x80063114
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores a byte into the actor's own extra-data buffer at +0x25.
 * Called by OpSetClodField25, reached only through g_keroNatives.
 */
void SetClodField25(Actor *actor, s32 value) {
    ClodExtraData *extra = actor->extraData;
    extra->unused25 = value;
}

/* Whether `frog` stands within 1 of `end` on the ground. */
static inline s32 IsFrogAtEnd(Actor *frog, Vec *end) {
    /* Artificial: volatile reads of the two positions, kept for register allocation. */
    f32 dx = *(volatile f32 *) &frog->pos.x;
    f32 ex = *(volatile f32 *) &end->x;
    f32 dz = *(volatile f32 *) &frog->pos.z;
    f32 ez = *(volatile f32 *) &end->z;

    dx -= ex;
    dz -= ez;
    dx *= dx;
    dx += dz * dz;
    return dx < 1.0f;
}

/**
 * @note Address: 0x80062E58
 * @note Size: 0x2BC
 * @note Match: 100%
 *
 * State 0 of a Clod: waits for the level player to come to rest within a unit (on the ground plane) of either end
 * of the trigger while the player stands (state 6, not hurt). Within one unit
 * of an end, the trigger takes the player: the trigger orientation is copied
 * without its translation and applied to the trigger children, the player is
 * made the carried actor and the state moves to 1. Returns after placing the
 * first child (type 5) over the end that was taken.
 */
s32 TickClodWaitForFrog(Scene *scene, Actor *actor, ClodExtraData *extra) {
    Actor *player = g_levelData->player;
    s32 taken = 0;

    if (player != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        if (((ModelExtraData *) player->extraData)->pose == MOVEMENT_POSE_RESTING && !(((ModelExtraData *) player->extraData)->flags & MODEL_REWOUND)) {
            if (IsFrogAtEnd(player, &extra->endB)) {
                taken = 1;
                StartActorEvent(extra->trigger, CLOD_EVENT_TAKEN_AT_END_B);
            } else if (IsFrogAtEnd(player, &extra->endA)) {
                taken = 1;
                extra->flags |= CLOD_FLAG_SECOND_END;
                StartActorEvent(extra->trigger, CLOD_EVENT_TAKEN_AT_END_A);
            }
            if (taken != 0) {
                AlignedMtx44 basis;
                Actor *child;

                basis = extra->basis;
                basis.m[3][0] = 0.0f;
                basis.m[3][1] = 0.0f;
                basis.m[3][2] = 0.0f;
                RotateVectors(basis.m, &extra->trigger->rot[0], g_unitAxes, 3);
                extra->trigger->flags &= ~ACTOR_FLAG_HIDDEN;
                extra->trigger->flags |= ACTOR_FLAG_ROTATED;
                SetMovementPose(player, MOVEMENT_POSE_CARRIED);
                extra->carried = player;
                extra->stateTimer = 0.0f;
                extra->state = CLOD_STATE_CRUSH;
                child = FindNthChildOfType(extra->trigger, 5, 0);
                if (child != NULL) {
                    switch (extra->flags & CLOD_FLAG_SECOND_END) {
                    case 1:
                        child->pos = extra->endA;
                        break;
                    case 0:
                        child->pos = extra->endB;
                        break;
                    }
                    child->pos.y += 0.5f;
                }
                return 1;
            }
        }
    }
    return 0;
}

/**
 * @note Address: 0x80062AE0
 * @note Size: 0x378
 * @note Match: 100%
 *
 * State 1 of a Clod: the frog is held while the Clod model (the trigger) jumps and crushes it. Runs the
 * trigger animation (its extra data counts frames at +0xB8) and starts the
 * trigger events and sounds as the animation reaches fixed frames; places the
 * trigger by the animation position. Flags in `extra->flags` remember which
 * of them have run. Once the animation sets 0x80000000 the state goes to 2.
 */
s32 TickClodCrush(Scene *scene, Actor *actor, ClodExtraData *extra) {
    ModelExtraData *anim;
    Actor *carried;
    Vec spot;

    carried = extra->carried;
    anim = extra->trigger->extraData;

    extra->stateTimer += scene->frameDt;
    anim->flags |= MODEL_SKIP_CULL;
    if (anim->flags & MODEL_ANIM_DONE) {
        extra->stateTimer = 0.0f;
        extra->state = CLOD_STATE_EVENT_A;
        return 1;
    }
    if (extra->flags & CLOD_FLAG_EXITING) {
        if (anim->animTime >= 0x421 && !(extra->flags & CLOD_FLAG_EVENT_6_RAN)) {
            extra->flags |= CLOD_FLAG_EVENT_6_RAN;
            StartActorEvent(extra->trigger, CLOD_EVENT_EXIT_RELEASE);
            PlaySfxAtPositionB(SFX_HOLD_RELEASE, &extra->trigger->pos, 60.0f);
            SetMovementPose(carried, MOVEMENT_POSE_CARRIED);
            SwitchAnimChannel(carried, 0x15);
            carried->pos.y -= 0.1f;
        }
        if (anim->animTime >= 0x44C) {
            if (!(extra->flags & CLOD_FLAG_EVENT_7_8_RAN)) {
                switch (extra->flags & CLOD_FLAG_SECOND_END) {
                case 1:
                    StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, (s32) extra->trigger, CLOD_EVENT_EXIT_AT_END_A);
                    break;
                case 0:
                    StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, (s32) extra->trigger, CLOD_EVENT_EXIT_AT_END_B);
                    break;
                }
                extra->flags |= CLOD_FLAG_EVENT_7_8_RAN;
            }
        }
        if (anim->animTime >= 0x514 && !(extra->flags & CLOD_FLAG_EVENT_9_RAN)) {
            StartActorEvent(extra->trigger, CLOD_EVENT_EXIT_LAUNCH);
            extra->flags |= CLOD_FLAG_EVENT_9_RAN;
            PlaySfxAtPositionB(SFX_LAVATRON_TELEPORTER_LAUNCH, &extra->trigger->pos, 60.0f);
        }
        if (anim->animTime >= 0xB61) {
            if (!(extra->flags & CLOD_FLAG_LAND_SOUND_PLAYED)) {
                extra->flags |= CLOD_FLAG_LAND_SOUND_PLAYED;
                PlaySfxAtPositionB(SFX_MENU_NOT_ALLOWED, &extra->trigger->pos, 60.0f);
            }
        }
        AdvanceAnimTimerAndEvaluate(extra->trigger, scene->frameDt);
        spot.x = anim->rootPos.x;
        spot.y = anim->rootPos.z - 0.25f;
        spot.z = anim->rootPos.y;
        TransformPoint(&spot, &spot, extra->basis.m);
        extra->trigger->pos = spot;
    }
    if (!(extra->flags & CLOD_FLAG_EVENT_3_RAN)) {
        StartActorEvent(extra->trigger, CLOD_EVENT_CRUSH_BEGIN);
        extra->flags |= CLOD_FLAG_EVENT_3_RAN;
    } else if (extra->stateTimer >= 1.057f && !(extra->flags & CLOD_FLAG_EVENT_4_RAN)) {
        StartActorEvent(extra->trigger, CLOD_EVENT_CRUSH_1S);
        extra->flags |= CLOD_FLAG_EVENT_4_RAN;
    } else if (extra->stateTimer >= 2.057f && !(extra->flags & CLOD_FLAG_EVENT_5_RAN)) {
        StartActorEvent(extra->trigger, CLOD_EVENT_CRUSH_2S);
        extra->flags |= CLOD_FLAG_EVENT_5_RAN;
        SwitchAnimChannel(extra->trigger, extra->flags & CLOD_FLAG_SECOND_END);
        anim->flags |= MODEL_ANIM_HOLD | MODEL_PIN_ROOT;
        extra->flags |= CLOD_FLAG_EXITING;
    }
    return 0;
}

/**
 * @note Address: 0x800628AC
 * @note Size: 0x234
 * @note Match: 100%
 *
 * The tick of a Clod (actor code 0x21, Bottle Cap #40; fire3 places 2), dispatched on extraData+0x24: 0 and 1
 * run TickClodWaitForFrog and TickClodCrush. 2 runs the trigger's event 0xA (when it
 * has events) and moves to 3. 3 runs its event 0xB, switches the carried
 * actor to animation 0x15 and clears and sets flags in its state, then moves
 * to 4. 4 waits for the carried actor to finish (flag 0x80000000), then hands
 * it back (state -1) and moves to 6. 5 restarts at 0. 6 waits for the trigger
 * (or for its `event` to reach a condition), runs event 0xC, lets the
 * carried actor go (AbandonGroundMovement) and moves to 7.
 */
void TickClod(Scene *scene, Actor *actor) {
    ClodExtraData *extra = actor->extraData;
    Actor *carried;
    ModelExtraData *carriedExtra;
    Actor *trigger;
    f32 speedAbs;
    f32 speed;

    switch (extra->state) {
    case CLOD_STATE_WAIT_FOR_FROG:
        TickClodWaitForFrog(scene, actor, extra);
        break;
    case CLOD_STATE_CRUSH:
        TickClodCrush(scene, actor, extra);
        break;
    case CLOD_STATE_EVENT_A:
        trigger = extra->trigger;
        StartActorEventFiber(trigger, CLOD_EVENT_CRUSH_DONE, &extra->event);
        extra->state = CLOD_STATE_EVENT_B;
        break;
    case CLOD_STATE_EVENT_B:
        trigger = extra->trigger;
        carried = extra->carried;
        carriedExtra = carried->extraData;
        StartActorEventFiber(trigger, CLOD_EVENT_CARRY, &extra->event);
        SwitchAnimChannel(carried, 0x15);
        carriedExtra->flags &= ~MODEL_PIN_ROOT;
        carriedExtra->flags |= MODEL_ANIM_HOLD;
        extra->state = CLOD_STATE_CARRIED_ANIM;
        break;
    case CLOD_STATE_CARRIED_ANIM:
        carried = extra->carried;
        carriedExtra = carried->extraData;
        if (carriedExtra->flags & MODEL_ANIM_DONE) {
            carriedExtra->flags &= MODEL_ANIM_HOLD;
            GrabFrog(carried, 0, -1);
            extra->state = CLOD_STATE_LET_GO_WAIT;
        } else {
            AdvanceAnimTimerAndEvaluate(carried, scene->frameDt);
            speedAbs = fabsf(speed = carriedExtra->rootDelta.z);
            if (speedAbs > 1e-07f) {
                ScaleAddVec(&carried->pos, &carried->rot[1], speed, &carried->pos);
            }
        }
        break;
    case CLOD_STATE_LET_GO_WAIT:
        trigger = extra->trigger;
        if (!(trigger->flags & ACTOR_FLAG_HAS_EVENT) || (((Actor *) extra->event)->shapeIndex & 0x80)) {
            StartActorEventFiber(trigger, CLOD_EVENT_LET_GO, &extra->event);
            actor->flags |= ACTOR_FLAG_SOLID;
            AbandonGroundMovement(extra->carried, extra->carried->extraData);
            extra->carried = NULL;
            extra->flags |= CLOD_FLAG_LET_GO;
            extra->state = CLOD_STATE_DONE;
        }
        break;
    case CLOD_STATE_RESET:
        extra->stateTimer = 0.0f;
        extra->state = CLOD_STATE_WAIT_FOR_FROG;
        break;
    case CLOD_STATE_DONE:
        break;
    }
}
