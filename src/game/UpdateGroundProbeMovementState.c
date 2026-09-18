#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/fn_80140DE4.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/fn_80041A14.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80141044.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/fn_800C7A3C.h"
#include "game/fn_800224DC.h"
#include "game/FindNearestNodeAndCacheResult.h"
#include "game/fn_800BCC38.h"
#include "game/fn_8003E43C.h"
#include "game/fn_800128F8.h"
#include "game/fn_80040FEC.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kHalf; /* 0.5f */
extern f32 lbl_8029BC48;
extern f32 lbl_8029CAD0;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB14;
extern f32 lbl_8029CB34;
extern f32 lbl_8029CB38;
extern f32 lbl_8029CB3C;

/* Still-undecompiled callees OUTSIDE this pass's own scope - signatures
 * inferred strictly from THIS function's own real disasm at each call
 * site (registers actually populated immediately before each `bl`), not
 * independently confirmed against their own bodies. */
extern f32 fn_800B7C14(void *actor, f32 *out, f32 dist);
/* Real definition (game/AccumulateSweepAgainstFaceRecordList.c) declares
 * its 3rd/4th params as generic void* - this file's own narrower f32*
 * pair here is the semantically correct match, not a disagreement:
 * the definition's own body immediately casts the 3rd param to f32* and
 * does f32*-scaled pointer arithmetic on it (c1+0/c1+1/c1+2), and the
 * 4th param is passed straight through as an opaque address to
 * MaybeAccumulateRecordOutput (raw asm byte offsets, works identically
 * either way). Kept the narrower, more accurate local type. */
extern s32 AccumulateSweepAgainstFaceRecordList(void *node, void *actor, f32 *pos, f32 *hitPosOut, f32 threshold);
extern s32 fn_80012E04(void *actor, void *obj, f32 *pos, f32 y, f32 dt, f32 posY, f32 normalY, f32 normalD);
extern void fn_801420F8(Mtx44 mtx, f32 angle, f32 pivot);

/**
 * @note Address: 0x80013E44
 * @note Size: 0xAE4
 * @note Match: 38.90% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState (same actor movement/
 * collision cluster filling this whole 0x800114F4-0x80021000 span) -
 * shares their exact collision-dispatch tail verbatim.
 *
 * On entry, if `obj->0x0` bit 0x800 is set, clears bits 0x4810 and
 * fires fn_800BCC38(g_actorManager->0xC, self, 0). Ticks the anim clock
 * (AdvanceAnimTimerAndEvaluate), then scales `obj->0x2C...` (a velocity-shaped vec3) by
 * `lbl_8029CAD0 * dt` into a scratch (`velAccum`, NOT written back to
 * `obj->0x2C` yet). If bit 0x2000 isn't set, computes the midpoint of
 * the current track node into `obj->0x104...` and rotates it to world
 * space. Probes twice via fn_800C7A3C (once at `obj->0x108` height,
 * once at `obj->0x80`) around `posAccum = obj->0x104... + self->0x38...`,
 * each hit accumulating fn_800C7A3C's own out-param into `velAccum` and
 * subtracting its own threshold from `velAccum`'s Y. Recomputes
 * `posAccum = self->0x38... + velAccum`, then updates
 * `obj->0x2C... += velAccum * ((lbl_8029CAD0*dt) / obj->0x18)` (against
 * `obj->0x2C`'s own ORIGINAL, still-unscaled value) - and if `obj->0x0`
 * bit 0x100 is set (left over from a prior frame's reflection below),
 * damps it by `lbl_8029BC48`.
 *
 * Resets a second accumulator to 0 and, if the pool-node list is
 * non-empty, sweeps the collision tree around `posAccum`
 * (fn_800B7C14/QueryCollisionTreeRange/AccumulateSweepAgainstFaceRecordList),
 * each hit accumulating `hitPos - posAccum` into that accumulator and
 * advancing `posAccum` to the hit position. Looks up the final ground
 * node via FindNearestNodeAndCacheResult: if found, adopts `posAccum` as `self`'s new
 * position, computes a plane-intersection duration from the node's own
 * plane equation, and (if it beats `self->0x3C`) adopts the node as
 * `self`'s new ground normal (`self->0x50...`) and computes a weighted
 * dot (`{0,lbl_8029CB14*obj->0x18,0}` against the normal, same "missing
 * X term" `ps_sum0` idiom as game/UpdateSwingRotationMovementState.c's own tail) whose
 * magnitude clearing `lbl_8029CB08` projects a purely-vertical
 * reference vector onto the ground plane into `obj->0x6C.../0x74`,
 * scaling `obj->0x70` by `lbl_8029CAE8` if still positive, and sets
 * `obj->0x0` bit 0x100. If `obj->0x114`'s high byte reads 0x400 (no
 * ground found) and the leftover velocity is tiny (or the terminal
 * value 0x7F), or bit 0x100 was set and the accumulated slide distance
 * (ComputeDistance3D) exceeds threshold, fires fn_800128F8 or spawns a
 * hit-reaction node (fn_80041A14 duration, fn_80040FEC probe,
 * fn_8003ED64 spawn, fn_800224DC event 0xA) exactly like
 * UpdateCorridorFollowMovementState's own corridor-advance block.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math).
 * The final reflection-vector magnitude test (abs+compare against
 * `lbl_8029CB08`) is done in plain C rather than a literal `ps_abs`
 * transcription - logically equivalent, not independently confirmed
 * byte-exact.
 *
 * REAL BUG found and fixed (scattered-extern disagreement audit): the
 * hit-reaction fn_80040FEC call had a spurious 4th argument
 * (`*(f32 *) (self + 0x38)`) that doesn't exist in retail - disasm at
 * this exact call site shows only r3/r4/r5 set immediately before the
 * `bl` (marker, marker+0x54, 0); the register a 4th arg would occupy
 * (r6) was already consumed by the preceding `marker->0x18 = self->0x38`
 * store and never reloaded for the call. Matches fn_80040FEC's real
 * 3-arg header (include/game/fn_80040FEC.h) and its other, already-
 * correct 3-arg call sites project-wide.
 */
void UpdateGroundProbeMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    f32 velAccum[3];
    f32 scale;

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x4810;
        fn_800BCC38(g_actorManager->primaryWidget, arg0, 0);
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);
    scale = lbl_8029CAD0 * farg0;

    {
        register void *v = obj + 0x2c;
        register f32 s = scale;
        register void *dst = velAccum;
        ASM {
            psq_l f1, 0x0(v), 0, 0
            psq_l f0, 0x8(v), 1, 0
            ps_muls0 f1, f1, s
            ps_muls0 f0, f0, s
            psq_st f1, 0x0(dst), 0, 0
            psq_st f0, 0x8(dst), 1, 0
        }
    }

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
        f32 posAccum[3];
        f32 normalOut[3];

        {
            register void *a = obj + 0x104;
            register void *b = self + 0x38;
            register void *dst = posAccum;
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

        if (fn_800C7A3C(g_actorManager->field0x1C, posAccum, velAccum, normalOut,
                         *(f32 *) (obj + 0x108), posAccum[1], posAccum[0]) != 0) {
            velAccum[0] += normalOut[0];
            velAccum[1] += normalOut[1];
            velAccum[2] += normalOut[2];
            velAccum[1] -= *(f32 *) (obj + 0x108);
        }

        if (fn_800C7A3C(g_actorManager->field0x1C, posAccum, velAccum, normalOut,
                         *(f32 *) (obj + 0x80), posAccum[1], posAccum[0]) != 0) {
            velAccum[0] += normalOut[0];
            velAccum[1] += normalOut[1];
            velAccum[2] += normalOut[2];
            velAccum[1] -= *(f32 *) (obj + 0x80);
        }

        {
            register void *a = self + 0x38;
            register void *b = velAccum;
            register void *dst = posAccum;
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
            f32 invDt = scale / *(f32 *) (obj + 0x18);
            register void *v = obj + 0x2c;
            register f32 mul = invDt;
            register void *addend = velAccum;
            ASM {
                psq_l f3, 0x0(v), 0, 0
                psq_l f1, 0x0(addend), 0, 0
                psq_l f2, 0x8(v), 1, 0
                psq_l f0, 0x8(addend), 1, 0
                ps_madds0 f3, f3, mul, f1
                ps_madds0 f2, f2, mul, f0
                psq_st f3, 0x0(v), 0, 0
                psq_st f2, 0x8(v), 1, 0
            }
        }

        if (*(u32 *) (obj + 0) & 0x100) {
            register void *v = obj + 0x2c;
            register f32 damp = lbl_8029BC48;
            ASM {
                psq_l f1, 0x0(v), 0, 0
                psq_l f0, 0x8(v), 1, 0
                ps_muls0 f1, f1, damp
                ps_muls0 f0, f0, damp
                psq_st f1, 0x0(v), 0, 0
                psq_st f0, 0x8(v), 1, 0
            }
        }

        normalOut[0] = lbl_8029CAD4;
        normalOut[1] = lbl_8029CAD4;
        normalOut[2] = lbl_8029CAD4;

        {
            u8 *pool = (u8 *) g_actorManager->field0x2C[0];
            u8 *face = NULL;

            if (pool != NULL && *(u32 *) (pool + 8) != 0) {
                f32 dvec[3];
                f32 rangeOut[3];
                /* fn_800B7C14's return (radius) is intentionally unused: its
                 * value is real (drives dvec/the query box via side effect),
                 * but ground-truth disasm at this call site confirms
                 * QueryCollisionTreeRange's real prototype takes only 4 args
                 * (see its own header/definition) - the compiled leftover in
                 * f1 just happens to still be there going into the next
                 * `bl` since nothing else touches a float register in
                 * between, not a genuine 5th parameter. Verified via
                 * rawdiff after removing the phantom arg: no regression. */
                fn_800B7C14(arg0, dvec, lbl_8029CAE4);

                face = QueryCollisionTreeRange(*(void **) (pool + 8), dvec, rangeOut, 0);

                while (face != NULL) {
                    f32 hitPos[3];

                    if (AccumulateSweepAgainstFaceRecordList(face, arg0, posAccum, hitPos, *(f32 *) (obj + 0x80)) != 0) {
                        normalOut[0] += hitPos[0] - posAccum[0];
                        normalOut[1] += hitPos[1] - posAccum[1];
                        normalOut[2] += hitPos[2] - posAccum[2];
                        posAccum[0] = hitPos[0];
                        posAccum[1] = hitPos[1];
                        posAccum[2] = hitPos[2];
                    }
                    face = *(u8 **) (face + 0x1c);
                }
            }
        }

        {
            u8 *hit = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, posAccum);

            *(u32 *) (obj + 0) &= ~0x100;
            *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
            *(f32 *) (obj + 0x70) = lbl_8029CAD4;
            *(f32 *) (obj + 0x74) = lbl_8029CAD4;

            if (hit != NULL) {
                f32 duration;

                *(f32 *) (self + 0x38) = posAccum[0];
                *(f32 *) (self + 0x3c) = posAccum[1];
                *(f32 *) (self + 0x40) = posAccum[2];

                duration = -(*(f32 *) (hit + 0xC) + (*(f32 *) (hit + 0) * posAccum[0]) +
                             (*(f32 *) (hit + 8) * posAccum[2])) / *(f32 *) (hit + 4);

                if (fn_80012E04(arg0, arg1, posAccum, posAccum[0], *(f32 *) (obj + 0x9c), posAccum[0], *(f32 *) (hit + 0), *(f32 *) (hit + 0xC)) == 0x10) {
                    *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_actorManager->field0x1C + 0x370);
                } else {
                    *(u16 *) (obj + 0x114) = 0;
                }

                if (duration > *(f32 *) (self + 0x3c)) {
                    f32 k[3];
                    f32 dot;

                    *(f32 *) (self + 0x38) = posAccum[0];
                    *(f32 *) (self + 0x3c) = duration;
                    *(f32 *) (self + 0x40) = posAccum[2];
                    *(f32 *) (self + 0x50) = *(f32 *) (hit + 0);
                    *(f32 *) (self + 0x54) = *(f32 *) (hit + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) (hit + 8);

                    k[0] = lbl_8029CAD4;
                    k[1] = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    k[2] = lbl_8029CAD4;

                    {
                        register void *pK = k;
                        register void *pN = self + 0x50;
                        register f32 *pDot = &dot;
                        ASM {
                            lfs f3, 0x8(pK)
                            psq_l f5, 0x0(pK), 0, 0
                            lfs f1, 0x8(pN)
                            psq_l f2, 0x0(pN), 0, 0
                            ps_mul f5, f5, f2
                            ps_madd f4, f3, f1, f5
                            ps_sum0 f5, f4, f5, f5
                            stfs f5, 0(pDot)
                        }
                    }

                    if ((dot < 0.0f ? -dot : dot) > lbl_8029CB08) {
                        *(f32 *) (obj + 0x6c) = k[0] - *(f32 *) (self + 0x50) * dot;
                        *(f32 *) (obj + 0x70) = k[1] - *(f32 *) (self + 0x54) * dot;
                        *(f32 *) (obj + 0x74) = k[2] - *(f32 *) (self + 0x58) * dot;

                        if (*(f32 *) (obj + 0x70) > lbl_8029CAD4) {
                            *(f32 *) (obj + 0x70) *= lbl_8029CAE8;
                        }
                        *(u32 *) (obj + 0) |= 0x100;
                    }
                } else {
                    *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                }
            } else {
                *(u16 *) (obj + 0x114) = 0x8000;
            }
        }

        *(s32 *) (obj + 0xac) = *(s32 *) (obj + 0x2c);
        *(s32 *) (obj + 0xb0) = *(s32 *) (obj + 0x30);
        *(s32 *) (obj + 0xb4) = *(s32 *) (obj + 0x34);

        if ((*(u16 *) (obj + 0x114) & 0xff00) == 0x400) {
            f32 speedSq = *(f32 *) (obj + 0x2c) * *(f32 *) (obj + 0x2c) + *(f32 *) (obj + 0x34) * *(f32 *) (obj + 0x34);
            if ((speedSq < lbl_8029CB08) &&
                (*(f32 *) (obj + 0x2c) * *(f32 *) (obj + 0x2c) + *(f32 *) (obj + 0x30) * *(f32 *) (obj + 0x30) < lbl_8029CB3C)) {
                fn_800128F8(arg0, arg1);
            } else if ((s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
                fn_800128F8(arg0, arg1);
            }
        } else if (*(u32 *) (obj + 0) & 0x100) {
            f32 dist3D = ComputeDistance3D((f32 *) (obj + 0x2c)) / lbl_8029CB34;
            if (dist3D > lbl_8029CAE4) {
                dist3D = lbl_8029CAE4;
            }
            if ((dist3D < 0.0f ? -dist3D : dist3D) > lbl_8029CB08) {
                Mtx44 mtx;
                fn_801420F8(mtx, lbl_8029CAD0 * (fn_80141044() - lbl_8029CAE8), lbl_8029CAE8);
                RotatePoint(obj + 0xf8, obj + 0xf8, mtx);
            }
            {
                u8 *marker = *(u8 **) (obj + 0x110);
                f32 dur = fn_80141044();

                *(f32 *) (marker + 0xc) = lbl_8029CB38;
                *(f32 *) (marker + 0) = fn_80041A14((lbl_8029CAD0 * dist3D * dur) + lbl_8029CAE4, lbl_8029CB38, *(f32 *) (obj + 0x18));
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
                    fn_800224DC((s32) arg0, 0xA);
                } else {
                    fn_800128F8(arg0, arg1);
                }
            }
        }
    }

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

                if (!(*(u32 *) (obj + 0) & 0x2000)) {
                    u8 *node2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

                    *(u32 *) (obj + 0) |= 0x2000;

                    {
                        register void *p = node2;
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
                        Mtx44 mtx2;
                        BuildNodeLocalToWorldMtx(mtx2, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, mtx2);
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
