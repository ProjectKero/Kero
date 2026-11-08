#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>
#include "game/GrassBurstExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/Mtx44.h"
#include "game/ActorPool.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/Snake.h"
#include "game/GameState.h"
#include "game/ModelExtraData.h"
#include "game/Actor.h"
#include "game/ShapeSkinning.h"
#include "game/KeroNatives.h"
#include "game/SoundPlayback.h"
#include "game/StickWiggle.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/FrogMovement.h"
#include "game/CourseMeshCollision.h"
#include "game/DolphinRuntimeState.h"
#include "game/KeroVM.h"
#include "game/SaveSlotState.h"
#include "game/ActorCode.h"
#include "game/SnakeState.h"
#include "game/MotionSweep.h"
#include "game/ActorTreeOps.h"
#include "game/FastSqrt.h"
#include "game/DispatchActorHit.h"
#include "game/SfxIds.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>

/* One quad of a QuadBatchExtraData (0x74 bytes): three corners and the
 * normal of its front face, plus the normal of the back face. */
typedef struct QuadBatchBlock {
    u8 pad00[0xC];
    Vec corner[3];   /* 0x0C */
    Vec frontNormal; /* 0x30 */
    Vec backNormal;  /* 0x3C */
    u8 pad48[0x74 - 0x48];
} QuadBatchBlock;

/* 64 quads and the tint they are drawn with. */
typedef struct QuadBatch {
    QuadBatchBlock quads[64]; /* 0x00 */
    u32 tint;                 /* 0x1D00 */
} QuadBatch;

/* Actor.extraData of the node DrawQuadBatchNode draws. */
typedef struct QuadBatchExtraData {
    u8 pad00[0x1C];
    QuadBatch batch;          /* 0x1C */
} QuadBatchExtraData;

static void SpawnGrassBurst(Actor *target, s32 value);

/* The level's player. */
static inline Actor *GetLevelPlayer(void) {
    return g_levelData->player;
}

/**
 * @note Address: 0x8004C2B4
 * @note Size: 0x140
 *
 * Calls InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_SNAKE), then
 * initializes actor's own +0x74 substruct: clears +0x1C, caches
 * target/eventIndex/aimX/aimZ into +0x24/+0x2C/+0x34/+0x38, sets fixed +0x3C/+0x40
 * constants (3.0f/-1.0f), copies 3 f32 fields from target (+0x38/+0x3C/+0x40 ->
 * +0x44/+0x48/+0x4C), and sets +0x50 to `10.0f*MTRandomFloat+2.0f`. ORs flag
 * bits into both target's and actor's own +0x10 flags words, then selects a
 * fixed ARGB color constant for +0x30 based on target's own +0x74 substruct's
 * own +0x78 u16 field (11/12/15, else a default). Returns actor.
 */
void *InitSnake(void *target, void *actor, s32 eventIndex, f32 aimX, f32 aimZ) {
    SnakeExtraData *sub;
    ModelExtraData *outer;
    u16 kind;

    outer = ((Actor *) target)->extraData;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_SNAKE);
    sub = ((Actor *) actor)->extraData;
    sub->state.state = SNAKE_PHASE_DORMANT;
    sub->state.target = target;
    sub->state.eventIndex = eventIndex;
    sub->state.launchAimX = aimX;
    sub->state.launchAimZ = aimZ;
    sub->state.launchSpeed = 3.0f;
    sub->state.launchLift = -1.0f;
    sub->state.home.x = ((Actor *) target)->pos.x;
    sub->state.home.y = ((Actor *) target)->pos.y;
    sub->state.home.z = ((Actor *) target)->pos.z;
    sub->state.timer = 10.0f * MTRandomFloat() + 2.0f;
    ((Actor *) target)->flags |= ACTOR_FLAG_HIDDEN;
    ((Actor *) actor)->flags |= ACTOR_FLAG_SOLID;
    kind = outer->modelKind;
    switch (kind) {
    case 11:
        sub->state.burstValue = 0x821432FF;
        break;
    case 12:
        sub->state.burstValue = 0xC3C6C8FF;
        break;
    case 15:
        sub->state.burstValue = 0x464646FF;
        break;
    default:
        sub->state.burstValue = 0x148232FF;
        break;
    }
    return actor;
}

/**
 * @note Address: 0x8004C2A0
 * @note Size: 0x14
 *
 * Increments the actor's extra-data +0x1D pause counter. Pairs with ResumeSnake;
 * reached through g_keroNatives.
 */
void PauseSnake(Actor *actor) {
    SnakeExtraData *extraData = actor->extraData;
    extraData->state.pauseCount += 1;
}

/**
 * @note Address: 0x8004C28C
 * @note Size: 0x14
 *
 * Decrements the actor's extra-data +0x1D pause counter. Pairs with PauseSnake;
 * reached through g_keroNatives.
 */
void ResumeSnake(Actor *actor) {
    SnakeExtraData *extraData = actor->extraData;
    extraData->state.pauseCount -= 1;
}

/**
 * @note Address: 0x8004C27C
 * @note Size: 0x10
 *
 * Sets the Snake's launch speed and lift. Called by OpSetSnakeLaunch,
 * which converts the lift from degrees to radians.
 */
