#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/Vec3NormalizeH.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/SwitchAnimChannel.h"
#include "game/fn_80041A14.h"
#include "game/fn_8003ED64.h"
#include "game/SeekAnimChannel.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_80050470.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/fn_800224DC.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/FindNearestNodeAndCacheResult.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fn_80018320.h"
#include "game/fn_8003E43C.h"
#include "game/fn_80040FEC.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Repeated Gekko paired-single islands (subtract/normalize, cross-
 * product-shuffle) - shared as macros per game/kero_ps_math_asm_blocks
 * convention, not functions; register choice (f0-f3) is a fixed
 * internal scratch set for each self-contained expansion, not
 * independently confirmed against retail's own per-site allocation. */
#define ASM_SUB3(A, B, DST) \
    do { \
        register void *a_ = (A); \
        register void *b_ = (B); \
        register void *dst_ = (DST); \
        ASM { psq_l f3, 0x0(a_), 0, 0 ; psq_l f1, 0x0(b_), 0, 0 ; psq_l f2, 0x8(a_), 1, 0 ; psq_l f0, 0x8(b_), 1, 0 ; \
              ps_sub f3, f3, f1 ; ps_sub f2, f2, f0 ; \
              psq_st f3, 0x0(dst_), 0, 0 ; psq_st f2, 0x8(dst_), 1, 0 } \
    } while (0)

#define ASM_ADD3(A, B, DST) \
    do { \
        register void *a_ = (A); \
        register void *b_ = (B); \
        register void *dst_ = (DST); \
        ASM { psq_l f3, 0x0(a_), 0, 0 ; psq_l f1, 0x0(b_), 0, 0 ; psq_l f2, 0x8(a_), 1, 0 ; psq_l f0, 0x8(b_), 1, 0 ; \
              ps_add f3, f3, f1 ; ps_add f2, f2, f0 ; \
              psq_st f3, 0x0(dst_), 0, 0 ; psq_st f2, 0x8(dst_), 1, 0 } \
    } while (0)

/* dst = cross-like shuffle of vecA against fixed row `row` (same idiom
 * as game/UpdateSwingRotationMovementState.c's own tail rotation step). */
#define ASM_CROSS(VECA, ROW, DST) \
    do { \
        register void *a_ = (VECA); \
        register void *row_ = (ROW); \
        register void *dst_ = (DST); \
        ASM { psq_l f2, 0x0(a_), 0, 0 ; lfs f30, 0x8(row_) ; psq_l f3, 0x0(row_), 0, 0 ; \
              ps_merge10 f0, f2, f2 ; ps_mul f30, f2, f30 ; lfs f31, 0x8(a_) ; \
              ps_muls0 f1, f2, f3 ; ps_msub f30, f3, f31, f30 ; ps_msub f3, f3, f0, f1 ; \
              ps_merge11 f1, f30, f30 ; ps_merge01 f3, f30, f3 ; \
              psq_st f1, 0x0(dst_), 1, 0 ; ps_neg f3, f3 ; psq_st f3, 0x4(dst_), 0, 0 } \
    } while (0)

extern const f32 kHalf; /* 0.5f */
extern u8 lbl_80168EE0[]; /* per-course-segment metadata table, stride 0x14 - see game/UpdateSwingRotationMovementState.c's own extern comment */
extern u8 lbl_80166450[]; /* shared identity-matrix-shaped constant, row[1] used as a fixed cross-product axis - see game/DrawChampionAimRibbon.c's own doc comment */
extern void *g_levelData;
extern f32 lbl_8029BC4C;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CAE0;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CAF0;
extern f32 lbl_8029CAF4;
extern f32 lbl_8029CAFC;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB38;
extern f32 lbl_8029CB84;

extern s32 fn_800AFFB4(void *out, s32 z, s32 x);
#include "game/fn_8012B7E4.h"
#include "game/GetReflectionAngle.h"
#include "game/fn_800128F8.h"
extern void fn_80012E04(void *actor, void *obj, void *pos, f32 weight);
extern s32 FindNearestNodeAndStoreResult(void *tree, void *pos, f32 *out);

