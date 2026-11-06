#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/DistSqXZ.h"
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "game/ActorCode.h"
#include "game/SpinSwitchConfig.h"
#include "game/SpinSwitch.h"
#include "game/Actor.h"
#include "game/SpinSwitchExtraData.h"
#include "game/AnimationNodeState.h"
#include "game/AnimationNodeOps.h"
#include "game/ActorMovement.h"
#include "game/GameState.h"
#include "game/SoundPlayback.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/CarryExtraData.h"
#include "game/RenderPipeline.h"
#include "game/CameraMatrices.h"
#include "game/EasingAndBasis.h"
#include "game/Mtx44.h"
#include "game/Vec3Math.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AllocAnimationNode.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

SpinSwitchConfig g_spinSwitchConfig;

/**
 * @note Address: 0x8004F478
 * @note Size: 0x200
 * @note Match: 100%
 *
 * Sets up a spin switch and its base: allocates both extra data blocks,
 * parents the base to the switch, copies the switch's rotation basis and
 * height, and stores the base and `launchSpeed` (the speed a hit launches the
 * player at). Both draw through their keyframe texture callbacks. Then it
 * gives each a motion marker child (stored in markerB and markerC)
 * keyed with the marker kinds and scales from g_spinSwitchConfig. Returns
 * `spinSwitch`; `unused` is never read.
 */
Actor *InitSpinSwitch(Actor *unused, Actor *spinSwitch, Actor *base, f32 launchSpeed) {
    SpinSwitchExtraData *extraData;
    Actor *newActor1;

    InitCtxSubtypeAndAllocExtraData(spinSwitch, ACTOR_CODE_SPIN_SWITCH);
    extraData = spinSwitch->extraData;
    InitCtxSubtypeAndAllocExtraData(base, ACTOR_CODE_SPIN_SWITCH_BASE);

    base->parent = spinSwitch;

    extraData->state = SPIN_SWITCH_STATE_IDLE;
    extraData->flags = 0;

    extraData->basis[0].x = spinSwitch->rot[0].x;
    extraData->basis[0].y = spinSwitch->rot[0].y;
    extraData->basis[0].z = spinSwitch->rot[0].z;
    extraData->basis[1].x = spinSwitch->rot[1].x;
    extraData->basis[1].y = spinSwitch->rot[1].y;
    extraData->basis[1].z = spinSwitch->rot[1].z;
    extraData->basis[2].x = spinSwitch->rot[2].x;
    extraData->basis[2].y = spinSwitch->rot[2].y;
    extraData->basis[2].z = spinSwitch->rot[2].z;
    extraData->homeY = spinSwitch->pos.y;

    extraData->partner = base;
    extraData->launchSpeed = launchSpeed;

    spinSwitch->callback = BindSpinSwitchKeyframeTextureViaLink;
    base->callback = BindSpinSwitchKeyframeTexture;

    spinSwitch->flags |= ACTOR_FLAG_NO_FADE;
    base->flags |= ACTOR_FLAG_NO_FADE;

    newActor1 = AllocAnimationNode(spinSwitch, ANIMATION_KIND_TEXTURE_KEYFRAMES, ANIMATION_EASING_LINEAR);
    ResetTextureKeyframes(newActor1);
    AppendTextureKeyframe(newActor1, g_spinSwitchConfig.actors[0]->shapeIndex, g_spinSwitchConfig.scale, 0);
    AppendTextureKeyframe(newActor1, g_spinSwitchConfig.actors[1]->shapeIndex,
                2.0f * g_spinSwitchConfig.scale, 0);
    extraData->markerB = newActor1;

    base = AllocAnimationNode(base, ANIMATION_KIND_TEXTURE_KEYFRAMES, ANIMATION_EASING_LINEAR);
    ResetTextureKeyframes(base);
    AppendTextureKeyframe(base, g_spinSwitchConfig.actors[2]->shapeIndex, g_spinSwitchConfig.scale, 0);
    AppendTextureKeyframe(base, g_spinSwitchConfig.actors[3]->shapeIndex,
                2.0f * g_spinSwitchConfig.scale, 0);
    AppendTextureKeyframe(base, g_spinSwitchConfig.actors[4]->shapeIndex,
                3.0f * g_spinSwitchConfig.scale, 0);
    extraData->markerC = base;

    SetTextureKeyframeFlags(extraData->markerB, 1);
    SetTextureKeyframeFlags(extraData->markerC, 1);

    return spinSwitch;
}

