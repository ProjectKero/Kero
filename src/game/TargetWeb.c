#include <dolphin/types.h>
#include "game/TargetWeb.h"
#include "game/Actor.h"
#include "game/TrampolineExtraData.h"
#include "game/Trampoline.h"
#include <stddef.h>
#include "game/ModelExtraData.h"
#include "game/MotionSweep.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/FrogMovement.h"
#include "game/KeroVM.h"
#include "game/SoundPlayback.h"
#include "game/TrigPoly.h"
#include "game/JitteredWaves.h"
#include "game/FastSqrt.h"
#include "game/Vec3Math.h"
#include "game/ProjectileSweep.h"
#include <dolphin/mtx.h>
#include "game/ActorEvent.h"
#include "game/ActorShape.h"
#include "game/SfxIds.h"
#include "game/MathConstants.h"
#include "game/PsVec.h"
#include "game/PortHooks.h"

/**
 * @note Address: 0x80053624
 * @note Size: 0x40
 *
 * `radius`/`launchPower` feed InitTrampoline's real
 * collision-scale/polynomial logic there, not dead. `actor->subtype` is
 * the same byte ActorTree zero-initializes and
 * OpSetActorSubtype/OpGetActorSubtype read and write; `extraData` is the actor's extra-data record.
 */
void InitTargetWeb(Actor *actor, f32 radius, f32 launchPower) {
    InitTrampoline(actor, radius, launchPower);
    actor->subtype = 0x13;
    ((TrampolineExtraData *) actor->extraData)->state = TARGET_WEB_STATE_RESET;
}

/**
 * @note Address: 0x80053310
 * @note Size: 0x314
 *
 * TickTargetWeb's own state-3 delegate for the "attached
 * projectile" record (`sub`): accumulates `sub->0x20` by `delta`
 * against a fixed 2.0-unit window.
 *
 * Once the window elapses (`sub->0x20 >= 2.0`): resets `sub->0x20`/
 * `sub->0x30` to 0, optionally dispatches TARGET_WEB_EVENT_SETTLED, advances the
 * record's own phase to 4 (TickTargetWeb's own "finished" state), and
 * returns 1.
 *
 * Otherwise (still mid-window): computes a spring oscillation
 * `cos(sub->timer * sqrt(20.0 / sub->mass))` (FastSqrt, same NR idiom as
 * everywhere else in this cluster), scales it by `sub->amplitude` and the
 * remaining half-window, and forwards it to the
 * same `SetSpiderwebSpokeDepth` ring press game/
 * TickTargetWeb's TARGET_WEB_STATE_PRESS uses. If the record has an attached
 * actor, blends its own position via `GetShapeVertexHeight` (same as PRESS);
 * otherwise integrates `sub->0x24` and sets a flag bit on `actor` once it
 * crosses 0.5. Then, if there IS an attached actor and the scaled
 * launch value is positive: copies the attached actor's own extraData
 * direction (`+0xf8`) into its `+0x110` sub-object's `+0x24` and
 * normalizes it, takes the sub-object's `+0xc` component as a launch angle
 * (when it is not below ~0 the angle becomes a fixed -1.047 and a
 * projectile speed is computed from it and discarded; otherwise it is
 * clamped to a -1.309 floor), computes a projectile speed
 * (`CalcProjectileSpeed`) from the angle and a second,
 * always-computed shot.power-scaled variant, takes the
 * larger of the two (the angle-based one is computed twice), forwards it
 * and the angle to `LaunchFrog`, clears the
 * attached-actor field, plays SFX 0x107, and dispatches TARGET_WEB_EVENT_LAUNCH_INNER or TARGET_WEB_EVENT_LAUNCH_OUTER
 * depending on `sub->0x2c`'s own near/far flags (gated on `actor->flags` bit
 * 0x800000) before clearing those flags.
 */
