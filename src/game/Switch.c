#include <stddef.h>
#include "game/Planet.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/Switch.h"
#include "game/ShapeRecord.h"
#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/FrogMovement.h"
#include "game/KeroVM.h"
#include "game/SwitchExtraData.h"
#include "game/SwitchList.h"
#include "game/PsVec.h"
#include "game/ModelExtraData.h"
#include "game/UnitAxes.h"
#include "game/Vec3Math.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/RenderPipeline.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

/**
 * @note Address: 0x80088098
 * @note Size: 0x108
 *
 * Empties g_switchList and sets its four textures from the first
 * primitive of the shapes the four nodes use: `firstA` and `firstB` are what
 * BindSwitchFirstTexture binds (firstTex[0] and [1]), `secondA` and `secondB` what BindSwitchSecondTexture
 * binds (secondTex[0] and [1]).
 */
void ResetSwitchList(Actor *firstA, Actor *secondA, Actor *firstB, Actor *secondB) {
    ShapeTable *shapes;

    g_switchList.count = 0;
    g_switchList.mode = 0;
    g_switchList.actors[0] = NULL;
    g_switchList.actors[1] = NULL;
    g_switchList.actors[2] = NULL;
    g_switchList.actors[3] = NULL;
    g_switchList.actors[4] = NULL;
    g_switchList.actors[5] = NULL;
    g_switchList.actors[6] = NULL;
    g_switchList.actors[7] = NULL;
    g_switchList.actors[8] = NULL;
    g_switchList.actors[9] = NULL;
    g_switchList.actors[10] = NULL;
    g_switchList.actors[11] = NULL;
    g_switchList.actors[12] = NULL;
    g_switchList.actors[13] = NULL;
    g_switchList.actors[14] = NULL;
    g_switchList.actors[15] = NULL;
    g_switchList.actors[16] = NULL;
    g_switchList.actors[17] = NULL;
    g_switchList.actors[18] = NULL;
    g_switchList.actors[19] = NULL;
    g_switchList.actors[20] = NULL;
    g_switchList.actors[21] = NULL;
    g_switchList.actors[22] = NULL;
    g_switchList.actors[23] = NULL;
    g_switchList.actors[24] = NULL;
    g_switchList.actors[25] = NULL;
    g_switchList.actors[26] = NULL;
    g_switchList.actors[27] = NULL;
    g_switchList.actors[28] = NULL;
    g_switchList.actors[29] = NULL;
    g_switchList.actors[30] = NULL;
    g_switchList.actors[31] = NULL;
    shapes = g_scene->shapeTable;
    g_switchList.firstTex[0] = shapes->entries[firstA->shapeIndex].shape->firstPrimitive.textureId;
    g_switchList.firstTex[1] = shapes->entries[firstB->shapeIndex].shape->firstPrimitive.textureId;
    g_switchList.secondTex[0] = shapes->entries[secondA->shapeIndex].shape->firstPrimitive.textureId;
    g_switchList.secondTex[1] = shapes->entries[secondB->shapeIndex].shape->firstPrimitive.textureId;
}

SwitchList g_switchList;

/**
 * @note Address: 0x80087FC0
 * @note Size: 0xD8
 *
 * Makes a Switch of `owner` and `partner` (which gets ACTOR_CODE_SWITCH): the
 * partner's extra data keeps a float, `owner`'s height (+0x24), the value 4
 * (+0x28) and both actors (+0x2C owner, +0x30 partner). `owner` draws with
 * BindSwitchFirstTexture and `partner` with BindSwitchSecondTexture; both get the 0x20 flag and
 * `partner` the 0x800000 one and `owner`'s +0x18 value. The partner is
 * appended to g_switchList and `owner` is returned.
 */
Actor *InitSwitch(Actor *owner, Actor *partner) {
    SwitchExtraData *extra;
    SwitchList *list = &g_switchList;

    InitCtxSubtypeAndAllocExtraData(partner, ACTOR_CODE_SWITCH);
    extra = partner->extraData;
    extra->timer = 0.0f;
    extra->state = SWITCH_STATE_WAIT_PLAYER_GONE;
    extra->baseY = owner->pos.y;
    extra->platform = owner;
    extra->lift = partner;
    extra->platform->callback = BindSwitchFirstTexture;
    extra->lift->callback = BindSwitchSecondTexture;
    partner->flags |= ACTOR_FLAG_HAS_EVENT;
    partner->eventIndex = owner->eventIndex;
    owner->flags |= ACTOR_FLAG_NO_FADE;
    partner->flags |= ACTOR_FLAG_NO_FADE;
    list->actors[list->count] = partner;
    list->count += 1;
    return owner;
}

