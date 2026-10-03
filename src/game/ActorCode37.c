#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/CarryExtraData.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/Scene.h"
#include "game/FireActorMovementEvent.h"
#include "game/StartActorEvent.h"
#include "game/TryPickUpItem.h"
#include "game/HitActorCode37.h"
#include <dolphin/mtx.h>
#include "game/ActorCode37ExtraData.h"
#include "game/LinkedActorList.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/TickActorCode37.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/AbandonGroundMovement.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/BindLinkedSecondTexture.h"
#include "game/BindLinkedFirstTexture.h"
#include "game/InitActorCode37Link.h"






/**
 * @note Address: 0x800879C0
 * @note Size: 0x14C
 * @note Match: 99.64% (fuzzy)
 *
 * Has `carrier` pick `item` up when it is not already holding something,
 * `item` allows it, and `item` is within pickup range of the carrier's
 * target (measured on the ground plane). Runs the carrier's trigger
 * event when it has one, switches `item` to animation 8, links the two
 * and plays the pickup sound (a different one on courses 24-27).
 * Returns whether it picked the item up.
 *
 * NonMatching: register numbering only (f1/f3 in the range test).
 */
BOOL TryPickUpItem(Actor *carrier, Actor *item) {
    CarrierExtraData *carrierExtra;
    CarriedExtraData *itemExtra;
    Actor *target;
    f32 dz;
    f32 dx;
    s32 course;

    if (carrier == NULL || item == NULL) {
        return FALSE;
    }
    itemExtra = (CarriedExtraData *) item->extraData;
    if (itemExtra->flags & 0x80) {
        return FALSE;
    }
    carrierExtra = (CarrierExtraData *) carrier->extraData;
    if (carrierExtra->holding == 0) {
        target = carrierExtra->target;
        dx = item->pos.x - target->pos.x;
        dz = item->pos.z - target->pos.z;
        if (dz * dz + dx * dx <= 2.25f) {
            if (carrier->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, carrier->unk18, carrier, 1);
            }
            FireActorMovementEvent(item, 8);
            itemExtra->carrier = carrier;
            carrierExtra->carried = item;
            carrierExtra->holding = 1;
            course = g_levelData->courseIndex;
            if (course == 0x18 || (u32) (course - 0x19) <= 1 || course == 0x1B) {
                PlaySfxAtPositionB(0xDF, &carrier->pos, 30.0f);
            } else {
                PlaySfxAtPositionB(0x110, &carrier->pos, 30.0f);
            }
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x80087B0C
 * @note Size: 0x174
 * @note Match: 99.78% (fuzzy)
 *
 * Variant of TryPickUpItem for a `mover` of kind 6: `target` picks it up when
 * the level allows (flags 0x820 clear), it is not already carrying, `mover`
 * allows it and is within pickup range of the carrier's own target both on
 * the ground plane and in height. Runs the carrier's trigger event when it has
 * one, switches `mover` to animation 8, remembers it and plays the pickup
 * sound (a different one on courses 24-27). Returns whether it picked it up.
 * The third argument is dead.
 *
 * NonMatching: register numbering only (f1/f3 in the range test, as in
 * TryPickUpItem).
 */
BOOL HitActorCode37(Actor *target, Actor *mover, Vec *moverPos) {
    CarriedExtraData *moverExtra = (CarriedExtraData *) mover->extraData;
    CarrierExtraData *carrierExtra;
    Actor *anchor;
    f32 dx;
    f32 dz;
    f32 anchorY;
    f32 moverY;
    s32 course;

    if (moverExtra->flags & 0x80) {
        return FALSE;
    }
    if (g_levelData->flags & 0x820) {
        return FALSE;
    }
    if (moverExtra->kind == 6) {
        carrierExtra = (CarrierExtraData *) target->extraData;
        anchor = carrierExtra->target;
        dx = mover->pos.x - anchor->pos.x;
        dz = mover->pos.z - anchor->pos.z;
        if (dz * dz + dx * dx <= 2.25f) {
            anchorY = anchor->pos.y;
            moverY = mover->pos.y;
            if (anchorY - 1.0f < moverY && moverY < 1.0f + anchorY && carrierExtra->holding == 0) {
                if (target->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartActorEvent(g_scene->eventRecords, target->unk18, target, 1);
                }
                FireActorMovementEvent(mover, 8);
                carrierExtra->carried = mover;
                carrierExtra->holding = 1;
                course = g_levelData->courseIndex;
                if (course == 0x18 || (u32) (course - 0x19) <= 1 || course == 0x1B) {
                    PlaySfxAtPositionB(0xDF, &target->pos, 30.0f);
                } else {
                    PlaySfxAtPositionB(0x110, &target->pos, 30.0f);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x80087C80
 * @note Size: 0x340
 *
 * Tick callback of a code 0x37 actor, a lift holding a platform. State 1
 * lowers the platform (and the rod on it) by 0.15f units over that many
 * seconds; at the end it flips which of the two linked-actor textures is
 * current, runs event 5 or 6 by that, plays a sound chosen by the course and
 * goes to 2. State 2 raises it back the same way; at the end the rod sits
 * 0.02f above and event 7 runs (kept in `event`), state 3. State 3
 * waits for that event, then runs event 2, gives the rod its value, turns
 * the rod to face along the ground and lets go of it (AbandonGroundMovement), state 4.
 * State 4 waits for the level player to be gone and resets to 0.
 */
void TickActorCode37(Scene *scene, Actor *actor) {
    ActorCode37ExtraData *extra = actor->extraData;
    s32 course;

    switch (extra->state) {
    case 0:
        break;
    case 1:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 0.15f) {
            g_linkedActorList.mode = g_linkedActorList.mode + 1;
            g_linkedActorList.mode = g_linkedActorList.mode & 1;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                if (g_linkedActorList.mode != 0) {
                    StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 5);
                } else {
                    StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 6);
                }
            }
            course = g_levelData->courseIndex;
            if (course == 0x18 || (u32) (course - 0x19) <= 1 || course == 0x1B) {
                PlaySfxAtPositionB(0xE0, &actor->pos, 30.0f);
            } else {
                PlaySfxAtPositionB(0x111, &actor->pos, 30.0f);
            }
            extra->timer = 0.0f;
            extra->state = 2;
            break;
        }
        extra->platform->pos.y = extra->baseY - 0.15f * (extra->timer / 0.15f);
        extra->rod->pos.y = extra->platform->pos.y;
        break;
    case 2:
        extra->timer = extra->timer + scene->frameDt;
        if (extra->timer >= 0.15f) {
            extra->platform->pos.y = extra->baseY;
            extra->rod->pos.y = 0.02f + extra->baseY;
            extra->state = 3;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                extra->event = StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 7);
            }
            break;
        }
        extra->platform->pos.y = 0.15f * (extra->timer / 0.15f) + (extra->baseY - 0.15f);
        extra->rod->pos.y = extra->platform->pos.y;
        break;
    case 3:
        if (extra->event != NULL) {
            if (extra->event->flags1 & 0x80) {
                extra->event = NULL;
            }
        } else {
            Actor *rod;

            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->unk18, actor, 2);
            }
            rod = extra->rod;
            ((RenderSlotExtraData *) rod->extraData)->contact = extra->self;
            rod->rot[1] = g_unitAxes[1];
            rod->rot[2].y = 0.0f;
            NormalizeVec3(&rod->rot[2]);
            CrossVec(&rod->rot[1], &rod->rot[2], &rod->rot[0]);
            NormalizeVec3(&rod->rot[0]);
            AbandonGroundMovement(extra->rod, extra->rod->extraData);
            extra->rod = NULL;
            extra->state = 4;
        }
        break;
    case 4:
        if (g_levelData->player == NULL) {
            extra->timer = 0.0f;
            extra->state = 0;
        }
        break;
    }
}