/**
 * @note Address: 0x800191D4
 * @note Size: 0x15E4
 * @note Match: 54.29%
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState/UpdateGroundProbeMovementState (same
 * actor movement/collision cluster) - shares their exact collision-
 * dispatch tail verbatim. On entry, if `obj->0x0` bit 0x800 is set,
 * clears bits 0x828 and resets `obj->0x45/0x46`. Dispatches on
 * `obj->0xBC`:
 *
 * - case 15: runs a swing-duration sub-state-machine (`obj->0x46/0x47`,
 *   same shape as UpdateSwingRotationMovementState.c's own), and once `obj->0xB8` clears the
 *   segment's own duration threshold, either finishes (spawns a
 *   hit-reaction node via fn_80041A14/fn_80040FEC/fn_8003ED64,
 *   SwitchAnimChannel/SeekAnimChannel state transition, advances the corridor
 *   cursor) or blends toward the segment midpoint. Falls through into
 *   the shared collision-dispatch tail.
 * - case 5: advances the corridor cursor, re-derives a fallback ground
 *   height (FindNearestNodeAndStoreResult/fn_800AFFB4), and if `obj->0x8`'s cached hit
 *   node is still valid, adopts its normal (else re-queries
 *   FindNearestNodeAndCacheResult) and dispatches on `obj->0x114`'s high byte to fire a
 *   terminal fn_800224DC event or fn_800128F8; otherwise runs the
 *   shared collision-dispatch tail with a vertical-probe check
 *   (TestVerticalProbeVsCollisionNode) against the cached hit node.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80014928_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm via the ASM_SUB3/ASM_ADD3/
 * ASM_CROSS macros above (m2c cannot decode ps_* math) - register
 * choice inside each macro is a fixed internal scratch set, not
 * independently confirmed against retail's own per-site allocation, so
 * this is a known source of residual register-tiebreak-class gaps.
 *
 * REAL BUG found and fixed 2026-09-10 (re-verified via fresh rawdiff -
 * the "first pass" comment above had never actually been checked
 * against retail bytes): the top-level dispatch read `obj->0xBC` via
 * `*(u8 *)`, but ground truth's very first instruction after the
 * switch value is loaded is `lwz r0, 0xbc(r30)` (a full word load), not
 * `lbz` - confirmed identical to the field's real type in
 * game/UpdateHitReactionMovementState.c's own `switch (*(s32 *) (obj + 0xBC))` on the same
 * actor struct. Fixed to `s32`; the switch's own compare/branch
 * sequence is now byte-identical to retail. 53.64% -> 53.68% fuzzy
 * (small - see below for the actual dominant residual).
 *
 * Remaining gap is NOT further byte-width/offset bugs - a full fresh
 * rawdiff pass found none - but a large genuine register-allocation
 * difference: retail's prologue saves r22-r31 (10 GPRs, via a single
 * `stmw r26,...` plus individual `stw`s for r22-r25) and f22-f31 (10
 * FPRs), while this compile only needs r28-r31 (4 GPRs) and f29-f31 (3
 * FPRs) - meaning retail's real source keeps roughly 6 more values
 * (very likely including `seg`, the `lbl_80168EE0`-indexed per-segment
 * record pointer, which retail computes once into a callee-saved
 * register and reuses via small-immediate loads like `lhz r0,
 * 0x12(r29)`, where this compile currently re-derives the same
 * `lis/addi/mulli/add` address sequence at each of its 2 separate use
 * sites instead) live across the function's several `bl` calls. This is
 * the same bug CLASS already fixed as `widgetBase` in
 * game/fn_8000E3A4.c, but confirming and re-threading every one of the
 * ~6 missing persistent locals through this function's several switch
 * cases is a substantially larger undertaking than a single-field fix -
 * not chased further this pass; the positional diff desyncs heavily
 * past the early prologue given the frame-size gap, so any further pass
 * needs address-by-address ground-truth cross-referencing, not a
 * straight side-by-side diff.
 *
 * REAL BUG found and fixed (scattered-extern disagreement audit): the
 * hit-reaction fn_80040FEC call had a spurious 4th argument
 * (`*(f32 *) (self + 0x38)`) that doesn't exist in retail - disasm at
 * this exact call site shows only r3/r4/r5 set immediately before the
 * `bl` (marker, marker+0x54, 0); the register a 4th arg would occupy
 * (r6) was already consumed by the preceding `marker->0x18 = self->0x38`
 * store and never reloaded. Matches fn_80040FEC's real 3-arg header
 * (include/game/fn_80040FEC.h) and its other, already-correct 3-arg call
 * sites project-wide. 53.89% -> 54.29% fuzzy.
 */
void UpdateSwingCorridorMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x828;
        *(u8 *) (obj + 0x45) = 0;
        *(u8 *) (obj + 0x46) = 0;
    }

    switch (*(s32 *) (obj + 0xbc)) {
    case 15: {
        u8 *seg = lbl_80168EE0 + *(u16 *) (obj + 0x78) * 0x14;

        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        if (*(u8 *) (obj + 0x46) == 0 && (u32) *(u32 *) (obj + 0xb8) >= *(u16 *) (seg + 0x10)) {
            *(u8 *) (obj + 0x46) = 1;
            *(u8 *) (obj + 0x47) = 3;
        }

        if (*(u8 *) (obj + 0x47) != 0) {
            u8 *p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
            f32 mid[3];
            f32 bound;
            s32 band;
            u8 st[0x30];

            *(u8 *) (obj + 0x47) -= 1;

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
            mid[2] = (mid[2] + *(f32 *) (p2 + 0x18)) * lbl_8029CAE8;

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

        if ((u32) *(u32 *) (obj + 0xb8) >= *(u16 *) (seg + 0x12)) {
            f32 dur;

            if (*(u32 *) (obj + 0) & 0x1000) {
                *(u32 *) (obj + 0) &= ~0x1000;
            }
            *(u32 *) (obj + 0) |= 0x40000000;

            {
                u8 courseState = *(u8 *) ((u8 *) g_levelData + 0x85F0);
                dur = (courseState == 0x11 || courseState == 0x12) ? lbl_8029CB38 : lbl_8029CB84;
            }

            {
                u8 *marker = *(u8 **) (obj + 0x110);

                *(f32 *) (marker + 0xc) = dur;
                *(f32 *) (marker + 0) = fn_80041A14(lbl_8029CAFC * *(f32 *) (seg + 4), dur, *(f32 *) (obj + 0x18));
                *(f32 *) (marker + 0x24) = *(f32 *) (obj + 0xf8);
                *(f32 *) (marker + 0x28) = *(f32 *) (obj + 0xfc);
                *(f32 *) (marker + 0x2c) = *(f32 *) (obj + 0x100);
                *(f32 *) (marker + 0x18) = *(f32 *) (self + 0x38);
                *(f32 *) (marker + 0x1c) = *(f32 *) (self + 0x3c);
                *(f32 *) (marker + 0x20) = *(f32 *) (self + 0x40);
                *(f32 *) (marker + 0x8c) = lbl_8029CAD4;

                if (fn_80040FEC(marker, marker + 0x54, 0) != 0) {
                    fn_8003ED64(marker);
                    *(u16 *) (marker + 0x7e) = 0;

                    SeekAnimChannel(arg0, 5, 0x64);

                    {
                        u8 *track = *(u8 **) (obj + 0x110);
                        u8 *arr = *(u8 **) (track + 0x78);
                        u16 cursor = *(u16 *) (track + 0x7e);
                        u8 *node;

                        if ((s32) cursor >= *(s32 *) (arr + 8)) {
                            node = *(u8 **) (arr + 0x14) + (*(s32 *) (arr + 8) - 1) * 0xC;
                        } else {
                            *(u16 *) (track + 0x7e) = cursor + 8;
                            node = *(u8 **) (arr + 0x14) + cursor * 0xC;

                            if (*(u32 *) (obj + 0) & 4) {
                                if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3c)) {
                                    *(u32 *) (obj + 0) = (*(u32 *) (obj + 0) & ~4) | 1;
                                }
                            }

                            {
                                f32 delta[3];
                                ASM_SUB3(node, self + 0x38, delta);
                                fn_80140E6C(delta);
                                if (delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + 1.0f > lbl_8029CB08) {
                                    *(f32 *) (obj + 0xf8) = delta[0];
                                    *(f32 *) (obj + 0xfc) = delta[1];
                                    *(f32 *) (obj + 0x100) = delta[2];
                                }
                            }
                        }

                        *(s32 *) (self + 0x38) = *(s32 *) (node + 0);
                        *(s32 *) (self + 0x3c) = *(s32 *) (node + 4);
                        *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

                        {
                            f32 vecA[3];
                            f32 vecB[3];
                            f32 delta2[3];

                            fn_8012B7E4(arg0, 2, &lbl_8029BC4C, vecB, 0);
                            ComputeNormalizedDelta(vecA, vecB, delta2);

                            ASM_SUB3(vecA, delta2, delta2);
                            fn_80140E6C(delta2);
                            if (!(delta2[0] * delta2[0] + delta2[1] * delta2[1] + delta2[2] * delta2[2] + 1.0f < lbl_8029CB08)) {
                                f32 axis[3];
                                f32 angle;

                                ASM_CROSS(delta2, lbl_80166450 + 0xc, axis);
                                fn_80140E6C(axis);
                                angle = GetReflectionAngle(vecA[0] * delta2[0] + vecA[1] * delta2[1] + vecA[2] * delta2[2]);
                                {
                                    Mtx44 rotMtx;
                                    AxisAngleToMtx44(rotMtx, axis, angle);
                                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                                }
                            }
                        }

                        MaybeInvokeMarkerCallbackB(0x14C, self + 0x38, 100.0f);
                    }
                } else {
                    SwitchAnimChannel(arg0, 4);
                    goto tail;
                }
            }
        } else {
            f32 delta[3];

            /* Position blend toward obj->0xF8.../0x100 scaled by farg0,
             * mirrored if the swing state's own dot test fails -
             * control flow matches UpdateCorridorFollowMovementState's own corridor-advance
             * shape (out of independent scope here). */
            ASM_ADD3(self + 0x38, obj + 0xf8, delta);
            fn_80140E6C(delta);
            if (delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + 1.0f > lbl_8029CB08) {
                f32 dot = delta[0] * *(f32 *) (self + 0x5c) + delta[2] * *(f32 *) (self + 0x64);
                if (dot < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                    *(f32 *) (obj + 0xF8) = -delta[0];
                    *(f32 *) (obj + 0xFC) = -delta[1];
                    *(f32 *) (obj + 0x100) = -delta[2];
                } else {
                    *(f32 *) (obj + 0xF8) = delta[0];
                    *(f32 *) (obj + 0xFC) = delta[1];
                    *(f32 *) (obj + 0x100) = delta[2];
                }
            }
        }

        if (!(*(u32 *) (obj + 0) & 8)) {
            f32 fallbackY;
            f32 pos[3];
            f32 tmp[0x30 / 4];
            s32 band;
            f32 candidate;
            s32 haveCandidate;

            if (FindNearestNodeAndStoreResult(g_actorManager->field0x1C, self + 0x38, &fallbackY) == 0) {
                fallbackY = lbl_8029CAE0;
            }

            pos[0] = *(f32 *) (self + 0x38);
            pos[1] = *(f32 *) (self + 0x3c);
            pos[2] = *(f32 *) (self + 0x40);

            band = fn_800AFFB4(tmp, *(s32 *) &pos[1], *(s32 *) &pos[0]);
            haveCandidate = 0;
            candidate = 0.0f;
            switch (band) {
            case 1:
                if (*(f32 *) ((u8 *) tmp + 0x24) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x24);
                    haveCandidate = 1;
                }
                break;
            case 2:
                if (*(f32 *) ((u8 *) tmp + 0x1c) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x1c);
                    haveCandidate = 1;
                }
                break;
            case 3:
                if (*(f32 *) ((u8 *) tmp + 0x24) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x24);
                    haveCandidate = 1;
                } else if (*(f32 *) ((u8 *) tmp + 0x1c) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x1c);
                    haveCandidate = 1;
                }
                break;
            default:
                break;
            }

            if (haveCandidate && *(f32 *) (self + 0x3c) > candidate) {
                *(u32 *) (obj + 0) |= 8;
            }
        }

        goto tail;
    }

    case 5: {
        u8 *track = *(u8 **) (obj + 0x110);
        u8 *arr = *(u8 **) (track + 0x78);
        u16 cursor = *(u16 *) (track + 0x7e);
        u8 *node;
        s32 atEnd = 0;

        if ((s32) cursor >= *(s32 *) (arr + 8)) {
            atEnd = 1;
            node = *(u8 **) (arr + 0x14) + (*(s32 *) (arr + 8) - 1) * 0xC;
        } else {
            *(u16 *) (track + 0x7e) = cursor + 8;
            node = *(u8 **) (arr + 0x14) + cursor * 0xC;

            if (*(u32 *) (obj + 0) & 4) {
                if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3c)) {
                    *(u32 *) (obj + 0) = (*(u32 *) (obj + 0) & ~4) | 1;
                }
            }

            {
                f32 delta[3];
                ASM_SUB3(node, self + 0x38, delta);
                fn_80140E6C(delta);
                if (delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + 1.0f > lbl_8029CB08) {
                    *(f32 *) (obj + 0xf8) = delta[0];
                    *(f32 *) (obj + 0xfc) = delta[1];
                    *(f32 *) (obj + 0x100) = delta[2];
                }
                delta[0] *= *(f32 *) (self + 0x9c);
                delta[1] *= *(f32 *) (self + 0x9c);
                delta[2] *= *(f32 *) (self + 0x9c);
            }
        }

        *(s32 *) (self + 0x38) = *(s32 *) (node + 0);
        *(s32 *) (self + 0x3c) = *(s32 *) (node + 4);
        *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

        if (!(*(u32 *) (obj + 0) & 8)) {
            f32 fallbackY;
            f32 pos[3];
            f32 tmp[0x30 / 4];
            s32 band;
            f32 candidate;
            s32 haveCandidate;

            if (FindNearestNodeAndStoreResult(g_actorManager->field0x1C, self + 0x38, &fallbackY) == 0) {
                fallbackY = lbl_8029CAE0;
            }

            pos[0] = *(f32 *) (self + 0x38);
            pos[1] = *(f32 *) (self + 0x3c);
            pos[2] = *(f32 *) (self + 0x40);

            band = fn_800AFFB4(tmp, *(s32 *) &pos[1], *(s32 *) &pos[0]);
            haveCandidate = 0;
            candidate = 0.0f;
            switch (band) {
            case 1:
                if (*(f32 *) ((u8 *) tmp + 0x24) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x24);
                    haveCandidate = 1;
                }
                break;
            case 2:
                if (*(f32 *) ((u8 *) tmp + 0x1c) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x1c);
                    haveCandidate = 1;
                }
                break;
            case 3:
                if (*(f32 *) ((u8 *) tmp + 0x24) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x24);
                    haveCandidate = 1;
                } else if (*(f32 *) ((u8 *) tmp + 0x1c) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x1c);
                    haveCandidate = 1;
                }
                break;
            default:
                break;
            }

            if (haveCandidate && *(f32 *) (self + 0x3c) > candidate) {
                *(u32 *) (obj + 0) |= 8;
            }
            goto ground_check;
        }

        {
            f32 fallbackY;
            f32 pos[3];
            f32 tmp[0x30 / 4];
            s32 band;
            f32 candidate;
            s32 haveCandidate;

            if (FindNearestNodeAndStoreResult(g_actorManager->field0x1C, self + 0x38, &fallbackY) == 0) {
                fallbackY = lbl_8029CAE0;
            }

            pos[0] = *(f32 *) (self + 0x38);
            pos[1] = *(f32 *) (self + 0x3c);
            pos[2] = *(f32 *) (self + 0x40);

            band = fn_800AFFB4(tmp, *(s32 *) &pos[1], *(s32 *) &pos[0]);
            haveCandidate = 0;
            candidate = 0.0f;
            switch (band) {
            case 1:
                if (*(f32 *) ((u8 *) tmp + 0x24) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x24);
                    haveCandidate = 1;
                }
                break;
            case 2:
                if (*(f32 *) ((u8 *) tmp + 0x1c) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x1c);
                    haveCandidate = 1;
                }
                break;
            case 3:
                if (*(f32 *) ((u8 *) tmp + 0x24) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x24);
                    haveCandidate = 1;
                } else if (*(f32 *) ((u8 *) tmp + 0x1c) > fallbackY) {
                    candidate = *(f32 *) ((u8 *) tmp + 0x1c);
                    haveCandidate = 1;
                }
                break;
            default:
                break;
            }

            if (haveCandidate && *(f32 *) (self + 0x3c) < candidate) {
                fn_80018320(arg0, arg1, farg0);
                return;
            }
        }

    ground_check:
        if (atEnd) {
            u8 *hit = *(u8 **) (obj + 8);

            if (hit == NULL) {
                hit = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                if (hit != NULL) {
                    ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                    fn_80140E6C(self + 0x44);
                    if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                        ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                        fn_80140E6C(self + 0x44);
                    }
                    ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x5c);
                    fn_80140E6C(self + 0x5c);
                    *(f32 *) (self + 0x50) = *(f32 *) (hit + 0);
                    *(f32 *) (self + 0x54) = *(f32 *) (hit + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) (hit + 8);
                }
            } else {
                *(f32 *) (self + 0x50) = *(f32 *) (hit + 0x50);
                *(f32 *) (self + 0x54) = *(f32 *) (hit + 0x54);
                *(f32 *) (self + 0x58) = *(f32 *) (hit + 0x58);
                ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                fn_80140E6C(self + 0x44);
                if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                    ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                    fn_80140E6C(self + 0x44);
                }
                ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x5c);
                fn_80140E6C(self + 0x5c);
            }

            {
                u16 hi = *(u16 *) (obj + 0x114) & 0xff00;
                if (hi == 0x500) {
                    *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    fn_800224DC((s32) arg0, 0x1B);
                    return;
                } else if ((s8) (u8) *(u16 *) (obj + 0x114) < 0) {
                    s32 index;
                    *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    if (hi == 0x300) {
                        index = 0x1A;
                    } else if (hi == 0x700) {
                        index = 0x1D;
                    } else if (hi == 0x400) {
                        index = 0x1C;
                    } else {
                        index = 0x19;
                    }
                    fn_800224DC((s32) arg0, index);
                    return;
                } else {
                    fn_800128F8(arg0, arg1);
                    return;
                }
            }
        }
        break;
    }

    default:
        break;
    }

