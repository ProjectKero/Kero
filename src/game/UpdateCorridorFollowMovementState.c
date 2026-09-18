#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/fn_800224DC.h"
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
#include "game/fn_80006F3C.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_8004F6A4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/ResolvedCourseHandle.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *g_levelData;
extern const f32 kHalf; /* 0.5f */
/* Real type is a pointer (see game/InitRumbleChannelPattern.h's own doc
 * comment: a plain `!= 0` check on it compiles to a signed `cmpwi`,
 * matching a pointer, not a scalar) - was wrongly `extern f32` here,
 * which would pass it through a float register instead of r3; fixed. */
extern void *lbl_8029C068;
extern f32 lbl_8029CAD0;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CAF4;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB0C;
extern f32 lbl_8029CB38;
extern f32 lbl_8029CB64;
extern f32 lbl_8029CB6C;
extern f32 lbl_8029CB78;
extern f32 lbl_8029CB7C;
extern f32 lbl_8029CB80;

/* Still-undecompiled callees OUTSIDE this pass's assigned address range
 * (all well below 0x80011000) - left as evidenced externs rather than
 * chased transitively, per this pass's own scope. Signatures below are
 * inferred strictly from THIS function's own real disasm at each call
 * site (registers actually populated immediately before each `bl`), not
 * independently confirmed against fn_800AFFB4/fn_800B7328/fn_800B32D0's
 * own bodies. */

/* fn_800AFFB4(out, x): `out` is a pointer into the MIDDLE of a caller-
 * owned scratch record - confirmed via disasm because the SAME physical
 * stack bytes get read at both NEGATIVE and POSITIVE offsets relative to
 * different calls' own `out` argument in this very function (see the
 * `st` scratch frame below, modeled as one flat buffer rather than
 * several named locals specifically to preserve that real aliasing).
 * Returns a 0-4 band code that the caller uses to pick one of the
 * fields `out` wrote. */
extern s32 fn_800AFFB4(void *out, s32 x);

/* fn_800B7328/fn_800B32D0: both take 4 pointer args (GPR r3-r6) then 3
 * float args (FPR f1-f3) - confirmed via disasm, the trailing 2 floats
 * are register-resident paired-single results (ps0 lanes) reused
 * directly from a just-computed vector sum, never round-tripped through
 * memory, which is why m2c cannot infer them. fn_800B32D0 additionally
 * takes a leading node pointer (the hit result from a prior
 * fn_800B7328 call) ahead of `self`. */

extern s32 fn_8003E43C(void *a, void *b);
#include "game/InitRumbleChannelPattern.h"

/* UpdateCorridorFallbackSearchMovementState sits inside this pass's own address range but is not one
 * of its 11 assigned targets - left as an extern, not decompiled here. */
extern void UpdateCorridorFallbackSearchMovementState(void *actor, void *obj, f32 dt);