s32 TickTargetWebLaunch(void *scene, Actor *actor, TrampolineExtraData *sub) {
    f32 remaining;

    sub->timer += ((Scene *) scene)->frameDt;
    remaining = 2.0f - sub->timer;

    if (remaining < 0.0f) {
        sub->timer = 0.0f;
        sub->amplitude = 0.0f;
        StartActorEvent(actor, TARGET_WEB_EVENT_SETTLED);
        sub->state = TARGET_WEB_STATE_RESET;
        return 1;
    }

    {
        f32 sqrtRatio;
        f32 cosVal;
        f32 scaled;
        ShapeRecord *tableEntry;
        Actor *attached;

        remaining /= 2.0f;
        sqrtRatio = FastSqrt(20.0f / sub->mass);
        cosVal = CosPoly(sub->timer * sqrtRatio);
        scaled = sub->amplitude * cosVal;
        scaled *= remaining;
        tableEntry = GetActorShape(actor);

        KERO_TWEEN_WEB(sub, tableEntry, scaled);
        SetSpiderwebSpokeDepth(sub, tableEntry, sub->spoke, scaled);

        attached = sub->holder;
        if (attached != NULL) {
            f32 blended = GetShapeVertexHeight(actor, sub->spoke);

            blended = actor->scale.y * blended + actor->pos.y;
            attached->pos.y = blended;
            sub->holderPos.y = attached->pos.y;
        } else if (!(actor->flags & ACTOR_FLAG_SOLID)) {
            sub->idleTimer += ((Scene *) scene)->frameDt;
            if (sub->idleTimer >= 0.5f) {
                actor->flags |= ACTOR_FLAG_SOLID;
            }
        }

        if (attached != NULL && scaled > 0.0f) {
            ModelExtraData *attachedExtra = attached->extraData;
            MotionSweep *ctx = attachedExtra->sweep;
            f32 angle;
            f32 speed1, speed2;

            ctx->sideAccel = 0.0f;
            ctx->anchor = attachedExtra->moveDir;
            NormalizeVec3(&ctx->anchor);

            angle = ctx->angle;
            if (angle >= -1e-07f) {
                angle = -DEG_TO_RAD(60.0f);
                speed1 = CalcProjectileSpeed(2.0f * sub->radius, angle, sub->mass);
            } else if (angle < -DEG_TO_RAD(75.0f)) {
                angle = -DEG_TO_RAD(75.0f);
            }

            speed2 = sub->launchPower * g_levelData->shot.power;
            speed1 = CalcProjectileSpeed(2.0f * sub->radius, angle, sub->mass);
            if (speed2 < speed1) {
                speed2 = speed1;
            }

            LaunchFrog(attached, 0, speed2, angle);
            sub->holder = NULL;
            PlaySfxAtPositionB(SFX_SPIDER_WEB_LAUNCH, &actor->pos, 60.0f);

            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                if (sub->sides & TARGET_WEB_HIT_INNER) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_TO_OFFSET(actor), TARGET_WEB_EVENT_LAUNCH_INNER);
                } else if (sub->sides & TARGET_WEB_HIT_OUTER) {
                    StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_TO_OFFSET(actor), TARGET_WEB_EVENT_LAUNCH_OUTER);
                }
            }
            sub->sides &= ~(TARGET_WEB_HIT_OUTER | TARGET_WEB_HIT_INNER);
        }
    }

    return 0;
}

/**
 * @note Address: 0x800530D8
 * @note Size: 0x238
 *
 * Per-frame update of a scripted web (ACTOR_CODE_TARGET_WEB):
 * TARGET_WEB_STATE_WAIT_LANDING waits for the landing, PRESS presses the spoke
 * down along a cosine for 0.8 s carrying the frog with it, then runs
 * TARGET_WEB_EVENT_PRESSED; LAUNCH launches (TickTargetWebLaunch); RESET puts
 * the web back to rest. A frog held off-centre wobbles while it is held.
 */
void TickTargetWeb(Scene *scene, Actor *actor) {
    Actor *attached;
    TrampolineExtraData *sub = actor->extraData;
    u16 phase = sub->state;

    attached = sub->holder;

    switch (phase) {
    case TARGET_WEB_STATE_IDLE:
        break;
    case TARGET_WEB_STATE_WAIT_LANDING:
        sub->timer += ((Scene *) scene)->frameDt;
        if (sub->sides & TARGET_WEB_HIT_OUTER) {
            sub->timer = 0.0f;
            sub->state = TARGET_WEB_STATE_PRESS;
        } else if (sub->sides & TARGET_WEB_HIT_INNER) {
            sub->timer = 0.0f;
            sub->state = TARGET_WEB_STATE_PRESS;
        }
        break;
    case TARGET_WEB_STATE_PRESS: {
        f32 cosVal;
        void *tableEntry;
        f32 blended;

        sub->timer += ((Scene *) scene)->frameDt;
        cosVal = CosPoly(sub->timer / 0.8f);
        tableEntry = GetActorShape(actor);

        SetSpiderwebSpokeDepth(sub, tableEntry, sub->spoke, sub->depth * cosVal);
        blended = GetShapeVertexHeight(actor, sub->spoke);
        blended = actor->scale.y * blended + actor->pos.y;
        attached->pos.y = blended;
        sub->holderPos.y = attached->pos.y;

        if (sub->timer >= 0.8f) {
            sub->timer = 0.0f;
            sub->amplitude = sub->depth;
            sub->state = TARGET_WEB_STATE_LAUNCH;
            StartActorEvent(actor, TARGET_WEB_EVENT_PRESSED);
        }
        break;
    }
    case TARGET_WEB_STATE_LAUNCH:
        TickTargetWebLaunch(scene, actor, sub);
        break;
    case TARGET_WEB_STATE_RESET:
        sub->timer = 0.0f;
        actor->shapeIndex = g_ringShapeIndex;
        sub->state = TARGET_WEB_STATE_IDLE;
        actor->shapeIndex = g_ringShapeIndex;
        break;
    }

    if (attached != NULL && (sub->sides & TARGET_WEB_HIT_OUTER)) {
        attached->pos.x = sub->holderPos.x + 0.2f * SampleJitteredSquareWave(*(f32 *) scene, 0.0f, 0.0f, 1.0f);
        attached->pos.y = sub->holderPos.y + 0.2f * SampleJitteredSquareWave(*(f32 *) scene, 0.0f, 0.0f, 1.0f);
        attached->pos.z = sub->holderPos.z + 0.2f * SampleJitteredSquareWave(*(f32 *) scene, 0.0f, 0.0f, 1.0f);
    }
}

