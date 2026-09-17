#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/fn_80141044.h"
#include "game/BuildRotationMatrices.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80134D70.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/fn_80041A14.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/UpdateHitReactionMovementState.h"
#include "game/PoolNodeList.h"
#include "game/ResolvedCourseHandle.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Repeated Gekko paired-single islands - shared as macros per
 * game/kero_ps_math_asm_blocks convention (semicolon-separated
 * statements: MWCC's inline asm needs real newlines between mnemonics
 * that a backslash-continued macro body collapses away otherwise).
 * Register choice (f0-f3) is a fixed internal scratch set for each
 * self-contained expansion, not independently confirmed against
 * retail's own per-site allocation. */
#define ASM_ADD3(A, B, DST) \
    do { \
        register void *a_ = (A); \
        register void *b_ = (B); \
        register void *dst_ = (DST); \
        ASM { psq_l f3, 0x0(a_), 0, 0 ; psq_l f1, 0x0(b_), 0, 0 ; psq_l f2, 0x8(a_), 1, 0 ; psq_l f0, 0x8(b_), 1, 0 ; \
              ps_add f3, f3, f1 ; ps_add f2, f2, f0 ; \
              psq_st f3, 0x0(dst_), 0, 0 ; psq_st f2, 0x8(dst_), 1, 0 } \
    } while (0)

#define ASM_SUB3(A, B, DST) \
    do { \
        register void *a_ = (A); \
        register void *b_ = (B); \
        register void *dst_ = (DST); \
        ASM { psq_l f3, 0x0(a_), 0, 0 ; psq_l f1, 0x0(b_), 0, 0 ; psq_l f2, 0x8(a_), 1, 0 ; psq_l f0, 0x8(b_), 1, 0 ; \
              ps_sub f3, f3, f1 ; ps_sub f2, f2, f0 ; \
              psq_st f3, 0x0(dst_), 0, 0 ; psq_st f2, 0x8(dst_), 1, 0 } \
    } while (0)

/* dst = cross-like shuffle of vecA against `row` (same idiom as
 * game/UpdateSwingRotationMovementState.c's own tail rotation step). */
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
extern u8 lbl_80166450[]; /* shared identity-matrix-shaped constant, row[1] (+0xC) used as a fixed cross-product axis - see game/DrawChampionAimRibbon.c's own doc comment */
extern void *g_levelData;
extern f32 lbl_8029BC4C;
extern f32 lbl_8029CAC8;
extern u16 lbl_8029CACC;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB18;
extern f32 lbl_8029CB24;
extern f32 lbl_8029CB28;
extern f32 lbl_8029CB2C;
extern f32 lbl_8029CB30;


/* Still-undecompiled siblings in this dispatch table, OUTSIDE this
 * pass's 4 assigned targets. Real disasm shows several of them invoked
 * with NO explicit register reload before their `bl` (r3/r4/f1 simply
 * carry the switch's own (arg0, arg1, farg0) unchanged) - correlated
 * exactly with which jump-table index is UNIQUE vs SHARED between 2+
 * case labels (shared targets DO get an explicit reload); given the 5
 * already-landed siblings above share this exact (void*, void*, f32)
 * signature regardless of whether their own call sites here reload,
 * the same signature/argument shape is used uniformly below and MWCC's
 * own codegen is left to decide the reload, matching the fact that
 * UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateYWindowMovementState/UpdateYBlendMovementState/UpdateSwingRotationMovementState (already
 * confirmed 3-arg) are ALSO among the "no reload" call sites here. */
extern void UpdateCorridorFallbackSearchMovementState(void *arg0, void *arg1, f32 farg0);
/* a DIFFERENT, materially different ground/ledge-probe subsystem per this pass's own scope note - not chased, only called from here */
/* UpdateGroundLedgeProbeMovementState.h/UpdateCorridorGroundNormalMovementState.h - real definitions both confirmed decompiled;
 * UpdateGroundLedgeProbeMovementState's real return type is f32 (see its own header), discarded
 * here since this dispatch call site uses it as a void statement - headers
 * used directly instead of local externs to keep the real signature (was
 * flagged void by a scattered-extern scan; fixed to match). */
