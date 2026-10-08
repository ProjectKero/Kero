#include <dolphin/types.h>
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"
#include "game/SharedConstants.h"
#include "game/HitSpiderWeb.h"
#include "game/Actor.h"
#include "game/RingShapeIndices.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/SetMovementPose.h"
#include "game/StartKeroEvent.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/FindNearestShapePoint.h"
#include "game/TickSpiderWeb.h"
#include "game/TickSpiderWebLaunch.h"
#include "game/CosPoly.h"
#include "game/GetShapeVertexHeight.h"
#include "game/JitteredWaves.h"
#include "game/SetSpiderwebSpokeDepth.h"
#include "game/SpiderwebExtraData.h"
#include "game/FastSqrt.h"
#include "game/Vec3NormalizeH.h"
#include "game/CalcProjectileRange.h"
#include "game/ResetWalkerForLaunch.h"


/**
 * @note Address: 0x80052F14
 * @note Size: 0x1C4
 * @note Match: 98.73% (fuzzy)
 *
 * A frog lands on a scripted web (code 0x13): unless the level is locked or
 * the frog is flagged 0x80, it is held on the web's nearest spoke (pose 8),
 * and the web starts its press (state 1). Landing in the inner two thirds of
 * the web runs event 1 and sound 0x105, further out event 2 and sound 0x106.
 * Returns 1 when caught, 2 when not, 0 to ignore.
 *
 * NonMatching: the constant loads and the distance math schedule a little
 * differently.
 */
s32 HitSpiderWeb(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *extra;
    SpiderwebExtraData *targetExtra;
    s32 result;
    f32 half, dx, dz, distSq, radiusSq;

    if (g_levelData->flags & 0x820) {
        return 2;
    }
    if (mover != NULL) {
        extra = (u8 *) mover->extraData;
        if (*(u32 *) extra & 0x80) {
            return 0;
        }

        result = FindNearestShapePoint(target, &mover->pos);
        if (result >= 0) {
            SetMovementPose(mover, 8);

            targetExtra = target->extraData;
            targetExtra->spoke = (u16) result;
            targetExtra->mass = ((RenderSlotExtraData *) mover->extraData)->scale;
            targetExtra->depth = -0.5f;
            target->shapeIndex = g_ringTargetShapeIndex;
            targetExtra->timer = 0.0f;
            targetExtra->state = 1;
            targetExtra->holder = mover;
            targetExtra->holderPos = mover->pos;

            half = 2.0f * (targetExtra->radius / 3.0f);
            radiusSq = half * half;
            dx = target->pos.x - mover->pos.x;
            dz = target->pos.z - mover->pos.z;
            distSq = dx * dx + dz * dz;

            if (distSq < radiusSq) {
                targetExtra->sides |= 1;
                if (target->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, target->eventIndex, (void *) target, 1);
                }
                PlaySfxAtPositionB(0x105, &target->pos, 20.0f);
            } else {
                targetExtra->sides |= 2;
                if (target->flags & ACTOR_FLAG_HAS_EVENT) {
                    StartKeroEvent(g_scene->vm, target->eventIndex, (void *) target, 2);
                }
                PlaySfxAtPositionB(0x106, &target->pos, 20.0f);
            }

            target->shapeIndex = g_ringTargetShapeIndex;
            target->flags &= ~ACTOR_FLAG_SOLID;

            return 1;
        }
    }
    return 2;
}

/**
 * @note Address: 0x800530D8
 * @note Size: 0x238
 * @note Match: 100.00% (fuzzy)
 *
 * Per-frame update of a scripted web (code 0x13): state 1 waits for the
 * landing, 2 presses the spoke down along a cosine for 0.8 s carrying the
 * frog with it, then runs event 3; 3 launches (TickSpiderWebLaunch); 4 puts
 * the web back to rest. A frog held off-centre wobbles while it is held.
 */
void TickSpiderWeb(void *a, Actor *b) {
    Actor *attached;
    SpiderwebExtraData *sub = b->extraData;
    u16 phase = sub->state;

    attached = sub->holder;

    switch (phase) {
    case 0:
        break;
    case 1:
        sub->timer += ((Scene *) a)->frameDt;
        if (sub->sides & 2) {
            sub->timer = 0.0f;
            sub->state = 2;
        } else if (sub->sides & 1) {
            sub->timer = 0.0f;
            sub->state = 2;
        }
        break;
    case 2: {
        f32 cosVal;
        void *tableEntry;
        f32 blended;

        sub->timer += ((Scene *) a)->frameDt;
        cosVal = CosPoly(sub->timer / 0.8f);
        tableEntry = g_scene->shapeTable->entries[b->param2].shape;

        SetSpiderwebSpokeDepth(sub, tableEntry, sub->spoke, sub->depth * cosVal);
        blended = GetShapeVertexHeight(b, sub->spoke);
        blended = b->scale.y * blended + b->pos.y;
        attached->pos.y = blended;
        sub->holderPos.y = attached->pos.y;

        if (sub->timer >= 0.8f) {
            sub->timer = 0.0f;
            sub->amplitude = sub->depth;
            sub->state = 3;
            if (b->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, b->eventIndex, b, 3);
            }
        }
        break;
    }
    case 3:
        TickSpiderWebLaunch(a, b, sub);
        break;
    case 4:
        sub->timer = 0.0f;
        b->shapeIndex = g_ringShapeIndex;
        sub->state = 0;
        b->shapeIndex = g_ringShapeIndex;
        break;
    }

    if (attached != NULL && (sub->sides & 2)) {
        attached->pos.x = sub->holderPos.x + 0.2f * SampleJitteredSquareWave(*(f32 *) a, 0.0f, 0.0f, 1.0f);
        attached->pos.y = sub->holderPos.y + 0.2f * SampleJitteredSquareWave(*(f32 *) a, 0.0f, 0.0f, 1.0f);
        attached->pos.z = sub->holderPos.z + 0.2f * SampleJitteredSquareWave(*(f32 *) a, 0.0f, 0.0f, 1.0f);
    }
}

