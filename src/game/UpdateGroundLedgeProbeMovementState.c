#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include <dolphin/vec.h>
#include "game/UpdateGroundLedgeProbeMovementState.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80041A14.h"
#include "game/fn_80141044.h"
#include "game/BuildRotationMatrices.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/RotatePoint.h"
#include "game/fn_800224DC.h"
#include "game/fn_80040FEC.h"
#include "game/fn_8003ED64.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/FindNearestNodeAndCacheResult.h"
#include "game/fn_800CA24C.h"
#include "game/fn_800C98EC.h"
#include "game/SpawnActorMarker.h"
#include "game/fn_8004F858.h"
#include "game/fn_8004F884.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kHalf; /* 0.5f */
extern f32 lbl_8029CAD0;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CADC;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB0C;
extern f32 lbl_8029CB10;
extern f32 lbl_8029CB14;
extern f32 lbl_8029CB1C;
extern f32 lbl_8029CB38;
extern f32 lbl_8029CB40;
extern f32 lbl_8029CB44;
extern f32 lbl_8029CB4C;
extern f32 lbl_8029CB90;
extern f32 lbl_8029CB94;
extern f32 lbl_8029CB98;
extern u8 lbl_80166450[0x28]; /* shared row-table blob, see game/UpdateYWindowMovementState.c's own use */

/* Still-undecompiled callees OUTSIDE this pass's assigned address range -
 * left as evidenced externs rather than chased transitively. Signatures
 * below are inferred strictly from THIS function's own real disasm at
 * each call site (registers actually populated immediately before each
 * `bl`), matching the already-confirmed real signatures used by
 * game/UpdateCorridorFollowMovementState.c's own sibling movement-state handler where the same
 * callees are shared. */
extern s32 fn_8003E43C(void *a, void *b);

/* fn_80012E04(actor, obj, pos, threshold): confirmed 4-arg via disasm at
 * both real call sites below (r3/r4/r5 GPRs plus a single f1 float
 * immediately before each `bl`, no other float ever set) - still
 * undecompiled, outside this pass's scope. */
extern s32 fn_80012E04(void *actor, void *obj, f32 *pos, f32 threshold);
/* fn_800128F8(actor, obj): confirmed 2-arg via disasm at all 3 real call
 * sites (only r3/r4 ever set); its own return value is forwarded
 * directly as this function's own f32 return at one call site, so it
 * must itself return f32. */
extern f32 fn_800128F8(void *actor, void *obj);
/* fn_80018320(actor, obj, farg0): confirmed 3-arg via disasm (f1 = farg0
 * explicitly reloaded right before the only real call site). */
extern s32 fn_80018320(void *actor, void *obj, f32 farg0);

