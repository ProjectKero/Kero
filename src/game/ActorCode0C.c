#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GrassBurstExtraData.h"
#include "game/AlignedMtx44.h"
#include "game/MtxRowConcat.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/SinCosPoly.h"
#include "game/ActorCode0C.h"
#include "game/TransformPoints.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/RenderSlotExtraData.h"
#include "game/Actor.h"
#include "game/ShapeSkinning.h"
#include "game/KeroNatives.h"
#include "game/SfxEmitters.h"
#include "game/ConfigState.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ActorMovement.h"

#include "game/OctreeCollision.h"
#include "game/DolphinRuntimeState.h"
#include "game/KeroVM.h"
#include "game/SaveSlotState.h"
#include "game/ActorCode.h"
#include "game/SnakeState.h"
#include "game/MotionSweep.h"
#include "game/ActorTreeOps.h"
#include "game/FastSqrt.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

/* Makes a grass burst (ACTOR_CODE_GRASS_BURST) on the Snake `target`'s
 * extents, position and scale, carrying `value`, its 64 blades started in
 * random directions.
 * Retail has this body in both branches of TickPieceBurstWait. */
static inline void SpawnGrassBurst(Actor *target, s32 value) {
    Actor *burst = AllocActor(3, (u32) target, -1);
    GrassBurstExtraData *burstExtra;
    BurstPiece *piece;
    s32 i;

    burst->extentMin = target->extentMin;
    burst->extentMax = target->extentMax;
    burst->pos = target->pos;
    burst->scale = target->scale;
    burst->drawKind = 12;
    burst->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    burst->flags |= ACTOR_FLAG_DYNAMIC;
    burst->param2 = g_actorTable[296]->param2;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_GRASS_BURST);
    burstExtra = burst->extraData;
    burstExtra->burst.value = value;
    burstExtra->burst.timer = 3.0f;
    piece = burstExtra->burst.pieces;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        SinCosPoly(&piece->headingSin, &piece->headingCos, 6.2831855f * MTRandomFloat());
        SinCosPoly(&piece->tumbleSin, &piece->tumbleCos, 6.2831855f * MTRandomFloat());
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
 * @note Address: 0x8004C2B4
 * @note Size: 0x140
 * @note Match: 100% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(arg1, ACTOR_CODE_SNAKE), then initializes arg1's own +0x74 substruct:
 * clears +0x1C, caches arg0/arg2/farg0/farg1 into +0x24/+0x2C/+0x34/+0x38,
 * sets fixed +0x3C/+0x40 constants (3.0f/-1.0f), copies 3 f32 fields from
 * arg0 (+0x38/+0x3C/+0x40 -> +0x44/+0x48/+0x4C), and sets +0x50 to
 * `10.0f*MTRandomFloat+2.0f`. ORs flag bits into both arg0's and arg1's own
 * +0x10 flags words, then selects a fixed ARGB color constant for +0x30 based
 * on arg0's own +0x74 substruct's own +0x78 u16 field (11/12/15, else a
 * default). Returns arg1. Real struct/field names and function name
 * unconfirmed.
 */
void *InitSnake(void *arg0, void *arg1, s32 arg2, f32 farg0, f32 farg1) {
    SnakeExtraData *sub;
    RenderSlotExtraData *outer;
    u16 kind;

    outer = ((Actor *) arg0)->extraData;
    InitCtxSubtypeAndAllocExtraData(arg1, ACTOR_CODE_SNAKE);
    sub = ((Actor *) arg1)->extraData;
    sub->state.state = 0;
    sub->state.target = arg0;
    sub->state.eventIndex = arg2;
    sub->state.launchAimX = farg0;
    sub->state.launchAimZ = farg1;
    sub->state.launchSpeed = 3.0f;
    sub->state.launchLift = -1.0f;
    sub->state.home.x = ((Actor *) arg0)->pos.x;
    sub->state.home.y = ((Actor *) arg0)->pos.y;
    sub->state.home.z = ((Actor *) arg0)->pos.z;
    sub->state.timer = 10.0f * MTRandomFloat() + 2.0f;
    ((Actor *) arg0)->flags |= 0x40;
    ((Actor *) arg1)->flags |= 4;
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
    return arg1;
}

