#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/fn_80053D78.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/SinPoly.h"
#include "game/BuildRotationMatrices.h"
#include "game/RotateVectors.h"
#include "game/MtxRowConcat.h"
#include "game/TransformPoint.h"
#include "game/Mtx44Identity.h"
#include "game/AlignedMtx44.h"
#include "game/StartActorEvent.h"
#include "game/ResetWalkerForLaunch.h"

extern const f32 lbl_8029D9C8; /* pi/2 */
extern const f32 lbl_8029D9D4; /* pi */
extern const f32 lbl_8029D9E8; /* -pi/4 */
extern const f32 lbl_8029D9F8; /* 1.0f */
extern const f32 lbl_8029D9FC; /* 7.0f */
extern const f32 lbl_8029DA00; /* 0.5f */
extern const f32 lbl_8029DA04; /* 2.0f */

/**
 * @note Address: 0x80053D78
 * @note Size: 0x268
 * @note Match: 92.42% (fuzzy)
 *
 * One of game/DispatchActorHit.c's own subtype hit-handler family's per-frame
 * state delegates - only caller is this cluster's own state machine
 * (game/TickActorType4Swing.c, not yet landed), tail-called as
 * `fn_80053D78(a, self, extra)` (same `(a, self, extra)` shape as game/
 * fn_800672D8.c's own sibling). `a`'s own `+0x4` is the per-frame delta
 * time.
 *
 * Returns 1 ("finished") once `extra->0x20` (a timer) exceeds
 * `7.0f * extra->0x40` (a duration field), after resetting it to 0 and
 * advancing state to 5; returns 0 ("still running") on every other
 * path, after the rest of this function's own work below. Otherwise
 * computes a progress ratio and an oscillating angle; once that angle
 * exceeds pi and `extra->0x36` bit 0 is still set, forwards event 3 (if
 * `self`'s own flags bit `0x800000` is set) and, on `extra->0x1c`'s own
 * cached actor: writes a derived offset into its own `extraData->0x110`
 * sub-object's `+0x24/+0x28/+0x2c`, calls `ResetWalkerForLaunch(linked, 0,
 * extra->0x38, -pi/4)`, clears `extra->0x36` bit 0, and clears
 * `extra->0x1c`.
 *
 * Always (whether or not the above hit-apply ran): computes a
 * shrinking-oscillation rotation angle from 2 nested `SinPoly` calls and
 * builds a rotation matrix (`AxisAngleToMtx44`) around the axis cached
 * at `extra->0x28`, applying it to `self->0x44` (a basis) into
 * `extra->0x6c`, then sets `self`'s own flags bit `0x800`. If
 * `extra->0x36` bit 0 is (still) set, additionally builds a
 * rotate-about-`self`'s-own-position matrix (translate by `-self->pos`,
 * apply the axis-angle matrix, translate back by `+self->pos`) and
 * applies it to the linked actor's own position (`TransformPoint`) and
 * basis (`RotateVectors` into its own `+0x90`), setting its own flags
 * bit `0x800` too.
 *
 * Finishes by advancing `extra->0x20` by `a->0x4` (delta time) unless
 * the early-exit (timer threshold) path already returned.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80053970_text.s). Written as plain scalar C
 * (retail's own real body here is ordinary scalar float math, no
 * paired-single SIMD, confirmed via disasm). Real struct/field names
 * beyond the confirmed `Actor.extraData`/`Actor.flags` fields are
 * unconfirmed - kept as raw offsets, same bar as this project's other
 * sibling clusters (game/HitActorCode13.c).
 */
s32 fn_80053D78(void *a, Actor *self, void *extra) {
    u8 *rec = (u8 *) extra;
    f32 threshold = lbl_8029D9FC * *(f32 *) (rec + 0x40);

    if (*(f32 *) (rec + 0x20) > threshold) {
        *(f32 *) (rec + 0x20) = lbl_8029D9D0;
        *(u16 *) (rec + 0x34) = 5;
        return 1;
    }

    {
        f32 t = *(f32 *) (rec + 0x20) / *(f32 *) (rec + 0x40);
        f32 angle = lbl_8029D9D4 * t * lbl_8029DA00 + lbl_8029D9C8;

        if (angle > lbl_8029D9D4 && (*(u16 *) (rec + 0x36) & 1) != 0) {
            Actor *linked = *(Actor **) (rec + 0x1c);
            u8 *linkedExtra;
            u8 *sub;

            if (self->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, self->unk18, self, 3);
            }

            linkedExtra = (u8 *) linked->extraData;
            sub = *(u8 **) (linkedExtra + 0x110);
            *(f32 *) (sub + 0x24) = *(f32 *) ((u8 *) linked + 0x5c);
            *(f32 *) (sub + 0x28) = lbl_8029D9D0;
            *(f32 *) (sub + 0x2c) = *(f32 *) ((u8 *) linked + 0x64);
            ResetWalkerForLaunch((Actor *) linked, 0, *(f32 *) (rec + 0x38), lbl_8029D9E8);
            *(u16 *) (rec + 0x36) &= ~1;
            *(s32 *) (rec + 0x1c) = 0;
        }
    }

    {
        AlignedMtx44 axisMtx;
        f32 t2 = *(f32 *) (rec + 0x20) / *(f32 *) (rec + 0x40);
        f32 s1 = SinPoly(t2);
        f32 s2 = SinPoly(lbl_8029D9D4 * s1 * lbl_8029DA00 + lbl_8029D9C8);
        f32 progress = *(f32 *) (rec + 0x20) / threshold;
        f32 rotAngle = *(f32 *) (rec + 0x44)
                       * (lbl_8029DA04 * (s2 - lbl_8029DA04))
                       * (lbl_8029D9F8 - progress);

        AxisAngleToMtx44(axisMtx.m, (Vec *) (rec + 0x28), rotAngle);
        RotateVectors(axisMtx.m, (u8 *) self + 0x44, rec + 0x6c, 3);
        self->flags |= 0x800;

        if (*(u16 *) (rec + 0x36) & 1) {
            AlignedMtx44 negTranslate;
            AlignedMtx44 posTranslate;
            AlignedMtx44 combined;
            Actor *linked = *(Actor **) (rec + 0x1c);

            Mtx44Identity(negTranslate.m);
            Mtx44Identity(posTranslate.m);
            negTranslate.m[3][0] = -self->pos.x;
            negTranslate.m[3][1] = -self->pos.y;
            negTranslate.m[3][2] = -self->pos.z;
            posTranslate.m[3][0] = self->pos.x;
            posTranslate.m[3][1] = self->pos.y;
            posTranslate.m[3][2] = self->pos.z;

            ConcatMtx44(combined.m, negTranslate.m, axisMtx.m);
            ConcatMtx44(negTranslate.m, combined.m, posTranslate.m);

            TransformPoint(&linked->pos.x, rec + 0xb4, negTranslate.m);
            RotateVectors(negTranslate.m, (u8 *) linked + 0x44, rec + 0x90, 3);
            linked->flags |= 0x800;
        }
    }

    *(f32 *) (rec + 0x20) += *(f32 *) ((u8 *) a + 0x4);
    return 0;
}