/* TickSpinSwitch, SPIN_SWITCH_STATE_TURN_OUT. */
static inline void TickSpinSwitchTurnOut(Scene *scene, Actor *actor, SpinSwitchExtraData *extra) {
    Mtx44 turnOut;
    Vec point;
    Actor *hitter = extra->hitter;
    f32 t;
    f32 ease;

    extra->timer += scene->frameDt;
    t = extra->timer / g_spinSwitchConfig.turnDuration;
    if (t >= 1.0f) {
        StartActorEvent(actor, SPIN_SWITCH_EVENT_TURNED);
        extra->timer = 0.0f;
        extra->state = SPIN_SWITCH_STATE_PAUSE;
        return;
    }
    ease = EvaluateEasingCurve(3, extra->timer, g_spinSwitchConfig.turnDuration);
    actor->pos.y = -(g_spinSwitchConfig.swingAngles[3] * ease - extra->homeY);
    hitter->pos.y = -(g_spinSwitchConfig.swingAngles[3] * ease - extra->homeY);
    RotYToMtx44(turnOut, extra->swing * ease);
    RotateVectors(turnOut, actor->rot, extra->basis, 3);
    actor->pos.y = -(g_spinSwitchConfig.swingAngles[3] * ease - extra->homeY);
    SubVec(&point, &extra->hitPos, &actor->pos);
    RotatePoint(&point, &point, turnOut);
    AddVec(&point, &point, &actor->pos);
    hitter->pos = point;
    RotateVectors(turnOut, hitter->rot, extra->hitBasis, 3);
    hitter->pos.y = -(g_spinSwitchConfig.swingAngles[3] * ease - extra->homeY);
}

/* TickSpinSwitch, SPIN_SWITCH_STATE_PAUSE. */
static inline void TickSpinSwitchPause(Scene *scene, Actor *actor, SpinSwitchExtraData *extra) {
    extra->timer += scene->frameDt;
    if (extra->timer >= 0.3f) {
        extra->timer = 0.0f;
        extra->state = SPIN_SWITCH_STATE_RISE;
    }
}

/* TickSpinSwitch, SPIN_SWITCH_STATE_RISE. */
static inline void TickSpinSwitchRise(Scene *scene, Actor *actor, SpinSwitchExtraData *extra) {
    Actor *hitter;
    f32 t;
    f32 ease;

    extra->timer += scene->frameDt;
    t = extra->timer / g_spinSwitchConfig.riseDuration;
    hitter = g_levelData->player;
    if (t > 0.6 && hitter != NULL) {
        MotionSweep *sweep = ((ModelExtraData *) hitter->extraData)->sweep;

        sweep->anchor.x = hitter->rot[2].x;
        sweep->anchor.y = 0.0f;
        sweep->anchor.z = hitter->rot[2].z;
        NormalizeVec3(&sweep->anchor);
        ResetWalkerForLaunch(hitter, 0, extra->launchSpeed, -1.2217306f);
    }
    if (t >= 1.0f) {
        StartActorEvent(actor, SPIN_SWITCH_EVENT_RISEN);
        actor->pos.y = extra->homeY;
        extra->timer = 0.0f;
        extra->state = SPIN_SWITCH_STATE_TURN_BACK;
        return;
    }
    ease = 1.0f - EvaluateEasingCurve(2, extra->timer, g_spinSwitchConfig.riseDuration);
    actor->pos.y = -(g_spinSwitchConfig.swingAngles[3] * ease - extra->homeY);
    hitter->pos.y = -(g_spinSwitchConfig.swingAngles[3] * ease - extra->homeY);
}