/**
 * @note Address: 0x8004C2A0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1D_3 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_keroNatives
 * via game/KeroNatives_8002B608.c.
 */
void IncrementActorCounterByte0x1D_3(Actor *actor) {
    SnakeExtraData *extraData = actor->extraData;
    extraData->state.field01 += 1;
}

/**
 * @note Address: 0x8004C28C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's DecrementActorCounterByte0x1D_1
 * at a different address: decrements the actor's own extra-data +0x1D
 * byte counter by 1. Reached only through g_keroNatives via
 * game/KeroNatives_8002B608.c.
 */
void DecrementActorCounterByte0x1D_3(Actor *actor) {
    SnakeExtraData *extraData = actor->extraData;
    extraData->state.field01 -= 1;
}

/**
 * @note Address: 0x8004C27C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Stores two raw floats into the actor's own extra-data buffer at
 * +0x3C/+0x40. Reached only through g_keroNatives via
 * game/ForwardScaledAngleParams1.c, which forwards a raw stack value
 * and a degrees-to-radians-converted stack float as the 2nd/3rd
 * args.
 */
void SetSnakeLaunch(Actor *actor, f32 a, f32 b) {
    SnakeExtraData *extraData = actor->extraData;
    extraData->state.launchSpeed = a;
    extraData->state.launchLift = b;
}

/**
 * @note Address: 0x8004BEE4
 * @note Size: 0x398
 * @note Match: 97.69% (fuzzy)
 *
 * The Snake (sub-state 17) pops up out of the terrain, throwing up a grass
 * burst (ACTOR_CODE_GRASS_BURST):
 * the target actor starts its second animation (held at its end) and loses
 * its 0x40 flag, a sound plays, and a burst actor is made on the target's
 * extents, position and scale. Its 64 pieces start half a unit from the
 * burst's centre in random directions with random sizes and speeds (the first
 * three turning angles drawn at random, the fourth a small spin) and a three
 * second timer. Then the target is moved two units to the player's side of
 * it, turned to face the player (flat), and the pad's event is started.
 */
void SpawnPieceBurst(Scene *scene, Actor *actor, SnakeState *state) {
    Actor *target = state->target;
    Actor *player = g_levelData->player;
    RenderSlotExtraData *targetExtra = target->extraData;
    Actor *burst;
    GrassBurstExtraData *burstExtra;
    BurstPiece *piece;
    s32 value;
    s32 i;
    f32 dx;
    f32 dz;

    SwitchAnimChannel(target, 2);
    targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
    target->flags &= ~ACTOR_FLAG_HIDDEN;
    PlaySfxAtPositionB(0x16F, &target->pos, 20.0f);
    state->state = 2;
    value = state->burstValue;
    burst = AllocActor(3, (u32) target, -1);
    burst->extentMin = target->extentMin;
    burst->extentMax = target->extentMax;
    burst->pos = target->pos;
    burst->scale = target->scale;
    burst->drawKind = 12;
    burst->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    burst->flags |= ACTOR_FLAG_DYNAMIC;
    burst->param2 = g_actorTable[296]->param2;
    InitCtxSubtypeAndAllocExtraData(burst, ACTOR_CODE_GRASS_BURST);
    burstExtra = burst->extraData;
    burstExtra->burst.value = value;
    burstExtra->burst.timer = 3.0f;
    piece = burstExtra->burst.pieces;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        SinCosPoly(&piece->headingSin, &piece->headingCos, 6.2831855f * MTRandomFloat());
        SinCosPoly(&piece->tumbleSin, &piece->tumbleCos, 6.2831855f * MTRandomFloat());
        SinCosPoly(&piece->pitchSin, &piece->pitchCos, 0.5236f * MTRandomFloat() + 1.04f);
        SinCosPoly(&piece->spinSin, &piece->spinCos, 2.0f * (MTRandomFloat() - 0.5f));
        piece->pos.x = 0.5f * piece->headingCos;
        piece->pos.y = 0.0f;
        piece->pos.z = 0.5f * piece->headingSin;
        piece->length = 0.05f * MTRandomFloat() + 0.05f;
        piece->width = 0.01f * MTRandomFloat() + 0.01f;
        piece->speed = 3.0f * MTRandomFloat() + 3.0f;
    }
    dx = player->pos.x - target->pos.x;
    dz = player->pos.z - target->pos.z;
    if (0.0f == dx && 0.0f == dz) {
        target->pos.x = player->pos.x - 2.0f;
        target->pos.z = player->pos.z;
    } else {
        f32 inv = FastInvSqrt(dx * dx + dz * dz);

        dx = dx * inv;
        dz = dz * inv;
        target->pos.x = player->pos.x - 2.0f * dx;
        target->pos.z = player->pos.z - 2.0f * dz;
    }
    target->rot[0].x = dz;
    target->rot[0].y = 0.0f;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = 0.0f;
    target->rot[2].z = dz;
    StartKeroFiberAt(g_scene->vm, state->eventIndex, actor, (void *) 1);
}