tail:
    if (!(*(u32 *) (obj + 0) & 0x2000)) {
        u8 *node = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

        *(u32 *) (obj + 0) |= 0x2000;

        {
            register void *p = node;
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
            Mtx44 mtx;
            BuildNodeLocalToWorldMtx(mtx, arg0);
            RotatePoint(obj + 0x104, obj + 0x104, mtx);
        }
    }

    {
        u8 *hitNode = NULL;
        f32 vecB[3];
        u8 st[0x30];

        ASM_ADD3(obj + 0x104, self + 0x38, st + 0x10);
        ASM_ADD3(obj + 0xec, obj + 0x104, st + 0x1c);
        vecB[0] = *(f32 *) (st + 0x1c);
        vecB[1] = *(f32 *) (st + 0x20);
        vecB[2] = *(f32 *) (st + 0x24);

        if (fn_800B7328(arg0, st + 0x8, st + 0x1c, st + 0x10, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
            u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

            switch (kind) {
            case 12: {
                s32 r = fn_8003E43C(*(void **) (st + 8), arg0);
                u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                if (!((sub == 2 || sub == 0x13) && r == 2)) {
                    hitNode = *(u8 **) (st + 0x8);
                }
                break;
            }
            case 4:
                fn_8003E3D4(*(void **) (st + 8), arg0);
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

            if (!skip) {
                u32 flags = *(u32 *) (hitNode + 0x10);

                if (flags & 0x100) {
                    f32 rangeMin[3];
                    f32 rangeOut[0x30 / 4];

                    if (TestVerticalProbeVsCollisionNode(hitNode, arg0, rangeMin, rangeOut, lbl_8029CAE4) != 0) {
                        f32 span = *(f32 *) (hitNode + 0x30) + *(f32 *) (hitNode + 0x3c);

                        if (rangeMin[1] == span - lbl_8029CAF0 && rangeMin[1] < lbl_8029CAF0 + span) {
                            *(void **) (obj + 8) = hitNode;
                            {
                                u8 *hit = *(u8 **) (obj + 8);

                                if (hit == NULL) {
                                    hit = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                                    if (hit != NULL) {
                                        ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                                        fn_80140E6C(self + 0x44);
                                        if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                                            ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                                            fn_80140E6C(self + 0x44);
                                        }
                                        ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x5c);
                                        fn_80140E6C(self + 0x5c);
                                        *(f32 *) (self + 0x50) = *(f32 *) (hit + 0);
                                        *(f32 *) (self + 0x54) = *(f32 *) (hit + 4);
                                        *(f32 *) (self + 0x58) = *(f32 *) (hit + 8);
                                    }
                                } else {
                                    *(f32 *) (self + 0x50) = *(f32 *) (hit + 0x50);
                                    *(f32 *) (self + 0x54) = *(f32 *) (hit + 0x54);
                                    *(f32 *) (self + 0x58) = *(f32 *) (hit + 0x58);
                                    ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                                    fn_80140E6C(self + 0x44);
                                    if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                                        ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x44);
                                        fn_80140E6C(self + 0x44);
                                    }
                                    ASM_CROSS(self + 0x44, lbl_80166450 + 0xc, self + 0x5c);
                                    fn_80140E6C(self + 0x5c);
                                }
                            }
                            fn_800128F8(arg0, arg1);
                            return;
                        }
                    }
                } else if ((flags & 0x200104) == 4) {
                    *(void **) (obj + 4) = hitNode;
                    fn_800224DC((s32) arg0, 0x17);
                    return;
                }
            }
        } else {
            f32 vecA[3];
            f32 vecB2[3];
            f32 delta2[3];

            fn_8012B7E4(arg0, 2, &lbl_8029BC4C, vecB2, 0);
            ComputeNormalizedDelta(vecA, vecB2, delta2);

            ASM_SUB3(vecA, delta2, delta2);
            fn_80140E6C(delta2);
            if (!(delta2[0] * delta2[0] + delta2[1] * delta2[1] + delta2[2] * delta2[2] + 1.0f < lbl_8029CB08)) {
                f32 axis[3];
                f32 angle;

                ASM_CROSS(delta2, lbl_80166450 + 0xc, axis);
                fn_80140E6C(axis);
                angle = GetReflectionAngle(vecA[0] * delta2[0] + vecA[1] * delta2[1] + vecA[2] * delta2[2]);
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }

            {
                f32 out[3];
                fn_80012E04(arg0, arg1, out, lbl_8029CAD4);
                if (*(f32 *) (self + 0x3c) < out[1]) {
                    *(f32 *) (self + 0x3c) = out[1];
                }
            }
        }
    }
}
