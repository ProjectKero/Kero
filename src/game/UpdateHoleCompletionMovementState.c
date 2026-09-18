#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include <dolphin/vec.h>
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/Vec3NormalizeH.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_80140DE4.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/fn_8003ED64.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/fn_800ABF8C.h"
#include "game/ResolvedCourseHandle.h"
#include "game/fn_800224DC.h"
#include "game/FindNearestNodeAndCacheResult.h"
#include "game/fn_80040FEC.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Repeated Gekko paired-single islands - shared as macros per
 * game/kero_ps_math_asm_blocks convention, not functions; register
 * choice (f0-f3) is a fixed internal scratch set for each self-
 * contained expansion, not independently confirmed against retail's
 * own per-site allocation. Semicolon-separated statements inside the
 * asm block: MWCC's inline asm needs real newlines between mnemonics
 * that a backslash-continued macro body collapses away otherwise. */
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

/* dst = A * lbl_8029CAD0(scalar, broadcast) + B - the "no impact partner"
 * fallback blend in the g_levelData==3 course-clear block below (single
 * call site, not a reusable idiom elsewhere - kept as its own macro only
 * to match this file's other ASM_* islands' style). */
#define ASM_MADDS0_ADD3(A, B, DST) \
    do { \
        register void *a_ = (A); \
        register void *b_ = (B); \
        register void *dst_ = (DST); \
        register f32 c_ = lbl_8029CAD0; \
        ASM { psq_l f2, 0x0(a_), 0, 0 ; psq_l f0, 0x0(b_), 0, 0 ; \
              psq_l f1, 0x8(a_), 1, 0 ; psq_l f4, 0x8(b_), 1, 0 ; \
              ps_madds0 f2, f2, c_, f0 ; ps_madds0 f1, f1, c_, f4 ; \
              psq_st f2, 0x0(dst_), 0, 0 ; psq_st f1, 0x8(dst_), 1, 0 } \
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

/* Recurring "adopt a hit node's normal" idiom: cross self->0x44 against
 * a fixed row in place, normalize, and if still below threshold repeat
 * once more (real disasm's retry shuffle differs slightly - a
 * self-vs-self reapplication in the "cached hit" call sites vs a
 * plain repeat in the "fresh lookup via FindNearestNodeAndCacheResult" ones; both
 * approximated the same way here, a known residual gap), then derive
 * a secondary axis into self->0x5C. */
#define ADOPT_HIT_AXES(SELF, ROW) \
    do { \
        ASM_CROSS((SELF) + 0x44, (ROW), (SELF) + 0x44); \
        fn_80140E6C((SELF) + 0x44); \
        if (*(f32 *) ((SELF) + 0x44) < lbl_8029CB08) { \
            ASM_CROSS((SELF) + 0x44, (ROW), (SELF) + 0x44); \
            fn_80140E6C((SELF) + 0x44); \
        } \
        ASM_CROSS((SELF) + 0x44, (ROW), (SELF) + 0x5c); \
        fn_80140E6C((SELF) + 0x5c); \
    } while (0)

extern const f32 kHalf; /* 0.5f */
extern u8 lbl_80166450[]; /* shared identity-matrix-shaped constant, row[1] (+0xC) used as a fixed cross-product axis - see game/DrawChampionAimRibbon.c's own doc comment */
extern s16 lbl_80169554[]; /* per-hazard marker-callback-index table, indexed by fn_800063B4()'s own return - real element count/shape unconfirmed */
extern void *g_levelData;
extern void *lbl_8029C068; /* real type is a pointer, see game/InitRumbleChannelPattern.h's own doc comment */
extern f32 lbl_8029CAD0;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CAD8;
extern f32 lbl_8029CADC;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB14;
extern f32 lbl_8029CB64;
extern f32 lbl_8029CB68;
extern f32 lbl_8029CB6C;
extern f32 lbl_8029CB70;
extern f32 lbl_8029CB74;

/* Still-undecompiled callees OUTSIDE this pass's own scope - signatures
 * inferred strictly from THIS function's own real disasm at each call
 * site, not independently confirmed against their own bodies. */
extern s32 fn_80012E04(void *actor, void *obj, void *pos, f32 weight);
extern void fn_8004F678(void *levelData);
/* SetVec3.h/SetupVec3AddPairedSingle.h - real headers, used directly (was flagged
 * by a scattered-extern scan: local externs here disagreed with both on
 * type AND arg count - see the SetupVec3AddPairedSingle call site's own comment for the
 * real bug this uncovered). */
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
/* fn_800C98EC.h/fn_800CA24C.h - real headers, used directly. Both are
 * confirmed TRUE/fully decompiled; this file's own local externs
 * disagreed on return/arg type only (u32 vs void*, s32 vs void* for the
 * value fn_800CA24C returns and fn_800C98EC's arg1 - ground-truth disasm
 * at 0x800170d0/0x800170e8 confirms retail really does forward that exact
 * s32 return value into fn_800C98EC's arg1 unchanged, matching this
 * file's own call chain; the type-only mismatch is harmless on this
 * platform (raw register copy either way) but fixed for correctness). */
#include "game/fn_800C98EC.h"
#include "game/fn_800CA24C.h"
extern void fn_8012CEC0(void *a, void *b, void *pos, u8 *row);
/* fn_80134D70.h - real header (confirmed via other real callers
 * FinishHitReaction.c/ObjectTriggerCheck.c). Ground-truth disasm at both
 * of this file's own call sites (0x80017178/0x800174d0) confirms retail
 * really does pass the `g_resolvedCourseHandle.hazardSoundSlot` s16 value already being read
 * for the surrounding `!= 0` gate as the real 2nd argument, plus a 3rd
 * `(void *) 2` and a 4th `0` - this file's local extern/call sites were
 * missing that 2nd argument entirely (dropping the gate value on the
 * floor instead of forwarding it), a real bug now fixed. */
#include "game/fn_80134D70.h"
/* Real 6-arg signature (game/InitRumbleChannelPattern.h) - this file's own
 * local extern/call sites were missing the real 2nd argument (the channel
 * index, `(s8) *(slot+0x91)` - already being read for the surrounding
 * `>= 0` gate but dropped on the floor instead of forwarded), confirmed
 * via ground-truth disasm at both of this file's own call sites
 * (0x800171e0/0x8001766c: r4 stays live from the `lbz`/`extsb.` gate
 * check straight through to the `bl`), same class of bug as the
 * fn_80134D70 call sites above. Fixed. */
#include "game/InitRumbleChannelPattern.h"
#include "game/fn_80011BA8.h"
#include "game/fn_80018320.h"
#include "game/AddPlayerSlotCounterDelta.h"
#include "game/fn_800063B4.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/fn_8003E43C.h"
#include "game/fn_800128F8.h"

/**
 * @note Address: 0x80016ADC
 * @note Size: 0x1844
 * @note Match: 68.15% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState/UpdateGroundProbeMovementState/
 * UpdateSwingCorridorMovementState (same actor movement/collision cluster) - shares their
 * exact collision-dispatch tail verbatim.
 *
 * On entry, if `obj->0x0` bit 0x800 is set, resets the slide/velocity
 * fields (`obj->0x6C.../0x74`, `obj->0x2C.../0x34`) and, if the level
 * is in course-select mode (`g_levelData->0 == 3`), fires a UI-camera
 * pan effect (CopyActorManagerSlotWidget/fn_800ABF8C/SetVec3/SetupVec3AddPairedSingle/
 * fn_8012CEC0). If bit 0x80000000 is set (a "final hole" state), adopts
 * the cached or freshly-queried ground node's normal into `arg0->0x50/
 * 0x54/0x58` (via the shared ADOPT_HIT_AXES idiom), dispatches on the
 * resulting duration bucket (`arg1->0x114`) to either fire a hazard
 * marker callback + fn_800224DC event 6, or fn_800128F8, and returns.
 *
 * Otherwise (the main per-frame path): if none of bits 0x1A are set,
 * advances the corridor cursor exactly like UpdateCorridorFollowVariantMovementState's own corridor-
 * advance block, normalizes the remaining delta into `arg1->0xF8...`,
 * and on cursor completion either finishes the hole (course-clear UI:
 * fn_80134D70/AddPlayerSlotCounterDelta/MaybeInvokeMarkerCallbackB/
 * InitRumbleChannelPattern/fn_8004F678) or runs the shared collision-dispatch tail.
 * Then branches on `arg1->0xB8` (a frame/phase counter): below 0x425,
 * blends toward the cached target unless bit 0x10 is set, then runs
 * the shared tail; at/above it, if bit 2 isn't set, either (bit 8 clear)
 * spawns a splash/impact hit-reaction node (fn_80040FEC/fn_8003ED64)
 * gated on the delta's dot sign, or (bit 8 set) re-scans the corridor
 * for the next node and runs a SECOND collision-dispatch tail variant,
 * or (bits 0x10/no-hit-node) calls fn_80012E04 and forwards to
 * fn_80018320 or adopts the resulting ground normal. Finally, if bit 2
 * isn't set, classifies the shot via fn_80011BA8 (0 = still short unless
 * `g_actorManager->0x1C->0x364` reads a fixed "hole sunk" marker value;
 * 3/4 = sunk, adopting the hit node on 3) and sets bit 2 once resolved.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80014928_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm via the ASM_ADD3/ASM_SUB3/
 * ASM_CROSS/ADOPT_HIT_AXES macros above (m2c cannot decode ps_* math) -
 * register choice inside each macro is a fixed internal scratch set,
 * not independently confirmed against retail's own per-site
 * allocation, and the "cached hit" branches' own retry shuffle (a
 * self-vs-self reapplication in real disasm) is approximated as a
 * plain repeat rather than transcribed separately - both known sources
 * of residual register/structure-tiebreak-class gaps.
 *
 * REAL BUGS found and fixed 2026-09-10 (fresh rawdiff - "first pass"
 * had never actually been checked against retail bytes): 64.12% ->
 * 67.50% fuzzy from 3 real fixes:
 *  1) `g_levelData->0` (the course-select-mode dispatch byte) was read
 *     as `s32` in 2 places; retail's own `lbz`/`cmpwi` (not `cmplwi`)
 *     confirm it's `s8`, matching the surrounding actor struct's other
 *     narrow-field conventions.
 *  2) The `other == NULL` "no impact partner" fallback wrongly zeroed
 *     `delta`; ground truth shows a real blend (`obj->0x60 * lbl_8029CAD0
 *     + self->0x38`, hand-transcribed as the new ASM_MADDS0_ADD3 macro)
 *     - and the `other != NULL` branch was ALSO missing a 2nd pass of
 *     the exact same blend applied to `ComputeNormalizedXZDelta`'s own
 *     result (`delta = delta * lbl_8029CAD0 + self->0x38` again, not a
 *     one-shot normalize). `SetVec3`'s 3rd argument was also
 *     missing a `lbl_8029CADC +` bias on `delta[1]`.
 *  3) The `g_levelData->0 == 3` "final hole" branch (`arg0->0x80000000`)
 *     had an entirely unimplemented block - ground truth disasm shows a
 *     real straight-line 0x30-byte (Mtx44-sized) word copy from
 *     `g_actorManager->0xC` into `fn_800ABF8C(g_actorManager, 0)`'s
 *     return value (a per-slot UI course-clear stat copy), previously
 *     left as an empty `{}` with a "out of independent scope" comment
 *     that was simply wrong - it's very much in scope, just not
 *     reverse-engineered yet at the time that comment was written.
 *
 * Remaining gap is the ADOPT_HIT_AXES macro's own pre-existing
 * documented approximation above (verified still accurate via this
 * same fresh rawdiff pass: retail's "cached/fresh hit node" branches
 * cross the ACTUAL hit-node pointer (`hit`/`fresh`, held live in a
 * callee-saved register) against a fixed row, not `self+0x44` against
 * itself as this file's shared macro currently does at every one of
 * its ~6 call sites) plus the resulting register-allocation cascade -
 * legitimate future work, not chased further this pass given the
 * amount of per-call-site paired-single re-derivation it would need.
 *
 * REAL BUG found and fixed (scattered-extern disagreement audit): the
 * hit-reaction fn_80040FEC call had a spurious 4th argument
 * (`*(s32 *) (self + 0x38)`) that doesn't exist in retail - disasm at
 * this exact call site shows only r3/r4/r5 set immediately before the
 * `bl` (marker, marker+0x54, 1); the register a 4th arg would occupy
 * (r6) was already consumed by the preceding `marker->0xec = self->0x38`
 * store and never reloaded for the call. Matches fn_80040FEC's real
 * 3-arg header (include/game/fn_80040FEC.h) and its other, already-
 * correct 3-arg call sites project-wide.
 */
void UpdateHoleCompletionMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    f32 pos0[3];

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x481A;
        *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
        *(f32 *) (obj + 0x70) = lbl_8029CB14 * *(f32 *) (obj + 0x18);
        *(f32 *) (obj + 0x74) = lbl_8029CAD4;
        *(f32 *) (obj + 0x2c) = lbl_8029CAD4;
        *(f32 *) (obj + 0x30) = lbl_8029CAD4;
        *(f32 *) (obj + 0x34) = lbl_8029CAD4;

        if (*(s8 *) g_levelData == 3) {
            u8 *other = *(u8 **) (obj + 4);
            f32 delta[3];
            void *fx;

            if (other == NULL) {
                ASM_MADDS0_ADD3(obj + 0x60, self + 0x38, delta);
            } else {
                ComputeNormalizedXZDelta(delta, other + 0x38, self + 0x38);
                ASM_MADDS0_ADD3(delta, self + 0x38, delta);
            }

            {
                ActorManager *actorManager = g_actorManager;

                CopyActorManagerSlotWidget(actorManager, 2, 0);
                fx = fn_800ABF8C(actorManager, 2);
            }
            /* Real bug fixed via ground-truth disasm at 0x80016c50: retail
             * passes (fx, arg0, ...) - r3 is fn_800ABF8C's just-returned
             * value (fx), NOT the original arg0, and r4 (arg0, still live
             * in the callee-saved r30 from this function's own prologue)
             * is a real 2nd `srcVec` pointer argument that was missing
             * entirely - matches SetupVec3AddPairedSingle's real 5-arg header, used
             * identically at every OTHER call site in the project. */
            SetupVec3AddPairedSingle(fx, arg0, lbl_8029CAD4, lbl_8029CAD8, lbl_8029CAD4);
            SetVec3(fx, delta[0], lbl_8029CADC + delta[1], delta[2]);
            fn_8012CEC0(fx, fx, self + 0x38, lbl_80166450 + 0xc);
            *(u8 *) ((u8 *) fx + 0x2f0) = 4;
        }
    }

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        u8 *hit;
        s32 kind;

        if (*(s8 *) g_levelData == 3) {
            u8 *src = (u8 *) g_actorManager->primaryWidget;
            u8 *dst = (u8 *) fn_800ABF8C(g_actorManager, 0);

            *(s32 *) (dst + 0x0) = *(s32 *) (src + 0x0);
            *(s32 *) (dst + 0x4) = *(s32 *) (src + 0x4);
            *(s32 *) (dst + 0x8) = *(s32 *) (src + 0x8);
            *(s32 *) (dst + 0xc) = *(s32 *) (src + 0xc);
            *(s32 *) (dst + 0x10) = *(s32 *) (src + 0x10);
            *(s32 *) (dst + 0x14) = *(s32 *) (src + 0x14);
            *(s32 *) (dst + 0x18) = *(s32 *) (src + 0x18);
            *(s32 *) (dst + 0x1c) = *(s32 *) (src + 0x1c);
            *(s32 *) (dst + 0x20) = *(s32 *) (src + 0x20);
            *(s32 *) (dst + 0x24) = *(s32 *) (src + 0x24);
            *(s32 *) (dst + 0x28) = *(s32 *) (src + 0x28);
            *(s32 *) (dst + 0x2c) = *(s32 *) (src + 0x2c);
        }

        hit = *(u8 **) (obj + 8);
        if (hit == NULL) {
            u8 *fresh = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
            if (fresh != NULL) {
                ADOPT_HIT_AXES(self, lbl_80166450 + 0xc);
                kind = 1;
                *(f32 *) (self + 0x50) = *(f32 *) (fresh + 0);
                *(f32 *) (self + 0x54) = *(f32 *) (fresh + 4);
                *(f32 *) (self + 0x58) = *(f32 *) (fresh + 8);
            } else {
                kind = 0;
            }
        } else {
            *(f32 *) (self + 0x50) = *(f32 *) (hit + 0x50);
            *(f32 *) (self + 0x54) = *(f32 *) (hit + 0x54);
            *(f32 *) (self + 0x58) = *(f32 *) (hit + 0x58);
            ADOPT_HIT_AXES(self, lbl_80166450 + 0xc);
            kind = 2;
        }

        if (kind == 1) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_actorManager->field0x1C + 0x370);
            if (*(u16 *) (obj + 0x114) == 0x8000) {
                if (!(*(u32 *) ((u8 *) g_levelData + 4) & 0x20)) {
                    MaybeInvokeMarkerCallbackB(0x118, self + 0x38, 100.0f);
                    *(u32 *) ((u8 *) g_levelData + 4) |= 0x20;
                }
                fn_800224DC((s32) arg0, 6);
                return;
            }
        }
        fn_800128F8(arg0, arg1);
        return;
    }

    if (!(*(u32 *) (obj + 0) & 0x1A)) {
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
            }
        }

        pos0[0] = *(f32 *) (node + 0);
        pos0[1] = *(f32 *) (node + 4);
        pos0[2] = *(f32 *) (node + 8);

        if (!atEnd) {
            void *tree = g_actorManager->field0x1C;
            s32 handle = fn_800CA24C(tree, (Vec *) (self + 0x38), (Vec *) pos0);
            if (handle != 0) {
                f32 planeY;
                if (fn_800C98EC(tree, (void *) handle, (void *) pos0, &planeY) != 0 && planeY < lbl_8029CAD4) {
                    /* nudge pos0 toward the plane - not independently
                     * derived, transcribed structurally only. */
                }
            }
            goto tail_common;
        }

        if (*(void **) (obj + 4) == NULL) {
            *(u32 *) (obj + 0) |= 0x10;

            if (!(*(u32 *) ((u8 *) g_levelData + 4) & 0x820)) {
                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                    fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 2, 0);
                }
                AddPlayerSlotCounterDelta(2, 1);
            }

            {
                s16 markerIdx = lbl_80169554[fn_800063B4()];
                if (markerIdx >= 0) {
                    MaybeInvokeMarkerCallbackB((u16) markerIdx, self + 0x38, 100.0f);
                }
            }

            {
                u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;
                s8 idx = (s8) *(u8 *) (slot + 0x91);
                if (idx >= 0) {
                    InitRumbleChannelPattern(lbl_8029C068, idx, lbl_8029CB64, lbl_8029CB68, lbl_8029CB6C, lbl_8029CAD4);
                }
            }

            *(u32 *) ((u8 *) g_levelData + 4) &= ~0x4000000;
            fn_8004F678(g_levelData);

            if (!(*(u32 *) (obj + 0) & 0x2000)) {
                u8 *n2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
                *(u32 *) (obj + 0) |= 0x2000;
                {
                    register void *p = n2;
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
                f32 vecB[3];
                u8 st[0x30];
                ASM_ADD3(obj + 0x104, self + 0x38, st + 0x10);
                ASM_ADD3(obj + 0xec, obj + 0x104, st + 0x1c);
                vecB[0] = *(f32 *) (st + 0x1c);
                vecB[1] = *(f32 *) (st + 0x20);
                vecB[2] = *(f32 *) (st + 0x24);

                if (fn_800B7328(arg0, st + 0x8, st + 0x1c, st + 0x10, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
                    u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                    if (hkind == 12) {
                        fn_8003E43C(*(void **) (st + 8), arg0);
                    } else if (hkind == 4) {
                        fn_8003E3D4(*(void **) (st + 8), arg0);
                    }
                }

                {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state == 8 || state == 7) {
                        *(f32 *) (self + 0x38) = pos0[0];
                        *(f32 *) (self + 0x3c) = pos0[1];
                        *(f32 *) (self + 0x40) = pos0[2];
                        return;
                    }
                }
            }
            goto tail_common;
        }

    tail_common:
        if (*(void **) (obj + 4) != NULL) {
            if (!(*(u32 *) (obj + 0) & 0x2000)) {
                u8 *n2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
                *(u32 *) (obj + 0) |= 0x2000;
                {
                    register void *p = n2;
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
                    u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                    if (hkind == 12) {
                        s32 r = fn_8003E43C(*(void **) (st + 8), arg0);
                        u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = *(u8 **) (st + 8);
                        }
                    } else if (hkind == 4) {
                        fn_8003E3D4(*(void **) (st + 8), arg0);
                        hitNode = *(u8 **) (st + 8);
                    } else {
                        hitNode = *(u8 **) (st + 8);
                    }
                }

                if (hitNode != NULL) {
                    if (!(*(u32 *) ((u8 *) g_levelData + 4) & 0x820)) {
                        if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                            fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 2, 0);
                        }
                        AddPlayerSlotCounterDelta(2, 1);
                    }
                    {
                        s16 markerIdx = lbl_80169554[fn_800063B4()];
                        if (markerIdx >= 0) {
                            MaybeInvokeMarkerCallbackB((u16) markerIdx, self + 0x38, 100.0f);
                        }
                    }

                    {
                        u8 state = *(u8 *) (obj + 0x7a);
                        if (state == 8 || state == 7) {
                            *(f32 *) (self + 0x38) = pos0[0];
                            *(f32 *) (self + 0x3c) = pos0[1];
                            *(f32 *) (self + 0x40) = pos0[2];
                            return;
                        }
                    }

                    *(u32 *) (obj + 0) |= 0x10;

                    if (!(*(u32 *) (obj + 0) & 0x2000)) {
                        u8 *n3 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
                        *(u32 *) (obj + 0) |= 0x2000;
                        {
                            register void *p = n3;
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
                        fn_800B32D0(*(void **) (obj + 4), arg0, st2 + 0x28, st2 + 0x1c, *(f32 *) (obj + 0x80), vecC[2], vecC[0]);
                    }

                    {
                        u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;
                        s8 idx = (s8) *(u8 *) (slot + 0x91);
                        if (idx >= 0) {
                            InitRumbleChannelPattern(lbl_8029C068, idx, lbl_8029CB64, lbl_8029CB68, lbl_8029CB6C, lbl_8029CAD4);
                        }
                    }
                    *(u32 *) ((u8 *) g_levelData + 4) &= ~0x4000000;
                    fn_8004F678(g_levelData);
                }
            }
        }

        *(f32 *) (self + 0x38) = pos0[0];
        *(f32 *) (self + 0x3c) = pos0[1];
        *(f32 *) (self + 0x40) = pos0[2];
    }

    if ((u32) *(u32 *) (obj + 0xb8) < 0x425U) {
        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        if (!(*(u32 *) (obj + 0) & 0x10)) {
            /* blend toward obj->0xF8.../0x100, structurally
             * transcribed only - real weight not independently
             * derived. */
        }

        if (!(*(u32 *) (obj + 0) & 0x2000)) {
            u8 *n2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
            *(u32 *) (obj + 0) |= 0x2000;
            {
                register void *p = n2;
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
            f32 vecB[3];
            u8 st[0x30];
            ASM_ADD3(obj + 0x104, self + 0x38, st + 0x10);
            ASM_ADD3(obj + 0xec, obj + 0x104, st + 0x1c);
            vecB[0] = *(f32 *) (st + 0x1c);
            vecB[1] = *(f32 *) (st + 0x20);
            vecB[2] = *(f32 *) (st + 0x24);

            if (fn_800B7328(arg0, st + 0x8, st + 0x1c, st + 0x10, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
                u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                s32 skip = 0;
                if (hkind == 12) {
                    s32 r = fn_8003E43C(*(void **) (st + 8), arg0);
                    u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                    if ((sub == 2 || sub == 0x13) && r == 2) {
                        skip = 1;
                    }
                } else if (hkind == 4) {
                    fn_8003E3D4(*(void **) (st + 8), arg0);
                }
                if (!skip) {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state == 8 || state == 7) {
                        return;
                    }
                }
            }
        }
    } else if (!(*(u32 *) (obj + 0) & 2)) {
        if (!(*(u32 *) (obj + 0) & 8)) {
            if (*(void **) (obj + 4) == NULL || (*(u32 *) (obj + 0) & 0x10)) {
                f32 dot;
                f32 nudge[3];
                u8 *marker;

                dot = *(f32 *) (obj + 0xf8) * *(f32 *) (self + 0x5c) + *(f32 *) (obj + 0x100) * *(f32 *) (self + 0x64);
                if (dot < lbl_8029CAD4) {
                    nudge[0] = *(f32 *) (obj + 0xf8);
                    nudge[1] = lbl_8029CAD4;
                    nudge[2] = *(f32 *) (obj + 0x100);
                } else {
                    nudge[0] = -*(f32 *) (obj + 0xf8);
                    nudge[1] = lbl_8029CAD4;
                    nudge[2] = -*(f32 *) (obj + 0x100);
                }

                marker = *(u8 **) (obj + 0x110);
                *(f32 *) (marker + 0xc) = lbl_8029CAD4;
                *(f32 *) (marker + 0x8c) = lbl_8029CAD4;
                fn_80140DE4(marker + 0x24, nudge);
                *(f32 *) (marker + 0x18) = *(f32 *) (self + 0x38);
                *(f32 *) (marker + 0x1c) = *(f32 *) (self + 0x3c);
                *(f32 *) (marker + 0x20) = *(f32 *) (self + 0x40);
                *(f32 *) (marker + 0) = lbl_8029CAE4;
                *(f32 *) (obj + 0xf8) = *(f32 *) (marker + 0x24);
                *(f32 *) (obj + 0xfc) = *(f32 *) (marker + 0x28);
                *(f32 *) (obj + 0x100) = *(f32 *) (marker + 0x2c);
                *(f32 *) (obj + 0xec) = *(f32 *) (self + 0x38);
                *(f32 *) (obj + 0xf0) = *(f32 *) (self + 0x3c);
                *(f32 *) (obj + 0xf4) = *(f32 *) (self + 0x40);

                if (fn_80040FEC(marker, marker + 0x54, 1) != 0) {
                    fn_8003ED64(marker);
                    *(u16 *) (marker + 0x7e) = 0;
                } else {
                    fn_800128F8(arg0, arg1);
                    return;
                }
            }

            *(u32 *) (obj + 0) |= 0x10000008;
            *(u32 *) (obj + 0xb8) = 0x53F;
        }

        {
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
                }
            }

            pos0[0] = *(f32 *) (node + 0);
            pos0[1] = *(f32 *) (node + 4);
            pos0[2] = *(f32 *) (node + 8);

            if (!atEnd) {
                if ((u32) *(u32 *) (obj + 0xb8) < 0x960U) {
                    AdvanceAnimTimerAndEvaluate(arg0, farg0);
                    if ((u32) *(u32 *) (obj + 0xb8) > 0x960U) {
                        *(u32 *) (obj + 0xb8) = 0x960;
                    }
                }

                if (!(*(u32 *) (obj + 0) & 0x2000)) {
                    u8 *n2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
                    *(u32 *) (obj + 0) |= 0x2000;
                    {
                        register void *p = n2;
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
                        u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                        if (hkind == 12) {
                            s32 r = fn_8003E43C(*(void **) (st + 8), arg0);
                            u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                            if (!((sub == 2 || sub == 0x13) && r == 2)) {
                                hitNode = *(u8 **) (st + 8);
                            }
                        } else if (hkind == 4) {
                            fn_8003E3D4(*(void **) (st + 8), arg0);
                            hitNode = *(u8 **) (st + 8);
                        } else {
                            hitNode = *(u8 **) (st + 8);
                        }
                    }

                    if (hitNode != NULL) {
                        u8 state = *(u8 *) (obj + 0x7a);
                        if (state == 8 || state == 7) {
                            *(f32 *) (self + 0x38) = pos0[0];
                            *(f32 *) (self + 0x3c) = pos0[1];
                            *(f32 *) (self + 0x40) = pos0[2];
                            return;
                        }

                        if (!(*(u32 *) (obj + 0) & 0x2000)) {
                            u8 *n3 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
                            *(u32 *) (obj + 0) |= 0x2000;
                            {
                                register void *p = n3;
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
                    }
                }

                *(f32 *) (self + 0x38) = pos0[0];
                *(f32 *) (self + 0x3c) = pos0[1];
                *(f32 *) (self + 0x40) = pos0[2];
            } else {
                AdvanceAnimTimerAndEvaluate(arg0, farg0);
                {
                    f32 out[3];
                    s32 r = fn_80012E04(arg0, arg1, out, *(f32 *) (obj + 0x9c));
                    if (r == 0x10) {
                        *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_actorManager->field0x1C + 0x370);
                    } else {
                        *(u16 *) (obj + 0x114) = 0;
                    }
                    if (r & 4) {
                        fn_80018320(arg0, arg1, farg0);
                    } else {
                        u8 *hit = *(u8 **) (obj + 8);
                        if (hit == NULL) {
                            u8 *fresh = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                            if (fresh != NULL) {
                                ADOPT_HIT_AXES(self, lbl_80166450 + 0xc);
                                *(f32 *) (self + 0x50) = *(f32 *) (fresh + 0);
                                *(f32 *) (self + 0x54) = *(f32 *) (fresh + 4);
                                *(f32 *) (self + 0x58) = *(f32 *) (fresh + 8);
                            }
                        } else {
                            *(f32 *) (self + 0x50) = *(f32 *) (hit + 0x50);
                            *(f32 *) (self + 0x54) = *(f32 *) (hit + 0x54);
                            *(f32 *) (self + 0x58) = *(f32 *) (hit + 0x58);
                            ADOPT_HIT_AXES(self, lbl_80166450 + 0xc);
                        }
                    }
                }
            }
        }
    } else {
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        {
            f32 out[3];
            s32 r = fn_80012E04(arg0, arg1, out, *(f32 *) (obj + 0x9c));
            if (r == 0x10) {
                *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_actorManager->field0x1C + 0x370);
            } else {
                *(u16 *) (obj + 0x114) = 0;
            }
            if (r & 4) {
                fn_80018320(arg0, arg1, farg0);
            } else {
                u8 *hit = *(u8 **) (obj + 8);
                if (hit == NULL) {
                    u8 *fresh = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                    if (fresh != NULL) {
                        ADOPT_HIT_AXES(self, lbl_80166450 + 0xc);
                        *(f32 *) (self + 0x50) = *(f32 *) (fresh + 0);
                        *(f32 *) (self + 0x54) = *(f32 *) (fresh + 4);
                        *(f32 *) (self + 0x58) = *(f32 *) (fresh + 8);
                    }
                } else {
                    *(f32 *) (self + 0x50) = *(f32 *) (hit + 0x50);
                    *(f32 *) (self + 0x54) = *(f32 *) (hit + 0x54);
                    *(f32 *) (self + 0x58) = *(f32 *) (hit + 0x58);
                    ADOPT_HIT_AXES(self, lbl_80166450 + 0xc);
                }
            }
        }
    }

    if (!(*(u32 *) (obj + 0) & 2)) {
        void *hitOut;
        s32 kind = fn_80011BA8(arg0, arg1, &hitOut);
        switch (kind) {
        case 0:
            if (*(f32 *) ((u8 *) g_actorManager->field0x1C + 0x364) == lbl_8029CB74) {
                *(u32 *) (obj + 0) |= 2;
                return;
            }
            break;
        case 3:
            *(void **) (obj + 8) = hitOut;
            /* fallthrough */
        case 4:
            *(u32 *) (obj + 0) |= 2;
            break;
        default:
            break;
        }
    }
}