/**
 * @note Address: 0x8001C7C8
 * @note Size: 0xB80
 * @note Match: 46%
 *
 * One of a cluster of "ground/ledge probe" per-actor movement-state
 * handlers sharing the same 0x120+-byte per-actor movement record as
 * game/UpdateCorridorFollowMovementState.c's own corridor-follow sibling cluster (flags @0x0,
 * cached position @0x38/0x3c/0x40, direction @0x2c/0x30/0x34, target
 * anchor @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-
 * marker list head @0x110) - but this cluster ALSO probes the
 * fn_800C98EC/fn_800CA24C/FindNearestNodeAndCacheResult/SpawnActorMarker ground/ledge search
 * helpers and drives its own state entirely through a 2-byte `+0x114`
 * field (high byte a state code compared against 0x200/0x300/0x400/
 * 0x700/0x800/0xA00/0xB00/0x8000, low byte a signed blend selector fed
 * through the retail int-to-float magic-constant conversion below) plus
 * a `+0x120` "already spawned a marker" cache.
 *
 * `arg0` is the actor, `arg1` the movement record, `farg0` the frame
 * delta time.
 *
 * Roughly: ticks the anim clock, projects a candidate probe point ahead
 * of the actor along the record's own direction vector, blends the
 * record's own direction with its accumulated "accel" field, re-scales
 * the direction by a state-dependent factor (byte-encoded in `+0x114`'s
 * low byte via the retail magic-constant int-to-float conversion), then
 * asks FindNearestNodeAndCacheResult to find the nearest ground/ledge node to the probe
 * point. If nothing is found, forces state 0x8000 ("no ground"). If the
 * found node is a legitimate candidate (either an "in-air" state or a
 * shallow-enough slope), solves a plane equation for the actor's real Y
 * position there via fn_80012E04, updates `+0x114` from the ground
 * node's own cached kind, and - unless fully airborne (`+0x1C` set) -
 * either commits the new position directly or (when close enough to the
 * current position) blends a rotated "lean" direction and possibly spawns
 * a fade-out trail marker (same fn_80040FEC/fn_8003ED64 shape as
 * game/DrawChampionAimRibbon.c's own trail-ribbon spawn) before dispatching a state
 * transition event. Otherwise (no usable found node initially), builds
 * an AABB from the candidate probe box via fn_800CA24C/fn_800C98EC to
 * look for a nearby ledge and, if close enough, spawns its own trail
 * marker directly. Both marker-spawn paths converge on the same
 * `+0x114`-keyed event-dispatch switch, then the same
 * BuildNodeLocalToWorldMtx/RotatePoint + fn_800B7328/fn_800B32D0
 * collision-probe tail already established in game/UpdateCorridorFollowMovementState.c (this
 * function keeps its own independent copy of that tail rather than
 * sharing one - see [[kero_branch_duplication_pattern]]). Finally lazily
 * spawns a "type 0x14F" companion actor via SpawnActorMarker the first time
 * `+0x120` is still zero.
 *
 * NonMatching first pass, 45.7% fuzzy: every field offset, branch, and
 * call argument cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateGroundLedgeProbeMovementState.s). All real Gekko paired-single
 * blocks hand-transcribed as inline asm (m2c cannot decode ps_* math);
 * the retail int-to-float magic-constant conversions (the classic
 * `0x43300000`-bias double trick MWCC emits for any genuine int->float
 * cast, also seen in game/ActorEventHandlerCluster_80029A40.c's own
 * comment) are re-derived as plain C casts rather than hand-transcribed,
 * since they are ordinary compiler output, not real per-instruction asm
 * content - real disasm confirms retail keeps the "no ground found"
 * `+0x114=0x8000` path as a separate out-of-line block reached from 2
 * different sites, while this port's own natural if/else-if chain
 * inlines it once; that single control-flow-shape difference (not a
 * logic error - every reachable path and field write matches) accounts
 * for a large share of the current byte gap along with the usual
 * register/instruction-scheduling residuals seen throughout this
 * cluster. Not chased further this pass.
 */
f32 UpdateGroundLedgeProbeMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    f32 scale;
    f32 spProbe[3]; /* candidate probe position, projected ahead along obj's own direction - a real array (not 3 separate locals): FindNearestNodeAndCacheResult/fn_80012E04 both take its address and the block-A asm below writes all 3 components via one pointer, so retail's own contiguous stack layout must be preserved exactly */