/* TickSwitch, SWITCH_STATE_LOWERING. */
static inline void TickSwitchLowering(Scene *scene, Actor *actor, SwitchExtraData *extra) {
    s32 course;

    extra->timer += scene->frameDt;
    if (extra->timer >= 0.15f) {
        g_switchList.mode += 1;
        g_switchList.mode &= 1;
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            if (g_switchList.mode != 0) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_VALUE_FROM_PTR(actor), SWITCH_EVENT_TOGGLED_ON);
            } else {
                StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_VALUE_FROM_PTR(actor), SWITCH_EVENT_TOGGLED_OFF);
            }
        }
        course = g_levelData->courseIndex;
        if (course == COURSE_HYPNOTRON_1 || (u32) (course - COURSE_HYPNOTRON_2) <= 1 || course == COURSE_HYPNOTRON_4) {
            PlaySfxAtPositionB(SFX_HYPNOTRON_SWITCH_FLIP, &actor->pos, 30.0f);
        } else {
            PlaySfxAtPositionB(SFX_TECHTRON_SWITCH_FLIP, &actor->pos, 30.0f);
        }
        extra->timer = 0.0f;
        extra->state = SWITCH_STATE_RAISING;
        return;
    }
    extra->platform->pos.y = extra->baseY - 0.15f * (extra->timer / 0.15f);
    extra->rod->pos.y = extra->platform->pos.y;
}

/* TickSwitch, SWITCH_STATE_RAISING. */
static inline void TickSwitchRaising(Scene *scene, Actor *actor, SwitchExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 0.15f) {
        extra->platform->pos.y = extra->baseY;
        extra->rod->pos.y = 0.02f + extra->baseY;
        extra->state = SWITCH_STATE_WAIT_EVENT;
        StartActorEventFiber(actor, SWITCH_EVENT_RAISED, &extra->event);
        return;
    }
    extra->platform->pos.y = 0.15f * (extra->timer / 0.15f) + (extra->baseY - 0.15f);
    extra->rod->pos.y = extra->platform->pos.y;
}

/* TickSwitch, SWITCH_STATE_WAIT_EVENT. */
static inline void TickSwitchWaitEvent(Scene *scene, Actor *actor, SwitchExtraData *extra) {
    if (extra->event != NULL) {
        if (extra->event->waitFlags & KERO_WAIT_ENDED) {
            extra->event = NULL;
        }
    } else {
        Actor *rod;

        StartActorEvent(actor, SWITCH_EVENT_REWARD);
        rod = extra->rod;
        ((ModelExtraData *) rod->extraData)->contact = extra->lift;
        rod->rot[1] = g_unitAxes[1];
        rod->rot[2].y = 0.0f;
        NormalizeVec3(&rod->rot[2]);
        CrossVec(&rod->rot[1], &rod->rot[2], &rod->rot[0]);
        NormalizeVec3(&rod->rot[0]);
        ChooseGroundPose(extra->rod, extra->rod->extraData);
        extra->rod = NULL;
        extra->state = SWITCH_STATE_WAIT_PLAYER_GONE;
    }
}

/* TickSwitch, SWITCH_STATE_WAIT_PLAYER_GONE. */
static inline void TickSwitchWaitPlayerGone(Scene *scene, Actor *actor, SwitchExtraData *extra) {
    if (g_levelData->player == NULL) {
        extra->timer = 0.0f;
        extra->state = SWITCH_STATE_IDLE;
    }
}

/**
 * @note Address: 0x80087C80
 * @note Size: 0x340
 *
 * Per-frame update of a Switch (ACTOR_CODE_SWITCH), which stops the frog that lands
 * on it and rewards it. SWITCH_STATE_LOWERING presses the switch down (and the rod on it) by 0.15f units over that many
 * seconds; at the end it flips which of the two linked-actor textures is
 * current, runs SWITCH_EVENT_TOGGLED_ON or SWITCH_EVENT_TOGGLED_OFF by that, plays a sound chosen by the course and
 * goes to RAISING. RAISING raises it back the same way; at the end the rod
 * sits 0.02f above and SWITCH_EVENT_RAISED runs (kept in `event`), and it goes
 * to WAIT_EVENT. WAIT_EVENT waits for that event, then runs
 * SWITCH_EVENT_REWARD, gives the rod its value, turns the rod to face along
 * the ground and lets go of it (ChooseGroundPose), and goes to
 * WAIT_PLAYER_GONE. WAIT_PLAYER_GONE waits for the level player to be gone
 * and resets to IDLE.
 */
void TickSwitch(Scene *scene, Actor *actor) {
    SwitchExtraData *extra = actor->extraData;

    switch (extra->state) {
    case SWITCH_STATE_IDLE:
        break;
    case SWITCH_STATE_LOWERING:
        TickSwitchLowering(scene, actor, extra);
        break;
    case SWITCH_STATE_RAISING:
        TickSwitchRaising(scene, actor, extra);
        break;
    case SWITCH_STATE_WAIT_EVENT:
        TickSwitchWaitEvent(scene, actor, extra);
        break;
    case SWITCH_STATE_WAIT_PLAYER_GONE:
        TickSwitchWaitPlayerGone(scene, actor, extra);
        break;
    }
}