/**
 * @note Address: 0x8004B898
 * @note Size: 0x64C
 * @note Match: 97.03% (fuzzy)
 *
 * Sub-state 12 of ACTOR_CODE_SNAKE, waiting for the level to be clear of its
 * player (otherwise back to sub-state 0): counts the state's timer down by
 * the frame time and, once it is out, makes the target burst into pieces.
 * Most of the time (a draw under 0.7f) the target is set on the
 * ground, turned to face away from the camera and goes to sub-state 13;
 * otherwise it is turned a random way about the spawner's position (a
 * direction drawn until it is long enough) and goes to sub-state 14 with a
 * sound. Either way the target starts its animation and a burst of pieces
 * (SpawnGrassBurst) is made over it.
 *
 * NonMatching: register numbering in the burst and the random turn, and
 * the burst's timer store is scheduled two loads earlier than retail's.
 */
void TickPieceBurstWait(Scene *scene, Actor *actor, SnakeState *state) {
    Actor *target = state->target;
    RenderSlotExtraData *targetExtra = target->extraData;
    f32 dx;
    f32 dz;
    f32 lenSq;
    f32 targetX;
    f32 targetZ;

    if (g_levelData->player != NULL || (g_levelData->flags & 0x800)) {
        state->state = 0;
        return;
    }
    state->timer = state->timer - scene->frameDt;
    if (state->timer > 0.0f) {
        return;
    }
    if (MTRandomFloat() < 0.7f) {
        state->state = 13;
        FindNearestNodeAndStoreResult(g_scene->octree, &target->pos, &target->pos.y);
        {
            Actor *turned = state->target;
            f32 fz = -scene->activeView->camera.forward.z;
            f32 fx = -scene->activeView->camera.forward.x;
            f32 fLenSq = fz * fz + fx * fx;

            if (!(fLenSq < 0.0001f)) {
                f32 inv = FastInvSqrt(fLenSq);

                fz = fz * inv;
                fx = fx * inv;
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
        target->flags &= ~ACTOR_FLAG_HIDDEN;
        targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
        SwitchAnimChannel(target, 1);
        SpawnGrassBurst(target, state->burstValue);
        return;
    }
    lenSq = 0.0f;
    targetX = target->pos.x;
    targetZ = target->pos.z;
    while (lenSq < 0.01f) {
        dx = (2.0f * MTRandomFloat() + actor->pos.x) - 1.0f - targetX;
        dz = (2.0f * MTRandomFloat() + actor->pos.z) - 1.0f - targetZ;
        lenSq = dx * dx + dz * dz;
    }
    {
        f32 inv = FastInvSqrt(lenSq);

        dz = dz * inv;
        dx = dx * inv;
    }
    target->rot[0].x = dz;
    target->rot[0].y = 0.0f;
    target->rot[0].z = -dx;
    target->rot[2].x = dx;
    target->rot[2].y = 0.0f;
    target->rot[2].z = dz;
    target->flags &= ~ACTOR_FLAG_HIDDEN;
    targetExtra->flags |= RENDER_SLOT_ANIM_HOLD;
    SwitchAnimChannel(target, 2);
    FindNearestNodeAndStoreResult(g_scene->octree, &target->pos, &target->pos.y);
    state->state = 14;
    SpawnGrassBurst(target, state->burstValue);
    PlaySfxAtPositionB(0x16F, &target->pos, 20.0f);
}

/**
 * @note Address: 0x8004ADBC
 * @note Size: 0xADC
 * @note Match: 97.16% (fuzzy)
 *
 * Tick callback of the snake (actor code 0xC): it bites a frog that comes
 * near (sounds 0x170/0x171), holds it at its mouth while the player shakes the
 * C stick (state 6: up to 5 rounds of the input check), then lets it go with
 * a launch toward (launchAimX, launchAimZ) (state 9), counting one more
 * escape toward Bottle Cap #21 "Snake".
 *
 * Runs the SnakeState sub-state machine (`st->state`, 0-17) unless
 * `st->field01` is set. Most states gate on the level's player being
 * present and on `g_levelData->flags`' 0x800/0x820 bits; the idle states
 * (13-16) put the target back at `home`, hidden, as soon as a player
 * appears. States 3, 4 and 9 measure the XZ distance or direction between
 * the player and the target (or the launch aim) with FastSqrt and
 * FastInvSqrt. State 6 records, for each round, whether the bite
 * animation's time reached 750 (SetConfigStateWord(round * 2 + reached)).
 * States 12 and 17 are TickPieceBurstWait and SpawnPieceBurst.
 *
 * Always finishes by advancing the target's animation by the frame's
 * `frameDt` and clearing `st->field03`; while `st->field05` is set the
 * player is held in pose 8.
 *
 * NonMatching: `st` and the per-state `rec` take r30/r31 the other way
 * round throughout, and state 6's configuration index is loaded one
 * instruction later than in retail.
 */
s32 TickSnake(Scene *arg0, Actor *arg1) {
    SnakeExtraData *sub = arg1->extraData;
    SnakeState *st = &sub->state;

    if (st->field01 == 0) {
        switch (st->state) {
        case 0: {
            Actor *rec = st->target;
            if (g_levelData->player == NULL) {
                rec->pos = arg1->pos;
                {
                    f32 adjusted;
                    if (FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &adjusted) != 0) {
                        rec->pos.y = adjusted;
                    }
                }
                st->state = 0xCU;
            } else if (!(g_levelData->flags & 0x820) && ((u8) st->field03 != 0)) {
                st->state = 1U;
            }
            break;
        }
        case 1: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            if ((actor == NULL) || (g_levelData->flags & 0x820)) {
                st->state = 0U;
            } else {
                RenderSlotExtraData *anim = actor->extraData;
                if ((u8) anim->pose == 6) {
                    anim->pose = 8U;
                    st->state = 0x11U;
                    st->field05 = 1U;
                    rec->pos.x = (f32) st->home.x;
                    rec->pos.y = (f32) st->home.y;
                    rec->pos.z = (f32) st->home.z;
                    FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &rec->pos.y);
                    StartKeroFiberAt(g_scene->vm, st->eventIndex, arg1, (void *) 1);
                }
            }
            break;
        }
        case 17:
            SpawnPieceBurst(arg0, arg1, st);
            break;
        case 2: {
            Actor *rec = st->target;
            RenderSlotExtraData *obj = rec->extraData;
            if (obj->flags & RENDER_SLOT_ANIM_DONE) {
                SwitchAnimChannel(rec, 0);
                obj->flags &= ~RENDER_SLOT_ANIM_HOLD;
                st->state = 3U;
                StartKeroFiberAt(g_scene->vm, st->eventIndex, arg1, (void *) 2);
            }
            break;
        }
        case 3: {
            Actor *rec = st->target;
            f32 dt = arg0->frameDt;
            Actor *actor = g_levelData->player;
            f32 dx;
            f32 dz;
            f32 dist;

            rec->pos.x = (f32) ((rec->rot[2].x * dt) + rec->pos.x);
            {
                f32 vz = rec->rot[2].z;
                rec->pos.z = (f32) ((vz * dt) + rec->pos.z);
                {
                    f32 adjusted;
                    if (FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &adjusted) != 0) {
                        rec->pos.y = adjusted;
                    }
                }
            }

            dz = actor->pos.z - rec->pos.z;
            dx = actor->pos.x - rec->pos.x;
            dist = FastSqrt(dx * dx + dz * dz);

            if (dist <= 1.0f) {
                s32 *flags;
                SwitchAnimChannel(rec, 3);
                flags = (s32 *) rec->extraData;
                *flags |= 0x40000000;
                st->state = 4U;
                StartKeroFiberAt(g_scene->vm, st->eventIndex, arg1, (void *) 3);
            }
            break;
        }
        case 4: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            if (((RenderSlotExtraData *) rec->extraData)->animTime >= 0x258U) {
                f32 dx;
                f32 dz;
                f32 inv;

                dz = actor->pos.z - rec->pos.z;
                dx = actor->pos.x - rec->pos.x;
                inv = FastInvSqrt(dx * dx + dz * dz);
                dx *= inv;
                dz *= inv;

                actor->rot[0].x = dx;
                actor->rot[0].y = (f32) 0.0f;
                actor->rot[0].z = dz;
                actor->rot[1].x = (f32) 0.0f;
                actor->rot[1].y = (f32) 1.0f;
                actor->rot[1].z = (f32) 0.0f;
                actor->rot[2].x = (f32) -dz;
                actor->rot[2].y = (f32) 0.0f;
                actor->rot[2].z = dx;
                SwitchAnimChannel(actor, 0x10);
                PlaySfxAtPositionB(0x170, &rec->pos, 20.0f);
                st->sfxEmitter = NULL;
                st->field02 = 0U;
                st->state = 5U;
                StartKeroFiberAt(g_scene->vm, st->eventIndex, arg1, (void *) 4);
            }
            break;
        }
        case 5: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos = pos;
            if (*(s32 *) rec->extraData & 0x80000000) {
                st->sfxEmitter = SpawnSfxEmitterActor(0x171, rec, 20.0f);
                st->counter = 0U;
                SwitchAnimChannel(rec, 4);
                st->state = 6U;
                StartKeroFiberAt(g_scene->vm, st->eventIndex, arg1, (void *) 5);
            }
            break;
        }
        case 6: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            RenderSlotExtraData *obj;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos = pos;
            obj = rec->extraData;
            if ((u8) st->field02 == 0) {
                s32 tblIdx = obj->animTime;
                u8 slot = st->counter;
                s32 wordIdx = slot * 2;
                SetConfigStateWord((s8) g_configStateIndex, wordIdx + ((u32) tblIdx >= 750U));
            }
            if (obj->flags & RENDER_SLOT_ANIM_DONE) {
                if ((u8) st->field02 == 0) {
                    st->field02 = (u8) CompareConfigStateWords((s8) g_configStateIndex);
                }
                st->counter = (u8) (st->counter + 1);
                if (((u8) st->field02 != 0) || ((u8) st->counter >= 5U)) {
                    if (st->sfxEmitter != NULL) {
                        ReleasePoolNode(g_scene->actorPool, st->sfxEmitter);
                        st->sfxEmitter = NULL;
                    }
                    SwitchAnimChannel(rec, 5);
                    st->state = 9U;
                    StartKeroFiberAt(g_scene->vm, st->eventIndex, arg1, (void *) 8);
                } else {
                    SwitchAnimChannel(rec, 4);
                }
            }
            break;
        }
        case 9: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos = pos;
            if (((RenderSlotExtraData *) rec->extraData)->animTime >= 0xFAU) {
                MotionSweep *dst = ((RenderSlotExtraData *) actor->extraData)->sweep;
                f32 dx;
                f32 dz;
                f32 inv;

                dz = st->launchAimZ - actor->pos.z;
                dx = st->launchAimX - actor->pos.x;
                inv = FastInvSqrt(dx * dx + dz * dz);
                dx *= inv;
                dz *= inv;

                dst->anchor.x = dx;
                dst->anchor.y = (f32) 0.0f;
                dst->anchor.z = dz;
                ResetWalkerForLaunch(actor, 0, st->launchSpeed, st->launchLift);
                st->field05 = 0U;
                {
                    u16 count = g_currentSaveSlot->snakeEscapes;
                    if (count < 0x32U) {
                        count++;
                        g_currentSaveSlot->snakeEscapes = count;
                        if (count >= 0x32U) {
                            UnlockBottleCap(0x14);
                        }
                    }
                }
                st->state = 0xAU;
            }
            break;
        }
        case 10: {
            Actor *rec = st->target;
            Actor *actor = g_levelData->player;
            u16 idx = 0;
            Vec pos;
            GetAttachPointPositions(rec, 1, &idx, &pos, 0);
            actor->pos = pos;
            if (*(s32 *) rec->extraData & 0x80000000) {
                SwitchAnimChannel(rec, 6);
                st->state = 0xBU;
                StartKeroFiberAt(g_scene->vm, st->eventIndex, arg1, (void *) 9);
            }
            break;
        }
        case 11: {
            Actor *rec = st->target;
            RenderSlotExtraData *obj = rec->extraData;
            if ((g_levelData->player == NULL) && (obj->flags & RENDER_SLOT_ANIM_DONE)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            }
            break;
        }
        case 12:
            TickPieceBurstWait(arg0, arg1, st);
            break;
        case 13: {
            Actor *rec = st->target;
            RenderSlotExtraData *obj = rec->extraData;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else if (obj->flags & RENDER_SLOT_ANIM_DONE) {
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->timer = (f32) ((20.0f * MTRandomFloat()) + 15.0f);
                st->state = 0xCU;
            }
            break;
        }
        case 14: {
            Actor *rec = st->target;
            RenderSlotExtraData *obj = rec->extraData;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else if (obj->flags & RENDER_SLOT_ANIM_DONE) {
                SwitchAnimChannel(rec, 0);
                st->counter = 0U;
                st->state = 0xFU;
            }
            break;
        }
        case 15: {
            Actor *rec = st->target;
            s32 *flags = (s32 *) rec->extraData;
            f32 dt = arg0->frameDt;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else {
                rec->pos.x = 0.5f * rec->rot[2].x * dt + rec->pos.x;
                rec->pos.z = 0.5f * rec->rot[2].z * dt + rec->pos.z;
                FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &rec->pos.y);
                if (*flags & 0x80000000) {
                    u8 count;
                    *flags &= 0x7FFFFFFF;
                    count = st->counter + 1;
                    st->counter = count;
                    if (count < 3U) {
                        SwitchAnimChannel(rec, 0);
                    } else {
                        SwitchAnimChannel(rec, 6);
                        st->state = 0x10U;
                    }
                }
            }
            break;
        }
        case 16: {
            Actor *rec = st->target;
            RenderSlotExtraData *obj = rec->extraData;
            if ((g_levelData->player != NULL) || (g_levelData->flags & 0x800)) {
                rec->pos.x = (f32) st->home.x;
                rec->pos.y = (f32) st->home.y;
                rec->pos.z = (f32) st->home.z;
                FindNearestNodeAndStoreResult(g_scene->octree, &rec->pos, &rec->pos.y);
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->state = 0U;
            } else if (obj->flags & RENDER_SLOT_ANIM_DONE) {
                rec->flags = (s32) (rec->flags | ACTOR_FLAG_HIDDEN);
                st->timer = (f32) ((20.0f * MTRandomFloat()) + 15.0f);
                st->state = 0xCU;
            }
            break;
        }
        }
    }

    AdvanceAnimTimerAndEvaluate(st->target, arg0->frameDt);
    st->field03 = 0U;
    if ((u8) st->field05 != 0) {
        ((RenderSlotExtraData *) g_levelData->player->extraData)->pose = 8;
    }
    return 0;
}