void SetSnakeLaunch(Actor *actor, f32 launchSpeed, f32 launchLift) {
    SnakeExtraData *extraData = actor->extraData;
    extraData->state.launchSpeed = launchSpeed;
    extraData->state.launchLift = launchLift;
}

/**
 * @note Address: 0x8004BEE4
 * @note Size: 0x398
 *
 * The Snake (SNAKE_PHASE_POP_UP) pops up out of the terrain, throwing up a grass
 * burst (ACTOR_CODE_GRASS_BURST):
 * the target actor starts its second animation (held at its end) and loses
 * its 0x40 flag, a sound plays, and a burst actor is made on the target's
 * extents, position and scale. Its 64 pieces start half a unit from the
 * burst's centre in random directions with random sizes and speeds (the first
 * three turning angles drawn at random, the fourth a small spin) and a three
 * second timer. Then the target is moved two units to the player's side of
 * it, turned to face the player (flat), and the pad's event is started.
 */
void StartSnakePopUp(Scene *scene, Actor *actor, SnakeState *state) {
    Actor *player;
    ModelExtraData *targetExtra;
    Actor *target;
    f32 dx;
    f32 dz;

    target = state->target;
    player = GetLevelPlayer();
    targetExtra = target->extraData;
    SwitchAnimChannel(target, SNAKE_ANIM_ENTER);
    targetExtra->flags |= MODEL_ANIM_HOLD;
    target->flags &= ~ACTOR_FLAG_HIDDEN;
    PlaySfxAtPositionB(SFX_PIECE_BURST, &target->pos, 20.0f);
    state->state = SNAKE_PHASE_EMERGE_ANIM;
    SpawnGrassBurst(target, state->burstValue);
    dx = player->pos.x - target->pos.x;
    dz = player->pos.z - target->pos.z;
    if (0.0f == dx && 0.0f == dz) {
        target->pos.x = player->pos.x - 2.0f;
        target->pos.z = player->pos.z;
    } else {
        f32 inv = FastInvSqrt(dx * dx + dz * dz);

        dx *= inv;
        dz *= inv;
        target->pos.x = player->pos.x - 2.0f * dx;
        target->pos.z = player->pos.z - 2.0f * dz;
    }
    target->rot[0].x = dz;
    target->rot[0].y = 0.0f;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = 0.0f;
    target->rot[2].z = dz;
    StartKeroFiberAt(g_scene->vm, state->eventIndex, (s32) actor, SNAKE_EVENT_POP_UP);
}

/* Turns `turned` flat to face away from the camera of `scene`'s view. */
static inline void FaceAwayFromCamera(Scene *scene, Actor *turned) {
    f32 fz = -scene->activeView->camera.forward.z;
    f32 fx = -scene->activeView->camera.forward.x;
    f32 fLenSq = fz * fz + fx * fx;

    if (!(fLenSq < 0.0001f)) {
        f32 inv = FastInvSqrt(fLenSq);

        fz *= inv;
        fx *= inv;
        turned->rot[0].x = fz;
        turned->rot[0].y = 0.0f;
        turned->rot[0].z = -fx;
        turned->rot[1].x = 0.0f;
        turned->rot[1].y = 1.0f;
        turned->rot[1].z = 0.0f;
        turned->rot[2].x = fx;
        turned->rot[2].y = 0.0f;
        turned->rot[2].z = fz;
    }
}

/**
 * @note Address: 0x8004B898
 * @note Size: 0x64C
 *
 * SNAKE_PHASE_AMBIENT_WAIT of ACTOR_CODE_SNAKE, waiting for the level to be
 * clear of its player (otherwise back to SNAKE_PHASE_DORMANT): counts the state's timer down by
 * the frame time and, once it is out, makes the target burst into pieces.
 * Most of the time (a draw under 0.7f) the target is set on the
 * ground, turned to face away from the camera and goes to
 * SNAKE_PHASE_AMBIENT_POP;
 * otherwise it is turned a random way about the spawner's position (a
 * direction drawn until it is long enough) and goes to
 * SNAKE_PHASE_AMBIENT_EMERGE with a
 * sound. Either way the target starts its animation and a burst of pieces
 * (SpawnGrassBurst) is made over it.
 */