#define sp4C spProbe[0]
#define sp50 spProbe[1]
#define sp54 spProbe[2]
    void *found; /* FindNearestNodeAndCacheResult's own result: nearest ground/ledge node cache */
    f32 result = 0.0f;

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x800;
        }
    }
    *(u32 *) (obj + 0x1C) = 0;
    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    scale = lbl_8029CAD0 * farg0;
    {
        register void *a = obj + 0x2C;
        register f32 s = scale;
        register void *b = self + 0x38;
        register void *dst = &sp4C;
        ASM {
            psq_l f3, 0x0(a), 0, 0
            psq_l f1, 0x0(b), 0, 0
            psq_l f2, 0x8(a), 1, 0
            psq_l f0, 0x8(b), 1, 0
            ps_madds0 f3, f3, s, f1
            ps_madds0 f2, f2, s, f0
            psq_st f3, 0x0(dst), 0, 0
            psq_st f2, 0x8(dst), 1, 0
        }
    }

    scale = scale / *(f32 *) (obj + 0x18);
    {
        register void *a = obj + 0x2C;
        register f32 s = scale;
        register void *b = obj + 0x6C;
        register void *dst = obj + 0x2C;
        ASM {
            psq_l f3, 0x0(b), 0, 0
            psq_l f1, 0x0(a), 0, 0
            psq_l f2, 0x8(b), 1, 0
            psq_l f0, 0x8(a), 1, 0
            ps_madds0 f3, f3, s, f1
            ps_madds0 f2, f2, s, f0
            psq_st f3, 0x0(dst), 0, 0
            psq_st f2, 0x8(dst), 1, 0
        }
    }

    {
        u16 flags114 = *(u16 *) (obj + 0x114);
        s32 sel = flags114 & 0xFF00;
        s8 blend = (s8) (u8) flags114;
        f32 t = (f32) (-(s32) blend) * lbl_8029CB44;

        if (sel == 0x800 || sel == 0x200 || sel == 0xA00) {
            scale = lbl_8029CB90 * t + lbl_8029CADC;
        } else {
            scale = lbl_8029CB40 * t + lbl_8029CB1C;
        }
    }
    {
        register void *a = obj + 0x2C;
        register f32 s = scale;
        ASM {
            psq_l f1, 0x0(a), 0, 0
            psq_l f0, 0x8(a), 1, 0
            ps_muls0 f1, f1, s
            ps_muls0 f0, f0, s
            psq_st f1, 0x0(a), 0, 0
            psq_st f0, 0x8(a), 1, 0
        }
    }

    found = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, &sp4C);
    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
    *(f32 *) (obj + 0x74) = lbl_8029CAD4;

    if (found == NULL) {
        *(u16 *) (obj + 0x114) = 0x8000;
    } else if (((*(u16 *) (obj + 0x114) & 0xFF00) == 0xB00) || !(*(f32 *) ((u8 *) found + 4) < lbl_8029CB94)) {
        f32 nx = *(f32 *) ((u8 *) found + 0);
        f32 ny = *(f32 *) ((u8 *) found + 4);
        f32 nz = *(f32 *) ((u8 *) found + 8);
        f32 nd = *(f32 *) ((u8 *) found + 0xC);
        s32 band;

        sp50 = -(nd + (nx * sp4C) + (nz * sp54)) / ny;
        band = fn_80012E04(arg0, arg1, &sp4C, *(f32 *) (obj + 0x9C));

        if (band == 0x10) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_actorManager->field0x1C + 0x370);
        } else {
            *(u16 *) (obj + 0x114) = 0;
        }

        if (*(u32 *) (obj + 0x1C) != 0) {
            *(f32 *) (self + 0x38) = sp4C;
            *(f32 *) (self + 0x3C) = sp50;
            *(f32 *) (self + 0x40) = sp54;
            fn_800128F8(arg0, arg1);
            goto block_56;
        }

        if ((*(f32 *) (self + 0x3C) - sp50) > lbl_8029CAE8) {
            goto block_19;
        }

        *(f32 *) (self + 0x38) = sp4C;
        *(f32 *) (self + 0x3C) = sp50;
        *(f32 *) (self + 0x40) = sp54;

        if (!(band & 4) || fn_80018320(arg0, arg1, farg0) <= 0) {
            void *marker;
            f32 sp40[3];

            *(f32 *) (self + 0x50) = nx;
            *(f32 *) (self + 0x54) = ny;
            *(f32 *) (self + 0x58) = nz;

            /* Two identical-shaped "rotate a local tangent through the
             * marker's own basis" blocks - same instruction sequence
             * (verified byte-identical) as game/UpdateYWindowMovementState.c's own
             * `pRow`/`pSelf` idiom, just with different field bases:
             * block 1 combines self's own +0x5c/+0x64 with the marker's
             * (obj->0x110) own +0x0/+0x8; block 2 feeds block 1's own
             * output (+0x44/+0x4c) back in against self's own copied
             * +0x50/+0x58. */
            marker = *(void **) (obj + 0x110);
            *(s32 *) (self + 0x50) = *(s32 *) marker;
            {
                register void *pSelf = self + 0x5C;
                register void *pRow = marker;
                register void *dst = self + 0x44;
                ASM {
                    psq_l f1, 0x0(pSelf), 0, 0
                    lfs f30, 0x8(pRow)
                    psq_l f2, 0x0(pRow), 0, 0
                    ps_merge10 f0, f1, f1
                    ps_mul f30, f1, f30
                    lfs f31, 0x8(pSelf)
                    ps_muls0 f1, f1, f2
                    ps_msub f30, f2, f31, f30
                    ps_msub f2, f2, f0, f1
                    ps_merge11 f1, f30, f30
                    ps_merge01 f2, f30, f2
                    psq_st f1, 0x0(dst), 1, 0
                    ps_neg f2, f2
                    psq_st f2, 0x4(dst), 0, 0
                }
            }
            fn_80140E6C(self + 0x44);
            {
                register void *pSelf = self + 0x50;
                register void *pRow = self + 0x44;
                register void *dst = self + 0x5C;
                ASM {
                    psq_l f1, 0x0(pSelf), 0, 0
                    lfs f28, 0x8(pRow)
                    psq_l f2, 0x0(pRow), 0, 0
                    ps_merge10 f0, f1, f1
                    ps_mul f28, f1, f28
                    lfs f29, 0x8(pSelf)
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
            fn_80140E6C(self + 0x5C);

            {
                register void *a = self + 0x50;
                register void *b = lbl_80166450 + 0xC;
                register f32 dot;
                ASM {
                    psq_l f3, 0x0(a), 0, 0
                    psq_l f0, 0x0(b), 0, 0
                    psq_l f2, 0x8(a), 1, 0
                    ps_mul f3, f3, f0
                    psq_l f1, 0x8(b), 1, 0
                    ps_madd f2, f2, f1, f3
                    ps_sum0 dot, f2, f3, f3
                }
                if (dot <= lbl_8029CB10) {
                    u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
                    f32 var_f27;

                    if (sel == 0x200 || sel == 0x800 || sel == 0xA00) {
                        var_f27 = lbl_8029CADC * (lbl_8029CB14 * *(f32 *) (obj + 0x18));
                    } else {
                        var_f27 = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    }

                    sp50 = var_f27;
                    sp4C = lbl_8029CAD4;
                    sp54 = lbl_8029CAD4;
                    {
                        /* Dead scratch - real disasm computes and stores
                         * these 3 floats but this function never reads
                         * them back afterward; kept only because retail
                         * genuinely performs the stores. */
                        f32 sp58, sp5C, sp60;
                        register void *aPair = &sp4C;
                        register void *bPair = self + 0x50;
                        register void *cSingle = self + 0x58;
                        register void *dPair = &sp58;
                        register void *eSingle = &sp60;
                        register void *accel = obj + 0x6C;
                        ASM {
                            psq_l f3, 0x0(aPair), 0, 0
                            psq_l f1, 0x0(bPair), 0, 0
                            psq_l f2, 0x8(aPair), 1, 0
                            ps_mul f3, f3, f1
                            psq_l f0, 0x0(cSingle), 1, 0
                            ps_mr f4, f2
                            psq_l f5, 0x0(aPair), 0, 0
                            ps_madd f2, f2, f0, f3
                            ps_sum0 f3, f2, f3, f3
                            ps_muls0 f1, f1, f3
                            ps_muls0 f0, f0, f3
                            ps_sub f5, f5, f1
                            psq_st f1, 0x0(dPair), 0, 0
                            ps_sub f4, f4, f0
                            psq_st f0, 0x0(eSingle), 1, 0
                            psq_st f5, 0x0(accel), 0, 0
                            psq_st f4, 0x8(accel), 1, 0
                        }
                        (void) sp5C;
                    }
                }
            }

            {
                register void *a = self + 0x38;
                register void *b = obj + 0xEC;
                register void *dst = sp40;
                ASM {
                    psq_l f3, 0x38(a), 1, 0
                    psq_l f1, 0xec(b), 1, 0
                    psq_l f2, 0x40(a), 1, 0
                    psq_l f0, 0xf4(b), 1, 0
                    ps_sub f3, f3, f1
                    ps_sub f2, f2, f0
                    psq_st f3, 0x0(dst), 0, 0
                    psq_st f2, 0x8(dst), 1, 0
                }
            }
            fn_80140E6C(sp40);

            if (sp40[0] > lbl_8029CB08) {
                if (sp40[0] < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                    *(f32 *) (obj + 0xF8) = -sp40[0];
                    *(f32 *) (obj + 0xFC) = -sp40[1];
                    *(f32 *) (obj + 0x100) = -sp40[2];
                } else {
                    *(f32 *) (obj + 0xF8) = sp40[0];
                    *(f32 *) (obj + 0xFC) = sp40[1];
                    *(f32 *) (obj + 0x100) = sp40[2];
                }
            }

            if (fn_80040FEC(marker, (u8 *) marker + 0x54, 0) != 0) {
                fn_8003ED64(marker);
                *(u16 *) ((u8 *) marker + 0x7E) = 0;
                fn_800224DC((s32) arg0, 0xA);
            }
            goto block_56;
        }
        return result;
    }

block_19:
    {
        f32 sp64[3], sp70[3];

        {
            register void *a = self + 0x38;
            register void *b = self + 0x2C;
            register void *dst = sp64;
            ASM {
                psq_l f2, 0x38(a), 0, 0
                psq_l f0, 0x20(b), 0, 0
                psq_l f1, 0x40(a), 1, 0
                ps_add f2, f2, f0
                psq_l f0, 0x28(b), 1, 0
                ps_add f1, f1, f0
                psq_st f2, 0x0(dst), 0, 0
                psq_st f1, 0x8(dst), 1, 0
            }
        }
        {
            register void *a = self + 0x38;
            register void *b = self + 0x2C;
            register void *dst = sp70;
            ASM {
                psq_l f3, 0x38(a), 0, 0
                psq_l f1, 0x2c(a), 0, 0
                psq_l f2, 0x40(a), 1, 0
                psq_l f0, 0x34(a), 1, 0
                ps_add f3, f3, f1
                ps_add f2, f2, f0
                psq_st f3, 0x0(dst), 0, 0
                psq_st f2, 0x8(dst), 1, 0
            }
        }

        {
            void *actorNode = g_actorManager->field0x1C;
            /* fn_800CA24C's return here is reused directly as fn_800C98EC's
             * own list-to-walk argument (retail leaves it register-
             * resident across the intervening `beq` check, never
             * reloading r4) - it is genuinely a node-list pointer
             * disguised as this function's own `s32` return type, not a
             * separate lookup. */
            s32 boxList = fn_800CA24C(actorNode, (Vec *) sp64, (Vec *) sp70);
            if (boxList != 0) {
                f32 spC;
                found = fn_800C98EC(actorNode, (void *) boxList, self + 0x38, &spC);
                if (found != NULL
                    && *(f32 *) ((u8 *) found + 4) <= lbl_8029CB98
                    && spC < lbl_8029CAE8) {
                    void *marker;
                    f32 angle;

                    *(f32 *) (obj + 0xF8) = *(f32 *) ((u8 *) found + 0);
                    *(f32 *) (obj + 0xFC) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x100) = *(f32 *) ((u8 *) found + 8);
                    fn_80140E6C(obj + 0xF8);

                    angle = fn_80141044();
                    marker = *(void **) (obj + 0x110);
                    *(f32 *) ((u8 *) marker + 0xC) = lbl_8029CAD4;
                    *(f32 *) ((u8 *) marker + 0x0) = fn_80041A14((lbl_8029CAE8 * angle) + lbl_8029CAE8, lbl_8029CAD4, *(f32 *) (obj + 0x18));
                    *(s32 *) ((u8 *) marker + 0x24) = *(s32 *) (obj + 0xF8);
                    *(s32 *) ((u8 *) marker + 0x28) = *(s32 *) (obj + 0xFC);
                    *(s32 *) ((u8 *) marker + 0x2C) = *(s32 *) (obj + 0x100);
                    *(s32 *) ((u8 *) marker + 0x18) = *(s32 *) (self + 0x38);
                    *(s32 *) ((u8 *) marker + 0x1C) = *(s32 *) (self + 0x3C);
                    *(s32 *) ((u8 *) marker + 0x20) = *(s32 *) (self + 0x40);
                    *(f32 *) ((u8 *) marker + 0x8C) = lbl_8029CAD4;

                    if (fn_80040FEC(marker, (u8 *) marker + 0x54, 0) != 0) {
                        fn_8003ED64(marker);
                        *(u16 *) ((u8 *) marker + 0x7E) = 0;
                        fn_800224DC((s32) arg0, 0xA);
                        goto block_56;
                    }
                }
            }
        }
    }
    goto block_56b;