/**
 * @note Address: 0x80020134
 * @note Size: 0x740
 * @note Match: 69.0%
 *
 * One of a cluster of near-identical per-actor "follow a corridor of
 * waypoint nodes" movement-state handlers occupying this whole
 * previously-unclaimed 0x800114F4-0x80021000 span (siblings include
 * UpdateYBlendMovementState, UpdateYWindowMovementState, UpdateSwingRotationMovementState, UpdateCorridorFollowVariantMovementState, etc - all share
 * the same fn_800AFFB4 "classify against a movement band" call, the
 * same `arg1->0x104` BuildNodeLocalToWorldMtx+RotatePoint dance, and the
 * same fn_800B7328/fn_800B32D0 collision-dispatch tail). `arg0` is the
 * actor being moved, `arg1` a per-actor movement record (flags @0x0,
 * cached position @0x38/0x3c/0x40, corridor cursor @0x7e, target anchor
 * @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-marker
 * list head @0x110), `farg0` the frame delta time.
 *
 * Ticks the keyframe/anim clock (AdvanceAnimTimerAndEvaluate), then uses fn_800AFFB4
 * twice to classify the actor's cached X position against the level's
 * current movement band; if either call rejects it (return 0, or the
 * band record's own node doesn't have flag bit 0x1000 set) or the
 * classified boundary is below the actor's cached Y, forwards entirely
 * to UpdateCorridorFallbackSearchMovementState instead. Otherwise walks `arg1`'s own corridor-node
 * array (via its `+0x78` track descriptor's count/array fields) one
 * step per call, using its own `+0x7e` cursor: at the last node, spawns
 * a fade-out "trail marker" record (fn_80040FEC/fn_8003ED64, same
 * record shape as game/DrawChampionAimRibbon.c's own trail-ribbon spawn) and
 * signals a state advance; otherwise re-derives a "remaining distance"
 * unit vector (fn_80140E6C) and a `lbl_8029CAE4/dt`-scaled delta into
 * `arg1->0xac/0xb0/0xb4`, then dispatches the corresponding collision
 * probe (fn_800B7328, with a second fn_800B32D0 refinement against any
 * hit node) that rotates `arg1->0x104` into world space first.
 *
 * `fn_800AFFB4`'s own `out` argument is a pointer into the MIDDLE of a
 * caller-owned record - confirmed because the SAME physical stack words
 * are read at both a NEGATIVE offset (relative to the first call's own
 * `out`) and a POSITIVE offset (relative to the second call's `out`) a
 * few instructions later. Modeled here as one flat `st` scratch buffer
 * addressed by literal stack offset (matching retail's own layout
 * exactly) rather than inventing separate named locals, since the real
 * struct shape isn't independently confirmed and a named split would
 * either lose or fabricate that aliasing.
 *
 * NonMatching first pass: every field offset, branch, and call argument
 * (including the register-resident float args to fn_800B7328/
 * fn_800B32D0) cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s). The 2 real Gekko
 * paired-single delta blocks are hand-transcribed as inline asm (m2c
 * cannot decode ps_* math); the "remaining magnitude" checks after each
 * fn_80140E6C call are re-derived algebraically from the pre-normalize
 * squared length rather than reading the post-call register state
 * directly, the same technique already used in game/DrawChampionActorManagerFrame.c.
 */
void UpdateCorridorFollowMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u8 st[0x1E0]; /* mirrors this function's real ~0x210-byte stack frame */
    s32 band;
    f32 bound;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    band = fn_800AFFB4(st + 0x19c, *(s32 *) (self + 0x38));
    if (band == 0 || !(*(s32 *) ((u8 *) *(void **) (st + 0x1cc) + 0x10) & 0x1000)) {
        UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
        return;
    }

    band = fn_800AFFB4(st + 0x158, *(s32 *) (self + 0x38));
    switch (band) {
    case 1:
        bound = *(f32 *) (st + 0x17c);
        break;
    case 2:
        bound = *(f32 *) (st + 0x174);
        break;
    case 3:
        bound = *(f32 *) (st + 0x174);
        if (!((bound - *(f32 *) (self + 0x3c)) < lbl_8029CAF4)) {
            bound = *(f32 *) (st + 0x17c);
        }
        break;
    default:
        bound = *(f32 *) (self + 0x3c);
        break;
    }

    if (bound < *(f32 *) (self + 0x3c)) {
        UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
        return;
    }

    {
        u8 *track = *(u8 **) (obj + 0x110);
        u8 *trackDesc = *(u8 **) (track + 0x78);
        u16 cursor = *(u16 *) (track + 0x7e);
        s32 count = *(s32 *) (trackDesc + 8);
        u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
        s32 atEnd = 0;
        u8 *node;

        if ((s32) cursor >= count) {
            atEnd = 1;
            node = nodeArr + (count - 1) * 0xC;
        } else {
            *(u16 *) (track + 0x7e) = (u16) (cursor + 8);
            node = nodeArr + cursor * 0xC;

            if (*(s32 *) (obj + 0) & 4) {
                if (*(f32 *) (node + 4) <= *(f32 *) (self + 0x3c)) {
                    *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                }
            }

            {
                f32 delta[3];
                f32 magSq;

                {
                    register void *a = node;
                    register void *b = obj;
                    register void *dst = delta;
                    ASM {
                        psq_l f3, 0x0(a), 1, 0
                        psq_l f1, 0xec(b), 1, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0xf4(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
                magSq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + 1.0f;
                fn_80140E6C(delta);
                if (magSq > lbl_8029CB08) {
                    *(s32 *) (obj + 0xf8) = *(s32 *) &delta[0];
                    *(s32 *) (obj + 0xfc) = *(s32 *) &delta[1];
                    *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                }
            }

            {
                register void *a = node;
                register void *b = obj;
                register f32 scale = lbl_8029CAE4 / farg0;
                register void *dst = obj + 0xac;
                ASM {
                    psq_l f3, 0x0(a), 0, 0
                    psq_l f1, 0xec(b), 0, 0
                    psq_l f2, 0x8(a), 1, 0
                    psq_l f0, 0xf4(b), 1, 0
                    ps_sub f3, f3, f1
                    ps_sub f2, f2, f0
                    ps_muls0 f3, f3, scale
                    ps_muls0 f2, f2, scale
                    psq_st f3, 0x0(dst), 0, 0
                    psq_st f2, 0x8(dst), 1, 0
                }
            }
        }

        *(s32 *) (self + 0x38) = *(s32 *) (node + 0);
        *(s32 *) (self + 0x3c) = *(s32 *) (node + 4);
        *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

        if (atEnd) {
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
        } else if (!(*(s32 *) (obj + 0) & 0x2000)) {
            void *p2 = *(void **) ((u8 *) *(void **) (obj + 0xd0) + 4);
            void *hitNode;
            f32 vecB[3];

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

            {
                register void *a = obj + 0x104;
                register void *b = self + 0x38;
                register void *dst = st + 0xc;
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
                register void *dst = st + 0x18;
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
            vecB[0] = *(f32 *) (st + 0x18);
            vecB[1] = *(f32 *) (st + 0x1c);
            vecB[2] = *(f32 *) (st + 0x20);

            hitNode = NULL;
            if (fn_800B7328(arg0, st + 0x8, st + 0x18, st + 0xc, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
                u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

                switch (kind) {
                case 12: {
                    s32 r = fn_8003E43C(arg0, self + 0x38);
                    u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                    if (!((sub == 2 || sub == 0x13) && r == 2)) {
                        hitNode = *(void **) (st + 0x8);
                    }
                    break;
                }
                case 4:
                    fn_8003E3D4(arg0, self + 0x38);
                    hitNode = *(void **) (st + 0x8);
                    break;
                default:
                    hitNode = *(void **) (st + 0x8);
                    break;
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7a);
                s32 skip = (state == 8 || state == 7);

                if (!skip && ((*(s32 *) ((u8 *) hitNode + 0x10) & 0x200104) == 4)) {
                    *(void **) (obj + 4) = hitNode;

                    if (!(*(s32 *) (obj + 0) & 0x2000)) {
                        void *p2b = *(void **) ((u8 *) *(void **) (obj + 0xd0) + 4);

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
                        register void *dst = st + 0x24;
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
                        register void *dst = st + 0x30;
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
                        vecC[0] = *(f32 *) (st + 0x30);
                        vecC[1] = *(f32 *) (st + 0x34);
                        vecC[2] = *(f32 *) (st + 0x38);

                        fn_800B32D0(hitNode, arg0, st + 0x30, st + 0x24, *(f32 *) (obj + 0x80), vecC[2], vecC[0]);
                    }

                    fn_800224DC((s32) arg0, 0x17);
                }
            }
        }
    }
}