void TickSnakeAmbientWait(Scene *scene, Actor *actor, SnakeState *state) {
    f32 targetX;
    Actor *target = state->target;
    ModelExtraData *targetExtra = target->extraData;
    f32 dx;
    f32 dz;
    f32 lenSq;
    f32 targetZ;

    if (GetLevelPlayer() != NULL || (g_levelData->flags & LEVEL_FLAG_FORCE_ADVANCE)) {
        state->state = SNAKE_PHASE_DORMANT;
        return;
    }
    state->timer = state->timer - scene->frameDt;
    if (state->timer > 0.0f) {
        return;
    }
    if (MTRandomFloat() < 0.7f) {
        state->state = SNAKE_PHASE_AMBIENT_POP;
        FindNearestNodeAndStoreResult(g_scene->courseMesh, &target->pos, &target->pos.y);
        FaceAwayFromCamera(scene, state->target);
        target->flags &= ~ACTOR_FLAG_HIDDEN;
        targetExtra->flags |= MODEL_ANIM_HOLD;
        SwitchAnimChannel(target, SNAKE_ANIM_AC_LOOP);
        SpawnGrassBurst(target, state->burstValue);
        return;
    }
    lenSq = 0.0f;
    targetX = target->pos.x;
    targetZ = target->pos.z;
    while (lenSq < 0.01f) {
        dx = (2.0f * MTRandomFloat() + actor->pos.x) - 1.0f;
        dz = (2.0f * MTRandomFloat() + actor->pos.z) - 1.0f - targetZ;
        dx -= targetX;
        lenSq = dx * dx + dz * dz;
    }
    {
        f32 inv = FastInvSqrt(lenSq);

        dz *= inv;
        dx *= inv;
    }
    target->rot[0].x = dz;
    target->rot[0].y = 0.0f;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = 0.0f;
    target->rot[2].z = dz;
    target->flags &= ~ACTOR_FLAG_HIDDEN;
    targetExtra->flags |= MODEL_ANIM_HOLD;
    SwitchAnimChannel(target, SNAKE_ANIM_ENTER);
    FindNearestNodeAndStoreResult(g_scene->courseMesh, &target->pos, &target->pos.y);
    state->state = SNAKE_PHASE_AMBIENT_EMERGE;
    SpawnGrassBurst(target, state->burstValue);
    PlaySfxAtPositionB(SFX_PIECE_BURST, &target->pos, 20.0f);
}

/* Puts the snake's target back on the ground at its home, hidden, and
 * returns the snake to SNAKE_PHASE_DORMANT. */
static inline void HideTargetAtHome(Actor *rec, SnakeState *st) {
    rec->pos.x = st->home.x;
    rec->pos.y = st->home.y;
    rec->pos.z = st->home.z;
    FindNearestNodeAndStoreResult(g_scene->courseMesh, &rec->pos, &rec->pos.y);
    rec->flags |= ACTOR_FLAG_HIDDEN;
    st->state = SNAKE_PHASE_DORMANT;
}

/* Once the snake's animation reaches tick 0x258, turns the player toward the snake and hands it
 * on to SNAKE_PHASE_GRAB. */
static inline void ReleaseSnakeCaptive(Actor **rec, SnakeState *st, Actor *player, Actor *actor) {
    (*rec) = st->target;

    if (((ModelExtraData *) (*rec)->extraData)->animTime >= 0x258U) {
        f32 dx;
        f32 dz;
        f32 inv;

        dx = player->pos.x - (*rec)->pos.x;
        dz = player->pos.z - (*rec)->pos.z;
        inv = FastInvSqrt(dx * dx + dz * dz);
        dx *= inv;
        dz *= inv;

        player->rot[0].x = dx;
        player->rot[0].y = 0.0f;
        player->rot[0].z = dz;
        player->rot[1].x = 0.0f;
        player->rot[1].y = 1.0f;
        player->rot[1].z = 0.0f;
        player->rot[2].x = -dz;
        player->rot[2].y = 0.0f;
        player->rot[2].z = dx;
        SwitchAnimChannel(player, FROG_ANIM_AWAY);
        PlaySfxAtPositionB(SFX_SNAKE_BITE, &(*rec)->pos, 20.0f);
        st->sfxEmitter = NULL;
        st->escaped = 0U;
        st->state = SNAKE_PHASE_GRAB;
        StartKeroFiberAt(g_scene->vm, st->eventIndex, (s32) actor, SNAKE_EVENT_BITTEN);
    }
}

/* Carries the player on the snake's attach point; at tick 0xFA launches it toward the aim, counts
 * the escape and unlocks the bottle cap at 50. */
static inline void LaunchSnakeCaptive(Actor **rec, SnakeState *st, u16 *idx, Vec *pos, Actor *player) {
    (*rec) = st->target;
    (*idx) = 0;

    GetAttachPointPositions((*rec), 1, idx, pos, 0);
    player->pos = (*pos);
    if (((ModelExtraData *) (*rec)->extraData)->animTime >= 0xFAU) {
        MotionSweep *dst = ((ModelExtraData *) player->extraData)->sweep;
        f32 dx;
        f32 dz;
        f32 inv;

        dz = st->launchAimZ - player->pos.z;
        dx = st->launchAimX - player->pos.x;
        inv = FastInvSqrt(dx * dx + dz * dz);
        dx *= inv;
        dz *= inv;

        dst->anchor.x = dx;
        dst->anchor.y = 0.0f;
        dst->anchor.z = dz;
        LaunchFrog(player, 0, st->launchSpeed, st->launchLift);
        st->playerHeld = 0U;
        {
            u16 count = g_currentSaveSlot->snakeEscapes;
            if (count < 0x32U) {
                count++;
                g_currentSaveSlot->snakeEscapes = count;
                if (count >= 0x32U) {
                    UnlockBottleCap(BOTTLE_CAP_SNAKE);
                }
            }
        }
        st->state = SNAKE_PHASE_RETREAT_ANIM;
    }
}

