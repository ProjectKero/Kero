#include <dolphin/types.h>
#include "game/InitPadRumbleChannelTable.h"
#include "game/fn_800AFFB4.h"
#include "game/fn_80012E04.h"
#include "game/Scene.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/fn_800224DC.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/MTRandomFloat.h"
#include "game/BuildRotationMatrices.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80134D70.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/CalcProjectileRange.h"
#include "game/fn_80006F3C.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_8004F6A4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/ResolvedCourseHandle.h"
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include <dolphin/mtx.h>
#include "game/TransformAndNormalizeVectors.h"
#include "game/fn_80011944.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/fn_8003E43C.h"


extern void *g_levelData;
extern const f32 lbl_8029CAD0;
extern const f32 lbl_8029CAE8;
extern const f32 lbl_8029CAF4;
extern const f32 lbl_8029CB08;
extern const f32 lbl_8029CB38;
extern const f32 lbl_8029CB64;
extern const f32 lbl_8029CB6C;
extern const f32 lbl_8029CB78;
extern const f32 lbl_8029CB7C;
extern const f32 lbl_8029CB80;
#include "game/DispatchActorMovementState.h"
extern const f32 lbl_8029CAE0;
extern const f32 lbl_8029CB04;

/* Still-undecompiled callees OUTSIDE this pass's assigned address range
 * (all well below 0x80011000) - left as evidenced externs rather than
 * chased transitively, per this pass's own scope. Signatures below are
 * inferred strictly from THIS function's own real disasm at each call
 * site (registers actually populated immediately before each `bl`), not
 * independently confirmed against fn_800AFFB4/fn_800B7328/fn_800B32D0's
 * own bodies. */

/* fn_800AFFB4: `out` is a pointer into the MIDDLE of a caller-
 * owned scratch record - confirmed via disasm because the SAME physical
 * stack bytes get read at both NEGATIVE and POSITIVE offsets relative to
 * different calls' own `out` argument in this very function (see the
 * `st` scratch frame below, modeled as one flat buffer rather than
 * several named locals specifically to preserve that real aliasing).
 * Returns a 0-4 band code that the caller uses to pick one of the
 * fields `out` wrote. Real canonical signature is 3-arg (game/
 * fn_800AFFB4.h); 2nd param genuinely unread, filled with 0 at these
 * 2-arg-only call sites. */

/* fn_800B7328/fn_800B32D0: both take 4 pointer args (GPR r3-r6) then 3
 * float args (FPR f1-f3) - confirmed via disasm, the trailing 2 floats
 * are register-resident paired-single results (ps0 lanes) reused
 * directly from a just-computed vector sum, never round-tripped through
 * memory, which is why m2c cannot infer them. fn_800B32D0 additionally
 * takes a leading node pointer (the hit result from a prior
 * fn_800B7328 call) ahead of `self`. */

#include "game/InitRumbleChannelPattern.h"

/* UpdateCorridorFallbackSearchMovementState now has a real confirmed header
 * (game/UpdateCorridorFallbackSearchMovementState.h, f32 return - the
 * function itself has since been landed in
 * game/GroundProbeAndHitReactionMovementStates.c) - was a stale local
 * void-return extern here, harmless since both call sites below discard
 * the result, now uses the real header instead. */
#include "game/UpdateCorridorFallbackSearchMovementState.h"

/**
 * @note Address: 0x80020134
 * @note Size: 0x740
 * @note Match: 70.85% (fuzzy)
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
 * unit vector (NormalizeVec3) and a `lbl_8029CAE4/dt`-scaled delta into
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
 * NormalizeVec3 call are re-derived algebraically from the pre-normalize
 * squared length rather than reading the post-call register state
 * directly, the same technique already used in game/DrawChampionSceneFrame.c.
 */
void UpdateCorridorFollowMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u8 st[0x1E0]; /* mirrors this function's real ~0x210-byte stack frame */
    s32 band;
    f32 bound;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    band = fn_800AFFB4(st + 0x19c, 0, *(s32 *) (self + 0x38));
    if (band == 0 || !(*(s32 *) ((u8 *) *(void **) (st + 0x1cc) + 0x10) & 0x1000)) {
        UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
        return;
    }

    band = fn_800AFFB4(st + 0x158, 0, *(s32 *) (self + 0x38));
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
                NormalizeVec3(delta);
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

        *(Vec *) (self + 0x38) = *(Vec *) (node + 0);

        if (atEnd) {
            /* Both sub-paths below fall through into the SAME "build and
             * spawn the trail marker" tail (real disasm: the counter>4
             * path's fn_800224DC(0xE) is immediately followed by an
             * unconditional branch INTO the MTRandomFloat/marker-build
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
                PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                fn_800224DC(arg0, 0xE);
            } else {
                s32 vecOut[3];

                PlaySfxAtPositionB(0x14D, self + 0x38, 100.0f);
                PlaySfxAtPositionB(0xF4, self + 0x38, 100.0f);
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                if (fn_80006F3C(vecOut) != 0) {
                    *(s32 *) (obj + 0xf8) = vecOut[0];
                    *(s32 *) (obj + 0xfc) = vecOut[1];
                    *(s32 *) (obj + 0x100) = vecOut[2];
                } else {
                    fn_801420F8(rotMtx, lbl_8029CB7C * (MTRandomFloat() - lbl_8029CAE8));
                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                }
            }

            angle = MTRandomFloat();
            marker = *(void **) (obj + 0x110);
            *(f32 *) ((u8 *) marker + 0xc) = lbl_8029CB38;
            *(f32 *) ((u8 *) marker + 0x0) = CalcProjectileSpeed(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
            *(Vec *) ((u8 *) marker + 0x24) = *(Vec *) (obj + 0xf8);
            *(Vec *) ((u8 *) marker + 0x18) = *(Vec *) (self + 0x38);
            *(f32 *) ((u8 *) marker + 0x8c) = lbl_8029CAD4;

            if (fn_80040FEC(marker, (u8 *) marker + 0x54, 0) != 0) {
                fn_8003ED64(marker);
                *(u16 *) ((u8 *) marker + 0x7e) = 0;

                fn_800224DC(arg0, 0xB);
                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                    fn_80134D70((s32) g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                }
                {
                    u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                    s8 idx = *(s8 *) (slot + 0x91);
                    if (idx >= 0) {
                        InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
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
                    s32 r = fn_8003E43C(*(void **) (st + 0x8), self, self + 0x38);
                    u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                    if (!((sub == 2 || sub == 0x13) && r == 2)) {
                        hitNode = *(void **) (st + 0x8);
                    }
                    break;
                }
                case 4:
                    fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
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

                    fn_800224DC(arg0, 0x17);
                }
            }
        }
    }
}

/* fn_8012B7E4: real output-struct shape unconfirmed (out of this pass's
 * scope) - `vecA`/`vecB` below are opaque 3-float scratch buffers matching
 * the exact stack offsets retail uses, not independently-typed structs. */
#include "game/fn_8012B7E4.h"
#include "game/GetReflectionAngle.h"

/**
 * @note Address: 0x80020874
 * @note Size: 0x704
 * @note Match: 71.47% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState (same "follow a corridor of waypoint nodes"
 * cluster filling this whole 0x800114F4-0x80021000 span) - shares its
 * exact collision-dispatch tail (the `arg1->0x0` bit-0x2000 gate,
 * midpoint+BuildNodeLocalToWorldMtx+RotatePoint dance, and
 * fn_800B7328/fn_800B32D0 dispatch) verbatim.
 *
 * Branches on `arg1->0xb8` (a frame/phase counter): below 0x50c, blends
 * the actor's own cached position with 2 weighted vectors
 * (`self->0x50.../0x5c...` scaled by `obj->0xa4`/`obj->0xa8`) via
 * fn_80012E04, then re-scans forward from the corridor cursor for the
 * closest node (bounded by a `bdnz` bounded search) and advances the
 * cursor if it improved. At/above 0x50c: if flag bit 0x800 is set,
 * scans forward from the cursor for the last node whose Y is still
 * within `lbl_8029CAD4` of self's own Y (tracking the closest
 * non-qualifying one as a fallback), storing the result back as the
 * new cursor; then does the SAME "advance to the next corridor node,
 * normalize the remaining delta, scale by `lbl_8029CAE4/dt`" step as
 * UpdateCorridorFollowMovementState's own corridor-advance block. Also computes (via
 * fn_8012B7E4/ComputeNormalizedDelta, both out of this pass's scope) a
 * perpendicular-ish vector via a Gekko paired-single cross-product
 * shuffle (`ps_merge10`/`ps_msub`/`ps_merge11`/`ps_merge01`/`ps_neg` -
 * same idiom as game/DrawChampionAimRibbon.c) between 2 opaque outputs, and if
 * its dot with the corridor delta clears `lbl_8029CB08`, builds a
 * rotation matrix from that axis (AxisAngleToMtx44) and applies it to
 * `self->0x44` (TransformAndNormalizeVectors) - real purpose of this
 * cross-product/rotation step not independently confirmed.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80020874_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math);
 * the fn_8012B7E4/ComputeNormalizedDelta cross-product block is transcribed
 * register-for-register without an independently-derived higher-level
 * meaning, same class of gap as game/Vec3NormalizeH.c's own asm blocks.
 *
 * Was missing a whole branch (found via disasm re-check): once
 * `obj->0xb8 >= 0x580` (a THIRD threshold above the `>= 0x50c` one
 * already handled), calls `fn_800224DC(self, 0xc)` then
 * `fn_80011944(self, obj, &localVec, 0)` - if it returns 5, copies
 * the hit position `*lbl_8029C088` into `obj->0x60`, clears
 * `obj->0x4`, and dispatches event 0x17; if it returns >=0 (but not
 * 5), sets `self->0x3c = localVec[0] + obj->0x9c`. Retail falls
 * through from this block straight into the SAME blend code the
 * `< 0x50c` case uses (not a separate branch) - restructured the
 * `if/else` into 2 independent `if`s (`>= 0x50c` for the existing
 * content, `< 0x580` for the blend) to reproduce that fallthrough.
 * 65.04%->71.47% fuzzy.
 */
void UpdateCorridorFollowVariantMovementState(void *arg0, void *arg1, f32 farg0) {
    /* fn_80012E04's real confirmed canonical signature (game/fn_80012E04.h)
     * is 4-arg - this call site's own posZ/posX extras were a stale,
     * never-disasm-verified over-guess (this project's established
     * m2c live-register over-guessing bug class), dropped here. */
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if ((u32) *(u32 *) (obj + 0xB8) >= 0x50CU) {
        if (*(s32 *) (obj + 0) & 0x800) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 idx = *(u16 *) (track + 0x7e);
            u8 *node = *(u8 **) (trackDesc + 0x14) + idx * 0xC;
            u16 bestIdx = 0xFFFF;
            f32 bestDist = lbl_8029CAE0;

            *(s32 *) (obj + 0) &= ~0x800;

            for (;;) {
                f32 bound = *(f32 *) (node + 4) - *(f32 *) (self + 0x3c);
                if (!(bound < lbl_8029CAD4)) {
                    break;
                }
                if (bound >= bestDist) {
                    bestIdx = idx;
                    bestDist = bound;
                }
                idx += 4;
                node += 0x30;
                if ((s32) idx >= (s32) *(u16 *) (track + 0x80)) {
                    if ((s16) bestIdx >= 0) {
                        idx = bestIdx;
                    }
                    break;
                }
            }
            *(u16 *) (track + 0x7e) = idx;
        }

        {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7e);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *arrBase = *(u8 **) (trackDesc + 0x14);
            u8 *node;

            if ((s32) cursor >= count) {
                node = arrBase + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7e) = (u16) (cursor + 8);
                node = arrBase + cursor * 0xC;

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
                    NormalizeVec3(delta);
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

            *(Vec *) (self + 0x38) = *(Vec *) (node + 0);

            {
                u8 *track2 = *(u8 **) (obj + 0x110);
                u8 *arr2 = *(u8 **) (track2 + 0x78);
                u8 *arrBase2 = *(u8 **) (arr2 + 0x14);
                u16 cursor2 = *(u16 *) (track2 + 0x7e);
                f32 vecA[3]; /* fn_8012B7E4's own opaque output */
                f32 vecB[3]; /* ComputeNormalizedDelta's own opaque output, ALSO reused as the cross-product/axis scratch below */
                f32 delta2[3];

                fn_8012B7E4(arg0, 2, &lbl_8029BC4C, vecB, 0);
                ComputeNormalizedDelta(vecA, vecB, delta2);

                if (cursor2 == 0) {
                    register void *a = arrBase2 + 0xC;
                    register void *b = arrBase2;
                    register void *dst = delta2;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                } else {
                    register void *a = arrBase2 + cursor2 * 0xC;
                    register void *b = arrBase2 + (cursor2 - 1) * 0xC;
                    register void *dst = delta2;
                    ASM {
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f0, 0x8(b), 1, 0
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }

                NormalizeVec3(delta2);
                if (!(delta2[0] * delta2[0] + delta2[1] * delta2[1] + delta2[2] * delta2[2] + 1.0f < lbl_8029CB08)) {
                    /* NOTE: this pre-normalize/post-normalize threshold
                     * check reads the value AFTER NormalizeVec3's own
                     * in-place normalize this time (retail's real f1 read
                     * happens right after the call with no intervening
                     * recompute) - kept as the literal post-call vector's
                     * own magnitude rather than the UpdateCorridorFollowMovementState-style
                     * pre-call cache, since delta2 is not otherwise read
                     * again before this check. */
                    Mtx44 axisMtx;
                    f32 dot;
                    f32 angle;

                    {
                        register void *pDelta = delta2;
                        register void *pVecA = vecA;
                        register void *pOut = vecB;
                        ASM {
                            psq_l f1, 0x0(pDelta), 0, 0
                            lfs f29, 0x8(pVecA)
                            psq_l f2, 0x0(pVecA), 0, 0
                            ps_merge10 f0, f1, f1
                            ps_mul f29, f1, f29
                            lfs f30, 0x8(pDelta)
                            ps_muls0 f1, f1, f2
                            ps_msub f29, f2, f30, f29
                            ps_msub f2, f2, f0, f1
                            ps_merge11 f1, f29, f29
                            ps_merge01 f2, f29, f2
                            psq_st f1, 0x0(pOut), 1, 0
                            ps_neg f2, f2
                            psq_st f2, 0x4(pOut), 0, 0
                        }
                    }
                    NormalizeVec3(vecB);

                    dot = vecA[0] * delta2[0] + vecA[1] * delta2[1] + vecA[2] * delta2[2];
                    angle = GetReflectionAngle(dot);
                    AxisAngleToMtx44(axisMtx, vecB, angle);
                    TransformAndNormalizeVectors(axisMtx, self + 0x44, self + 0x44, 3);
                }
            }
        }

        if (*(u32 *) (obj + 0xB8) >= 0x580U) {
            f32 hit[3];
            s32 result;

            fn_800224DC((Actor *) self, 0xc);
            result = fn_80011944(self, obj, hit, 0);

            if (result == 5) {
                *(Vec *) (obj + 0x60) = *lbl_8029C088;
                *(s32 *) (obj + 4) = 0;
                fn_800224DC((Actor *) self, 0x17);
            } else if (result >= 0) {
                *(f32 *) (self + 0x3c) = hit[0] + *(f32 *) (obj + 0x9c);
            }
        }
    }
    if (*(u32 *) (obj + 0xB8) < 0x580U) {
        register void *pPos = self + 0x38;
        register f32 wA = *(f32 *) (obj + 0xa4);
        register void *vA = self + 0x5c;
        ASM {
            psq_l f3, 0x0(vA), 0, 0
            psq_l f1, 0x0(pPos), 0, 0
            psq_l f2, 0x8(vA), 1, 0
            psq_l f0, 0x8(pPos), 1, 0
            ps_madds0 f3, f3, wA, f1
            ps_madds0 f2, f2, wA, f0
            psq_st f3, 0x0(pPos), 0, 0
            psq_st f2, 0x8(pPos), 1, 0
        }
        {
            register f32 wB = *(f32 *) (obj + 0xa8);
            register void *vB = self + 0x50;
            ASM {
                psq_l f3, 0x0(vB), 0, 0
                psq_l f1, 0x0(pPos), 0, 0
                psq_l f2, 0x8(vB), 1, 0
                psq_l f0, 0x8(pPos), 1, 0
                ps_madds0 f3, f3, wB, f1
                ps_madds0 f2, f2, wB, f0
                psq_st f3, 0x0(pPos), 0, 0
                psq_st f2, 0x8(pPos), 1, 0
            }
        }
        fn_80012E04(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));
    }

    /* Shared by both branches above (retail falls straight through from
     * the arg1->0xb8<0x50c path into this same code, not a duplicate):
     * a `bdnz`-bounded search comparing SELF's own XZ position against
     * `arrBase[0]` (the corridor array's FIRST entry) REPEATEDLY -
     * confirmed via disasm the candidate pointer is never advanced
     * per-iteration, only the counted index is, so this can only ever
     * improve on its first iteration (once distSq stops improving
     * against that same fixed entry, the loop exits immediately). */
    {
        u8 *track = *(u8 **) (obj + 0x110);
        u16 cursor = *(u16 *) (track + 0x7e);
        u16 count = *(u16 *) (track + 0x80);
        u8 *cand = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
        s32 idx = cursor;

        if (cursor < count) {
            f32 best = lbl_8029CB04;
            s32 remain = count - cursor;

            do {
                f32 dx = *(f32 *) (cand + 0) - *(f32 *) (self + 0x38);
                f32 dz = *(f32 *) (cand + 8) - *(f32 *) (self + 0x40);
                f32 distSq = dx * dx + dz * dz;

                if (distSq >= best) {
                    break;
                }
                best = distSq;
                idx++;
                remain--;
            } while (remain != 0);
        }

        idx--;
        if (idx > (s32) *(u16 *) (track + 0x7e)) {
            *(u16 *) (track + 0x7e) = (u16) idx;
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
                s32 r = fn_8003E43C(*(void **) (st + 0x8), self, self + 0x38);
                u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                if (!((sub == 2 || sub == 0x13) && r == 2)) {
                    hitNode = *(u8 **) (st + 0x8);
                }
                break;
            }
            case 4:
                fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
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

                fn_800224DC(arg0, 0x17);
            }
        }
    }
}
