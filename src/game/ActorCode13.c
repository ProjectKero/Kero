#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/HitActorCode13.h"
#include "game/Actor.h"
#include "game/RingShapeIndices.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/FireActorMovementEvent.h"
#include "game/StartActorEvent.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/FindNearestShapePoint.h"
#include "game/TickAttachedProjectile.h"
#include "game/TickAttachedProjectileState3.h"
#include "game/CosPoly.h"
#include "game/GetShapeVertexHeight.h"
#include "game/JitteredWaves.h"
#include "game/fn_800851E0.h"
#include "game/FastSqrt.h"
#include "game/Vec3NormalizeH.h"
#include "game/CalcProjectileRange.h"
#include "game/ResetWalkerForLaunch.h"

/**
 * @note Address: 0x80052F14
 * @note Size: 0x1C4
 * @note Match: 98.73% (fuzzy)
 *
 * One of game/DispatchActorHit.c's own subtype-13 hit handlers (real
 * `(target, mover, moverPos)` signature already established by that
 * dispatcher; `moverPos` is a genuine dead argument here - never read).
 *
 * Fails (returns 2) if `g_levelData`'s own `+0x4` word has either of
 * bits 0x800/0x20 set, or if `mover` is NULL. Otherwise reads `mover`'s
 * own `extraData`; if its own `+0x0` byte has bit 0x80 set, returns 0
 * (a no-op skip). Otherwise calls FindNearestShapePoint
 * (target, mover's own position) - fails (returns 2) if it returns
 * negative. On success: `FireActorMovementEvent(mover, 8)`, then initializes
 * `target`'s own `extraData` as an "attached projectile" record: caches
 * `FindNearestShapePoint`'s own return into its own `+0x54`, copies `mover`'s own
 * `extraData->0x18` float into its own `+0x3c`, sets its own `+0x34`/
 * `+0x20` to fixed `-0.5`/`0.0`, resets `target`'s own `+0x14` sentinel
 * to `0xFFFF`, sets the record's own `+0x56` state to 1, stores `mover`
 * into its own `+0x1c`, and copies `mover`'s own position into its own
 * `+0x48/+0x4c/+0x50`.
 *
 * Then compares the squared XZ distance between `target` and `mover`'s
 * positions against the squared radius 2/3 of the record's own `+0x28`
 * field: if the distance is inside it, ORs bit 1 into the record's own
 * `+0x2c` flags, optionally forwards event `1` via `StartActorEvent` (gated on
 * `target->0x10` bit 0x800000) and plays SFX `0x105`; otherwise ORs bit 2,
 * forwards event `2` and plays SFX `0x106` - both via
 * `PlaySfxAtPositionB(id, &target->pos, 20.0f)`. Finally resets `target`'s
 * own `+0x14` shape index again and clears bit `0x4` of `target`'s own
 * `+0x10` word, then returns 1.
 *
 * NonMatching: the constant loads and the distance math schedule a little
 * differently.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed `Actor.extraData`/position
 * fields are unconfirmed - kept as raw offsets, same bar as this
 * file's own sibling hit-handler cluster (game/DispatchActorHit.c). Two
 * sibling functions remain unclaimed in the same original blob
 * (0x80053... region) - not landed this pass.
 */