/* SNAKE_PHASE_DORMANT: hidden; ambient wandering starts when there is no player, an ambush when one is near. */
static inline void TickSnakeDormant(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;

    rec = st->target;
    if (GetLevelPlayer() == NULL) {
        rec->pos = actor->pos;
        {
            f32 adjusted;
            if (FindNearestNodeAndStoreResult(g_scene->courseMesh, &rec->pos, &adjusted) != 0) {
                rec->pos.y = adjusted;
            }
        }
        st->state = SNAKE_PHASE_AMBIENT_WAIT;
    } else if (!(g_levelData->flags & (LEVEL_FLAG_SHOT_LOST | LEVEL_FLAG_FORCE_ADVANCE)) && (st->playerNear != 0)) {
        st->state = SNAKE_PHASE_AMBUSH_WAIT;
    }
}

/* SNAKE_PHASE_EMERGE_ANIM: the pop-up animation plays; at its end SNAKE_EVENT_CHASE. */
static inline void TickSnakeEmergeAnim(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    ModelExtraData *obj;

    rec = st->target;
    obj = rec->extraData;

    if (obj->flags & MODEL_ANIM_DONE) {
        SwitchAnimChannel(rec, SNAKE_ANIM_WALK);
        obj->flags &= ~MODEL_ANIM_HOLD;
        st->state = SNAKE_PHASE_CHASE;
        StartKeroFiberAt(g_scene->vm, st->eventIndex, (s32) actor, SNAKE_EVENT_CHASE);
    }
}

/* SNAKE_PHASE_RETREAT_ANIM: the retreat animation plays. */
static inline void TickSnakeRetreatAnim(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    Actor *player = g_levelData->player;
    u16 idx;
    Vec pos;

    rec = st->target;
    idx = 0;

    GetAttachPointPositions(rec, 1, &idx, &pos, 0);
    player->pos = pos;
    if (((ModelExtraData *) rec->extraData)->flags & MODEL_ANIM_DONE) {
        SwitchAnimChannel(rec, SNAKE_ANIM_IN);
        st->state = SNAKE_PHASE_RETREAT_WAIT;
        StartKeroFiberAt(g_scene->vm, st->eventIndex, (s32) actor, SNAKE_EVENT_RETREAT);
    }
}

/* SNAKE_PHASE_AMBIENT_POP and SNAKE_PHASE_AMBIENT_RETREAT: once the animation ends, hides the
 * target and waits 15 to 35 seconds (AMBIENT_WAIT); a player appearing sends it home at once. */
static inline void TickSnakeSinkWhenDone(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    ModelExtraData *obj;

    rec = st->target;
    obj = rec->extraData;

    if ((GetLevelPlayer() != NULL) || (g_levelData->flags & LEVEL_FLAG_FORCE_ADVANCE)) {
        HideTargetAtHome(rec, st);
    } else if (obj->flags & MODEL_ANIM_DONE) {
        rec->flags = (rec->flags | ACTOR_FLAG_HIDDEN);
        st->timer = ((20.0f * MTRandomFloat()) + 15.0f);
        st->state = SNAKE_PHASE_AMBIENT_WAIT;
    }
}

/* SNAKE_PHASE_AMBIENT_WALK: walks for three animation cycles. */
static inline void TickSnakeAmbientWalk(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    s32 *flags;
    f32 dt;

    rec = st->target;
    flags = rec->extraData;
    dt = scene->frameDt;

    if ((GetLevelPlayer() != NULL) || (g_levelData->flags & LEVEL_FLAG_FORCE_ADVANCE)) {
        HideTargetAtHome(rec, st);
    } else {
        rec->pos.x = 0.5f * rec->rot[2].x * dt + rec->pos.x;
        rec->pos.z = 0.5f * rec->rot[2].z * dt + rec->pos.z;
        FindNearestNodeAndStoreResult(g_scene->courseMesh, &rec->pos, &rec->pos.y);
        if (*flags & MODEL_ANIM_DONE) {
            u8 count;
            *flags &= ~MODEL_ANIM_DONE;
            count = (st->counter = st->counter + 1);
            if (count < 3U) {
                SwitchAnimChannel(rec, SNAKE_ANIM_WALK);
            } else {
                SwitchAnimChannel(rec, SNAKE_ANIM_IN);
                st->state = SNAKE_PHASE_AMBIENT_RETREAT;
            }
        }
    }
}

/* SNAKE_PHASE_AMBUSH_WAIT: waits for the player to rest, then holds it. */
static inline void TickSnakeAmbushWait(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    Actor *player = g_levelData->player;

    rec = st->target;

    if ((player == NULL) || (g_levelData->flags & (LEVEL_FLAG_SHOT_LOST | LEVEL_FLAG_FORCE_ADVANCE))) {
        st->state = SNAKE_PHASE_DORMANT;
    } else {
        ModelExtraData *anim = player->extraData;
        if (anim->pose == MOVEMENT_POSE_RESTING) {
            anim->pose = MOVEMENT_POSE_CARRIED;
            st->state = SNAKE_PHASE_POP_UP;
            st->playerHeld = 1U;
            rec->pos.x = st->home.x;
            rec->pos.y = st->home.y;
            rec->pos.z = st->home.z;
            FindNearestNodeAndStoreResult(g_scene->courseMesh, &rec->pos, &rec->pos.y);
            StartKeroFiberAt(g_scene->vm, st->eventIndex, (s32) actor, SNAKE_EVENT_POP_UP);
        }
    }
}