/* Marks side `side` hit, with its event (the side bit doubles as the
 * TARGET_WEB_EVENT_CATCH_* message) and sound `sfx`. */
static inline void HitTargetWebSide(TrampolineExtraData *targetExtra, s32 side, Actor *target, s32 sfx) {
    targetExtra->sides |= side;
    StartActorEvent(target, side);
    PlaySfxAtPositionB(sfx, &target->pos, 20.0f);
}

/**
 * @note Address: 0x80052F14
 * @note Size: 0x1C4
 *
 * A frog lands on a target web (ACTOR_CODE_TARGET_WEB, Techtron): unless the level is locked or
 * the frog is rewound to a snapshot (MODEL_REWOUND), it is held on the web's nearest spoke (MOVEMENT_POSE_CARRIED),
 * and the web waits for it to land (TARGET_WEB_STATE_WAIT_LANDING). Landing in the inner two thirds of
 * the web runs TARGET_WEB_EVENT_CATCH_INNER and SFX_SPIDER_WEB_CATCH_INNER, further out TARGET_WEB_EVENT_CATCH_OUTER and
 * SFX_SPIDER_WEB_CATCH_OUTER. The course script answers TARGET_WEB_EVENT_CATCH_OUTER by starting the
 * ElectricBall on the frog (StartElectricBall): the shock.
 * The launch that follows scores 30 for the target and 10 otherwise (TARGET_WEB_EVENT_LAUNCH_INNER or TARGET_WEB_EVENT_LAUNCH_OUTER).
 * Returns 1 when caught, 2 when not, 0 to ignore.
 */
s32 HitTargetWeb(Actor *target, Actor *mover, Vec *moverPos) {
    ModelExtraData *extra;
    TrampolineExtraData *targetExtra;
    s32 result;
    f32 half, distSq;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 2;
    }
    if (mover != NULL) {
        extra = mover->extraData;
        if (extra->flags & MODEL_REWOUND) {
            return 0;
        }

        result = FindNearestShapePoint(target, &mover->pos);
        if (result >= 0) {
            SetMovementPose(mover, MOVEMENT_POSE_CARRIED);

            targetExtra = target->extraData;
            targetExtra->spoke = result;
            targetExtra->mass = ((ModelExtraData *) mover->extraData)->scale;
            targetExtra->depth = -0.5f;
            target->shapeIndex = g_ringTargetShapeIndex;
            targetExtra->timer = 0.0f;
            targetExtra->state = TARGET_WEB_STATE_WAIT_LANDING;
            targetExtra->holder = mover;
            targetExtra->holderPos = mover->pos;

            distSq = SquareDistXZ(&target->pos, &mover->pos);
            half = 2.0f * (targetExtra->radius / 3.0f);
            if (distSq < half * half) {
                HitTargetWebSide(targetExtra, TARGET_WEB_HIT_INNER, target, SFX_SPIDER_WEB_CATCH_INNER);
            } else {
                HitTargetWebSide(targetExtra, TARGET_WEB_HIT_OUTER, target, SFX_SPIDER_WEB_CATCH_OUTER);
            }

            target->shapeIndex = g_ringTargetShapeIndex;
            target->flags &= ~ACTOR_FLAG_SOLID;

            return 1;
        }
    }
    return 2;
}
