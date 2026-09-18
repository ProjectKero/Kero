#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/fn_800224DC.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/Vec3NormalizeH.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_80041A14.h"
#include "game/UpdateSwingCorridorMovementState.h"
#include "game/fn_80011DD0.h"
#include "game/fn_8001211C.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_80050470.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/fn_8003E43C.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kHalf; /* 0.5f */
extern u8 lbl_80168EE0[]; /* per-course-segment metadata table, stride 0x14: +0 f32 (unconfirmed), +0xC/+0xE u16 phase-duration thresholds - same table UpdateYBlendMovementState indexes via obj->0x78 */
extern u8 lbl_80166450[]; /* shared identity-matrix-shaped constant, row[1] (+0xC/+0x14) used as a fixed cross-product axis - see game/DrawChampionAimRibbon.c's own doc comment */
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CADC;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CAF0;
extern f32 lbl_8029CAF4;
extern f32 lbl_8029CAFC;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB18;
extern void *g_levelData;

extern s32 fn_800AFFB4(void *out, s32 z, s32 x); /* raw GPR word args (lwz/stw at this call site, not lfs) - confirmed NOT real float params despite the source values being f32 bit patterns */
extern f32 GetReflectionAngle(f32 x);

/* fn_80011DD0/fn_8001211C/fn_8001C3B8/UpdateSwingCorridorMovementState sit inside this pass's
 * own 0x80011000-0x80021000 span but are not among its 11 assigned
 * targets - left as evidenced externs, not decompiled here. */
extern s32 fn_8001C3B8(void *actor, void *obj, f32 dt);

/**
 * @note Address: 0x8001A7B8
 * @note Size: 0x758
 * @note Match: 74.02%
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState (same "actor movement/collision"
 * cluster filling this whole 0x800114F4-0x80021000 span) - shares their
 * exact collision-dispatch tail verbatim.
 *
 * Unlike the corridor-follower siblings, this variant doesn't walk a
 * waypoint array: on entry, if `obj->0x0` bit 0x80000000 is set,
 * forwards to UpdateSwingCorridorMovementState (bit 0x1000 also set) or fires a
 * MaybeInvokeMarkerCallbackB event (index 0x152/0x153 based on
 * `obj->0x78==4`) and falls through. If bit 0x800 is set, clears it and
 * tries fn_80011DD0 then fn_8001211C (both passed a per-segment
 * threshold from the shared `lbl_80168EE0` table, indexed by
 * `obj->0x78`), forwarding to UpdateSwingCorridorMovementState on success; otherwise resets
 * `obj->0x46` (a sub-phase byte) and `obj->0xC4` (from one of 2 level-
 * state-gated constants). Then ticks the anim clock and calls
 * fn_8001C3B8 (its return latched for later), normalizes the
 * self-to-obj delta and mirrors it into `obj->0xf8.../0x100...`
 * (negated if it and `obj->0xa4` both point the "wrong way" against
 * `self->0x5c...`, a fixed heading vector). Runs `obj->0x46`'s own
 * 2-stage swing-duration state machine (gated by
 * `lbl_80168EE0[obj->0x78].0xC/0xE`), and while `obj->0x47`'s swing
 * counter is running, applies a scaled position nudge (segment
 * midpoint blended via fn_800AFFB4's band classification) then
 * fn_80050470. If fn_8001C3B8 returned 0, computes a fixed-axis
 * (`lbl_80166450` row) cross-product/rotation step identical in shape
 * to UpdateCorridorFollowVariantMovementState's own fn_8012B7E4-derived one, applied to `self->0x44`
 * when the dot product clears `lbl_8029CB18`.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math).
 */
void UpdateSwingRotationMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    s32 noRotate;

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        if (*(s32 *) (obj + 0) & 0x1000) {
            fn_800224DC((s32) arg0, 0x14);
            UpdateSwingCorridorMovementState(arg0, arg1, farg0);
            return;
        }
        fn_800224DC((s32) arg0, 0x13);
        MaybeInvokeMarkerCallbackB((*(u16 *) (obj + 0x78) == 4) + 0x152, self + 0x38, 100.0f);
    }

    if (*(s32 *) (obj + 0) & 0x800) {
        u8 *seg = lbl_80168EE0 + 4 + *(u16 *) (obj + 0x78) * 0x14;

        *(s32 *) (obj + 0) &= ~0x800;

        if (fn_80011DD0(arg0, arg1, obj + 0x10, *(f32 *) seg) != 0) {
            *(s32 *) (obj + 0) |= 0x1000;
            if (*(f32 *) (obj + 0x10) < lbl_8029CAE8) {
                fn_800224DC((s32) arg0, 0x14);
                UpdateSwingCorridorMovementState(arg0, arg1, farg0);
                return;
            }
        } else if (fn_8001211C(arg0, *(f32 *) seg) != 0) {
            *(s32 *) (obj + 0) |= 0x1000;
            fn_800224DC((s32) arg0, 0x14);
            UpdateSwingCorridorMovementState(arg0, arg1, farg0);
            return;
        }

        *(u8 *) (obj + 0x46) = 0;
        if (*(u8 *) ((u8 *) g_levelData + 0x85F0) == 0x13) {
            *(f32 *) (obj + 0xC4) = lbl_8029CADC;
        } else {
            *(f32 *) (obj + 0xC4) = lbl_8029CAFC;
        }
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);
    noRotate = fn_8001C3B8(arg0, arg1, farg0) == 0;

    {
        f32 delta[3];
        f32 magSq;

        {
            register void *a = self + 0x38;
            register void *b = obj + 0xec;
            register void *dst = delta;
            ASM {
                psq_l f3, 0x0(a), 1, 0
                psq_l f1, 0x0(b), 1, 0
                psq_l f2, 0x8(a), 1, 0
                psq_l f0, 0x8(b), 1, 0
                ps_sub f3, f3, f1
                ps_sub f2, f2, f0
                psq_st f3, 0x0(dst), 0, 0
                psq_st f2, 0x8(dst), 1, 0
            }
        }
        magSq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + 1.0f;
        fn_80140E6C(delta);
        if (magSq > lbl_8029CB08) {
            f32 dot = delta[0] * *(f32 *) (self + 0x5c) + delta[2] * *(f32 *) (self + 0x64);
            if (dot < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                *(f32 *) (obj + 0xF8) = -delta[0];
                *(f32 *) (obj + 0xFC) = -delta[1];
                *(f32 *) (obj + 0x100) = -delta[2];
            } else {
                *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
            }
        }
    }

    {
        u8 stage = *(u8 *) (obj + 0x46);
        u8 *seg = lbl_80168EE0 + *(u16 *) (obj + 0x78) * 0x14;

        if (stage == 0) {
            if ((u32) *(u32 *) (obj + 0xB8) >= *(u16 *) (seg + 0xC)) {
                *(u8 *) (obj + 0x46) = stage + 1;
                *(u8 *) (obj + 0x47) = (u8) ((MTRandomSmall() & 7) + 4);
            }
        } else if (stage == 1) {
            if ((u32) *(u32 *) (obj + 0xB8) >= *(u16 *) (seg + 0xE)) {
                *(u8 *) (obj + 0x46) = stage + 1;
                *(u8 *) (obj + 0x47) = (u8) ((MTRandomSmall() & 7) + *(u8 *) (obj + 0x47) + 4);
            }
        }
    }

    if (*(u8 *) (obj + 0x47) != 0) {
        u8 *p2;
        f32 mid[3];
        f32 bound;
        s32 band;
        u8 st[0x30];

        *(u8 *) (obj + 0x47) -= 1;

        p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
        {
            register void *p = p2;
            register void *out = mid;
            register const f32 *pHalf = &kHalf;
            ASM {
                psq_l f4, 0x0(p), 0, 0
                psq_l f2, 0x10(p), 0, 0
                psq_l f3, 0x8(p), 1, 0
                psq_l f1, 0x18(p), 1, 0
                ps_add f4, f4, f2
                lfs f2, 0(pHalf)
                ps_add f3, f3, f1
                ps_mul f4, f4, f2
                ps_mul f3, f3, f2
                psq_st f4, 0x0(out), 0, 0
                psq_st f3, 0x8(out), 1, 0
            }
        }
        mid[2] = (mid[2] + *(f32 *) (p2 + 0x18)) * kHalf;

        {
            Mtx44 mtx;
            BuildNodeLocalToWorldMtx(mtx, arg0);
            TransformPoint(mid, mid, mtx);
        }

        band = fn_800AFFB4(st, *(s32 *) &mid[1], *(s32 *) &mid[0]);
        switch (band) {
        case 1:
            bound = *(f32 *) (st + 0x24);
            break;
        case 2:
            bound = *(f32 *) (st + 0x1c);
            break;
        case 3:
            bound = *(f32 *) (st + 0x1c);
            if (!((bound - mid[1]) < lbl_8029CAF4)) {
                bound = *(f32 *) (st + 0x24);
            }
            break;
        default:
            bound = mid[1];
            break;
        }
        mid[1] = bound;
        fn_80050470(mid);
    }

    if (noRotate) {
        /* Real reduction only combines the Y/Z terms (`ps_sum0`'s real
         * frD.ps0 = frA.ps0 + frB.ps1 semantics drop the X*X term here,
         * same class of "+1 missing" ps_sum0 gotcha as
         * game/ComputeDistanceHelpers.c's own doc comment) - confirmed
         * via disasm, not a transcription bug. */
        f32 dot = *(f32 *) (self + 0x54) * *(f32 *) (lbl_80166450 + 0x10) +
                  *(f32 *) (self + 0x58) * *(f32 *) (lbl_80166450 + 0x14);
        if (dot < lbl_8029CB18) {
            f32 axis[3];

            {
                register void *pSelf = self + 0x50;
                register void *pRow = lbl_80166450 + 0xc;
                register void *dst = axis;
                ASM {
                    psq_l f2, 0x0(pSelf), 0, 0
                    lfs f30, 0x8(pRow)
                    psq_l f3, 0x0(pRow), 0, 0
                    ps_merge10 f0, f2, f2
                    ps_mul f30, f2, f30
                    lfs f31, 0x8(pSelf)
                    ps_muls0 f1, f2, f3
                    ps_msub f30, f3, f31, f30
                    ps_msub f3, f3, f0, f1
                    ps_merge11 f1, f30, f30
                    ps_merge01 f3, f30, f3
                    psq_st f1, 0x0(dst), 1, 0
                    ps_neg f3, f3
                    psq_st f3, 0x4(dst), 0, 0
                }
            }
            fn_80140E6C(axis);
            if (axis[1] > lbl_8029CB08) {
                Mtx44 rotMtx;
                f32 angle = -GetReflectionAngle(dot) * lbl_8029CAF0;
                AxisAngleToMtx44(rotMtx, axis, angle);
                TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
            }
        }
    }

    if (!(*(s32 *) (obj + 0) & 0x2000)) {
        u8 *p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

        *(s32 *) (obj + 0) |= 0x2000;

        {
            register void *p = p2;
            register void *out = obj + 0x104;
            register const f32 *pHalf = &kHalf;
            ASM {
                psq_l f3, 0x0(p), 0, 0
                psq_l f1, 0x10(p), 0, 0
                psq_l f2, 0x8(p), 1, 0
                ps_add f3, f3, f1
                psq_l f0, 0x18(p), 1, 0
                lfs f1, 0(pHalf)
                ps_add f2, f2, f0
                ps_mul f3, f3, f1
                ps_mul f2, f2, f1
                psq_st f3, 0x0(out), 0, 0
                psq_st f2, 0x8(out), 1, 0
            }
        }
        {
            Mtx44 selfMtx;
            BuildNodeLocalToWorldMtx(selfMtx, arg0);
            RotatePoint(obj + 0x104, obj + 0x104, selfMtx);
        }
    }

    {
        u8 *hitNode = NULL;
        f32 vecB[3];
        u8 st[0x30];

        {
            register void *a = obj + 0x104;
            register void *b = self + 0x38;
            register void *dst = st + 0x10;
            ASM {
                psq_l f3, 0x0(a), 0, 0
                psq_l f1, 0x0(b), 0, 0
                psq_l f2, 0x8(a), 1, 0
                psq_l f0, 0x8(b), 1, 0
                ps_add f3, f3, f1
                ps_add f2, f2, f0
                psq_st f3, 0x0(dst), 0, 0
                psq_st f2, 0x8(dst), 1, 0
            }
        }
        {
            register void *a = obj + 0xec;
            register void *b = obj + 0x104;
            register void *dst = st + 0x1c;
            ASM {
                psq_l f3, 0x0(a), 0, 0
                psq_l f1, 0x0(b), 0, 0
                psq_l f2, 0x8(a), 1, 0
                psq_l f0, 0x8(b), 1, 0
                ps_add f3, f3, f1
                ps_add f2, f2, f0
                psq_st f3, 0x0(dst), 0, 0
                psq_st f2, 0x8(dst), 1, 0
            }
        }
        vecB[0] = *(f32 *) (st + 0x1c);
        vecB[1] = *(f32 *) (st + 0x20);
        vecB[2] = *(f32 *) (st + 0x24);

        if (fn_800B7328(arg0, st + 0x8, st + 0x1c, st + 0x10, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
            u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

            switch (kind) {
            case 12: {
                s32 r = fn_8003E43C(arg0, self + 0x38);
                u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                if (!((sub == 2 || sub == 0x13) && r == 2)) {
                    hitNode = *(u8 **) (st + 0x8);
                }
                break;
            }
            case 4:
                fn_8003E3D4(arg0, self + 0x38);
                hitNode = *(u8 **) (st + 0x8);
                break;
            default:
                hitNode = *(u8 **) (st + 0x8);
                break;
            }
        }

        if (hitNode != NULL) {
            u8 state = *(u8 *) (obj + 0x7a);
            s32 skip = (state == 8 || state == 7);

            if (!skip && ((*(s32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                *(void **) (obj + 4) = hitNode;

                if (!(*(s32 *) (obj + 0) & 0x2000)) {
                    u8 *p2b = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

                    *(s32 *) (obj + 0) |= 0x2000;

                    {
                        register void *p = p2b;
                        register void *out = obj + 0x104;
                        register const f32 *pHalf = &kHalf;
                        ASM {
                            psq_l f3, 0x0(p), 0, 0
                            psq_l f1, 0x10(p), 0, 0
                            psq_l f2, 0x8(p), 1, 0
                            ps_add f3, f3, f1
                            psq_l f0, 0x18(p), 1, 0
                            lfs f1, 0(pHalf)
                            ps_add f2, f2, f0
                            ps_mul f3, f3, f1
                            ps_mul f2, f2, f1
                            psq_st f3, 0x0(out), 0, 0
                            psq_st f2, 0x8(out), 1, 0
                        }
                    }
                    {
                        Mtx44 selfMtx2;
                        BuildNodeLocalToWorldMtx(selfMtx2, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, selfMtx2);
                    }
                }

                {
                    register void *a = obj + 0x104;
                    register void *b = self + 0x38;
                    register void *dst = st + 0x28;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_add f3, f3, f1
                        ps_add f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
                {
                    f32 vecC[3];
                    register void *a = obj + 0xec;
                    register void *b = obj + 0x104;
                    register void *dst = &vecC[0];
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_add f3, f3, f1
                        ps_add f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                    fn_800B32D0(hitNode, arg0, vecC, st + 0x28, *(f32 *) (obj + 0x80), vecC[2], vecC[0]);
                }

                fn_800224DC((s32) arg0, 0x17);
            }
        }
    }
}