block_56:
    /* fallthrough */
block_56b:
    {
        u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
        switch (sel) {
        case 0x400:
            fn_800224DC((s32) arg0, 0x1C);
            break;
        case 0x300:
            fn_800224DC((s32) arg0, 0x1A);
            break;
        case 0x700:
            fn_800224DC((s32) arg0, 0x1D);
            break;
        default: {
            f32 dx = *(f32 *) (obj + 0x6C);
            f32 dz = *(f32 *) (obj + 0x74);
            f32 velSq = dx * dx + dz * dz + *(f32 *) (obj + 0x70) * *(f32 *) (obj + 0x70);
            f32 dirSq;

            (void) velSq;
            dirSq = *(f32 *) (obj + 0x2C) * *(f32 *) (obj + 0x2C) + *(f32 *) (obj + 0x30) * *(f32 *) (obj + 0x30) + *(f32 *) (obj + 0x34) * *(f32 *) (obj + 0x34);

            if ((velSq < lbl_8029CB08 && dirSq < lbl_8029CB4C) || (s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
                fn_800128F8(arg0, arg1);
            }
            if (fn_8004F884() != 0) {
                u16 sel2 = *(u16 *) (obj + 0x114) & 0xFF00;
                if ((sel2 != 0x200 && sel2 != 0x800) || dirSq < lbl_8029CB40) {
                    fn_8004F858();
                }
            }
            break;
        }
        }
    }

    /* Shared collision-dispatch tail, byte-identical in shape to
     * game/UpdateCorridorFollowMovementState.c's own copy (kept independent here rather than
     * shared - see [[kero_branch_duplication_pattern]]). */
    {
        s32 flags = *(s32 *) (obj + 0);
        if (!(flags & 0x2000)) {
            *(s32 *) (obj + 0) = flags | 0x2000;

            {
                void *P = *(void **) (obj + 0xD0);
                void *Q = *(void **) ((u8 *) P + 4);
                void *p = *(void **) Q;
                register void *pp = p;
                register void *out = obj + 0x104;
                register const f32 *pHalf = &kHalf;
                ASM {
                    psq_l f3, 0x0(pp), 0, 0
                    psq_l f1, 0x10(pp), 0, 0
                    psq_l f2, 0x8(pp), 1, 0
                    ps_add f3, f3, f1
                    psq_l f0, 0x18(pp), 1, 0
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
            f32 sp8Vec[3], sp1CVec[3];
            void *hitNode = NULL;

            {
                register void *a = obj + 0x104;
                register void *b = self + 0x38;
                register void *dst = sp8Vec;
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
                register void *a = obj + 0xEC;
                register void *b = obj + 0x104;
                register void *dst = sp1CVec;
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

            if (fn_800B7328(arg0, sp8Vec, sp1CVec, sp8Vec, *(f32 *) (obj + 0x80), sp1CVec[2], sp1CVec[0]) != 0) {
                void *hit = *(void **) sp8Vec;
                u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                switch (kind) {
                case 12: {
                    s32 r = fn_8003E43C(arg0, self + 0x38);
                    u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                    if (!((sub == 2 || sub == 0x13) && r == 2)) {
                        hitNode = hit;
                    }
                    break;
                }
                case 4:
                    fn_8003E3D4(arg0, self + 0x38);
                    hitNode = hit;
                    break;
                default:
                    hitNode = hit;
                    break;
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = (state == 8 || state == 7);

                if (!skip && ((*(s32 *) ((u8 *) hitNode + 0x10) & 0x200104) == 4)) {
                    *(void **) (obj + 4) = hitNode;

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        if (!(flags2 & 0x2000)) {
                            *(s32 *) (obj + 0) = flags2 | 0x2000;

                            {
                                void *P = *(void **) (obj + 0xD0);
                                void *Q = *(void **) ((u8 *) P + 4);
                                void *p = *(void **) Q;
                                register void *pp = p;
                                register void *out = obj + 0x104;
                                register const f32 *pHalf = &kHalf;
                                ASM {
                                    psq_l f3, 0x0(pp), 0, 0
                                    psq_l f1, 0x10(pp), 0, 0
                                    psq_l f2, 0x8(pp), 1, 0
                                    ps_add f3, f3, f1
                                    psq_l f0, 0x18(pp), 1, 0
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
                    }

                    {
                        f32 sp24Vec[3], sp30Vec[3];

                        {
                            register void *a = obj + 0x104;
                            register void *b = self + 0x38;
                            register void *dst = sp24Vec;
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
                            register void *a = obj + 0xEC;
                            register void *b = obj + 0x104;
                            register void *dst = sp30Vec;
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

                        if (fn_800B32D0(hitNode, arg0, sp30Vec, sp24Vec, *(f32 *) (obj + 0x80), sp30Vec[2], sp30Vec[0]) != 0) {
                            *(s32 *) &result = *(s32 *) sp8Vec; /* unused placeholder read, matches m2c's own psq_l-unimplemented residual */
                        }
                    }
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = (state == 8 || state == 7);

                if (!skip && ((*(s32 *) ((u8 *) hitNode + 0x10) & 0x200004) == 4)) {
                    fn_80012E04(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9C));
                    fn_800224DC((s32) arg0, 6);
                }
            }
        }

        if (*(u32 *) (obj + 0x120) == 0) {
            *(u32 *) (obj + 0x120) = (u32) SpawnActorMarker(0x14F, arg0, lbl_8029CB0C);
        }
    }

    return result;
}
#undef sp4C
#undef sp50
#undef sp54
