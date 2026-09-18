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

#include "game/fn_8012B7E4.h"
#include "game/GetReflectionAngle.h"
#include "game/fn_800128F8.h"
#include "game/UpdateSwingCorridorMovementState.h"
#include "game/fn_80011DD0.h"
#include "game/fn_8001211C.h"
#include "game/fn_80141044.h"
#include "game/fn_80134D70.h"
#include "game/fn_80006F3C.h"
#include "game/fn_8004F6A4.h"
#include "game/ResolvedCourseHandle.h"

#include "game/InitRumbleChannelPattern.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/fn_8004FA08.h"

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



#include "game/fn_80012E04.h" /* real confirmed 4-arg signature (see that header's own doc comment) - was a stale local void-return/void*-param extern here, harmless since this call site's own result was always discarded, but now uses the real header instead */
/* FindNearestNodeAndStoreResult: real header (game/FindNearestNodeAndStoreResult.h)
 * declares a totally different-shaped `void FindNearestNodeAndStoreResult(s32 courseId,
 * void *dst, f32 *out, f32 baseValue)` that matches NEITHER this file's own
 * 3-arg call sites below NOR game/GroundProbeAndHitReactionMovementStates.c's
 * own (also 3-arg, s32-returning) call site - a pre-existing header/call-site
 * disagreement, not something this fusion pass introduced or resolved; kept
 * as the pre-existing local declaration rather than guessing which side is
 * right (flagged for a future real-disasm pass, out of scope here). */
extern s32 FindNearestNodeAndStoreResult(void *tree, void *pos, f32 *out);
extern f32 lbl_8029CADC;
extern f32 lbl_8029CB18;
/* fn_80011DD0/fn_8001211C/fn_8001C3B8/UpdateSwingCorridorMovementState sit inside this pass's
 * own 0x80011000-0x80021000 span but are not among its 11 assigned
 * targets - left as evidenced externs, not decompiled here. */
/* Real type is a pointer (see game/InitRumbleChannelPattern.h's own doc
 * comment) - was wrongly `extern f32` here, which would pass it through
 * a float register instead of r3; fixed. */
extern void *lbl_8029C068;
extern f32 lbl_8029CAD0;
extern f32 lbl_8029CB64;
extern f32 lbl_8029CB6C;
extern f32 lbl_8029CB78;
extern f32 lbl_8029CB7C;
extern f32 lbl_8029CB80;

/* fn_800AFFB4/fn_8001C3B8 (both below): each of this cluster's 4
 * functions independently declared its own real per-call-site arity for
 * these 2 shared callees (a real cross-TU signature disagreement from
 * separate compilation, not a bug) - UpdateSwingCorridorMovementState and
 * UpdateSwingRotationMovementState both call fn_800AFFB4 with the same
 * real 3-arg (out, z, x) shape; UpdateYWindowMovementState's own call is
 * 2-arg (out, x); UpdateYBlendMovementState's own call is 2-arg (out, y).
 * fn_8001C3B8 is 3-arg from UpdateSwingRotationMovementState but a real
 * 4-arg shape from UpdateYBlendMovementState (see that function's own
 * local declaration comment for the full derivation). MWCC hard-errors on
 * a block-scope extern that redeclares a visible file-scope one with a
 * different type, so none of these stay at file scope here - each
 * function below carries its own function-local extern (same fix class
 * as this project's DebugMarkerEventUtils.c fusion). */

/* fn_80140DE4's shared header (game/fn_80140DE4.h) types its 2nd param
 * f32* - this call site passes a u8*-typed pointer expression
 * (`obj + 0xf8`), which MWCC refuses to implicitly convert to f32*
 * (verified: "illegal implicit conversion from 'unsigned char *' to
 * 'float *'"). Kept local with the wider void* param instead. */
extern void fn_80140DE4(void *heading, void *out);
extern u8 lbl_80168EE0[];
extern void fn_8004F678(void *levelData);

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

/**
 * @note Address: 0x800191D4
 * @note Size: 0x15E4
 * @note Match: 54.29% (fuzzy)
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
    /* FLAGGED, NOT RESOLVED: fn_800AFFB4's own real canonical definition
     * (game/fn_800AFFB4.c, no header) is a 2-arg `s32 fn_800AFFB4(void
     * *out, s32 x)` - this call site (and UpdateSwingRotationMovementState's
     * own below) genuinely passes 3 arguments, and
     * game/GroundProbeAndHitReactionMovementStates.c's own
     * UpdateCorridorFallbackSearchMovementState call site has the same
     * disagreement. Not resolved here - kept function-local pending a real
     * ground-truth disasm pass at each of these specific call sites. */
    extern s32 fn_800AFFB4(void *out, s32 z, s32 x);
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

