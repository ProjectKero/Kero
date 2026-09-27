#include <dolphin/types.h>
#include "game/fn_80053310.h"
#include "game/fn_800530D8.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/CosPoly.h"
#include "game/FastSqrt.h"
#include "game/fn_800851B8.h"
#include "game/fn_80134D70.h"
#include "game/Vec3NormalizeH.h"
#include "game/CalcProjectileRange.h"
#include "game/fn_80022108.h"
#include "game/InvokeMarkerCallbackA.h"

extern const f32 lbl_8029D994; /* 0.0f */
extern const f32 lbl_8029D998; /* 2.0f */
extern const f32 lbl_8029D9A0; /* 20.0f */
extern const f32 lbl_8029D9B0; /* 0.5f */
extern const f32 lbl_8029D9B4; /* ~0.0f epsilon */
extern const f32 lbl_8029D9B8; /* -1.047f (-pi/3, fallback launch angle) */
extern const f32 lbl_8029D9BC; /* -1.309f (min launch angle clamp) */
extern const f32 lbl_8029D9C0; /* 60.0f */

extern void fn_800851E0(void *record, void *tableEntry, f32 value);

/**
 * @note Address: 0x80053310
 * @note Size: 0x314
 * @note Match: 82.40% (fuzzy)
 *
 * game/fn_800530D8.c's own state-3 delegate for the "attached
 * projectile" record (`sub`): accumulates `sub->0x20` by `delta`
 * against a fixed 2.0-unit window.
 *
 * Once the window elapses (`sub->0x20 >= 2.0`): resets `sub->0x20`/
 * `sub->0x30` to 0, optionally dispatches event 6, advances the
 * record's own phase to 4 (fn_800530D8's own "finished" state), and
 * returns 1.
 *
 * Otherwise (still mid-window): computes a launch-arc value from
 * `sqrt(20.0 / sub->0x3c)` (FastSqrt, same NR idiom as everywhere
 * else in this cluster) run through `CosPoly`, scales it by
 * `sub->0x30` and the remaining half-window, and forwards it to the
 * same still-unclaimed `fn_800851E0` table setter game/
 * fn_800530D8.c's own state 2 uses. If the record has an attached
 * actor, blends its own position via `fn_800851B8` (same as state 2);
 * otherwise integrates `sub->0x24` and sets a flag bit on `b` once it
 * crosses 0.5. Then, if there IS an attached actor and the scaled
 * launch value is positive: normalizes a direction vector from
 * `g_scene`'s own `+0xf8/+0xfc/+0x100` into `b`'s own extraData
 * `+0x110` sub-object (`fn_80140E6C`), derives a launch angle from
 * its own resulting `+0xc` component (clamped to a `-1.309` floor,
 * or a fixed `-1.047` fallback near zero), computes a projectile
 * speed (`CalcProjectileSpeed`) both from that angle and a second,
 * always-computed `g_levelData->0x468`-scaled variant, takes the
 * larger of the two (retail computes the angle-based one twice - once
 * inside the near-zero fallback branch, discarded, and once more
 * unconditionally - reproduced literally, not simplified), forwards
 * both to `fn_80022108`, clears the attached-actor field, plays SFX
 * 0x107, and dispatches event 4 or 5 depending on `sub->0x2c`'s own
 * near/far flags (gated on `b->0x10` bit 0x800000) before clearing
 * those flags.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed Actor/Scene fields are
 * unconfirmed - kept as raw offsets, same bar as this cluster's other
 * first cuts. NonMatching, honest first cut: control flow/callees/
 * constants confirmed against disasm, exact register/branch shape
 * not chased given the function's size.
 */
s32 fn_80053310(void *a, Actor *b, void *sub_) {
    u8 *sub = (u8 *) sub_;
    f32 delta = *(f32 *) ((u8 *) a + 0x4);
    f32 phase = (*(f32 *) (sub + 0x20) += delta);
    f32 remaining = lbl_8029D998 - phase;

    if (remaining < lbl_8029D994) {
        *(f32 *) (sub + 0x20) = lbl_8029D994;
        *(f32 *) (sub + 0x30) = lbl_8029D994;
        if (b->flags & 0x800000) {
            fn_80134D70((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 6);
        }
        *(u16 *) (sub + 0x56) = 4;
        return 1;
    }

    {
        f32 ratio = lbl_8029D9A0 / *(f32 *) (sub + 0x3c);
        f32 sqrtRatio = FastSqrt(ratio);
        f32 cosVal = CosPoly(*(f32 *) (sub + 0x3c) * sqrtRatio);
        f32 scaled = *(f32 *) (sub + 0x30) * cosVal * (remaining * lbl_8029D9B0);
        s32 tableIdx = *(s16 *) ((u8 *) b + 0x14);
        void *tableEntry = *(void **) ((u8 *) *(void **) ((u8 *) g_scene + 0x4c) + tableIdx * 8 + 8);
        Actor *attached = *(Actor **) (sub + 0x1c);

        fn_800851E0(sub, tableEntry, scaled);

        if (attached != NULL) {
            f32 blended = fn_800851B8(b, *(s16 *) (sub + 0x54));

            blended = *(f32 *) (b + 0x6c) * blended + *(f32 *) (b + 0x3c);
            attached->posY = blended;
            *(f32 *) (sub + 0x4c) = blended;
        } else if (!(*(u32 *) ((u8 *) b + 0x10) & 4)) {
            f32 t = (*(f32 *) (sub + 0x24) += delta);

            if (t >= lbl_8029D9B0) {
                *(u32 *) ((u8 *) b + 0x10) |= 4;
            }
        }

        if (attached != NULL && scaled > lbl_8029D994) {
            void *ctx = *(void **) ((u8 *) b->extraData + 0x110);
            f32 angle;
            f32 speed1, speed2;

            *(f32 *) ((u8 *) ctx + 0x8c) = lbl_8029D994;
            *(s32 *) ((u8 *) ctx + 0x24) = *(s32 *) ((u8 *) g_scene + 0xf8);
            *(s32 *) ((u8 *) ctx + 0x28) = *(s32 *) ((u8 *) g_scene + 0xfc);
            *(s32 *) ((u8 *) ctx + 0x2c) = *(s32 *) ((u8 *) g_scene + 0x100);
            fn_80140E6C(ctx);

            angle = *(f32 *) ((u8 *) ctx + 0xc);
            if (angle < lbl_8029D9B4) {
                angle = lbl_8029D9B8;
                speed1 = CalcProjectileSpeed(lbl_8029D998 * *(f32 *) (sub + 0x28), angle, *(f32 *) (sub + 0x3c));
            } else if (angle < lbl_8029D9BC) {
                angle = lbl_8029D9BC;
            }

            speed2 = *(f32 *) (sub + 0x44) * *(f32 *) ((u8 *) g_levelData + 0x468);
            speed1 = CalcProjectileSpeed(lbl_8029D998 * *(f32 *) (sub + 0x28), angle, *(f32 *) (sub + 0x3c));
            if (speed2 >= speed1) {
                speed1 = speed2;
            }

            fn_80022108(attached, 0, speed1, angle);
            *(void **) (sub + 0x1c) = NULL;
            PlaySfxAtPositionB(0x107, &b->posX, lbl_8029D9C0);

            if (b->flags & 0x800000) {
                if (*(u16 *) (sub + 0x2c) & 1) {
                    fn_80134D70((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 4);
                } else if (*(u16 *) (sub + 0x2c) & 2) {
                    fn_80134D70((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 5);
                }
            }
            *(u16 *) (sub + 0x2c) &= ~3;
        }
    }

    return 0;
}