/**
 * @note Address: 0x80087FC0
 * @note Size: 0xD8
 * @note Match: 87.07% (fuzzy)
 *
 * Links `partner` (which gets extraData subtype 0x37) to `owner`: the
 * partner's extra data keeps a float, `owner`'s height (+0x24), the value 4
 * (+0x28) and both actors (+0x2C owner, +0x30 partner). `owner` draws with
 * BindLinkedFirstTexture and `partner` with BindLinkedSecondTexture; both get the 0x20 flag and
 * `partner` the 0x800000 one and `owner`'s +0x18 value. The partner is
 * appended to g_linkedActorList and `owner` is returned. Real struct names
 * past the offsets used here are unconfirmed - kept as raw offset casts.
 *
 * NonMatching: instruction scheduling only (retail forms the three symbol
 * addresses together and stores the fixed fields in another order).
 */
Actor *InitActorCode37Link(Actor *owner, Actor *partner) {
    u8 *extra;
    LinkedActorList *list = &g_linkedActorList;

    InitCtxSubtypeAndAllocExtraData(partner, ACTOR_CODE_37);
    extra = (u8 *) partner->extraData;
    *(f32 *) (extra + 0x20) = 0.0f;
    extra[0x28] = 4;
    *(f32 *) (extra + 0x24) = owner->pos.y;
    *(Actor **) (extra + 0x2C) = owner;
    *(Actor **) (extra + 0x30) = partner;
    (*(Actor **) (extra + 0x2C))->callback = BindLinkedFirstTexture;
    (*(Actor **) (extra + 0x30))->callback = BindLinkedSecondTexture;
    partner->flags |= ACTOR_FLAG_HAS_EVENT;
    partner->unk18 = owner->unk18;
    owner->flags |= 0x20;
    partner->flags |= 0x20;
    list->actors[list->count] = partner;
    list->count = list->count + 1;
    return owner;
}