s32 HitActorCode13(Actor *target, Actor *mover, void *moverPos) {
    u8 *extra;
    u8 *targetExtra;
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
            FireActorMovementEvent(mover, 8);

            targetExtra = (u8 *) target->extraData;
            *(u16 *) (targetExtra + 0x54) = (u16) result;
            *(f32 *) (targetExtra + 0x3c) = *(f32 *) ((u8 *) mover->extraData + 0x18);
            *(f32 *) (targetExtra + 0x34) = -0.5f;
            *(u16 *) ((u8 *) target + 0x14) = lbl_8029BD64;
            *(f32 *) (targetExtra + 0x20) = lbl_8029D994;
            *(u16 *) (targetExtra + 0x56) = 1;
            *(Actor **) (targetExtra + 0x1c) = mover;
            *(Vec *) (targetExtra + 0x48) = mover->pos;

            half = lbl_8029D998 * (*(f32 *) (targetExtra + 0x28) / 3.0f);
            radiusSq = half * half;
            dx = target->pos.x - mover->pos.x;
            dz = target->pos.z - mover->pos.z;
            distSq = dx * dx + dz * dz;

            if (distSq < radiusSq) {
                *(u16 *) (targetExtra + 0x2c) |= 1;
                if (*(u32 *) ((u8 *) target + 0x10) & 0x800000) {
                    StartActorEvent(*(s32 *) ((u8 *) g_scene + 0x44), *(s16 *) ((u8 *) target + 0x18), (void *) target, 1);
                }
                PlaySfxAtPositionB(0x105, &target->pos.x, lbl_8029D9A0);
            } else {
                *(u16 *) (targetExtra + 0x2c) |= 2;
                if (*(u32 *) ((u8 *) target + 0x10) & 0x800000) {
                    StartActorEvent(*(s32 *) ((u8 *) g_scene + 0x44), *(s16 *) ((u8 *) target + 0x18), (void *) target, 2);
                }
                PlaySfxAtPositionB(0x106, &target->pos.x, lbl_8029D9A0);
            }

            *(u16 *) ((u8 *) target + 0x14) = lbl_8029BD64;
            *(u32 *) ((u8 *) target + 0x10) &= ~0x4;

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
 * The per-frame companion to game/HitActorCode13.c's own init: drives the
 * "attached projectile" record (`b`'s own extraData, `sub`) through
 * its own `+0x56` phase state (0-4) and applies a small per-axis
 * jittered wobble to the attached actor (`sub->0x1c`) afterward.
 *
 * State 0: no-op (record not yet armed).
 * State 1: accumulates `sub->0x20` by `delta`; once either of
 * `sub->0x2c`'s own near/far flag bits (set by HitActorCode13) is set,
 * resets `sub->0x20` to 0 and advances to state 2 (retail tests the two
 * bits as two separate branches with the same body).
 * State 2: accumulates `sub->0x20` by `delta`, computes a
 * `CosPoly(sub->0x20 / 0.8)`-based value forwarded to the still-
 * unclaimed `fn_800851E0` (a per-table-entry setter) and to
 * `GetShapeVertexHeight` (blended into the attached actor's own `+0x3c`/
 * `sub->0x4c`, with the actor's Y scale as the weight); once `sub->0x20 >= 0.8`, restarts the timer, caches `sub->0x34` into
 * `sub->0x30` and advances to state 3, dispatching event 3.
 * State 3: delegates entirely to `TickAttachedProjectileState3(a, b, sub)`.
 * State 4: resets `sub->0x20` to 0, `b->0x14` (the shape index) to the
 * cached ring shape index lbl_8029BD60, and the state back to 0.
 *
 * Tail (only if `sub->0x1c`'s attached actor is non-NULL and bit 2 of
 * `sub->0x2c` is set): offsets
 * the attached actor's own position by `b->0x48/+0x4c/+0x50` plus a
 * `SampleJitteredSquareWave(a->0x0, ...)` per axis - the same jitter
 * idiom as game/JitteredWaves.c.
 */
void TickAttachedProjectile(void *a, Actor *b) {
    Actor *attached;
    u8 *sub = (u8 *) b->extraData;
    u16 phase = *(u16 *) (sub + 0x56);

    attached = *(Actor **) (sub + 0x1c);

    switch (phase) {
    case 0:
        break;
    case 1:
        *(f32 *) (sub + 0x20) += *(f32 *) ((u8 *) a + 0x4);
        if (*(u16 *) (sub + 0x2c) & 2) {
            *(f32 *) (sub + 0x20) = lbl_8029D994;
            *(u16 *) (sub + 0x56) = 2;
        } else if (*(u16 *) (sub + 0x2c) & 1) {
            *(f32 *) (sub + 0x20) = lbl_8029D994;
            *(u16 *) (sub + 0x56) = 2;
        }
        break;
    case 2: {
        f32 cosVal;
        void *tableEntry;
        f32 blended;

        *(f32 *) (sub + 0x20) += *(f32 *) ((u8 *) a + 0x4);
        cosVal = CosPoly(*(f32 *) (sub + 0x20) / 0.8f);
        tableEntry = g_scene->shapeTable->entries[b->param2].shape;

        fn_800851E0(sub, tableEntry, *(u16 *) (sub + 0x54), *(f32 *) (sub + 0x34) * cosVal);
        blended = GetShapeVertexHeight(b, *(u16 *) (sub + 0x54));
        blended = b->scale.y * blended + b->pos.y;
        attached->pos.y = blended;
        *(f32 *) (sub + 0x4c) = attached->pos.y;

        if (*(f32 *) (sub + 0x20) >= 0.8f) {
            *(f32 *) (sub + 0x20) = lbl_8029D994;
            *(f32 *) (sub + 0x30) = *(f32 *) (sub + 0x34);
            *(u16 *) (sub + 0x56) = 3;
            if (b->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 3);
            }
        }
        break;
    }
    case 3:
        TickAttachedProjectileState3(a, b, sub);
        break;
    case 4:
        *(f32 *) (sub + 0x20) = lbl_8029D994;
        *(u16 *) ((u8 *) b + 0x14) = lbl_8029BD60;
        *(u16 *) (sub + 0x56) = 0;
        *(u16 *) ((u8 *) b + 0x14) = lbl_8029BD60;
        break;
    }

    if (attached != NULL && (*(u16 *) (sub + 0x2c) & 2)) {
        f32 p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, 1.0f);
        attached->pos.x = *(f32 *) (sub + 0x48) + 0.2f * p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, 1.0f);
        attached->pos.y = *(f32 *) (sub + 0x4c) + 0.2f * p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, 1.0f);
        attached->pos.z = *(f32 *) (sub + 0x50) + 0.2f * p;
    }
}

