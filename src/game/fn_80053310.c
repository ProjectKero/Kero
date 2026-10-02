#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/fn_80053310.h"
#include "game/TickAttachedProjectile.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/CosPoly.h"
#include "game/FastSqrt.h"
#include "game/GetShapeVertexHeight.h"
#include "game/StartActorEvent.h"
#include "game/Vec3NormalizeH.h"
#include "game/CalcProjectileRange.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_800851E0.h"

extern const f32 lbl_8029D9B0; /* 0.5f */
extern const f32 lbl_8029D9B4; /* ~0.0f epsilon */
extern const f32 lbl_8029D9B8; /* -1.047f (-pi/3, fallback launch angle) */
extern const f32 lbl_8029D9BC; /* -1.309f (min launch angle clamp) */
extern const f32 lbl_8029D9C0; /* 60.0f */

/**
 * @note Address: 0x80053310
 * @note Size: 0x314
 * @note Match: 95.74% (fuzzy)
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
s32 fn_80053310(void *a, Actor *b, void *sub_) {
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
        f32 halfRemaining = remaining * lbl_8029D9B0;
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
            if (*(f32 *) (sub + 0x24) >= lbl_8029D9B0) {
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
            if (angle >= lbl_8029D9B4) {
                angle = lbl_8029D9B8;
                speed1 = CalcProjectileSpeed(lbl_8029D998 * *(f32 *) (sub + 0x28), angle, *(f32 *) (sub + 0x3c));
            } else if (angle < lbl_8029D9BC) {
                angle = lbl_8029D9BC;
            }

            speed2 = *(f32 *) (sub + 0x44) * *(f32 *) ((u8 *) g_levelData + 0x468);
            speed1 = CalcProjectileSpeed(lbl_8029D998 * *(f32 *) (sub + 0x28), angle, *(f32 *) (sub + 0x3c));
            if (speed2 < speed1) {
                speed2 = speed1;
            }

            ResetWalkerForLaunch((Actor *) attached, 0, speed2, angle);
            *(void **) (sub + 0x1c) = NULL;
            PlaySfxAtPositionB(0x107, &b->pos.x, lbl_8029D9C0);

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
