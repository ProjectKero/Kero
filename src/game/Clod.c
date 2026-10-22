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
#include "game/SfxEmitters.h"
#include "game/ActorTreeOps.h"
#include "game/GimmickNatives.h"
#include "game/TransformPoints.h"
#include "game/UnitAxes.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Vec3Math.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/RenderSlotExtraData.h"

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
    Actor *actor = AllocActor(ACTOR_TYPE_CODED, source, -1);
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
    extra->unk20 = 0.0f;
    extra->state = 5;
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
    extra->unkA0 = 0;
    extra->unkA4 = 0;
    extra->unkA8 = 0;
    return actor;
}

/**
 * @note Address: 0x80063120
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Sibling of SetClodField25 above
 * (retail-contiguous, immediately following it): same
 * actor-extra-data-setter shape, storing a s32 at +0xA4 instead.
 */
void SetClodLinkedActor(Actor *actor, s32 value, f32 unused) {
    ClodExtraData *extra = actor->extraData;
    extra->unkA4 = value;
}

/**
 * @note Address: 0x80063114
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores a byte into the actor's own extra-data buffer at +0x25.
 * Confirmed caller is OpSetClodField25 (ForwardTwoValues25),
 * reached only through g_keroNatives.
 */
void SetClodField25(Actor *actor, s32 value) {
    ClodExtraData *extra = actor->extraData;
    extra->field25 = value;
}

/**
 * @note Address: 0x80062E58
 * @note Size: 0x2BC
 * @note Match: 99.14% (fuzzy) 16 (objcmp) 16 (rawdiff) equivalent
 *
 * State 0 of a Clod: waits for the level player to come to rest within a unit (on the ground plane) of either end
 * of the trigger while the player stands (state 6, not hurt). Within one unit
 * of an end, the trigger takes the player: the trigger orientation is copied
 * without its translation and applied to the trigger children, the player is
 * made the carried actor and the state moves to 1. Returns after placing the
 * first child (type 5) over the end that was taken.
 *
 * NonMatching: float register numbering in the two distance tests. The no-op
 * self-assignment of `endA.z` in the first test is an artificial perturbation:
 * as a float store it makes the second test reload the player's x and z, as
 * retail does; without it they stay in registers (rawdiff 16 -> 140). A
 * shared helper for the two tests, `dx` first, other sum orders, and a
 * separate `if (!taken)` for the second test all keep them cached.
 */