/* TickSpinSwitch, SPIN_SWITCH_STATE_TURN_BACK. */
static inline void TickSpinSwitchTurnBack(Scene *scene, Actor *actor, SpinSwitchExtraData *extra) {
    Mtx44 turnHome;
    f32 t;

    extra->timer += scene->frameDt;
    t = extra->timer / g_spinSwitchConfig.turnBackDuration;
    if (t >= 1.0f) {
        StartActorEvent(actor, SPIN_SWITCH_EVENT_TURNED_BACK);
        SetTextureKeyframeFlags(extra->markerB, 1);
        SetTextureKeyframeFlags(extra->markerC, 1);
        actor->rot[0] = extra->basis[0];
        actor->rot[1] = extra->basis[1];
        actor->rot[2] = extra->basis[2];
        extra->timer = 0.0f;
        extra->state = SPIN_SWITCH_STATE_IDLE;
        return;
    }
    t = EvaluateEasingCurve(1, extra->timer, g_spinSwitchConfig.turnBackDuration);
    RotYToMtx44(turnHome, extra->swing * (1.0f - t));
    RotateVectors(turnHome, actor->rot, extra->basis, 3);
}

/**
 * @note Address: 0x8004F024
 * @note Size: 0x454
 * @note Match: 100%
 *
 * Per-frame update of a code 0x11 actor, the main half of the pair
 * InitSpinSwitch makes (the code 0x16 partner is what a mover hits to start
 * it; what the pair is in the game is not identified yet). `state` runs
 * 0 idle, 1 the actor turns about Y by its swing angle while sinking and
 * carries the player that hit it round with it, 2 a short pause, 3 it rises
 * back while the player is launched along its own facing (a walker launch)
 * and 4 it turns back to its starting basis. The durations come from
 * g_spinSwitchConfig and the actor's event is started at the end of each phase.
 */
void TickSpinSwitch(Scene *scene, Actor *actor) {
    SpinSwitchExtraData *extra = actor->extraData;
    AnimationNodeState *markerExtra = extra->partner->child->extraData;

    if (markerExtra->u.keys.index == 0) {
        markerExtra->u.keys.timer = markerExtra->u.keys.thresholds[0];
    }
    switch (extra->state) {
    case SPIN_SWITCH_STATE_TURN_OUT:
        TickSpinSwitchTurnOut(scene, actor, extra);
        break;
    case SPIN_SWITCH_STATE_PAUSE:
        TickSpinSwitchPause(scene, actor, extra);
        break;
    case SPIN_SWITCH_STATE_IDLE:
        break;
    case SPIN_SWITCH_STATE_RISE:
        TickSpinSwitchRise(scene, actor, extra);
        break;
    case SPIN_SWITCH_STATE_TURN_BACK:
        TickSpinSwitchTurnBack(scene, actor, extra);
        break;
    }
}

/**
 * @note Address: 0x8004EFE8
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Sibling of BindSpinSwitchKeyframeTexture: binds texture slot 0 the same
 * way, but through one extra level of indirection - the texture cache
 * index comes from the extra data of `actor`'s markerB. Always returns 1.
 */
BOOL BindSpinSwitchKeyframeTextureViaLink(Actor *actor, void *item) {
    SpinSwitchExtraData *extraData = actor->extraData;
    Actor *sub = extraData->markerB;
    AnimationNodeState *subExtraData = sub->extraData;
    SetTexObjByIndex(0, subExtraData->u.keys.out0);
    return 1;
}

/**
 * @note Address: 0x8004EFB0
 * @note Size: 0x38
 * @note Match: 100%
 *
 * The draw hook InitSpinSwitch gives the Spin Switch base (code 0x16): binds texture
 * slot 0 to the current item texture (u.keys.out0) of the texture keyframe
 * child InitSpinSwitch hung on it (Actor.child, the AllocAnimationNode
 * kind 0x11 actor). Always returns 1.
 */