/* SNAKE_PHASE_CHASE: moves toward the player until within one unit. */
static inline void TickSnakeChase(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    f32 dt = scene->frameDt;
    Actor *player = GetLevelPlayer();
    f32 dx;
    f32 dz;
    f32 dist;

    rec = st->target;

    rec->pos.x = ((rec->rot[2].x * dt) + rec->pos.x);
    {
        f32 vz = rec->rot[2].z;
        rec->pos.z = ((vz * dt) + rec->pos.z);
        {
            f32 adjusted;
            if (FindNearestNodeAndStoreResult(g_scene->courseMesh, &rec->pos, &adjusted) != 0) {
                rec->pos.y = adjusted;
            }
        }
    }

    dx = player->pos.x - rec->pos.x;
    dz = player->pos.z - rec->pos.z;
    dist = FastSqrt(dx * dx + dz * dz);

    if (dist <= 1.0f) {
        s32 *flags;
        SwitchAnimChannel(rec, SNAKE_ANIM_HOLD);
        flags = rec->extraData;
        *flags |= MODEL_ANIM_HOLD;
        st->state = SNAKE_PHASE_BITE;
        StartKeroFiberAt(g_scene->vm, st->eventIndex, (s32) actor, SNAKE_EVENT_BITE);
    }
}

/* SNAKE_PHASE_RETREAT_WAIT: hides once the player is gone and the animation ends. */
static inline void TickSnakeRetreatWait(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    ModelExtraData *obj;

    rec = st->target;
    obj = rec->extraData;

    if ((GetLevelPlayer() == NULL) && (obj->flags & MODEL_ANIM_DONE)) {
        HideTargetAtHome(rec, st);
    }
}

/* SNAKE_PHASE_AMBIENT_EMERGE: pops up facing a random way. */
static inline void TickSnakeAmbientEmerge(Scene *scene, Actor *actor, SnakeState *st) {
    Actor *rec;
    ModelExtraData *obj;

    rec = st->target;
    obj = rec->extraData;

    if ((GetLevelPlayer() != NULL) || (g_levelData->flags & LEVEL_FLAG_FORCE_ADVANCE)) {
        HideTargetAtHome(rec, st);
    } else if (obj->flags & MODEL_ANIM_DONE) {
        SwitchAnimChannel(rec, SNAKE_ANIM_WALK);
        st->counter = 0U;
        st->state = SNAKE_PHASE_AMBIENT_WALK;
    }
}

/**
 * @note Address: 0x8004ADBC
 * @note Size: 0xADC
 *
 * Tick callback of the snake (ACTOR_CODE_SNAKE): it bites a frog that comes
 * near (SFX_SNAKE_BITE, then SFX_SNAKE_HOLD), holds it at its mouth while the player shakes the
 * C stick (SNAKE_PHASE_HOLD: up to 5 rounds of the input check), then lets it go with
 * a launch toward (launchAimX, launchAimZ) (SNAKE_PHASE_LAUNCH), counting one more
 * escape toward Bottle Cap #21 "Snake".
 *
 * Runs the SnakeState phase machine (`st->state`, a SnakePhase) unless
 * `st->pauseCount` is set. Most states gate on the level's player being
 * present and on `g_levelData->flags`' 0x800/0x820 bits; the ambient phases
 * (AMBIENT_POP through AMBIENT_RETREAT) put the target back at `home`, hidden, as soon as a player
 * appears. CHASE, BITE and LAUNCH measure the XZ distance or direction between
 * the player and the target (or the launch aim) with FastSqrt and
 * FastInvSqrt. HOLD records, for each round, whether the bite
 * animation's time reached 750 (SetStickWiggleStage(round * 2 + reached)).
 * AMBIENT_WAIT and POP_UP are TickSnakeAmbientWait and StartSnakePopUp.
 *
 * Always finishes by advancing the target's animation by the frame's
 * `frameDt` and clearing `st->playerNear`; while `st->playerHeld` is set the
 * player is held in MOVEMENT_POSE_CARRIED.
 */