s32 TickClodWaitForFrog(Scene *scene, Actor *actor, ClodExtraData *extra) {
    Actor *player = g_levelData->player;
    s32 taken = 0;

    if (player != NULL) {
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        if (((RenderSlotExtraData *) player->extraData)->pose == 6 && !(((RenderSlotExtraData *) player->extraData)->flags & 0x80)) {
            f32 dx;
            f32 dz;

            dz = player->pos.z - extra->endB.z;
            dx = player->pos.x - extra->endB.x;
            /* Artificial register-allocator perturbation: a no-op self-assignment with no
             * confirmed basis in retail source. */
            extra->endA.z = extra->endA.z;
            if (dz * dz + dx * dx < 1.0f) {
                taken = 1;
                if (extra->trigger->flags & 0x800000) {
                    StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 2);
                }
            } else {
                dz = player->pos.z - extra->endA.z;
                dx = player->pos.x - extra->endA.x;
                if (dz * dz + dx * dx < 1.0f) {
                    taken = 1;
                    extra->flags |= 1;
                    if (extra->trigger->flags & 0x800000) {
                        StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 1);
                    }
                }
            }
            if (taken != 0) {
                AlignedMtx44 basis;
                Actor *child;

                basis = extra->basis;
                basis.m[3][0] = 0.0f;
                basis.m[3][1] = 0.0f;
                basis.m[3][2] = 0.0f;
                RotateVectors(basis.m, &extra->trigger->rot[0], g_unitAxes, 3);
                extra->trigger->flags &= ~0x40;
                extra->trigger->flags |= ACTOR_FLAG_ROTATED;
                SetMovementPose(player, 8);
                extra->carried = player;
                extra->unk20 = 0.0f;
                extra->state = 1;
                child = FindNthChildByTreeState(extra->trigger, 5, 0);
                if (child != NULL) {
                    switch (extra->flags & 1) {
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
    RenderSlotExtraData *anim;
    Actor *carried;
    Vec spot;

    carried = extra->carried;
    anim = extra->trigger->extraData;

    extra->unk20 += scene->frameDt;
    anim->flags |= 0x04000000;
    if (anim->flags & 0x80000000) {
        extra->unk20 = 0.0f;
        extra->state = 2;
        return 1;
    }
    if (extra->flags & 2) {
        if (anim->animTime >= 0x421 && !(extra->flags & 0x40)) {
            extra->flags |= 0x40;
            if (extra->trigger->flags & 0x800000) {
                StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 6);
            }
            PlaySfxAtPositionB(0x160, &extra->trigger->pos, 60.0f);
            SetMovementPose(carried, 8);
            SwitchAnimChannel(carried, 0x15);
            carried->pos.y -= 0.1f;
        }
        if (anim->animTime >= 0x44C) {
            if (!(extra->flags & 0x100)) {
                switch (extra->flags & 1) {
                case 1:
                    StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 7);
                    break;
                case 0:
                    StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 8);
                    break;
                }
                extra->flags |= 0x100;
            }
        }
        if (anim->animTime >= 0x514 && !(extra->flags & 0x80)) {
            if (extra->trigger->flags & 0x800000) {
                StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 9);
            }
            extra->flags |= 0x80;
            PlaySfxAtPositionB(0xFB, &extra->trigger->pos, 60.0f);
        }
        if (anim->animTime >= 0xB61) {
            if (!(extra->flags & 0x200)) {
                extra->flags |= 0x200;
                PlaySfxAtPositionB(0x17C, &extra->trigger->pos, 60.0f);
            }
        }
        AdvanceAnimTimerAndEvaluate(extra->trigger, scene->frameDt);
        spot.x = anim->rootPos.x;
        spot.y = anim->rootPos.z - 0.25f;
        spot.z = anim->rootPos.y;
        TransformPoint(&spot, &spot, extra->basis.m);
        extra->trigger->pos = spot;
    }
    if (!(extra->flags & 0x20)) {
        if (extra->trigger->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 3);
        }
        extra->flags |= 0x20;
    } else if (extra->unk20 >= 1.057f && !(extra->flags & 0x10)) {
        if (extra->trigger->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 4);
        }
        extra->flags |= 0x10;
    } else if (extra->unk20 >= 2.057f && !(extra->flags & 8)) {
        if (extra->trigger->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, extra->trigger, 5);
        }
        extra->flags |= 8;
        SwitchAnimChannel(extra->trigger, extra->flags & 1);
        anim->flags |= 0x50000000;
        extra->flags |= 2;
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
    ClodExtraData *extra = (ClodExtraData *) actor->extraData;
    Actor *carried;
    RenderSlotExtraData *carriedExtra;
    Actor *trigger;
    f32 speedAbs;
    f32 speed;

    switch (extra->state) {
    case 0:
        TickClodWaitForFrog(scene, actor, extra);
        break;
    case 1:
        TickClodCrush(scene, actor, extra);
        break;
    case 2:
        trigger = extra->trigger;
        if (extra->trigger->flags & ACTOR_FLAG_HAS_EVENT) {
            extra->event = StartKeroEvent(g_scene->vm, extra->trigger->eventIndex, trigger, 0xA);
        }
        extra->state = 3;
        break;
    case 3:
        trigger = extra->trigger;
        carried = extra->carried;
        carriedExtra = carried->extraData;
        if (trigger->flags & ACTOR_FLAG_HAS_EVENT) {
            extra->event = StartKeroEvent(g_scene->vm, trigger->eventIndex, trigger, 0xB);
        }
        SwitchAnimChannel(carried, 0x15);
        carriedExtra->flags &= ~0x10000000;
        carriedExtra->flags |= 0x40000000;
        extra->state = 4;
        break;
    case 4:
        carried = extra->carried;
        carriedExtra = carried->extraData;
        if (carriedExtra->flags & 0x80000000) {
            carriedExtra->flags &= 0x40000000;
            GrabFrog(carried, 0, -1);
            extra->state = 6;
        } else {
            AdvanceAnimTimerAndEvaluate(carried, scene->frameDt);
            speedAbs = fabsf(speed = carriedExtra->rootDelta.z);
            if (speedAbs > 1e-07f) {
                ScaleAddVec(&carried->pos, (Vec *) &carried->rot[1], speed, &carried->pos);
            }
        }
        break;
    case 6:
        trigger = extra->trigger;
        if (!(trigger->flags & ACTOR_FLAG_HAS_EVENT) || (((Actor *) extra->event)->shapeIndex & 0x80)) {
            if (trigger->flags & ACTOR_FLAG_HAS_EVENT) {
                extra->event = StartKeroEvent(g_scene->vm, trigger->eventIndex, trigger, 0xC);
            }
            actor->flags |= ACTOR_FLAG_SOLID;
            AbandonGroundMovement(extra->carried, extra->carried->extraData);
            extra->carried = NULL;
            extra->flags |= 4;
            extra->state = 7;
        }
        break;
    case 5:
        extra->unk20 = 0.0f;
        extra->state = 0;
        break;
    case 7:
        break;
    }
}