/**
 * @note Address: 0x8004AD78
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Touch handler of the snake (DispatchActorHit, code 0xC): when the level's
 * frog is in pose 6, marks the target touched (extra data +0x1F = 1) and
 * returns 1; otherwise returns 0. Reads only the target. The course scripts
 * also call it on other actors through OpHitSnake.
 */
s32 HitSnake(Actor *target, Actor *mover, Vec *moverPos) {
    Actor *level = g_levelData->player;

    if (level == NULL) {
        return 0;
    }
    if (((RenderSlotExtraData *) level->extraData)->pose != 6) {
        return 0;
    }

    {
        u8 *slot = target->extraData;
        slot[0x1F] = 1;
        return slot[0x1F];
    }
}

/**
 * @note Address: 0x8004A870
 * @note Size: 0x48C
 * @note Match: 98.48% (fuzzy)
 *
 * Per-frame update of a grass burst: 64 blades thrown up from the ground as
 * the Snake pops out of it (the burst takes the Snake's extents, and each
 * blade moves `speed` along its direction): every piece moves, its direction bends toward the ground, its
 * heading turns by a rate that grows with its first heading, its speed bleeds
 * off toward a floor and its tumble turns on. Its shape (five points) is
 * rebuilt from the three turning angles and the piece's position. The burst
 * is released once its timer has run out. Returns 0.
 *
 * NonMatching: retail holds -1.0f in a float register across the loop and
 * schedules the first constant loads differently.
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
    f32 dt = scene->frameDt;
    f32 bendSteep = -1.5f * dt;
    f32 slow = 0.7f * dt;
    f32 bend = -5.0f * dt;
    BurstPiece *piece = burst->pieces;
    s32 i;

    actor->extentMin = actor->parent->extentMin;
    actor->extentMax = actor->parent->extentMax;
    for (i = 0; i < BURST_PIECE_COUNT; i++, piece++) {
        f32 distance;

        point.x = piece->pitchCos * piece->headingCos;
        point.y = piece->pitchSin;
        point.z = piece->pitchCos * piece->headingSin;
        distance = piece->speed * dt;
        ScaleVec(&point, &point, distance);
        AddVecInPlace(&piece->pos, &point);
        if (piece->pitchSin > 0.0f) {
            f32 c = piece->pitchCos;
            f32 s = piece->pitchSin;

            SinCosPoly(&sine, &cosine, bend);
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

                SinCosPoly(&sine, &cosine, bendSteep);
                piece->pitchCos = pc * cosine - ps * sine;
                piece->pitchSin = ps * cosine + pc * sine;
            }
        }
        if (piece->speed > 0.03f) {
            piece->speed = piece->speed - slow;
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
        point.y = point.y * -2.0f;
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
        ReleasePoolNode(g_scene->actorPool, actor);
    }
    return 0;
}