s32 TickSnake(Scene *scene, Actor *actor) {
    SnakeExtraData *sub = actor->extraData;
    SnakeState *st = &sub->state;
    Actor *rec;

    if (st->pauseCount == 0) {
        switch (st->state) {
        case SNAKE_PHASE_DORMANT:
            TickSnakeDormant(scene, actor, st);
            break;
        case SNAKE_PHASE_AMBUSH_WAIT:
            TickSnakeAmbushWait(scene, actor, st);
            break;
        case SNAKE_PHASE_POP_UP:
            StartSnakePopUp(scene, actor, st);
            break;
        case SNAKE_PHASE_EMERGE_ANIM:
            TickSnakeEmergeAnim(scene, actor, st);
            break;
        case SNAKE_PHASE_CHASE:
            TickSnakeChase(scene, actor, st);
            break;
        case SNAKE_PHASE_BITE: {
            Actor *player = GetLevelPlayer();

            ReleaseSnakeCaptive(&rec, st, player, actor);
            break;
        }
        case SNAKE_PHASE_GRAB: {
            Actor *player = g_levelData->player;
            u16 idx;
            Vec pos;

            rec = st->target;
            idx = 0;

            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            player->pos = pos;
            if (((ModelExtraData *) rec->extraData)->flags & MODEL_ANIM_DONE) {
                st->sfxEmitter = SpawnSfxEmitterActor(SFX_SNAKE_HOLD, rec, 20.0f);
                st->counter = 0U;
                SwitchAnimChannel(rec, SNAKE_ANIM_HOLD_LOOP);
                st->state = SNAKE_PHASE_HOLD;
                StartKeroFiberAt(g_scene->vm, st->eventIndex, (s32) actor, SNAKE_EVENT_HOLD);
            }
            break;
        }
        case SNAKE_PHASE_HOLD: {
            Actor *player = GetLevelPlayer();
            u16 idx;
            Vec pos;
            ModelExtraData *obj;

            rec = st->target;
            idx = 0;

            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            player->pos = pos;
            obj = rec->extraData;
            if (st->escaped == 0) {
                s32 tblIdx = obj->animTime;
                u8 slot = st->counter;
                s32 wordIdx = slot * 2;
                SetStickWiggleStage(g_stickWigglePadSlot, wordIdx + (tblIdx >= 750U));
            }
            if (obj->flags & MODEL_ANIM_DONE) {
                if (st->escaped == 0) {
                    st->escaped = IsStickWiggleGoalReached(g_stickWigglePadSlot);
                }
                st->counter = (st->counter + 1);
                if ((st->escaped != 0) || (st->counter >= 5U)) {
                    if (st->sfxEmitter != NULL) {
                        ReleaseActor(g_scene->actorPool, st->sfxEmitter);
                        st->sfxEmitter = NULL;
                    }
                    SwitchAnimChannel(rec, SNAKE_ANIM_THROW);
                    st->state = SNAKE_PHASE_LAUNCH;
                    StartKeroFiberAt(g_scene->vm, st->eventIndex, (s32) actor, SNAKE_EVENT_LAUNCH);
                } else {
                    SwitchAnimChannel(rec, SNAKE_ANIM_HOLD_LOOP);
                }
            }
            break;
        }
        case SNAKE_PHASE_LAUNCH: {
            Actor *player = g_levelData->player;
            u16 idx;
            Vec pos;

            LaunchSnakeCaptive(&rec, st, &idx, &pos, player);
            break;
        }
        case SNAKE_PHASE_RETREAT_ANIM:
            TickSnakeRetreatAnim(scene, actor, st);
            break;
        case SNAKE_PHASE_RETREAT_WAIT:
            TickSnakeRetreatWait(scene, actor, st);
            break;
        case SNAKE_PHASE_AMBIENT_WAIT:
            TickSnakeAmbientWait(scene, actor, st);
            break;
        case SNAKE_PHASE_AMBIENT_POP:
            TickSnakeSinkWhenDone(scene, actor, st);
            break;
        case SNAKE_PHASE_AMBIENT_EMERGE:
            TickSnakeAmbientEmerge(scene, actor, st);
            break;
        case SNAKE_PHASE_AMBIENT_WALK:
            TickSnakeAmbientWalk(scene, actor, st);
            break;
        case SNAKE_PHASE_AMBIENT_RETREAT:
            TickSnakeSinkWhenDone(scene, actor, st);
            break;
        }
    }

    AdvanceAnimTimerAndEvaluate(st->target, scene->frameDt);
    st->playerNear = 0U;
    if (st->playerHeld != 0) {
        ((ModelExtraData *) GetLevelPlayer()->extraData)->pose = MOVEMENT_POSE_CARRIED;
    }
    return 0;
}

/* Makes a grass burst (ACTOR_CODE_GRASS_BURST) on the Snake `target`'s
 * extents, position and scale, carrying `value`, its 64 blades started in
 * random directions. Used by both branches of TickSnakeAmbientWait. */
static void SpawnGrassBurst(Actor *target, s32 value) {
    Actor *burst = AllocActor(ACTOR_TYPE_SHAPE, target, -1);
    GrassBurst *grass;
    BurstPiece *piece;
    s32 i;

    burst->extentMin = target->extentMin;
    burst->extentMax = target->extentMax;
    burst->pos = target->pos;
    burst->scale = target->scale;
    burst->drawKind = DRAW_KIND_QUAD_BATCH;
    burst->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    burst->flags |= ACTOR_FLAG_DYNAMIC;
    burst->shapeIndex = g_actorTable[296]->shapeIndex;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_GRASS_BURST);
    grass = &((GrassBurstExtraData *) burst->extraData)->burst;
    grass->value = value;
    grass->timer = 3.0f;
    piece = grass->pieces;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        SinCosPoly(&piece->headingSin, &piece->headingCos, 2.0f * PI_F * MTRandomFloat());
        SinCosPoly(&piece->tumbleSin, &piece->tumbleCos, 2.0f * PI_F * MTRandomFloat());
        SinCosPoly(&piece->pitchSin, &piece->pitchCos, 0.5236f * MTRandomFloat() + 1.04f);
        SinCosPoly(&piece->spinSin, &piece->spinCos, 2.0f * (MTRandomFloat() - 0.5f));
        piece->pos.x = 0.5f * piece->headingCos;
        piece->pos.y = 0.0f;
        piece->pos.z = 0.5f * piece->headingSin;
        piece->length = 0.05f * MTRandomFloat() + 0.05f;
        piece->width = 0.01f * MTRandomFloat() + 0.01f;
        piece->speed = 3.0f * MTRandomFloat() + 3.0f;
    }
}

