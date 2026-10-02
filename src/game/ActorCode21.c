#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/GadgetStateExtraData.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/fabsf.h"
#include "game/fn_800128F8.h"
#include "game/TickGadgetRide.h"
#include "game/TickGadgetWaitForPlayer.h"
#include "game/StartActorEvent.h"
#include "game/sweep_data/TickGadget.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/CollisionTree.h"
#include "game/RotateVectors.h"
#include "game/TransformPoint.h"
#include "game/UnitAxes.h"
#include "game/FireActorMovementEvent.h"
#include "game/SetActorExtraDataByteField0x25.h"
#include "game/ActorCode33ExtraData.h"
#include "game/AllocActor.h"
#include "game/RenderSlotFlags.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8004281C.h"
#include "game/InitActorCode21.h"

/**
 * @note Address: 0x800628AC
 * @note Size: 0x234
 * @note Match: 95.69% (fuzzy)
 *
 * The tick of a gadget state machine, dispatched on extraData+0x24: 0 and 1
 * run TickGadgetWaitForPlayer and TickGadgetRide. 2 runs the trigger's event 0xA (when it
 * has events) and moves to 3. 3 runs its event 0xB, switches the carried
 * actor to animation 0x15 and clears and sets flags in its state, then moves
 * to 4. 4 waits for the carried actor to finish (flag 0x80000000), then hands
 * it back (state -1) and moves to 6. 5 restarts at 0. 6 waits for the trigger
 * (or for its `event` to reach a condition), runs event 0xC, lets the
 * carried actor go (fn_800128F8) and moves to 7. Real struct names are
 * unconfirmed - kept partly as raw offsets.
 *
 * NonMatching: register numbering (retail keeps the carried actor's speed in
 * f30 and its absolute value in f31, this compile one float register less)
 * and its jump table still sits in sweep_data_8016B678.c.
 */
