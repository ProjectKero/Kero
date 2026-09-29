#include <dolphin/types.h>
#include "game/fn_80053664.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_800224DC.h"
#include "game/fn_80042AE8.h"
#include "game/fn_80134D70.h"
#include "game/MTRandom.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MathConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80053664
 * @note Size: 0x30C
 * @note Match: 73.03% (fuzzy)
 *
 * One of game/fn_8003E43C.c's own subtype hit handlers (subtype 4;
 * real `(target, mover, moverPos)` signature already established by
 * that dispatcher - `moverPos` is a genuine dead argument here, never
 * read).
 *
 * Fails (returns 0) if `mover`'s own `extraData->0x0` bit `0x80` is
 * set, or `g_levelData->0x4` has bits `0x820` set, or `target`'s own
 * `extraData->0x34` (u16) is already non-zero, or `mover`'s own
 * `extraData->0x7a` state isn't 6, 14, or 15. Otherwise:
 * `fn_800224DC(mover, 8)`, computes a normalized rotation axis (a real
 * Gekko paired-single cross-product shuffle between `mover`'s and
 * `target`'s own position deltas and `g_unitAxes[1]`, same idiom as
 * game/UpdateCorridorFollowMovementStates.c's own documented cross-product
 * block) into `target`'s own `+0x28/+0x2c/+0x30`, then picks a base
 * angle (+-pi/2, via a dot-product-style sign test against `target`'s
 * own `+0x44/+0x48/+0x4c` and the cross-product's own pre-normalize
 * value) and adds a random jitter (`(MTRandomSmall() % 5) *
 * fn_80042AE8()` degrees, converted to radians) to it, storing the
 * result into `target->0x24`. Forwards event 1 to `target` (flags bit
 * `0x100` gate), then overwrites a large block of `target`'s own
 * `extraData` fields (`+0x6c/+0x70/+0x74/+0x78/+0x7c/+0x80/+0x84/+0x88/
 * +0x8c` from `target`'s own pre-overwrite `+0x48/+0x4c/+0x50/+0x54/
 * +0x58/+0x5c/+0x60/+0x64/+0x68`, and `+0x90/+0x94/+0x98/+0x9c/+0xa0/
 * +0xa4/+0xa8/+0xac/+0xb0/+0xb4/+0xb8/+0xbc` from `mover`'s own
 * `+0x38..+0x64`), sets `target->0x20` to 0.0f, sets flag bit `0x1` on
 * `target->0x36`, caches `mover` into `target->0x1c`, sets
 * `target->0x34` to `0x11c`, plays SFX `0x11c` at `mover`'s own
 * position (`+0x38`) with the fixed extra float `20.0f`, and returns 1.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80053664_text.s). The cross-product/angle-
 * selection block is hand-transcribed directly from disasm as one
 * inline asm block (m2c cannot decode `ps_*` math; the exact per-lane
 * meaning of the shuffle is not independently re-derived, same class
 * of gap as game/Vec3NormalizeH.c's own asm blocks) operating on a
 * local scratch buffer matching retail's own stack layout. The random-
 * jitter int-to-float conversion and `% 5` are written as ordinary C
 * (a cast and a modulo) rather than hand-transcribed, since retail's
 * `0x43300000`-bias-double/`mulhw`-based sequences there are ordinary
 * -O4 compiler output for those operations, not real per-instruction
 * content (same convention as game/GroundProbeAndHitReactionMovementStates.c's
 * own doc comment). Real struct/field names beyond the confirmed
 * `Actor.extraData` field are unconfirmed - kept as raw offsets, same
 * bar as this project's other sibling hit-handler clusters (game/
 * fn_80052F14.c).
 */
s32 fn_80053664(Actor *target, Actor *mover, void *moverPos) {
    u8 *moverExtra = (u8 *) mover->extraData;
    u8 *targetExtra;

    if (*(u32 *) moverExtra & 0x80) {
        return 0;
    }
    if (*(u32 *) ((u8 *) g_levelData + 4) & 0x820) {
        return 0;
    }
    targetExtra = (u8 *) target->extraData;
    if (*(u16 *) (targetExtra + 0x34) != 0) {
        return 0;
    }
    if (moverExtra[0x7a] != 6 && moverExtra[0x7a] != 14 && moverExtra[0x7a] != 15) {
        return 0;
    }

    fn_800224DC(mover, 8);

    {
        f32 axis[3];
        f32 scratch1[2];
        f32 scratch2[2];
        f32 baseAngle;
        s32 mod5;
        s32 speed;
        f32 jitterDeg;

        {
            register void *pMover = mover;
            register void *pTarget = target;
            register void *pUnitAxes = g_unitAxes;
            register void *pAxis = axis;
            register void *pScratch1 = scratch1;
            register void *pScratch2 = scratch2;

            ASM {
                psq_l f2, 0x40(pMover), 1, 0
                psq_l f0, 0x40(pTarget), 1, 0
                psq_l f3, 0x38(pMover), 0, 0
                psq_l f1, 0x38(pTarget), 0, 0
                ps_sub f2, f2, f0
                lfs f30, 0x14(pUnitAxes)
                ps_sub f3, f3, f1
                psq_st f2, 0x0(pScratch1), 1, 0
                ps_merge10 f0, f3, f3
                lfs f31, 0x0(pScratch1)
                ps_mul f30, f3, f30
                psq_st f3, 0x0(pScratch2), 0, 0
                ps_muls0 f1, f3, f30
                psq_l f4, 0xc(pUnitAxes), 0, 0
                ps_msub f30, f4, f31, f30
                ps_msub f4, f4, f0, f1
                ps_merge11 f1, f30, f30
                ps_merge01 f4, f30, f4
                psq_st f1, 0x0(pAxis), 1, 0
                ps_neg f4, f4
                psq_st f4, 0x4(pAxis), 0, 0
            }
        }

        NormalizeVec3(axis);
        *(f32 *) (targetExtra + 0x28) = axis[0];
        *(f32 *) (targetExtra + 0x2c) = axis[1];
        *(f32 *) (targetExtra + 0x30) = axis[2];

        if (scratch2[0] * *(f32 *) ((u8 *) target + 0x44)
                + scratch2[1] * *(f32 *) ((u8 *) target + 0x48)
                + scratch1[0] * *(f32 *) ((u8 *) target + 0x4c)
            > 0.0f) {
            baseAngle = -(PI_F / 2.0f);
        } else {
            baseAngle = (PI_F / 2.0f);
        }

        speed = fn_80042AE8();
        mod5 = MTRandomSmall() % 5;
        jitterDeg = (f32) (mod5 * speed);
        *(f32 *) (targetExtra + 0x24) = baseAngle + jitterDeg * 3.1415927410125732f / 180.0f;
    }

    if (target->flags & 0x100) {
        fn_80134D70((s32) g_scene->eventRecords, target->unk18, target, 1);
    }

    *(u32 *) (targetExtra + 0x6c) = *(u32 *) (targetExtra + 0x48);
    *(u32 *) (targetExtra + 0x70) = *(u32 *) (targetExtra + 0x4c);
    *(u32 *) (targetExtra + 0x74) = *(u32 *) (targetExtra + 0x50);
    *(u32 *) (targetExtra + 0x78) = *(u32 *) (targetExtra + 0x54);
    *(u32 *) (targetExtra + 0x7c) = *(u32 *) (targetExtra + 0x58);
    *(u32 *) (targetExtra + 0x80) = *(u32 *) (targetExtra + 0x5c);
    *(u32 *) (targetExtra + 0x84) = *(u32 *) (targetExtra + 0x60);
    *(u32 *) (targetExtra + 0x88) = *(u32 *) (targetExtra + 0x64);
    *(u32 *) (targetExtra + 0x8c) = *(u32 *) (targetExtra + 0x68);
    *(u32 *) (targetExtra + 0xb4) = *(u32 *) ((u8 *) mover + 0x38);
    *(u32 *) (targetExtra + 0xb8) = *(u32 *) ((u8 *) mover + 0x3c);
    *(u32 *) (targetExtra + 0xbc) = *(u32 *) ((u8 *) mover + 0x40);
    *(u32 *) (targetExtra + 0x90) = *(u32 *) ((u8 *) mover + 0x44);
    *(u32 *) (targetExtra + 0x94) = *(u32 *) ((u8 *) mover + 0x48);
    *(u32 *) (targetExtra + 0x98) = *(u32 *) ((u8 *) mover + 0x4c);
    *(u32 *) (targetExtra + 0x9c) = *(u32 *) ((u8 *) mover + 0x50);
    *(u32 *) (targetExtra + 0xa0) = *(u32 *) ((u8 *) mover + 0x54);
    *(u32 *) (targetExtra + 0xa4) = *(u32 *) ((u8 *) mover + 0x58);
    *(u32 *) (targetExtra + 0xa8) = *(u32 *) ((u8 *) mover + 0x5c);
    *(u32 *) (targetExtra + 0xac) = *(u32 *) ((u8 *) mover + 0x60);
    *(u32 *) (targetExtra + 0xb0) = *(u32 *) ((u8 *) mover + 0x64);

    *(f32 *) (targetExtra + 0x20) = 0.0f;
    *(u16 *) (targetExtra + 0x36) |= 1;
    *(Actor **) (targetExtra + 0x1c) = mover;
    *(u16 *) (targetExtra + 0x34) = 0x11c;
    PlaySfxAtPositionB(0x11c, (u8 *) mover + 0x38, 20.0f);
    return 1;
}