/**
 * @note Address: 0x8004AD78
 * @note Size: 0x44
 *
 * Touch handler of the snake (DispatchActorHit, ACTOR_CODE_SNAKE): when the level's
 * frog is in MOVEMENT_POSE_RESTING, marks the target touched (extra data +0x1F = 1) and
 * returns 1; otherwise returns 0. Reads only the target. The course scripts
 * also call it on other actors through OpHitSnake.
 */
s32 HitSnake(Actor *target, Actor *mover, Vec *moverPos) {
    Actor *level = GetLevelPlayer();

    if (level == NULL) {
        return 0;
    }
    if (((ModelExtraData *) level->extraData)->pose != MOVEMENT_POSE_RESTING) {
        return 0;
    }

    {
        SnakeExtraData *slot = target->extraData;
        slot->state.playerNear = 1;
        return slot->state.playerNear;
    }
}

/**
 * @note Address: 0x8004A870
 * @note Size: 0x48C
 *
 * Per-frame update of a grass burst: 64 blades thrown up from the ground as
 * the Snake pops out of it (the burst takes the Snake's extents, and each
 * blade moves `speed` along its direction): every piece moves, its direction bends toward the ground, its
 * heading turns by a rate that grows with its first heading, its speed bleeds
 * off toward a floor and its tumble turns on. Its shape (five points) is
 * rebuilt from the three turning angles and the piece's position. The burst
 * is released once its timer has run out. Returns 0.
 */
s32 TickGrassBurst(Scene *scene, Actor *actor) {
    GrassBurst *burst = &((GrassBurstExtraData *) actor->extraData)->burst;
    AlignedMtx44 final;
    AlignedMtx44 partial;
    AlignedMtx44 tumbleMtx;
    AlignedMtx44 pitchMtx;
    AlignedMtx44 headingMtx;
    Vec point;
    f32 cosine;
    f32 sine;
    f32 dt;
    BurstPiece *piece = burst->pieces;
    s32 i;

    dt = scene->frameDt;
    {
        Actor *parent = actor->parent;

        actor->extentMin = parent->extentMin;
        actor->extentMax = parent->extentMax;
    }
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        point.x = piece->pitchCos * piece->headingCos;
        point.y = piece->pitchSin;
        point.z = piece->pitchCos * piece->headingSin;
        ScaleVec(&point, &point, piece->speed * dt);
        AddVecInPlace(&piece->pos, &point);
        if (piece->pitchSin > 0.0f) {
            f32 c = piece->pitchCos;
            f32 s = piece->pitchSin;

            SinCosPoly(&sine, &cosine, -5.0f * dt);
            piece->pitchCos = c * cosine - s * sine;
            piece->pitchSin = s * cosine + c * sine;
        } else {
            f32 c = piece->headingCos;
            f32 s = piece->headingSin;

            SinCosPoly(&sine, &cosine, 500.0f * piece->spinSin * dt);
            piece->headingCos = c * cosine - s * sine;
            piece->headingSin = s * cosine + c * sine;
            if (piece->pitchSin > -0.2f) {
                f32 pc = piece->pitchCos;
                f32 ps = piece->pitchSin;

                SinCosPoly(&sine, &cosine, -1.5f * dt);
                piece->pitchCos = pc * cosine - ps * sine;
                piece->pitchSin = ps * cosine + pc * sine;
            }
        }
        if (piece->speed > 0.03f) {
            piece->speed -= 0.7f * dt;
            if (piece->speed < 0.03f) {
                piece->speed = 0.03f;
            }
        }
        {
            f32 a = piece->tumbleCos;
            f32 b = piece->tumbleSin;

            cosine = piece->spinCos;
            sine = piece->spinSin;
            piece->tumbleCos = a * cosine - b * sine;
            piece->tumbleSin = b * cosine + a * sine;
        }
        tumbleMtx.m[0][0] = piece->tumbleCos;
        tumbleMtx.m[0][1] = 0.0f;
        tumbleMtx.m[0][2] = -piece->tumbleSin;
        tumbleMtx.m[0][3] = 0.0f;
        tumbleMtx.m[1][0] = 0.0f;
        tumbleMtx.m[1][1] = 1.0f;
        tumbleMtx.m[1][2] = 0.0f;
        tumbleMtx.m[1][3] = 0.0f;
        tumbleMtx.m[2][0] = piece->tumbleSin;
        tumbleMtx.m[2][1] = 0.0f;
        tumbleMtx.m[2][2] = piece->tumbleCos;
        tumbleMtx.m[2][3] = 0.0f;
        tumbleMtx.m[3][0] = 0.0f;
        tumbleMtx.m[3][1] = 0.0f;
        tumbleMtx.m[3][2] = 0.0f;
        tumbleMtx.m[3][3] = 1.0f;
        pitchMtx.m[0][0] = 1.0f;
        pitchMtx.m[0][1] = 0.0f;
        pitchMtx.m[0][2] = 0.0f;
        pitchMtx.m[0][3] = 0.0f;
        pitchMtx.m[1][0] = 0.0f;
        pitchMtx.m[1][1] = piece->pitchSin;
        pitchMtx.m[1][2] = -piece->pitchCos;
        pitchMtx.m[1][3] = 0.0f;
        pitchMtx.m[2][0] = 0.0f;
        pitchMtx.m[2][1] = piece->pitchCos;
        pitchMtx.m[2][2] = piece->pitchSin;
        pitchMtx.m[2][3] = 0.0f;
        pitchMtx.m[3][0] = 0.0f;
        pitchMtx.m[3][1] = 0.0f;
        pitchMtx.m[3][2] = 0.0f;
        pitchMtx.m[3][3] = 1.0f;
        headingMtx.m[0][0] = -piece->headingCos;
        headingMtx.m[0][1] = 0.0f;
        headingMtx.m[0][2] = piece->headingSin;
        headingMtx.m[0][3] = 0.0f;
        headingMtx.m[1][0] = 0.0f;
        headingMtx.m[1][1] = 1.0f;
        headingMtx.m[1][2] = 0.0f;
        headingMtx.m[1][3] = 0.0f;
        headingMtx.m[2][0] = -piece->headingSin;
        headingMtx.m[2][1] = 0.0f;
        headingMtx.m[2][2] = -piece->headingCos;
        headingMtx.m[2][3] = 0.0f;
        headingMtx.m[3][0] = 0.0f;
        headingMtx.m[3][1] = 0.0f;
        headingMtx.m[3][2] = 0.0f;
        headingMtx.m[3][3] = 1.0f;
        ConcatMtx44(partial.m, tumbleMtx.m, pitchMtx.m);
        ConcatMtx44(final.m, partial.m, headingMtx.m);
        final.m[3][0] = piece->pos.x;
        final.m[3][1] = piece->pos.y;
        final.m[3][2] = piece->pos.z;
        point.x = 0.0f;
        point.y = piece->length;
        point.z = 0.0f;
        TransformPoint(&piece->points[0], &point, final.m);
        point.y *= -2.0f;
        point.x = piece->width;
        TransformPoint(&piece->points[1], &point, final.m);
        point.x = -point.x;
        TransformPoint(&piece->points[2], &point, final.m);
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = -1.0f;
        TransformPoint(&piece->points[3], &point, final.m);
        point.z = -point.z;
        TransformPoint(&piece->points[4], &point, final.m);
    }
    burst->timer = burst->timer - scene->frameDt;
    if (burst->timer < 0.0f) {
        ReleaseActor(g_scene->actorPool, actor);
    }
    return 0;
}