void TickGadget(ActorTick *tick, Actor *actor) {
    GadgetStateExtraData *extra = (GadgetStateExtraData *) actor->extraData;
    Actor *carried;
    u8 *carriedExtra;
    Actor *trigger;
    f32 speed;
    f32 speedAbs;

    switch (extra->state) {
    case 0:
        TickGadgetWaitForPlayer(tick, actor, extra);
        break;
    case 1:
        TickGadgetRide(tick, actor, extra);
        break;
    case 2:
        trigger = extra->trigger;
        if (trigger->flags & 0x800000) {
            extra->event = StartActorEvent((s32) g_scene->eventRecords, trigger->unk18, trigger, 0xA);
        }
        extra->state = 3;
        break;
    case 3:
        trigger = extra->trigger;
        carried = extra->carried;
        carriedExtra = (u8 *) carried->extraData;
        if (trigger->flags & 0x800000) {
            extra->event = StartActorEvent((s32) g_scene->eventRecords, trigger->unk18, trigger, 0xB);
        }
        SwitchAnimChannel(carried, 0x15);
        *(u32 *) carriedExtra &= ~0x10000000;
        *(u32 *) carriedExtra |= 0x40000000;
        extra->state = 4;
        break;
    case 4:
        carried = extra->carried;
        carriedExtra = (u8 *) carried->extraData;
        if (*(u32 *) carriedExtra & 0x80000000) {
            *(u32 *) carriedExtra &= 0x40000000;
            SetActorStateAndForward(carried, 0, -1);
            extra->state = 6;
        } else {
            AdvanceAnimTimerAndEvaluate(carried, tick->dt);
            speed = *(f32 *) (carriedExtra + 0xA8);
            speedAbs = speed;
            speedAbs = fabsf(speedAbs);
            if (speedAbs > 1e-07f) {
                ScaleAddVec(&carried->pos, (Vec *) &carried->rot[1], speed, &carried->pos);
            }
        }
        break;
    case 6:
        trigger = extra->trigger;
        if (!(trigger->flags & 0x800000) || (((Actor *) extra->event)->param2 & 0x80)) {
            if (trigger->flags & 0x800000) {
                extra->event = StartActorEvent((s32) g_scene->eventRecords, trigger->unk18, trigger, 0xC);
            }
            actor->flags |= 4;
            fn_800128F8(extra->carried, extra->carried->extraData);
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

/**
 * @note Address: 0x80062AE0
 * @note Size: 0x378
 * @note Match: 100% (fuzzy)
 *
 * State 1 of the gadget: the carried actor is riding the trigger. Runs the
 * trigger animation (its extra data counts frames at +0xB8) and starts the
 * trigger events and sounds as the animation reaches fixed frames; places the
 * trigger by the animation position. Flags in `extra->flags` remember which
 * of them have run. Once the animation sets 0x80000000 the state goes to 2.
 */
s32 TickGadgetRide(ActorTick *tick, Actor *actor, GadgetStateExtraData *extra) {
    u8 *anim;
    Actor *carried;
    Vec spot;

    carried = extra->carried;
    anim = (u8 *) extra->trigger->extraData;

    extra->unk20 += tick->dt;
    *(u32 *) anim |= 0x04000000;
    if (*(u32 *) anim & 0x80000000) {
        extra->unk20 = 0.0f;
        extra->state = 2;
        return 1;
    }
    if (extra->flags & 2) {
        if (*(u32 *) (anim + 0xB8) >= 0x421 && !(extra->flags & 0x40)) {
            extra->flags |= 0x40;
            if (extra->trigger->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 6);
            }
            PlaySfxAtPositionB(0x160, &extra->trigger->pos, 60.0f);
            FireActorMovementEvent(carried, 8);
            SwitchAnimChannel(carried, 0x15);
            carried->pos.y -= 0.1f;
        }
        if (*(u32 *) (anim + 0xB8) >= 0x44C) {
            if (!(extra->flags & 0x100)) {
                switch (extra->flags & 1) {
                case 1:
                    StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 7);
                    break;
                case 0:
                    StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 8);
                    break;
                }
                extra->flags |= 0x100;
            }
        }
        if (*(u32 *) (anim + 0xB8) >= 0x514 && !(extra->flags & 0x80)) {
            if (extra->trigger->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 9);
            }
            extra->flags |= 0x80;
            PlaySfxAtPositionB(0xFB, &extra->trigger->pos, 60.0f);
        }
        if (*(u32 *) (anim + 0xB8) >= 0xB61) {
            if (!(extra->flags & 0x200)) {
                extra->flags |= 0x200;
                PlaySfxAtPositionB(0x17C, &extra->trigger->pos, 60.0f);
            }
        }
        AdvanceAnimTimerAndEvaluate(extra->trigger, tick->dt);
        spot.x = *(f32 *) (anim + 0x94);
        spot.y = *(f32 *) (anim + 0x9C) - 0.25f;
        spot.z = *(f32 *) (anim + 0x98);
        TransformPoint(&spot, &spot, extra->basis.m);
        extra->trigger->pos = spot;
    }
    if (!(extra->flags & 0x20)) {
        if (extra->trigger->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 3);
        }
        extra->flags |= 0x20;
    } else if (extra->unk20 >= 1.057f && !(extra->flags & 0x10)) {
        if (extra->trigger->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 4);
        }
        extra->flags |= 0x10;
    } else if (extra->unk20 >= 2.057f && !(extra->flags & 8)) {
        if (extra->trigger->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 5);
        }
        extra->flags |= 8;
        SwitchAnimChannel(extra->trigger, extra->flags & 1);
        *(u32 *) anim |= 0x50000000;
        extra->flags |= 2;
    }
    return 0;
}

/**
 * @note Address: 0x80062E58
 * @note Size: 0x2BC
 * @note Match: 97.93% (fuzzy)
 *
 * State 0 of the gadget: waits for the level player to walk up to either end
 * of the trigger while the player stands (state 6, not hurt). Within one unit
 * of an end, the trigger takes the player: the trigger orientation is copied
 * without its translation and applied to the trigger children, the player is
 * made the carried actor and the state moves to 1. Returns after placing the
 * first child (tree state 5) over the end that was taken.
 *
 * NonMatching: float register numbering in the two distance tests.
 */