BOOL BindSpinSwitchKeyframeTexture(Actor *actor, void *item) {
    Actor *sub = actor->child;
    AnimationNodeState *extraData = sub->extraData;
    SetTexObjByIndex(0, extraData->u.keys.out0);
    return 1;
}

/**
 * @note Address: 0x8004ED54
 * @note Size: 0x25C
 * @note Match: 100%
 *
 * Hit handler of a subtype 0x11 `target`. Takes the mover in (a kind-14
 * carriable within range on the ground plane, level flags 0x820 clear):
 * puts it in animation 8, makes the level's player its rider, notes which
 * side of the target's first basis row the player stands on (flag 1 or 2
 * and a random swing amount from g_spinSwitchConfig, negated for the second side),
 * runs the target's trigger event, marks it taken (state 1), enables both
 * parts, remembers where the mover was and its basis, and plays a sound.
 * Returns whether it took the mover. `moverPos` is dead.
 */
s32 HitSpinSwitch(Actor *target, Actor *mover, Vec *moverPos) {
    SpinSwitchExtraData *extra = target->extraData;
    Vec axis;
    f32 dz;
    f32 dx;
    f32 side;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if (((CarriedExtraData *) mover->extraData)->kind == 0xE) {
        if (DistSqXZ(&target->pos, &mover->pos) < 4.84f) {
            SetMovementPose(mover, MOVEMENT_POSE_CARRIED);
            extra->hitter = g_levelData->player;
            extra->timer = 0.0f;
            axis.x = target->rot[0].x;
            axis.y = target->rot[0].y;
            axis.z = target->rot[0].z;
            side = -DotVec(&axis, &target->pos) + DotVec(&axis, &extra->hitter->pos);
            if (side < 0.0f) {
                extra->flags |= SPIN_SWITCH_FLAG_HIT_FROM_A;
                extra->swing = g_spinSwitchConfig.swingAngles[MTRandomSmall() & 3];
            } else {
                extra->flags |= SPIN_SWITCH_FLAG_HIT_FROM_B;
                extra->swing = -g_spinSwitchConfig.swingAngles[MTRandomSmall() & 3];
            }
            StartActorEvent(target, SPIN_SWITCH_EVENT_HIT);
            extra->state = SPIN_SWITCH_STATE_TURN_OUT;
            ((AnimationNodeState *) extra->markerB->extraData)->u.keys.flags &= ~ANIM_KEYS_FLAG_PAUSED;
            ((AnimationNodeState *) extra->markerC->extraData)->u.keys.flags &= ~ANIM_KEYS_FLAG_PAUSED;
            extra->hitPos.x = mover->pos.x;
            extra->hitPos.y = mover->pos.y;
            extra->hitPos.z = mover->pos.z;
            StartActorEvent(target, SPIN_SWITCH_EVENT_HIT);
            PlaySfxAtPositionB(SFX_SPIN_SWITCH_HIT, &target->pos, 40.0f);
            extra->hitBasis[0] = mover->rot[0];
            extra->hitBasis[1] = mover->rot[1];
            extra->hitBasis[2] = mover->rot[2];
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x8004EAE8
 * @note Size: 0x26C
 * @note Match: 100%
 *
 * Hit handler of code 0x16, the partner InitSpinSwitch makes for a code 0x11
 * actor (its parent). A mover in state 14 within 2.2 units of the pair
 * sets it off: the mover gets movement event 8, the pair remembers the
 * level's player and the mover's position and basis, notes on which side
 * (flag 1 or 2, by the sign of the mover's offset along the pair's own
 * first basis row) it was hit, picks a random swing size from
 * g_spinSwitchConfig.swingAngles (negated for the second side), starts the pair's event
 * and switches the two markers' flag 1 off. Returns 1 when it triggered.
 */
s32 HitSpinSwitchBase(Actor *target, Actor *mover, Vec *moverPos) {
    u8 moverState = ((ModelExtraData *) mover->extraData)->pose;
    SpinSwitchExtraData *extra;
    Actor *owner;

    if (moverState == 0xE) {
        owner = target->parent;
        extra = owner->extraData;
        if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
            return 0;
        }
        if (moverState == 0xE) {
            f32 dz;
            f32 dx;

            if (DistSqXZ(&owner->pos, &mover->pos) < 4.84f) {
                Vec heading;

                SetMovementPose(mover, MOVEMENT_POSE_CARRIED);
                extra->hitter = g_levelData->player;
                extra->timer = 0.0f;
                heading.x = owner->rot[0].x;
                heading.y = owner->rot[0].y;
                heading.z = owner->rot[0].z;
                if (-DotVec(&heading, &owner->pos) + DotVec(&heading, &extra->hitter->pos) < 0.0f) {
                    extra->flags |= SPIN_SWITCH_FLAG_HIT_FROM_A;
                    extra->swing = g_spinSwitchConfig.swingAngles[MTRandomSmall() & 3];
                } else {
                    extra->flags |= SPIN_SWITCH_FLAG_HIT_FROM_B;
                    extra->swing = -g_spinSwitchConfig.swingAngles[MTRandomSmall() & 3];
                }
                StartActorEvent(owner, SPIN_SWITCH_EVENT_HIT);
                extra->state = SPIN_SWITCH_STATE_TURN_OUT;
                ((AnimationNodeState *) extra->markerB->extraData)->u.keys.flags &= ~ANIM_KEYS_FLAG_PAUSED;
                ((AnimationNodeState *) extra->markerC->extraData)->u.keys.flags &= ~ANIM_KEYS_FLAG_PAUSED;
                extra->hitPos.x = mover->pos.x;
                extra->hitPos.y = mover->pos.y;
                extra->hitPos.z = mover->pos.z;
                StartActorEvent(owner, SPIN_SWITCH_EVENT_HIT);
                PlaySfxAtPositionB(SFX_SPIN_SWITCH_HIT, &owner->pos, 40.0f);
                extra->hitBasis[0] = mover->rot[0];
                extra->hitBasis[1] = mover->rot[1];
                extra->hitBasis[2] = mover->rot[2];
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

/**
 * @note Address: 0x8004EA90
 * @note Size: 0x58
 * @note Match: 100%
 *
 * Initializes g_spinSwitchConfig: swingAngles[0..2] = pi/2, then 1.2/1.0/0.2/1.5 in
 * swingAngles[3]/turnDuration/riseDuration/turnBackDuration, the five actor
 * handles, and `scale` and `unused30`. Called by OpInitSpinSwitchConfig with five
 * g_actorTable entries.
 */
void InitSpinSwitchConfig(Actor *actor0, Actor *actor1, f32 scale, Actor *actor2, Actor *actor3, Actor *actor4, f32 unused30) {
    g_spinSwitchConfig.swingAngles[3] = 1.2f;
    g_spinSwitchConfig.turnDuration = 1.0f;
    g_spinSwitchConfig.riseDuration = 0.2f;
    g_spinSwitchConfig.turnBackDuration = 1.5f;
    g_spinSwitchConfig.swingAngles[2] = g_spinSwitchConfig.swingAngles[1] = g_spinSwitchConfig.swingAngles[0] = 1.5707964f;
    g_spinSwitchConfig.actors[0] = actor0;
    g_spinSwitchConfig.actors[1] = actor1;
    g_spinSwitchConfig.actors[2] = actor2;
    g_spinSwitchConfig.actors[3] = actor3;
    g_spinSwitchConfig.actors[4] = actor4;
    g_spinSwitchConfig.scale = scale;
    g_spinSwitchConfig.unused30 = unused30;
}