/**
 * @note Address: 0x8004A6A4
 * @note Size: 0x1CC
 *
 * Draw callback of a node whose extra data holds 64 quads (see
 * QuadBatchExtraData): binds the texture of `item`, sets up position and
 * normal vertices, sets the color from the extra data's tint and emits the
 * 64 quads as 6 vertices each: three corners with the front normal, then the
 * same corners in the other winding with the back normal.
 */
void DrawQuadBatchNode(Actor *node, void *item) {
    QuadBatchExtraData *extra = node->extraData;
    QuadBatch *batch = &extra->batch;
    QuadBatchBlock *quad;
    s32 i;

    BindTexture(((ShapePrimitive *) item)->textureId);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_DIRECT, GX_NRM_XYZ, GX_F32, 0);
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, batch->tint);
    FlushChannelState();
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 0x180);
    quad = batch->quads;
    for (i = 0; i < 64; i++, quad++) {
        GXPosition3f32(quad->corner[0].x, quad->corner[0].y, quad->corner[0].z);
        GXNormal3f32(quad->frontNormal.x, quad->frontNormal.y, quad->frontNormal.z);
        GXPosition3f32(quad->corner[1].x, quad->corner[1].y, quad->corner[1].z);
        GXNormal3f32(quad->frontNormal.x, quad->frontNormal.y, quad->frontNormal.z);
        GXPosition3f32(quad->corner[2].x, quad->corner[2].y, quad->corner[2].z);
        GXNormal3f32(quad->frontNormal.x, quad->frontNormal.y, quad->frontNormal.z);
        GXPosition3f32(quad->corner[0].x, quad->corner[0].y, quad->corner[0].z);
        GXNormal3f32(quad->backNormal.x, quad->backNormal.y, quad->backNormal.z);
        GXPosition3f32(quad->corner[2].x, quad->corner[2].y, quad->corner[2].z);
        GXNormal3f32(quad->backNormal.x, quad->backNormal.y, quad->backNormal.z);
        GXPosition3f32(quad->corner[1].x, quad->corner[1].y, quad->corner[1].z);
        GXNormal3f32(quad->backNormal.x, quad->backNormal.y, quad->backNormal.z);
    }
    GXEnd();
}

/**
 * @note Address: 0x8004A698
 * @note Size: 0xC
 *
 * Returns the snake's target actor, as a script value. Called only from
 * the script native OpGetSnakeTarget.
 */
s32 GetSnakeTarget(Actor *actor) {
    return (s32) ((SnakeExtraData *) actor->extraData)->state.target;
}