s32 TickGadgetWaitForPlayer(ActorTick *tick, Actor *actor, GadgetStateExtraData *extra) {
    Actor *player = g_levelData->player;
    s32 taken = 0;

    if (player != NULL) {
        if (*(s32 *) ((u8 *) g_levelData + 4) & 0x820) {
            return 0;
        }
        if (((u8 *) player->extraData)[0x7A] == 6 && !(*(u32 *) player->extraData & 0x80)) {
            f32 dx;
            f32 dz;

            dx = player->pos.x - extra->endB.x;
            dz = player->pos.z - extra->endB.z;
            if (dz * dz + dx * dx < 1.0f) {
                taken = 1;
                if (extra->trigger->flags & 0x800000) {
                    StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 2);
                }
            } else {
                dx = player->pos.x - extra->endA.x;
                dz = player->pos.z - extra->endA.z;
                if (dz * dz + dx * dx < 1.0f) {
                    taken = 1;
                    extra->flags |= 1;
                    if (extra->trigger->flags & 0x800000) {
                        StartActorEvent((s32) g_scene->eventRecords, extra->trigger->unk18, extra->trigger, 1);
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
                FireActorMovementEvent(player, 8);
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
 * @note Address: 0x80063114
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a byte into the actor's own extra-data buffer at +0x25.
 * Confirmed caller is OpSetActorExtraDataByteField0x25 (game/ForwardTwoValues25.c),
 * reached only through g_actorEventOpcodeTable.
 */
void SetActorExtraDataByteField0x25(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s8 *) ((u8 *) extraData + 0x25) = value;
}

/**
 * @note Address: 0x80063120
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Sibling of SetActorExtraDataByteField0x25 above
 * (retail-contiguous, immediately following it): same
 * actor-extra-data-setter shape, storing a s32 at +0xA4 instead.
 */
void SetActorExtraDataIntField0xA4(Actor *actor, s32 value, f32 unused) {
    void *extraData = actor->extraData;
    *(s32 *) ((u8 *) extraData + 0xA4) = value;
}

/**
 * @note Address: 0x8006312C
 * @note Size: 0x204
 * @note Match: 100% (fuzzy)
 *
 * Makes a type 3 actor for `source` with extra data code 0x21: it keeps
 * the three vectors `from`, `to` and `toEnd`, a timer setup, and the
 * unit direction from `from` to `toEnd` crossed with Y (its
 * basis is built from that), and lays `source`'s own basis out the same
 * way: rot[0] that direction, rot[1] up, rot[2] their normalized cross
 * product. Returns the new actor.
 */
Actor *InitActorCode21(Actor *source, Vec *from, Vec *to, Vec *toEnd) {
    Actor *actor = AllocActor(3, (u32) source, -1);
    ActorCode33ExtraData *extra;
    Vec dir;
    Vec delta;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_21);
    extra = (ActorCode33ExtraData *) actor->extraData;
    extra->source = source;
    extra->to = *to;
    extra->from = *from;
    extra->toEnd = *toEnd;
    extra->unk26 = 0;
    extra->unk20 = 0.0f;
    extra->unk24 = 5;
    SubVec(&delta, &extra->toEnd, &extra->from);
    CrossVec(&delta, &g_unitAxes[1], &dir);
    NormalizeVec3(&dir);
    BuildBasisFromDirection(&dir, &extra->basis);
    extra->toCopy.x = extra->to.x;
    extra->toCopy.y = extra->to.y;
    extra->toCopy.z = extra->to.z;
    source->rot[0] = dir;
    source->rot[1] = g_unitAxes[1];
    CrossVec(&source->rot[1], &source->rot[0], &source->rot[2]);
    NormalizeVec3(&source->rot[2]);
    *(s32 *) &extra->zero.x = 0;
    *(s32 *) &extra->zero.y = 0;
    *(s32 *) &extra->zero.z = 0;
    return actor;
}