/**
 * @note Address: 0x80053310
 * @note Size: 0x314
 * @note Match: 92.44% (fuzzy)
 *
 * game/TickAttachedProjectile.c's own state-3 delegate for the "attached
 * projectile" record (`sub`): accumulates `sub->0x20` by `delta`
 * against a fixed 2.0-unit window.
 *
 * Once the window elapses (`sub->0x20 >= 2.0`): resets `sub->0x20`/
 * `sub->0x30` to 0, optionally dispatches event 6, advances the
 * record's own phase to 4 (TickAttachedProjectile's own "finished" state), and
 * returns 1.
 *
 * Otherwise (still mid-window): computes a launch-arc value from
 * `sqrt(20.0 / sub->0x3c)` (FastSqrt, same NR idiom as everywhere
 * else in this cluster) run through `CosPoly`, scales it by
 * `sub->0x30` and the remaining half-window, and forwards it to the
 * same still-unclaimed `fn_800851E0` table setter game/
 * TickAttachedProjectile.c's own state 2 uses. If the record has an attached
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
 * always-computed `g_levelData->0x468`-scaled variant, takes the
 * larger of the two (retail computes the angle-based one twice, reproduced
 * literally), forwards it and the angle to `ResetWalkerForLaunch`, clears the
 * attached-actor field, plays SFX 0x107, and dispatches event 4 or 5
 * depending on `sub->0x2c`'s own near/far flags (gated on `b->0x10` bit
 * 0x800000) before clearing those flags.
 *
 * NonMatching: float register allocation around the sqrt/CosPoly part.
 */
s32 TickAttachedProjectileState3(void *a, Actor *b, void *sub_) {
    u8 *sub = (u8 *) sub_;
    f32 remaining;

    *(f32 *) (sub + 0x20) += *(f32 *) ((u8 *) a + 0x4);
    remaining = lbl_8029D998 - *(f32 *) (sub + 0x20);

    if (remaining < lbl_8029D994) {
        *(f32 *) (sub + 0x20) = lbl_8029D994;
        *(f32 *) (sub + 0x30) = lbl_8029D994;
        if (b->flags & 0x800000) {
            StartActorEvent((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 6);
        }
        *(u16 *) (sub + 0x56) = 4;
        return 1;
    }

    {
        f32 halfRemaining = remaining * 0.5f;
        f32 ratio = lbl_8029D9A0 / *(f32 *) (sub + 0x3c);
        f32 sqrtRatio = FastSqrt(ratio);
        f32 cosVal = CosPoly(*(f32 *) (sub + 0x3c) * sqrtRatio);
        f32 scaled = *(f32 *) (sub + 0x30) * cosVal * halfRemaining;
        void *tableEntry = g_scene->shapeTable->entries[b->param2].shape;
        Actor *attached;

        fn_800851E0(sub, tableEntry, *(u16 *) (sub + 0x54), scaled);

        attached = *(Actor **) (sub + 0x1c);
        if (attached != NULL) {
            f32 blended = GetShapeVertexHeight(b, *(u16 *) (sub + 0x54));

            blended = b->scale.y * blended + b->pos.y;
            attached->pos.y = blended;
            *(f32 *) (sub + 0x4c) = attached->pos.y;
        } else if (!(*(u32 *) ((u8 *) b + 0x10) & 4)) {
            *(f32 *) (sub + 0x24) += *(f32 *) ((u8 *) a + 0x4);
            if (*(f32 *) (sub + 0x24) >= 0.5f) {
                *(u32 *) ((u8 *) b + 0x10) |= 4;
            }
        }

        if (attached != NULL && scaled > lbl_8029D994) {
            u8 *attachedExtra = (u8 *) attached->extraData;
            void *ctx = *(void **) (attachedExtra + 0x110);
            f32 angle;
            f32 speed1, speed2;

            *(f32 *) ((u8 *) ctx + 0x8c) = lbl_8029D994;
            *(Vec *) ((u8 *) ctx + 0x24) = *(Vec *) (attachedExtra + 0xf8);
            NormalizeVec3((u8 *) ctx + 0x24);

            angle = *(f32 *) ((u8 *) ctx + 0xc);
            if (angle >= -1e-07f) {
                angle = -1.0471976f;
                speed1 = CalcProjectileSpeed(lbl_8029D998 * *(f32 *) (sub + 0x28), angle, *(f32 *) (sub + 0x3c));
            } else if (angle < -1.308997f) {
                angle = -1.308997f;
            }

            speed2 = *(f32 *) (sub + 0x44) * *(f32 *) ((u8 *) g_levelData + 0x468);
            speed1 = CalcProjectileSpeed(lbl_8029D998 * *(f32 *) (sub + 0x28), angle, *(f32 *) (sub + 0x3c));
            if (speed2 < speed1) {
                speed2 = speed1;
            }

            ResetWalkerForLaunch((Actor *) attached, 0, speed2, angle);
            *(void **) (sub + 0x1c) = NULL;
            PlaySfxAtPositionB(0x107, &b->pos.x, 60.0f);

            if (b->flags & 0x800000) {
                if (*(u16 *) (sub + 0x2c) & 1) {
                    StartActorEvent((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 4);
                } else if (*(u16 *) (sub + 0x2c) & 2) {
                    StartActorEvent((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 5);
                }
            }
            *(u16 *) (sub + 0x2c) &= ~3;
        }
    }

    return 0;
}