#include "game/UpdateGroundLedgeProbeMovementState.h" /* same note as UpdateHitReactionMovementState */
#include "game/UpdateCorridorGroundNormalMovementState.h"

extern s32 fn_8012B7E4(void *actor, s32 kind, void *ref, f32 *out, s32 zero, void *arr);
extern void ComputeNormalizedDelta(f32 *out, f32 *a, f32 *b);
#include "game/fn_8001267C.h"
#include "game/AddPlayerSlotFloatDelta.h"
#include "game/IncrementStickyErrorCounter.h"
#include "game/UpdateGroundProbeMovementState.h"
#include "game/UpdateHoleCompletionMovementState.h"
#include "game/UpdateSwingCorridorMovementState.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/UpdateYWindowMovementState.h"
#include "game/UpdateYBlendMovementState.h"
#include "game/UpdateCorridorFollowMovementState.h"
#include "game/UpdateCorridorFollowVariantMovementState.h"
#include "game/fn_8000716C.h"
#include "game/fn_800071FC.h"
#include "game/fn_80007420.h"
#include "game/fn_80014928.h"
#include "game/fn_800151E8.h"
#include "game/fn_80015C70.h"
#include "game/fn_80016468.h"
#include "game/fn_8001884C.h"
#include "game/fn_80018EF0.h"
#include "game/fn_8001FA6C.h"
#include "game/fn_80020F78.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_80050470.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
extern void fn_80012E04(void *actor, void *obj, void *pos, f32 weight);
extern f32 fn_800AFFB4(void *out, s32 y, s32 x);
extern f32 fn_801405A4(f32 x);
extern s32 fn_8003E43C(void *a, void *b);
extern void fn_800224DC(s32 self, s32 index);

/**
 * @note Address: 0x80013024
 * @note Size: 0xE20
 * @note Match: 59.57%
 *
 * Top-level per-state dispatcher for the actor movement/collision
 * cluster filling this whole 0x800114F4-0x80021000 span: switches on
 * `obj->0x7A` (via `jumptable_80166498`) to one of ~30 movement-state
 * handlers, including the already-landed siblings UpdateCorridorFollowMovementState/
 * UpdateCorridorFollowVariantMovementState/UpdateYWindowMovementState/UpdateYBlendMovementState/UpdateSwingRotationMovementState/UpdateSwingCorridorMovementState/
 * UpdateGroundProbeMovementState/UpdateHoleCompletionMovementState.
 *
 * On entry, if `obj->0x0` bit 0x80 is set, forwards to fn_800071FC
 * (either with `fn_8000716C()`'s own non-null return as the first arg,
 * or `g_levelData+0x7C0` as a fallback) and, if the level's own course-
 * state (`g_levelData->0x298`) isn't flagged done (bit 0x20000000),
 * derives a local reference/out pair via fn_8012B7E4(kind=3)/
 * ComputeNormalizedDelta and writes 2 chained cross-product axes into that
 * course-state's own 0x50/0x54/0x58 and 0x44/0x48 fields, then returns
 * immediately (never reaching the switch below).
 *
 * Otherwise, dispatches on `obj->0x7A`. Cases 0/4 tick the anim clock
 * and reset a pending "reduce accuracy" flag. Cases 16 and 5 each
 * independently re-derive the same "advance to next corridor node,
 * cross-product-rotate `self->0x44` if the delta clears a threshold,
 * then dispatch on fn_8001267C's own classification" shape (real
 * retail duplication, not shared here either). Case 33 blends `self`'s
 * position toward a fixed target using `self->0x50/0x58`/`self->0x5C/
 * 0x64` weights, then runs the exact same collision-dispatch tail as
 * UpdateSwingRotationMovementState.c's own ending. After the switch, if the level has a
 * hazard sound slot (`g_resolvedCourseHandle.hazardSoundSlot`) and the state is one of
 * 0x11/0x13/0x18/0x1E, accumulates farg0 into `obj->0x11C` and fires
 * `fn_80134D70` once it crosses a threshold; if `obj->0x7A>=7`, checks
 * `ComputeXZDistance` against `lbl_8029BFE8` for `AddPlayerSlotFloatDelta`;
 * if this actor owns the level's "active" slot, re-derives the same
 * course-state cross-product axes as the entry block and checks
 * `g_levelData->0x85F0` against several difficulty-scaled Y thresholds
 * to flag a sticky-error counter; finally releases `obj->0x120`'s pool
 * node once the state leaves 0x18/0x19.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s) and the self-relative
 * `jumptable_80166498` (game/sweep_data/sweep_data_80164714.c). All
 * Gekko paired-single math hand-transcribed as inline asm via the
 * ASM_ADD3/ASM_SUB3/ASM_CROSS macros above (m2c cannot decode ps_*
 * math) - register choice inside each macro is a fixed internal
 * scratch set, not independently confirmed against retail's own
 * per-site allocation.
 */
void DispatchActorMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x80) {
        s32 slot = fn_8000716C();

        if (slot != 0) {
            fn_800071FC((void *) slot, arg0, arg1);
            *(u32 *) (obj + 0) |= 0x80;
        } else {
            fn_800071FC((u8 *) g_levelData + 0x7C0, arg0, arg1);
        }

        {
            u8 *courseState = *(u8 **) ((u8 *) g_levelData + 0x298);

            if (!(*(u32 *) (courseState + 0x10) & 0x20000000)) {
                struct {
                    f32 val;
                    u16 idx;
                } ref;
                f32 out[3];

                ref.val = lbl_8029CAC8;
                ref.idx = lbl_8029CACC;

                if (fn_8012B7E4(arg0, 3, &ref, out, 0, NULL) != 0) {
                    f32 a[3];
                    f32 b[3];

                    *(f32 *) (courseState + 0x38) = out[0];
                    *(f32 *) (courseState + 0x3C) = out[1];
                    *(f32 *) (courseState + 0x40) = out[2];
                    ComputeNormalizedDelta((f32 *) (courseState + 0x5c), a, b);
                    ASM_CROSS(self + 0x44, courseState + 0x5c, courseState + 0x50);
                    ASM_CROSS(courseState + 0x5c, courseState + 0x50, courseState + 0x44);
                }
            }
        }
        return;
    }

    *(s32 *) (obj + 0xec) = *(s32 *) (self + 0x38);
    *(f32 *) (obj + 0xf0) = *(f32 *) (self + 0x3c);
    *(s32 *) (obj + 0xf4) = *(s32 *) (self + 0x40);
    *(u32 *) (obj + 0) &= ~0x2000;

    switch (*(u8 *) (obj + 0x7a)) {
    case 0:
    case 4:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        fn_80012E04(arg0, arg1, self + 0x38, *(f32 *) (obj + 0x9c));
        if (*(u32 *) ((u8 *) g_levelData + 4) & 0x400) {
            *(u32 *) ((u8 *) g_levelData + 4) &= ~0x400;
        }
        break;

    case 9:
        fn_80020F78(arg0, arg1, farg0);
        break;
    case 10:
        UpdateCorridorFollowVariantMovementState(arg0, arg1, farg0);
        break;
    case 11:
        UpdateCorridorFollowMovementState(arg0, arg1, farg0);
        break;
    case 3:
        fn_8001FA6C(arg0, arg1, farg0);
        break;
    case 12:
    case 13:
        UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
        break;
    case 14:
    case 15:
        UpdateCorridorGroundNormalMovementState(arg0, arg1, farg0);
        break;
    case 6:
    case 32:
        fn_80018EF0(arg0, arg1, farg0);
        break;
    case 31:
        UpdateHitReactionMovementState(arg0, arg1, farg0);
        break;
    case 25:
        UpdateGroundLedgeProbeMovementState(arg0, arg1, farg0);
        break;

    case 16: {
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

            fn_8012B7E4(arg0, 2, &lbl_8029BC4C, vecB, 0, arr);
            ComputeNormalizedDelta(vecA, vecB, delta2);

            ASM_SUB3(vecA, delta2, delta2);
            fn_80140E6C(delta2);
            if (!(delta2[0] * delta2[0] + delta2[1] * delta2[1] + delta2[2] * delta2[2] + 1.0f < lbl_8029CB08)) {
                f32 axis[3];
                f32 angle = fn_801405A4(vecA[0] * delta2[0] + vecA[1] * delta2[1] + vecA[2] * delta2[2]);
                ASM_CROSS(delta2, lbl_80166450 + 0xc, axis);
                fn_80140E6C(axis);
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }
        }

        {
            s32 pos[3];
            void *hitOut;
            s32 kind;

            pos[0] = *(s32 *) (self + 0x38);
            pos[1] = *(s32 *) (self + 0x3c);
            pos[2] = *(s32 *) (self + 0x40);
            kind = fn_8001267C(arg0, arg1, 4, pos, &hitOut);
            if (kind == 2 || kind == 3) {
                s32 fireMarker = 1;

                if (kind == 2 && !(*(u32 *) (*(u8 **) (obj + 0x118) + 0x26) & 2)) {
                    s32 courseState = (*(u32 *) ((u8 *) g_levelData + 4) & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29C);
                    fireMarker = !((courseState != 0xA) && (hitOut != NULL) && (*(u32 *) ((u8 *) hitOut + 0x10) & 0x1000));
                }

                if (fireMarker) {
                    fn_800224DC((s32) arg0, 0x11);
                } else {
                    fn_800224DC((s32) arg0, 0x12);
                }

                fn_80140DE4(self + 0x5c, obj + 0xf8);
                ASM_CROSS(obj + 0xf8, lbl_80166450 + 0xc, self + 0x44);
                *(f32 *) (self + 0x50) = *(f32 *) (lbl_80166450 + 0xc);
                *(f32 *) (self + 0x54) = *(f32 *) (lbl_80166450 + 0x10);
                *(f32 *) (self + 0x58) = *(f32 *) (lbl_80166450 + 0x14);
            }
        }
        break;
    }

    case 17:
        UpdateYBlendMovementState(arg0, arg1, farg0);
        break;
    case 18:
        UpdateYWindowMovementState(arg0, arg1, farg0);
        break;
    case 19:
        UpdateSwingRotationMovementState(arg0, arg1, farg0);
        break;
    case 20:
    case 21:
        UpdateSwingCorridorMovementState(arg0, arg1, farg0);
        break;
    case 22:
        fn_8001884C(arg0, arg1, farg0);
        break;
    case 23:
        UpdateHoleCompletionMovementState(arg0, arg1, farg0);
        break;

    case 1:
        *(u16 *) (obj + 0x7e) = 0;
        fn_80012E04(arg0, arg1, self + 0x38, *(f32 *) (obj + 0x9c));
        break;

    case 2:
        fn_80016468(arg0, arg1, farg0);
        break;

    case 5: {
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

            fn_8012B7E4(arg0, 2, &lbl_8029BC4C, vecB, 0, arr);
            ComputeNormalizedDelta(vecA, vecB, delta2);

            ASM_SUB3(vecA, delta2, delta2);
            fn_80140E6C(delta2);
            if (!(delta2[0] * delta2[0] + delta2[1] * delta2[1] + delta2[2] * delta2[2] + 1.0f < lbl_8029CB08)) {
                f32 axis[3];
                f32 angle = fn_801405A4(vecA[0] * delta2[0] + vecA[1] * delta2[1] + vecA[2] * delta2[2]);
                ASM_CROSS(delta2, lbl_80166450 + 0xc, axis);
                fn_80140E6C(axis);
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }
        }
        break;
    }

    case 24:
        fn_80015C70(arg0, arg1, farg0);
        break;
    case 26:
    case 29:
        fn_800151E8(arg0, arg1, farg0);
        break;
    case 7:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        break;
    case 27:
        fn_80014928(arg0, arg1, farg0);
        break;
    case 28:
        UpdateGroundProbeMovementState(arg0, arg1, farg0);
        break;

    case 33: {
        f32 wB, wA;

        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        wB = *(f32 *) (obj + 0xa8);
        wA = *(f32 *) (obj + 0xa4);

        *(f32 *) (self + 0x38) = *(f32 *) (self + 0x38) + *(f32 *) (self + 0x50) * wB + *(f32 *) (self + 0x5c) * wA;
        *(f32 *) (self + 0x3c) = *(f32 *) (self + 0x3c) + *(f32 *) (self + 0x54) * wB + *(f32 *) (self + 0x60) * wA;
        *(f32 *) (self + 0x40) = *(f32 *) (self + 0x40) + *(f32 *) (self + 0x58) * wB + *(f32 *) (self + 0x64) * wA;

        if (*(u32 *) (obj + 0) & 0x80000000U) {
            fn_800224DC((s32) arg0, *(u8 *) (obj + 0x7b));
        }

        if (!(*(u32 *) (obj + 0) & 0x2000)) {
            u8 *node = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

            *(u32 *) (obj + 0) |= 0x2000;

            {
                register void *p = node;
                register void *out = obj + 0x104;
                register const f32 *pHalf = &kHalf;
                ASM { psq_l f3, 0x0(p), 0, 0 ; psq_l f1, 0x10(p), 0, 0 ; psq_l f2, 0x8(p), 1, 0 ; ps_add f3, f3, f1 ; \
                      psq_l f0, 0x18(p), 1, 0 ; lfs f1, 0(pHalf) ; ps_add f2, f2, f0 ; \
                      ps_mul f3, f3, f1 ; ps_mul f2, f2, f1 ; \
                      psq_st f3, 0x0(out), 0, 0 ; psq_st f2, 0x8(out), 1, 0 }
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

                    if (!(*(u32 *) (obj + 0) & 0x2000)) {
                        u8 *node2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

                        *(u32 *) (obj + 0) |= 0x2000;

                        {
                            register void *p = node2;
                            register void *out = obj + 0x104;
                            register const f32 *pHalf = &kHalf;
                            ASM { psq_l f3, 0x0(p), 0, 0 ; psq_l f1, 0x10(p), 0, 0 ; psq_l f2, 0x8(p), 1, 0 ; ps_add f3, f3, f1 ; \
                                  psq_l f0, 0x18(p), 1, 0 ; lfs f1, 0(pHalf) ; ps_add f2, f2, f0 ; \
                                  ps_mul f3, f3, f1 ; ps_mul f2, f2, f1 ; \
                                  psq_st f3, 0x0(out), 0, 0 ; psq_st f2, 0x8(out), 1, 0 }
                        }
                        {
                            Mtx44 mtx2;
                            BuildNodeLocalToWorldMtx(mtx2, arg0);
                            RotatePoint(obj + 0x104, obj + 0x104, mtx2);
                        }
                    }

                    {
                        f32 vecC[3];
                        u8 st2[0x30];
                        ASM_ADD3(obj + 0x104, self + 0x38, st2 + 0x10);
                        ASM_ADD3(obj + 0xec, obj + 0x104, st2 + 0x1c);
                        vecC[0] = *(f32 *) (st2 + 0x1c);
                        vecC[1] = *(f32 *) (st2 + 0x20);
                        vecC[2] = *(f32 *) (st2 + 0x24);
                        fn_800B32D0(hitNode, arg0, st2 + 0x28, st2 + 0x1c, *(f32 *) (obj + 0x80), vecC[2], vecC[0]);
                    }

                    fn_800224DC((s32) arg0, 0x17);
                }
            }
        }
        break;
    }
    }

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        u8 state = *(u8 *) (obj + 0x7a);
        if (state == 0x11 || state == 0x13 || state == 0x18 || state == 0x1E) {
            f32 accum = *(f32 *) (obj + 0x11c) + farg0;

            if (accum > *(f32 *) (obj + 0x11c)) {
                s32 idx;

                if (state == 0x18) {
                    idx = 3;
                } else if (state == 0x1E) {
                    idx = 0xA;
                } else {
                    idx = 1;
                }
                fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) idx, (s32) accum);
            }
            *(f32 *) (obj + 0x11c) = accum;
        }
    }

    if ((u8) *(u8 *) (obj + 0x7a) >= 7U) {
        f32 delta[3];
        f32 dist;

        ASM_SUB3(self + 0x38, obj + 0xec, delta);
        dist = ComputeXZDistance(delta);

        if (dist > lbl_8029CB08) {
            AddPlayerSlotFloatDelta(0, dist);
            if ((u8) *(u8 *) (obj + 0x7a) == 0x13) {
                AddPlayerSlotFloatDelta(1, dist);
            }
        }
    }

    {
        u8 *activeSlot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;

        if (*(void **) (activeSlot + 0x24) == arg0) {
            u8 *courseState = *(u8 **) ((u8 *) g_levelData + 0x298);
            s32 nudge = 0;
            u8 diff;

            if (!(*(u32 *) (courseState + 0x10) & 0x20000000)) {
                struct {
                    f32 val;
                    u16 idx;
                } ref;
                f32 out[3];

                ref.val = lbl_8029CAC8;
                ref.idx = lbl_8029CACC;

                if (fn_8012B7E4(arg0, 3, &ref, out, 0, NULL) != 0) {
                    f32 a[3];
                    f32 b[3];

                    *(f32 *) (courseState + 0x38) = out[0];
                    *(f32 *) (courseState + 0x3C) = out[1];
                    *(f32 *) (courseState + 0x40) = out[2];
                    ComputeNormalizedDelta((f32 *) (courseState + 0x5c), a, b);
                    ASM_CROSS(self + 0x44, courseState + 0x5c, courseState + 0x50);
                    ASM_CROSS(courseState + 0x5c, courseState + 0x50, courseState + 0x44);
                }
            }

            diff = *(u8 *) ((u8 *) g_levelData + 0x85F0);
            if (diff < 0x18) {
                if (diff == 0x14) {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state != 8 && state != 7 && *(f32 *) (self + 0x3c) < lbl_8029CB24) {
                        IncrementStickyErrorCounter();
                    }
                } else if (diff < 0x14) {
                    /* real disasm: goto's the SAME g_actorManager
                     * threshold check as the diff>=0x1D branch below. */
                    if (*(f32 *) (self + 0x3c) < *(f32 *) ((u8 *) g_actorManager->field0x1C + 0x24) - lbl_8029CB30) {
                        nudge = 1;
                    }
                } else {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state != 8 && state != 7 && *(f32 *) (self + 0x3c) < lbl_8029CB28) {
                        IncrementStickyErrorCounter();
                    }
                }
            } else if (diff < 0x1D) {
                if (*(f32 *) (self + 0x3c) < lbl_8029CB2C) {
                    nudge = 1;
                }
            } else {
                if (*(f32 *) (self + 0x3c) < *(f32 *) ((u8 *) g_actorManager->field0x1C + 0x24) - lbl_8029CB30) {
                    nudge = 1;
                }
            }

            if (nudge) {
                u8 *am = (u8 *) g_actorManager->primaryWidget;
                *(u32 *) ((u8 *) g_levelData + 4) |= 0x420;
                if (*(u8 *) (am + 0x2F0) != 4) {
                    *(u8 *) (am + 0x2F0) = 4;
                }
            }

            fn_80007420(arg0, arg1);
        }
    }

    if (*(void **) (obj + 0x120) != NULL) {
        u8 state = *(u8 *) (obj + 0x7a);
        if (state != 0x19 && state != 0x18) {
            MaybeReleasePoolNode(*(s32 *) (self + 0xC), *(void **) (obj + 0x120));
            *(void **) (obj + 0x120) = NULL;
        }
    }
}