/**
 * @note Address: 0x80087B0C
 * @note Size: 0x174
 *
 * Variant of TryPickUpItem for a `mover` of kind 6: `target` picks it up when
 * the level allows (flags 0x820 clear), it is not already carrying, `mover`
 * allows it and is within pickup range of the carrier's own target both on
 * the ground plane and in height. Runs the carrier's trigger event when it has
 * one, switches `mover` to animation 8, remembers it and plays the pickup
 * sound (a different one on courses 24-27). Returns whether it picked it up.
 * The third argument is dead.
 */
BOOL HitSwitch(Actor *target, Actor *mover, Vec *moverPos) {
    ModelExtraData *moverExtra = mover->extraData;
    SwitchExtraData *carrierExtra;
    Actor *anchor;
    f32 dz;
    f32 dx;
    f32 anchorY;
    f32 moverY;
    s32 course;

    if (moverExtra->flags & MODEL_REWOUND) {
        return FALSE;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return FALSE;
    }
    if (moverExtra->pose == MOVEMENT_POSE_RESTING) {
        carrierExtra = target->extraData;
        anchor = carrierExtra->platform;
        if (SquareDistXZ(&mover->pos, &anchor->pos) <= 2.25f) {
            anchorY = anchor->pos.y;
            moverY = mover->pos.y;
            if (anchorY - 1.0f < moverY && moverY < 1.0f + anchorY && carrierExtra->state == SWITCH_STATE_IDLE) {
                StartActorEvent(target, SWITCH_EVENT_PRESSED);
                SetMovementPose(mover, MOVEMENT_POSE_CARRIED);
                carrierExtra->rod = mover;
                carrierExtra->state = SWITCH_STATE_LOWERING;
                course = g_levelData->courseIndex;
                if (course == COURSE_HYPNOTRON_1 || (u32) (course - COURSE_HYPNOTRON_2) <= 1 || course == COURSE_HYPNOTRON_4) {
                    PlaySfxAtPositionB(SFX_HYPNOTRON_SWITCH_CATCH, &target->pos, 30.0f);
                } else {
                    PlaySfxAtPositionB(SFX_TECHTRON_SWITCH_CATCH, &target->pos, 30.0f);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x800879C0
 * @note Size: 0x14C
 *
 * Has `carrier` pick `item` up when it is not already holding something,
 * `item` allows it, and `item` is within pickup range of the carrier's
 * target (measured on the ground plane). Runs the carrier's trigger
 * event when it has one, switches `item` to animation 8, links the two
 * and plays the pickup sound (a different one on courses 24-27).
 * Returns whether it picked the item up.
 */
BOOL TryPickUpItem(Actor *carrier, Actor *item) {
    SwitchExtraData *carrierExtra;
    ModelExtraData *itemExtra;
    Actor *target;
    f32 dz;
    f32 dx;
    s32 course;

    if (carrier == NULL || item == NULL) {
        return FALSE;
    }
    itemExtra = item->extraData;
    if (itemExtra->flags & MODEL_REWOUND) {
        return FALSE;
    }
    carrierExtra = carrier->extraData;
    if (carrierExtra->state == SWITCH_STATE_IDLE) {
        target = carrierExtra->platform;
        if (SquareDistXZ(&item->pos, &target->pos) <= 2.25f) {
            StartActorEvent(carrier, SWITCH_EVENT_PRESSED);
            SetMovementPose(item, MOVEMENT_POSE_CARRIED);
            itemExtra->contact = carrier;
            carrierExtra->rod = item;
            carrierExtra->state = SWITCH_STATE_LOWERING;
            course = g_levelData->courseIndex;
            if (course == COURSE_HYPNOTRON_1 || (u32) (course - COURSE_HYPNOTRON_2) <= 1 || course == COURSE_HYPNOTRON_4) {
                PlaySfxAtPositionB(SFX_HYPNOTRON_SWITCH_CATCH, &carrier->pos, 30.0f);
            } else {
                PlaySfxAtPositionB(SFX_TECHTRON_SWITCH_CATCH, &carrier->pos, 30.0f);
            }
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x80087968
 * @note Size: 0x58
 *
 * A 2-case switch on `g_switchList`'s own +0x2 mode byte (`u8`, not
 * `s8`), binding a texture via BindTexture from either its own
 * +0x88 (mode 1) or +0x8A (mode 0) u16 field.
 */
BOOL BindSwitchFirstTexture(Actor *node, void *item) {
    switch (g_switchList.mode) {
    case 1:
        BindTexture(g_switchList.firstTex[0]);
        break;
    case 0:
        BindTexture(g_switchList.firstTex[1]);
        break;
    }
    return 1;
}

/**
 * @note Address: 0x80087910
 * @note Size: 0x58
 *
 * A 2-case switch on `g_switchList`'s own +0x2 mode byte (`u8`, not
 * `s8`), binding a texture via BindTexture from either its own
 * +0x8C (mode 1) or +0x8E (mode 0) u16 field.
 */
BOOL BindSwitchSecondTexture(Actor *node, void *item) {
    switch (g_switchList.mode) {
    case 1:
        BindTexture(g_switchList.secondTex[0]);
        break;
    case 0:
        BindTexture(g_switchList.secondTex[1]);
        break;
    }
    return 1;
}