/**
 * @note Address: 0x8001A7B8
 * @note Size: 0x758
 * @note Match: 74.02% (fuzzy)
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
    /* raw GPR word args (lwz/stw at this call site, not lfs) - confirmed
     * NOT real float params despite the source values being f32 bit
     * patterns. Same real 3-arg shape UpdateSwingCorridorMovementState
     * uses. */
    extern s32 fn_800AFFB4(void *out, s32 z, s32 x);
    extern s32 fn_8001C3B8(void *actor, void *obj, f32 dt);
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

/**
 * @note Address: 0x8001AF10
 * @note Size: 0x808
 * @note Match: 70.98% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState (same actor movement/
 * collision cluster) - shares UpdateSwingRotationMovementState's own delta-normalize/dot/
 * cross-product/tail-dispatch block verbatim (the `else` branch below),
 * and UpdateCorridorFollowMovementState's own trail-marker-spawn block verbatim (the `if`
 * branch), but gates between them on the ACTOR'S OWN cached Y position
 * vs a window (`self->0x3c` vs `self->0x3c+self->0x24`) rather than a
 * corridor-array cursor - this variant has no corridor array at all.
 *
 * On entry, if `arg1->0x0` bit 0x100000 is set, clears it and derives a
 * fixed local frame from `self->0x5c` (fn_80140DE4 + a Gekko paired-
 * single cross-product against `lbl_80166450`'s row) into `self->0x44/
 * 0x48` and `self->0x50/0x54/0x58`. Ticks the anim clock, integrates
 * `self`'s own position by its cached velocity (`self->0xac...`
 * scaled by `dt`), then classifies the new Y against the movement band
 * (fn_800AFFB4, out of scope) to pick a boundary. If that boundary
 * exceeds `self->0x3c+self->0x24`, spawns a fade-out trail-marker
 * record (same shape as game/UpdateCorridorFollowMovementState.c's own); otherwise
 * normalizes the self-to-obj delta, mirrors it (negated if pointing
 * the "wrong way") into `arg1->0xf8...`, and runs the same fixed-axis
 * cross-product/rotation step as UpdateSwingRotationMovementState before falling into the
 * shared collision-dispatch tail (fn_800B7328/fn_800B32D0).
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8001AF10_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math).
 *
 * Match improved 69.42% -> 70.98% (byte length 1936 -> 1908, closer to
 * retail's real 2056) purely from being fused into the same TU as its 3
 * real MovementState siblings above - no source line changed here, only
 * the file's own register-pressure/scheduling context, the same class of
 * effect this project's file-fusion backlog exists to recover (see
 * kero-file-fusion skill's own "Why bother" section).
 */
void UpdateYWindowMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(s32 *) (obj + 0) & 0x800) {
        *(s32 *) (obj + 0) &= ~0x800;
        fn_80140DE4(self + 0x5c, obj + 0xf8);

        {
            register void *pSelf = self + 0x5c;
            register void *pRow = lbl_80166450 + 0xc;
            register void *dst = self + 0x44;
            ASM {
                psq_l f1, 0x0(pSelf), 0, 0
                lfs f29, 0x8(pSelf)
                lfs f28, 0x8(pRow)
                ps_merge10 f0, f1, f1
                psq_l f2, 0x0(pRow), 0, 0
                ps_mul f28, f1, f28
                ps_muls0 f1, f1, f2
                ps_msub f28, f2, f29, f28
                ps_msub f2, f2, f0, f1
                ps_merge11 f1, f28, f28
                ps_merge01 f2, f28, f2
                psq_st f1, 0x0(dst), 1, 0
                ps_neg f2, f2
                psq_st f2, 0x4(dst), 0, 0
            }
        }
        *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xc);
        *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
        *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    {
        register void *pPos = self + 0x38;
        register f32 dt = farg0;
        register void *pVel = self + 0xac;
        ASM {
            psq_l f3, 0x0(pVel), 0, 0
            psq_l f1, 0x0(pPos), 0, 0
            psq_l f2, 0x8(pVel), 1, 0
            psq_l f0, 0x8(pPos), 1, 0
            ps_madds0 f3, f3, dt, f1
            ps_madds0 f2, f2, dt, f0
            psq_st f3, 0x0(pPos), 0, 0
            psq_st f2, 0x8(pPos), 1, 0
        }
    }

    {
        /* Still-undecompiled callee out of this pass's scope - real 2-arg
         * shape confirmed via this function's own real disasm at each
         * call site, not chased transitively. */
        extern s32 fn_800AFFB4(void *out, s32 x);
        s32 band;
        f32 bound;
        u8 st[0x30];

        band = fn_800AFFB4(st, *(s32 *) (self + 0x38));
        switch (band) {
        case 1:
            bound = *(f32 *) (st + 0x24);
            break;
        case 2:
            bound = *(f32 *) (st + 0x1c);
            break;
        case 3:
            bound = *(f32 *) (st + 0x1c);
            if (!((bound - *(f32 *) (self + 0x3c)) < lbl_8029CAF4)) {
                bound = *(f32 *) (st + 0x24);
            }
            break;
        default:
            bound = *(f32 *) (self + 0x3c);
            break;
        }

        if (bound > *(f32 *) (self + 0x3c) + *(f32 *) (self + 0x24)) {
            /* Both sub-paths below fall through into the SAME "build and
             * spawn the trail marker" tail (real disasm: the counter>4
             * path's fn_800224DC(0xE) is immediately followed by an
             * unconditional branch INTO the fn_80141044/marker-build
             * code, not a separate exit) - only the extra 0x14D/0xF4
             * events and the fn_80006F3C-vs-fn_801420F8 reflect step are
             * skipped when the counter overflows. */
            u8 counter = *(u8 *) (obj + 0x7e) + 1;
            Mtx44 rotMtx;
            f32 angle;
            void *marker;

            *(u8 *) (obj + 0x7e) = counter;

            if (counter > 4U) {
                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x20;
                MaybeInvokeMarkerCallbackB(0x118, self + 0x38, 100.0f);
                fn_800224DC((s32) arg0, 0xE);
            } else {
                s32 vecOut[3];

                MaybeInvokeMarkerCallbackB(0x14D, self + 0x38, 100.0f);
                MaybeInvokeMarkerCallbackB(0xF4, self + 0x38, 100.0f);
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                if (fn_80006F3C(vecOut) != 0) {
                    *(s32 *) (obj + 0xf8) = vecOut[0];
                    *(s32 *) (obj + 0xfc) = vecOut[1];
                    *(s32 *) (obj + 0x100) = vecOut[2];
                } else {
                    fn_801420F8(rotMtx, lbl_8029CB7C * (fn_80141044() - lbl_8029CAE8));
                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                }
            }

            angle = fn_80141044();
            marker = *(void **) (obj + 0x110);
            *(f32 *) ((u8 *) marker + 0xc) = lbl_8029CB38;
            *(f32 *) ((u8 *) marker + 0x0) = fn_80041A14(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
            *(s32 *) ((u8 *) marker + 0x24) = *(s32 *) (obj + 0xf8);
            *(s32 *) ((u8 *) marker + 0x28) = *(s32 *) (obj + 0xfc);
            *(s32 *) ((u8 *) marker + 0x2c) = *(s32 *) (obj + 0x100);
            *(s32 *) ((u8 *) marker + 0x18) = *(s32 *) (self + 0x38);
            *(s32 *) ((u8 *) marker + 0x1c) = *(s32 *) (self + 0x3c);
            *(s32 *) ((u8 *) marker + 0x20) = *(s32 *) (self + 0x40);
            *(f32 *) ((u8 *) marker + 0x8c) = lbl_8029CAD4;

            if (fn_80040FEC(marker, (u8 *) marker + 0x54, 0) != 0) {
                fn_8003ED64(marker);
                *(u16 *) ((u8 *) marker + 0x7e) = 0;

                fn_800224DC((s32) arg0, 0xB);
                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                    fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                }
                {
                    u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                    s8 idx = *(s8 *) (slot + 0x91);
                    if (idx >= 0) {
                        InitRumbleChannelPattern(lbl_8029C068, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                    }
                }
            }
        } else {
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

            {
                /* Real reduction only combines the Y/Z terms (`ps_sum0`'s
                 * real frD.ps0 = frA.ps0 + frB.ps1 semantics drop the X*X
                 * term here) - confirmed via disasm, same class of gotcha
                 * as UpdateSwingRotationMovementState's own equivalent block. */
                f32 rowDot = *(f32 *) (self + 0x54) * *(f32 *) (lbl_80166450 + 0x10) +
                             *(f32 *) (self + 0x58) * *(f32 *) (lbl_80166450 + 0x14);
                if (rowDot < lbl_8029CB18) {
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
                        f32 angle = -GetReflectionAngle(rowDot) * lbl_8029CAF0;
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
                u8 st2[0x30];

                {
                    register void *a = obj + 0x104;
                    register void *b = self + 0x38;
                    register void *dst = st2 + 0x10;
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
                    register void *dst = st2 + 0x1c;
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
                vecB[0] = *(f32 *) (st2 + 0x1c);
                vecB[1] = *(f32 *) (st2 + 0x20);
                vecB[2] = *(f32 *) (st2 + 0x24);

                if (fn_800B7328(arg0, st2 + 0x8, st2 + 0x1c, st2 + 0x10, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
                    u8 kind = *(u8 *) ((u8 *) *(void **) (st2 + 0x8) + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = fn_8003E43C(arg0, self + 0x38);
                        u8 sub = *(u8 *) ((u8 *) *(void **) (st2 + 0x8) + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = *(u8 **) (st2 + 0x8);
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(arg0, self + 0x38);
                        hitNode = *(u8 **) (st2 + 0x8);
                        break;
                    default:
                        hitNode = *(u8 **) (st2 + 0x8);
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
                            register void *dst = st2 + 0x28;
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
                            fn_800B32D0(hitNode, arg0, vecC, st2 + 0x28, *(f32 *) (obj + 0x80), vecC[2], vecC[0]);
                        }

                        fn_800224DC((s32) arg0, 0x17);
                    }
                }
            }
        }
    }
}

/**
 * @note Address: 0x8001B718
 * @note Size: 0xCA0
 * @note Match: 71.76% (fuzzy)
 *
 * Largest sibling of the actor movement/collision cluster filling this
 * whole 0x800114F4-0x80021000 span (UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/
 * UpdateSwingRotationMovementState/UpdateYWindowMovementState). Shares UpdateSwingRotationMovementState's own entry dispatch
 * shape (bit 0x80000000 forwards to UpdateSwingCorridorMovementState or UpdateSwingRotationMovementState; bit
 * 0x800 clears and re-derives a fixed local frame from `self->0x5c` via
 * a Gekko cross-product against `lbl_80166450`'s row, then tries
 * fn_80011DD0/fn_8001211C against the shared `lbl_80168EE0` per-segment
 * table) and its own tail (fixed-axis cross-product/rotation, then the
 * standard collision-dispatch block).
 *
 * The middle section blends `self`'s cached Y toward `obj->0x9c` (a
 * target), scaled by `obj->0xa4*obj->0x10` when clamped by
 * `lbl_8029CB08`, classifies the blended position against the movement
 * band (fn_800AFFB4, out of scope) twice (once to decide whether to
 * spawn a trail-marker record when the actor is moving the "wrong way"
 * relative to `obj->0xa8`'s sign, matching game/UpdateCorridorFollowMovementState.c's own
 * spawn block; once more - only when NOT spawning - to nudge the
 * blended Y toward one of 3 band-boundary candidates before committing
 * it and calling fn_8001C3B8), then runs the same normalized-delta /
 * negate-if-wrong-way mirroring and swing-counter position-nudge blocks
 * as UpdateSwingRotationMovementState.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8001B718_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math).
 *
 * Match improved 70.05% -> 71.76% (byte length 3028 -> 3000, closer to
 * retail's real 3232) purely from being fused into the same TU as its 3
 * real MovementState siblings above - no source line changed here, only
 * the file's own register-pressure/scheduling context, the same class of
 * effect this project's file-fusion backlog exists to recover (see
 * kero-file-fusion skill's own "Why bother" section).
 */
void UpdateYBlendMovementState(void *arg0, void *arg1, f32 farg0) {
    /* fn_800AFFB4's own `out` argument is a pointer into the MIDDLE of a
     * caller-owned scratch record (see game/UpdateCorridorFollowMovementState.c's
     * own doc comment for the full writeup of this cluster-wide idiom).
     * Some call sites in this function additionally leave a 2nd word live
     * in a register beyond `out`/`y` - not confirmed as a real 3rd
     * argument (same unresolved ambiguity noted in
     * game/UpdateCorridorFollowMovementState.c), so kept at this
     * cluster's already-established 2-arg shape for consistency. */
    extern s32 fn_800AFFB4(void *out, s32 y);
    /* fn_8001C3B8's real arity is genuinely ambiguous across this
     * cluster's own call sites (UpdateSwingRotationMovementState calls it
     * with just 3 args; here a 4th word is also live at the real `bl`) -
     * kept as the richest confirmed shape for THIS file's own call, not
     * reconciled against UpdateSwingRotationMovementState's simpler one.
     * A prior version of this comment claimed that 4th value was "the
     * pre-update Y position, resident in f2" - re-verified against real
     * disasm and both halves were wrong: by the actual `bl`, the live
     * register is r5 (a GPR, not f2/any FPR), and its value is the raw
     * bits of the already-updated (post `posY += obj->0x9c`) NEW posY -
     * the exact same word `self->0x3c` gets set to immediately before
     * this call, reloaded from the same stack slot (`lwz r5, ...` right
     * after `stfs f0, ...`), not a fresh subtraction back to the
     * pre-blend value. Declared s32 (a raw-bits GPR forward, not a real
     * float register argument), matching this cluster's established
     * fn_800AFFB4 idiom. */
    extern s32 fn_8001C3B8(void *actor, void *obj, f32 dt, s32 newPosYBits);
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~0x4211) | 0x20;
        *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
        fn_8004F678(g_levelData);
        if (*(s32 *) (obj + 0) & 0x1000) {
            fn_800224DC((s32) arg0, 0x14);
            UpdateSwingCorridorMovementState(arg0, arg1, farg0);
            return;
        }
        fn_800224DC((s32) arg0, 0x13);
        UpdateSwingRotationMovementState(arg0, arg1, farg0);
        return;
    }

    if (*(s32 *) (obj + 0) & 0x800) {
        *(s32 *) (obj + 0) &= ~0x811;
        fn_80140DE4(self + 0x5c, obj + 0xf8);

        {
            register void *pSelf = self + 0x5c;
            register void *pRow = lbl_80166450 + 0xc;
            register void *dst = self + 0x44;
            ASM {
                psq_l f1, 0x0(pSelf), 0, 0
                lfs f25, 0x8(pRow)
                psq_l f2, 0x0(pRow), 0, 0
                ps_merge10 f0, f1, f1
                ps_mul f25, f1, f25
                lfs f26, 0x8(pSelf)
                ps_muls0 f1, f1, f2
                ps_msub f25, f2, f26, f25
                ps_msub f2, f2, f0, f1
                ps_merge11 f1, f25, f25
                ps_merge01 f2, f25, f2
                psq_st f1, 0x0(dst), 1, 0
                ps_neg f2, f2
                psq_st f2, 0x4(dst), 0, 0
            }
        }
        *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xc);
        *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
        *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);

        {
            u8 *seg = lbl_80168EE0 + *(u16 *) (obj + 0x78) * 0x14;
            if (fn_80011DD0(arg0, arg1, obj + 0x10, *(f32 *) seg) != 0 ||
                fn_8001211C(arg0, *(f32 *) seg) != 0) {
                *(s32 *) (obj + 0) |= 0x1000;
            }
        }

        *(u8 *) (obj + 0x47) = (u8) ((MTRandomSmall() & 3) + 3);
        if (!(*(s32 *) (obj + 0) & 0x10)) {
            *(s32 *) (obj + 0) |= 0x10;
            fn_8004FA08(arg0);
            MaybeInvokeMarkerCallbackB(0x150, self + 0x38, 100.0f);
        }
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    {
        f32 posX = *(f32 *) (self + 0x38);
        f32 posY = *(f32 *) (self + 0x3c);
        s32 posZ = *(s32 *) (self + 0x40);

        posY -= *(f32 *) (obj + 0x9c);
        {
            f32 rate = *(f32 *) (obj + 0xa4);
            f32 absRate = rate < 0.0f ? -rate : rate;
            if (absRate > lbl_8029CB08) {
                register void *pPos;
                register f32 scale = rate * *(f32 *) (obj + 0x10);
                f32 tmp[3];

                tmp[0] = posX;
                tmp[1] = posY;
                *(s32 *) &tmp[2] = posZ;
                pPos = tmp;
                {
                    register void *pVel = self + 0x5c;
                    ASM {
                        psq_l f3, 0x0(pVel), 0, 0
                        psq_l f1, 0x0(pPos), 0, 0
                        psq_l f2, 0x8(pVel), 1, 0
                        psq_l f0, 0x8(pPos), 1, 0
                        ps_madds0 f3, f3, scale, f1
                        ps_madds0 f2, f2, scale, f0
                        psq_st f3, 0x0(pPos), 0, 0
                        psq_st f2, 0x8(pPos), 1, 0
                    }
                }
                posX = tmp[0];
                posY = tmp[1];
                posZ = *(s32 *) &tmp[2];
            }
        }

        {
            s32 band;
            f32 bound;
            u8 st[0x30];

            band = fn_800AFFB4(st, *(s32 *) &posY);
            switch (band) {
            case 1:
                bound = *(f32 *) (st + 0x24);
                break;
            case 2:
                bound = *(f32 *) (st + 0x1c);
                break;
            case 3:
                bound = *(f32 *) (st + 0x1c);
                if (!((bound - posY) < lbl_8029CAF4)) {
                    bound = *(f32 *) (st + 0x24);
                }
                break;
            default:
                bound = posY;
                break;
            }

            if ((*(f32 *) (obj + 0xa8) > lbl_8029CAD4 && bound < posY) ||
                (*(f32 *) (obj + 0xa8) < lbl_8029CAD4 && bound > posY)) {
                if (!(*(u8 *) ((u8 *) *(void **) (obj + 0x118) + 0x26) & 2)) {
                    s32 zone;
                    if (*(s32 *) ((u8 *) g_levelData + 4) & 0x08000000) {
                        zone = -1;
                    } else {
                        zone = *(s32 *) ((u8 *) g_levelData + 0x29C);
                    }

                    if (zone != 0xA) {
                        s32 band2 = fn_800AFFB4(st, *(s32 *) &posX);

                        if (band2 != 0 && (*(s32 *) ((u8 *) *(void **) (st + 0x2c) + 0x10) & 0x1000)) {
                            /* Both sub-paths below fall through into the
                             * SAME "build and spawn the trail marker" tail
                             * (real disasm: the counter>4 path's
                             * fn_800224DC(0xE) is immediately followed by
                             * an unconditional branch INTO the
                             * fn_80141044/marker-build code, not a
                             * separate exit) - only the extra 0x14D/0xF4
                             * events and the fn_80006F3C-vs-fn_801420F8
                             * reflect step are skipped when the counter
                             * overflows. The whole spawn (either sub-path)
                             * then returns immediately - real disasm
                             * branches straight to this function's own
                             * epilogue, skipping the collision-dispatch
                             * tail below entirely for this frame. */
                            u8 counter = *(u8 *) (obj + 0x7e) + 1;
                            Mtx44 rotMtx;
                            f32 angle;
                            void *marker;

                            *(u8 *) (obj + 0x7e) = counter;

                            if (counter > 4U) {
                                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                                *(s32 *) ((u8 *) g_levelData + 4) |= 0x20;
                                MaybeInvokeMarkerCallbackB(0x118, self + 0x38, 100.0f);
                                fn_800224DC((s32) arg0, 0xE);
                            } else {
                                s32 vecOut[3];

                                MaybeInvokeMarkerCallbackB(0x14D, self + 0x38, 100.0f);
                                MaybeInvokeMarkerCallbackB(0xF4, self + 0x38, 100.0f);
                                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                                if (fn_80006F3C(vecOut) != 0) {
                                    *(s32 *) (obj + 0xf8) = vecOut[0];
                                    *(s32 *) (obj + 0xfc) = vecOut[1];
                                    *(s32 *) (obj + 0x100) = vecOut[2];
                                } else {
                                    fn_801420F8(rotMtx, lbl_8029CB7C * (fn_80141044() - lbl_8029CAE8));
                                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                                }
                            }

                            angle = fn_80141044();
                            marker = *(void **) (obj + 0x110);
                            *(f32 *) ((u8 *) marker + 0xc) = lbl_8029CB38;
                            *(f32 *) ((u8 *) marker + 0x0) = fn_80041A14(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
                            *(s32 *) ((u8 *) marker + 0x24) = *(s32 *) (obj + 0xf8);
                            *(s32 *) ((u8 *) marker + 0x28) = *(s32 *) (obj + 0xfc);
                            *(s32 *) ((u8 *) marker + 0x2c) = *(s32 *) (obj + 0x100);
                            *(s32 *) ((u8 *) marker + 0x18) = *(s32 *) &posX;
                            *(s32 *) ((u8 *) marker + 0x1c) = *(s32 *) &posY;
                            *(s32 *) ((u8 *) marker + 0x20) = posZ;
                            *(f32 *) ((u8 *) marker + 0x8c) = lbl_8029CAD4;

                            if (fn_80040FEC(marker, (u8 *) marker + 0x54, 0) != 0) {
                                fn_8003ED64(marker);
                                *(u16 *) ((u8 *) marker + 0x7e) = 0;

                                fn_800224DC((s32) arg0, 0xB);
                                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                                    fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                                }
                                {
                                    u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                                    s8 idx = *(s8 *) (slot + 0x91);
                                    if (idx >= 0) {
                                        InitRumbleChannelPattern(lbl_8029C068, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                                    }
                                }
                            }
                            return;
                        }
                    }
                }
            }

            /* not spawning this frame - nudge the blended Y toward a
             * 2nd band-boundary classification before committing it */
            if ((u32) *(u32 *) (obj + 0xB8) >= 0x31FU) {
                s32 band3 = fn_800AFFB4(st, *(s32 *) &posX);
                switch (band3) {
                case 1:
                    if ((posY - *(f32 *) (st + 0x24)) > lbl_8029CB08) {
                        posY += (*(f32 *) (st + 0x24) - posY) * lbl_8029CAF0;
                    }
                    break;
                case 2: {
                    f32 d = *(f32 *) (st + 0x1c) - posY;
                    if (d > lbl_8029CB08) {
                        posY += d * lbl_8029CAF0;
                    }
                    break;
                }
                case 3: {
                    f32 d = *(f32 *) (st + 0x1c) - posY;
                    if (d < lbl_8029CAF4) {
                        posY += d * lbl_8029CAF0;
                    } else {
                        posY += (*(f32 *) (st + 0x24) - posY) * lbl_8029CAF0;
                    }
                    break;
                }
                }
            }

            *(s32 *) (self + 0x38) = *(s32 *) &posX;
            posY += *(f32 *) (obj + 0x9c);
            *(s32 *) (self + 0x3c) = *(s32 *) &posY;
            *(s32 *) (self + 0x40) = posZ;

            {
                s32 noRotate = fn_8001C3B8(arg0, arg1, farg0, *(s32 *) &posY) == 0;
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

                if (*(u8 *) (obj + 0x47) != 0) {
                    u8 *p2;
                    f32 mid[3];
                    f32 bound2;
                    s32 band4;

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

                    band4 = fn_800AFFB4(st, *(s32 *) &mid[1]);
                    switch (band4) {
                    case 1:
                        bound2 = *(f32 *) (st + 0x24);
                        break;
                    case 2:
                        bound2 = *(f32 *) (st + 0x1c);
                        break;
                    case 3:
                        bound2 = *(f32 *) (st + 0x1c);
                        if (!((bound2 - mid[1]) < lbl_8029CAF4)) {
                            bound2 = *(f32 *) (st + 0x24);
                        }
                        break;
                    default:
                        bound2 = mid[1];
                        break;
                    }
                    mid[1] = bound2;
                    fn_80050470(mid);
                }

                if (noRotate) {
                    f32 rowDot = *(f32 *) (self + 0x54) * *(f32 *) (lbl_80166450 + 0x10) +
                                 *(f32 *) (self + 0x58) * *(f32 *) (lbl_80166450 + 0x14);
                    if (rowDot < lbl_8029CB18) {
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
                            f32 angle = -GetReflectionAngle(rowDot) * lbl_8029CAF0;
                            AxisAngleToMtx44(rotMtx, axis, angle);
                            TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                        }
                    }
                }
            }

            if ((u32) *(u32 *) (obj + 0xB8) >= 0x3E7U) {
                if (*(s32 *) (obj + 0) & 0x1000) {
                    fn_800224DC((s32) arg0, 0x15);
                } else {
                    *(f32 *) (obj + 0xC4) = lbl_8029CAFC;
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
    }
}