/**
 * @note Address: 0x80053310
 * @note Size: 0x314
 * @note Match: 94.77% (fuzzy)
 *
 * game/TickSpiderWeb.c's own state-3 delegate for the "attached
 * projectile" record (`sub`): accumulates `sub->0x20` by `delta`
 * against a fixed 2.0-unit window.
 *
 * Once the window elapses (`sub->0x20 >= 2.0`): resets `sub->0x20`/
 * `sub->0x30` to 0, optionally dispatches event 6, advances the
 * record's own phase to 4 (TickSpiderWeb's own "finished" state), and
 * returns 1.
 *
 * Otherwise (still mid-window): computes a launch-arc value from
 * `sqrt(20.0 / sub->0x3c)` (FastSqrt, same NR idiom as everywhere
 * else in this cluster) run through `CosPoly`, scales it by
 * `sub->0x30` and the remaining half-window, and forwards it to the
 * same `SetSpiderwebSpokeDepth` ring press game/
 * TickSpiderWeb.c's own state 2 uses. If the record has an attached
 * actor, blends its own position via `GetShapeVertexHeight` (same as state 2);
 * otherwise integrates `sub->0x24` and sets a flag bit on `b` once it
 * crosses 0.5. Then, if there IS an attached actor and the scaled
 * launch value is positive: copies the attached actor's own extraData
 * direction (`+0xf8`) into its `+0x110` sub-object's `+0x24` and
 * normalizes it, takes the sub-object's `+0xc` component as a launch angle
 * (when it is not below ~0 the angle becomes a fixed -1.047 and a
 * projectile speed is computed from it and discarded; otherwise it is
 * clamped to a -1.309 floor), computes a projectile speed
 * (`CalcProjectileSpeed`) from the angle and a second,
 * always-computed shot.power-scaled variant, takes the
 * larger of the two (retail computes the angle-based one twice, reproduced
 * literally), forwards it and the angle to `ResetWalkerForLaunch`, clears the
 * attached-actor field, plays SFX 0x107, and dispatches event 4 or 5
 * depending on `sub->0x2c`'s own near/far flags (gated on `b->0x10` bit
 * 0x800000) before clearing those flags.
 *
 * NonMatching: float register allocation around the sqrt/CosPoly part.
 */
s32 TickSpiderWebLaunch(void *a, Actor *b, SpiderwebExtraData *sub) {
    f32 remaining;

    sub->timer += ((Scene *) a)->frameDt;
    remaining = 2.0f - sub->timer;

    if (remaining < 0.0f) {
        sub->timer = 0.0f;
        sub->amplitude = 0.0f;
        if (b->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, b->eventIndex, b, 6);
        }
        sub->state = 4;
        return 1;
    }

    {
        f32 halfRemaining = remaining * 0.5f;
        f32 ratio = 20.0f / sub->mass;
        f32 sqrtRatio = FastSqrt(ratio);
        f32 cosVal = CosPoly(sub->mass * sqrtRatio);
        f32 scaled = sub->amplitude * cosVal * halfRemaining;
        void *tableEntry = g_scene->shapeTable->entries[b->param2].shape;
        Actor *attached;

        SetSpiderwebSpokeDepth(sub, tableEntry, sub->spoke, scaled);

        attached = sub->holder;
        if (attached != NULL) {
            f32 blended = GetShapeVertexHeight(b, sub->spoke);

            blended = b->scale.y * blended + b->pos.y;
            attached->pos.y = blended;
            sub->holderPos.y = attached->pos.y;
        } else if (!(b->flags & ACTOR_FLAG_SOLID)) {
            sub->idleTimer += ((Scene *) a)->frameDt;
            if (sub->idleTimer >= 0.5f) {
                b->flags |= ACTOR_FLAG_SOLID;
            }
        }

        if (attached != NULL && scaled > 0.0f) {
            u8 *attachedExtra = (u8 *) attached->extraData;
            MotionSweep *ctx = ((RenderSlotExtraData *) attachedExtra)->sweep;
            f32 angle;
            f32 speed1, speed2;

            ctx->sideAccel = 0.0f;
            ctx->anchor = ((RenderSlotExtraData *) attachedExtra)->unkF8;
            NormalizeVec3(&ctx->anchor);

            angle = ctx->angle;
            if (angle >= -1e-07f) {
                angle = -1.0471976f;
                speed1 = CalcProjectileSpeed(2.0f * sub->radius, angle, sub->mass);
            } else if (angle < -1.308997f) {
                angle = -1.308997f;
            }

            speed2 = sub->launchPower * g_levelData->shot.power;
            speed1 = CalcProjectileSpeed(2.0f * sub->radius, angle, sub->mass);
            if (speed2 < speed1) {
                speed2 = speed1;
            }

            ResetWalkerForLaunch((Actor *) attached, 0, speed2, angle);
            sub->holder = NULL;
            PlaySfxAtPositionB(0x107, &b->pos, 60.0f);

            if (b->flags & ACTOR_FLAG_HAS_EVENT) {
                if (sub->sides & 1) {
                    StartKeroEvent(g_scene->vm, b->eventIndex, b, 4);
                } else if (sub->sides & 2) {
                    StartKeroEvent(g_scene->vm, b->eventIndex, b, 5);
                }
            }
            sub->sides &= ~3;
        }
    }

    return 0;
}
