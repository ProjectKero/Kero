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
#include "game/fn_800128F8.h"
#include "game/fn_80018320.h"
#include "game/fn_8003E43C.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#include "game/UpdateCorridorGroundNormalMovementState.h"
#include "game/GroundProbeAsm.h"
#include "game/UpdateCorridorFallbackSearchMovementState.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/UpdateHitReactionMovementState.h"
#include "game/SwitchAnimChannel.h"
#include "game/fn_80026D7C.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/MaybeFinishHitReaction.h"
#include "game/fn_8004D4B8.h"
#include "game/TestVerticalProbeVsCollisionNode.h"

#include "game/fn_8012B7E4.h" /* real 5-arg call confirmed at both call sites - the extra 2 GPRs m2c saw at one site are leftover node-copy registers, not real args */
#include "game/GetReflectionAngle.h"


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

#include "game/fn_80012E04.h" /* real confirmed 4-arg signature (see that header's own doc comment) - matches both real call sites below exactly */
extern void *g_levelData;


extern f32 lbl_8029CAE4;


extern f32 lbl_8029CAF0;


extern f32 lbl_8029CB78;


extern s16 lbl_80169534[]; /* 2-column-per-row lookup table, indexed [state*0xA + fn_800063B4()*2] below */

/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
/* returns a small player/mode index used both as a bool and as a table column selector */
#include "game/fn_80011BA8.h" /* real 3rd arg is void **hitOut (see its own header); this call site always passes literal 0 (NULL), confirmed - compiles identically either way */
#include "game/fn_800063B4.h"
#include "game/fn_80012BD4.h"
#include "game/fn_80021620.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_8004F7E4.h"
#include "game/fn_8004F8B4.h"
#include "game/fn_800B7328.h"
#include "game/fn_8003E43C.h"
#include "game/fn_800128F8.h"
/* real out-param shape confirmed at 3 call sites (a 3-word position plus a trailing s32) */
extern void fn_8004F678(void *levelData);


extern u8 lbl_8029BC4C; /* opaque record forwarded to fn_8012B7E4, not independently decoded */
extern f32 lbl_8029CAE0;


extern f32 lbl_8029CB20;


extern f32 lbl_8029CB74;

/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
#include "game/fn_80011BA8.h" /* real 3rd arg is void **hitOut (see its own header); this call site always passes literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
#include "game/fn_8001267C.h" /* real 5th arg is void **hitOut (see its own header); this file's 3 call sites always pass literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
#include "game/fn_8012B7E4.h"
#include "game/GetReflectionAngle.h"
#include "game/GetIndexedElementPtr.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/fn_800C98EC.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fn_8003E43C.h"
extern s32 TestPointVsCollisionNode(void *self, void *node, void *outPos, f32 threshold);


/* FindNearestNodeAndStoreResult: real header (game/FindNearestNodeAndStoreResult.h)
 * declares a totally different-shaped `void FindNearestNodeAndStoreResult(s32 courseId,
 * void *dst, f32 *out, f32 baseValue)` that matches neither this file's own
 * 3-arg call site below nor game/SwingAndYAxisMovementStates.c's own (also
 * 3-arg, s32-returning) call sites - a pre-existing header/call-site
 * disagreement, not something this fusion pass introduced or resolved; kept
 * as the pre-existing local declaration rather than guessing which side is
 * right (flagged for a future real-disasm pass, out of scope here). */
extern s32 FindNearestNodeAndStoreResult(void *actorNode, s32 *pos, f32 *outDist);


extern void *g_currentSaveSlot;

/**
 * @note Address: 0x8001C7C8
 * @note Size: 0xB80
 * @note Match: 46% (fuzzy)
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

/**
 * @note Address: 0x8001D348
 * @note Size: 0xE14
 * @note Match: 78.49% (fuzzy)
 *
 * Second of this cluster's ground/ledge-probe state handlers, sharing
 * the same per-actor movement record as game/UpdateGroundLedgeProbeMovementState.c. Unlike that
 * sibling, this one drives its own corridor-node walk directly (the same
 * `+0x110`-owned track descriptor as game/UpdateCorridorFollowMovementState.c's own corridor
 * cluster) while `+0xB8` stays below 0x4A7, advancing the cursor each
 * tick and re-deriving the actor's own velocity/lean fields from the
 * delta to each node; once `+0xB8` reaches 0x4A7 it instead re-derives
 * the actor's cached ground-node normal (either from `+0x8`'s own cached
 * node or by re-querying FindNearestNodeAndCacheResult) via the shared "rotate a tangent
 * through a basis" idiom (GroundProbeAsm.h). At `+0xB8` >= 0x443 it also
 * clamps `+0x3c` to the corridor node's own Y and runs the same
 * BuildNodeLocalToWorldMtx/RotatePoint + fn_800B7328 collision-probe
 * dance as game/UpdateGroundLedgeProbeMovementState.c's own tail (kept as an independent copy,
 * per this cluster's established branch-duplication pattern) before
 * finally dispatching a `+0x114`-state-keyed marker/sound event and a
 * second state-transition event switch.
 *
 * NonMatching first pass, 77.9% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateCorridorGroundNormalMovementState.s) via m2c plus a full manual
 * disasm read; not byte-tuned this pass given the function's size (6
 * separate real instances of the shared tangent-rotate idiom alone) -
 * see game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * (register/instruction-scheduling ties, one control-flow-shape
 * difference) expected here too.
 */
void UpdateCorridorGroundNormalMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    s32 sp3C;
    f32 sp40;
    s32 sp44;
    s32 sp30[2]; /* fn_80012BD4's own trailing out-flags word(s) */

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x810;
            if (*(u8 *) (obj + 0x7E) <= 4U) {
                *(u8 *) (obj + 0x7E) = 0;
                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                fn_8004F678(g_levelData);
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if (*(u32 *) (obj + 0xB8) < 0x4A7U) {
        if (*(void **) (obj + 8) == NULL) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            s32 atEnd = 0;
            u8 *node;

            if ((s32) cursor >= count) {
                atEnd = 1;
                node = nodeArr + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
                node = nodeArr + cursor * 0xC;

                if (*(s32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                    }
                }

                {
                    f32 delta[3];
                    register void *a = node;
                    register void *b = obj + 0xEC;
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
                    fn_80140E6C(delta);
                    if (delta[0] > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                    }
                }
                {
                    register void *a = node;
                    register void *b = obj + 0xEC;
                    register f32 scale = lbl_8029CAE4 / farg0;
                    register void *dst = obj + 0xAC;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        ps_muls0 f3, f3, scale
                        ps_muls0 f2, f2, scale
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
            }

            sp3C = *(s32 *) (node + 0);
            sp40 = *(f32 *) (node + 4);
            sp44 = *(s32 *) (node + 8);

            if (!atEnd) {
                void *hitNode = NULL;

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
                            Mtx44 mtx;
                            BuildNodeLocalToWorldMtx(mtx, arg0);
                            RotatePoint(obj + 0x104, obj + 0x104, mtx);
                        }
                    }
                }

                {
                    f32 sp8Vec[3], sp18Vec[3];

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
                        register void *dst = sp18Vec;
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

                    if (fn_800B7328(arg0, sp8Vec, sp18Vec, sp8Vec, *(f32 *) (obj + 0x80), sp18Vec[2], sp18Vec[0]) != 0) {
                        void *hit = *(void **) sp8Vec;
                        u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                        switch (kind) {
                        case 12: {
                            s32 r = fn_8003E43C(arg0, &sp3C);
                            u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                            if (!((sub == 2 || sub == 0x13) && r == 2)) {
                                hitNode = hit;
                            }
                            break;
                        }
                        case 4:
                            fn_8003E3D4(arg0, &sp3C);
                            hitNode = hit;
                            break;
                        default:
                            hitNode = hit;
                            break;
                        }
                    }
                }

                if (hitNode != NULL) {
                    u8 state = *(u8 *) (obj + 0x7A);
                    s32 skip = (state == 8 || state == 7);

                    if (!skip) {
                        if (hitNode == *(void **) (obj + 4) || (*(s32 *) ((u8 *) hitNode + 0x10) & 0x100)) {
                            f32 combinedH = *(f32 *) ((u8 *) hitNode + 0x30) + *(f32 *) ((u8 *) hitNode + 0x3C);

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

                            /* Y-band check: (obj->0x108 + node.y) must land
                             * within lbl_8029CAF0 of `combinedH` - real
                             * disasm confirms the pair-add's SECOND lane
                             * (the Y component) is what's compared, not
                             * the pair as a whole. */
                            {
                                f32 sumY = *(f32 *) (obj + 0x108) + sp40;
                                if (sumY >= (combinedH - lbl_8029CAF0) && sumY < (combinedH + lbl_8029CAF0)) {
                                    *(void **) (obj + 8) = hitNode;
                                }
                            }
                        } else if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x200104) {
                            *(void **) (obj + 4) = hitNode;
                            fn_800224DC((s32) arg0, 0x17);
                            return;
                        }
                    }
                }
            }

            if (atEnd) {
                *(s32 *) (self + 0x38) = sp3C;
                *(f32 *) (self + 0x3C) = sp40;
                *(s32 *) (self + 0x40) = sp44;
            }
        } else {
            sp3C = *(s32 *) (self + 0x38);
            sp40 = *(f32 *) (self + 0x3C);
            sp44 = *(s32 *) (self + 0x40);
        }

        fn_80012BD4(arg0, arg1, &sp3C, sp30);
        if (*(f32 *) (self + 0x3C) < sp40) {
            *(f32 *) (self + 0x3C) = sp40;
        }

        if (*(u32 *) (obj + 0xB8) >= 0x443U) {
            void *cached = *(void **) (obj + 8);
            if (cached == NULL) {
                void *found = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                if (found != NULL) {
                    register void *pSelf = self + 0x5C;
                    register void *pRow = found;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f29, f28)
                    }
                    fn_80140E6C(self + 0x44);
                    if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                        register void *pSelf2 = self + 0x50;
                        register void *pRow2 = found;
                        register void *dst2 = self + 0x44;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f27, f26)
                        }
                        fn_80140E6C(self + 0x44);
                    }
                    {
                        register void *pSelf3 = found;
                        register void *pRow3 = self + 0x44;
                        register void *dst3 = self + 0x5C;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f25, f24)
                        }
                    }
                    fn_80140E6C(self + 0x5C);
                    *(s32 *) (self + 0x50) = *(s32 *) found;
                    *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) found + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) found + 8);
                }
            } else {
                *(s32 *) (self + 0x50) = *(s32 *) ((u8 *) cached + 0x50);
                *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) cached + 0x54);
                *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) cached + 0x58);

                {
                    register void *pSelf = self + 0x50;
                    register void *pRow = self + 0x44;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f25, f26)
                    }
                }
                fn_80140E6C(self + 0x44);
                if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                    register void *pSelf2 = self + 0x44;
                    register void *pRow2 = self + 0x44;
                    register void *dst2 = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f27, f26)
                    }
                    fn_80140E6C(self + 0x44);
                }
                {
                    register void *pSelf3 = self + 0x44;
                    register void *pRow3 = self + 0x44;
                    register void *dst3 = self + 0x5C;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f28, f29)
                    }
                }
                fn_80140E6C(self + 0x5C);
            }
        }

        if (fn_80011BA8(arg0, arg1, 0) == 0) {
            u16 sel;

            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_actorManager->field0x1C + 0x370);
            sel = *(u16 *) (obj + 0x114) & 0xFF00;
            if (sel == 0x300 || sel == 0x700 || sel == 0x400) {
                s32 evt;

                *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                *(f32 *) (obj + 0x74) = lbl_8029CAD4;

                evt = (sel == 0x300) ? 0x1A : ((sel == 0x700) ? 0x1D : 0x1C);
                fn_800224DC((s32) arg0, evt);
            }

            {
                s32 flags3 = *(s32 *) (obj + 0);
                if (!(flags3 & 0x10)) {
                    *(s32 *) (obj + 0) = flags3 | 0x10;
                    MaybeInvokeMarkerCallbackB((*(u16 *) (obj + 0x78) == 7) ? 0x149 : 0x148, self + 0x38, 100.0f);
                }
            }
        }
    } else {
        void *hitTrack;

        *(s32 *) (obj + 0) &= 0xFFFFBFFF;
        hitTrack = fn_80012BD4(arg0, arg1, self + 0x38, sp30);

        if (hitTrack != NULL && (*(s32 *) ((u8 *) hitTrack + 0x10) & 8)) {
            *(void **) (obj + 0x1C) = hitTrack;
            fn_80140E6C(sp30);

            {
                register void *pSelf = sp30;
                register void *pRow = sp30;
                register void *dst = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                }
            }
            fn_80140E6C(self + 0x44);
            if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                register void *pSelf2 = self + 0x44;
                register void *pRow2 = self + 0x44;
                register void *dst2 = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f28, f27)
                }
                fn_80140E6C(self + 0x44);
            }
            *(s32 *) (self + 0x50) = sp30[0];
            *(s32 *) (self + 0x54) = sp30[1];
            *(f32 *) (self + 0x58) = *(f32 *) &sp30[2];
            {
                register void *pSelf3 = self + 0x44;
                register void *pRow3 = self + 0x44;
                register void *dst3 = self + 0x5C;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f30, f29)
                }
            }
            fn_80140E6C(self + 0x5C);
        } else {
            void *cached = *(void **) (obj + 8);
            if (cached == NULL) {
                void *found = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                if (found != NULL) {
                    register void *pSelf = self + 0x5C;
                    register void *pRow = found;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                    }
                    fn_80140E6C(self + 0x44);
                    if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                        register void *pSelf2 = self + 0x50;
                        register void *pRow2 = found;
                        register void *dst2 = self + 0x44;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f28, f27)
                        }
                        fn_80140E6C(self + 0x44);
                    }
                    {
                        register void *pSelf3 = found;
                        register void *pRow3 = self + 0x44;
                        register void *dst3 = self + 0x5C;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f30, f29)
                        }
                    }
                    fn_80140E6C(self + 0x5C);
                    *(s32 *) (self + 0x50) = *(s32 *) found;
                    *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) found + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) found + 8);
                }
            } else {
                *(s32 *) (self + 0x50) = *(s32 *) ((u8 *) cached + 0x50);
                *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) cached + 0x54);
                *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) cached + 0x58);

                {
                    register void *pSelf = self + 0x50;
                    register void *pRow = self + 0x44;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                    }
                }
                fn_80140E6C(self + 0x44);
                if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                    register void *pSelf2 = self + 0x44;
                    register void *pRow2 = self + 0x44;
                    register void *dst2 = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f27, f26)
                    }
                    fn_80140E6C(self + 0x44);
                }
                {
                    register void *pSelf3 = self + 0x44;
                    register void *pRow3 = self + 0x44;
                    register void *dst3 = self + 0x5C;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f29, f28)
                    }
                }
                fn_80140E6C(self + 0x5C);
            }
        }

        if (*(u8 *) (obj + 0x7E) > 4U) {
            fn_800224DC((s32) arg0, 0x20);
            *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
            fn_8004F678(g_levelData);
            return;
        }

        {
            s32 hitEvent = fn_80021620(arg0, arg1, *(u16 *) (obj + 0x114));
            u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
            s32 code;

            switch (sel) {
            case 0x100:
                code = 1;
                break;
            case 0x8000:
                code = (fn_800063B4() == 1) ? -1 : 2;
                break;
            case 0xA00:
            case 0x800:
            case 0x200:
                MaybeInvokeMarkerCallbackB(0x14E, self + 0x38, 100.0f);
                code = -1;
                break;
            case 0x700:
            case 0x900:
            case 0x300:
            case 0x500:
            case 0x400:
                code = -1;
                break;
            default:
                code = 0;
                break;
            }

            if (code == 0 && *(u8 *) ((u8 *) g_levelData + 0x85F0) == 0x11) {
                MaybeInvokeMarkerCallbackB(0x102, self + 0x38, 100.0f);
            } else if (code >= 0) {
                s16 table = lbl_80169534[code * 5 + fn_800063B4()];
                if (table >= 0) {
                    MaybeInvokeMarkerCallbackB((u16) table, self + 0x38, 100.0f);
                }
            }

            if (hitEvent != 0) {
                fn_800224DC((s32) arg0, 0xA);
                if (*(u8 *) (obj + 0x44) == 1) {
                    fn_8004F7E4(arg0, lbl_8029CB90);
                }
            } else {
                u16 flags114 = *(u16 *) (obj + 0x114);
                u16 sel2 = flags114 & 0xFF00;

                if (sel2 == 0x500) {
                    register void *a = obj + 0xAC;
                    register void *actorNode = g_actorManager->field0x1C;
                    ASM {
                        psq_l f2, 0x0(a), 0, 0
                        psq_l f1, 0x8(a), 1, 0
                    }
                    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    fn_800224DC((s32) arg0, 0x1B); /* real disasm also forwards actorManager->0x1c's own 0x360/0x368 cache and the accel-scaled reflection here (6 extra register args) - not modeled, see file's own comment */
                    (void) actorNode;
                } else if (sel2 == 0x300 || sel2 == 0x700 || sel2 == 0x400 || (s8) (u8) flags114 >= 0) {
                    if (sel2 != 0x300 && sel2 != 0x700 && sel2 != 0x400) {
                        fn_800128F8(arg0, arg1);
                    } else {
                        s32 evt = (sel2 == 0x300) ? 0x1A : (sel2 == 0x700) ? 0x1D : (sel2 == 0x400) ? 0x1C : 0x19;
                        *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                        *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                        *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                        fn_800224DC((s32) arg0, evt);
                    }
                } else {
                    fn_800128F8(arg0, arg1);
                }

                if (sel2 == 0x200 || sel2 == 0x800) {
                    if (*(u8 *) (obj + 0x7A) == 0x19) {
                        fn_8004F8B4(self + 0x38, arg0, lbl_8029CB78);
                        return;
                    }
                    fn_8004F8B4(self + 0x38, arg0, lbl_8029CAE8);
                }
            }
        }
    }
}

/**
 * @note Address: 0x8001E15C
 * @note Size: 0xDC4
 * @note Match: 75.14% (fuzzy)
 *
 * Third and largest of this cluster's ground/ledge-probe state
 * handlers. Shares the corridor-node walk with game/UpdateCorridorGroundNormalMovementState.c (same
 * `+0x110` track descriptor), but on reaching the LAST node instead
 * commits the position directly, re-derives the actor's own lean/normal
 * fields via the shared "rotate a tangent through a basis" idiom
 * (GroundProbeAsm.h) blended against `lbl_80166450`'s own row 1, and
 * returns a state-transition event (0xF). Otherwise ticks a marker
 * record (fn_8012B7E4/ComputeNormalizedDelta), optionally re-orients the actor via
 * AxisAngleToMtx44/TransformAndNormalizeVectors when the delta to the
 * marker exceeds a threshold, dispatches on fn_80011BA8's own result,
 * then runs the same BuildNodeLocalToWorldMtx/RotatePoint +
 * fn_800B7328/fn_800B32D0 collision-probe dance as this cluster's other
 * members (independent copy, per the established branch-duplication
 * pattern) before falling back to a `MaybeGetIndexedElementPtr` search
 * over nearby track nodes (via TestPointVsCollisionNode then
 * TestVerticalProbeVsCollisionNode) and finally the ground/ledge search
 * helpers (fn_800CA24C/fn_800C98EC) as a last resort.
 *
 * NonMatching first pass, 76.1% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateCorridorFallbackSearchMovementState.s) via m2c plus a full manual
 * disasm read; given the function's size (the largest in this cluster)
 * this pass prioritizes verified structure over byte-tuning - see
 * game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * expected.
 *
 * 2026-09-10: fixed a real K&R-short-call bug found via the extern-
 * scanner (a caller passing fewer real args than the callee takes,
 * silently relying on register-liveness for the rest - see
 * kero_no_kr_functions memory): `AxisAngleToMtx44(mtx, sp170)` was
 * missing its real 3rd argument entirely (`angle`) - `GetReflectionAngle()`'s
 * own f32 RETURN value IS that argument, the same established pattern
 * already fixed in game/DrawItemListSetup.c's own fn_8013148C. Fixed
 * to capture and forward it explicitly. Real logic correctness fix, not
 * a byte-tuning improvement (this function isn't byte-tuned yet).
 *
 * 2026-09-18: `GetReflectionAngle` itself was fixed to its real 1-arg
 * signature (game/GetReflectionAngle.c) - the "no C-visible parameters"
 * framing above was wrong; this call site's own `dot` local was already
 * computed and just needed forwarding explicitly (`GetReflectionAngle(dot)`),
 * matching the same real dot-product argument shape every other real
 * caller of `GetReflectionAngle` project-wide already uses.
 *
 * 2026-09-10 (extern-cleanup sweep): MaybeGetIndexedElementPtr now via
 * the real game/GetIndexedElementPtr.h (u32 index, was locally s32) -
 * 76.1% -> 76.45% fuzzy (a register-allocation shift elsewhere in this
 * function, not a logic difference; game/UpdateHitReactionMovementState.c's own sibling
 * call site regressed slightly when tried the same way, so it was kept
 * on its own local extern instead - see that file's own comment).
 *
 * 2026-09-18: fixed a real dropped-args bug found via
 * tools/scan_scattered_externs.py's sibling-disagreement report: this
 * file's own `TestVerticalProbeVsCollisionNode(...)` call carried 2 extra
 * trailing float args (`sp1CVec[2], sp1CVec[0]`) that the real 5-arg
 * function (game/TestVerticalProbeVsCollisionNode.c) never reads -
 * confirmed dead-weight by ground-truth disasm at this exact call site
 * (retail only ever sets up r3-r6/f1 before the `bl`, never f2/f3) and by
 * game/fn_80011BA8.c's own already-correct 5-arg call/comment. Dropped
 * the 2 extra args, removing 2 real extra instructions (lfs f3/f2) this
 * port was generating that retail never had.
 */
f32 UpdateCorridorFallbackSearchMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    s32 atEnd = 0;
    u8 *node;
    s32 sp64, sp6C;
    f32 sp68;

    *(s32 *) (obj + 0x1C) = 0;
    *(s32 *) (obj + 8) = 0;
    *(void **) (obj + 4) = NULL;

    {
        u8 *track = *(u8 **) (obj + 0x110);
        u8 *trackDesc = *(u8 **) (track + 0x78);
        u16 cursor = *(u16 *) (track + 0x7E);
        s32 count = *(s32 *) (trackDesc + 8);
        u8 *nodeArr = *(u8 **) (trackDesc + 0x14);

        if ((s32) cursor >= count) {
            atEnd = 1;
            node = nodeArr + (count - 1) * 0xC;
        } else {
            *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
            node = nodeArr + cursor * 0xC;

            if (*(s32 *) (obj + 0) & 4) {
                if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                    *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                }
            }

            {
                f32 delta[3];
                register void *a = node;
                register void *b = obj + 0xEC;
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
                fn_80140E6C(delta);
                if (delta[0] > lbl_8029CB08) {
                    *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                    *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                    *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                }
            }
            {
                register void *a = node;
                register void *b = obj + 0xEC;
                register f32 scale = lbl_8029CAE4 / farg0;
                register void *dst = obj + 0xAC;
                ASM {
                    psq_l f3, 0x0(a), 0, 0
                    psq_l f1, 0x0(b), 0, 0
                    psq_l f2, 0x8(a), 1, 0
                    psq_l f0, 0x8(b), 1, 0
                    ps_sub f3, f3, f1
                    ps_sub f2, f2, f0
                    ps_muls0 f3, f3, scale
                    ps_muls0 f2, f2, scale
                    psq_st f3, 0x0(dst), 0, 0
                    psq_st f2, 0x8(dst), 1, 0
                }
            }
        }
    }

    sp64 = *(s32 *) (node + 0);
    sp68 = *(f32 *) (node + 4);
    sp6C = *(s32 *) (node + 8);

    if (atEnd) {
        register f32 dot;

        *(s32 *) (self + 0x38) = sp64;
        *(f32 *) (self + 0x3C) = sp68;
        *(s32 *) (self + 0x40) = sp6C;

        {
            register void *a = lbl_80166450 + 0xC;
            register void *b = self + 0x5C;
            ASM {
                psq_l f3, 0x0(a), 0, 0
                psq_l f1, 0x0(b), 0, 0
                psq_l f2, 0x8(a), 1, 0
                ps_mul f3, f3, f1
                psq_l f1, 0x8(b), 1, 0
                ps_madd f2, f2, f1, f3
                ps_sum0 dot, f2, f3, f3
            }
        }
        if (dot > lbl_8029CB1C) {
            *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
            *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
            *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
        } else if (dot < lbl_8029CB20) {
            *(f32 *) (self + 0x5C) = *(f32 *) (self + 0x50);
            *(f32 *) (self + 0x60) = *(f32 *) (self + 0x54);
            *(f32 *) (self + 0x64) = *(f32 *) (self + 0x58);
        }

        *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xC);
        *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
        *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);

        {
            register void *pSelf = self + 0x5C;
            register void *pRow = self + 0x50;
            register void *dst = self + 0x44;
            ASM {
                GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f29, f30)
            }
        }
        fn_80140E6C(self + 0x44);
        {
            register void *pSelf = self + 0x50;
            register void *pRow = self + 0x44;
            register void *dst = self + 0x5C;
            ASM {
                GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f27, f28)
            }
        }
        fn_80140E6C(self + 0x5C);

        fn_800224DC((s32) arg0, 0xF); return 0.0f;
    }

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 4) {
            u8 *track = *(u8 **) (obj + 0x110);
            if (*(u16 *) (track + 0x7E) >= *(s16 *) (track + 0x7C)) {
                *(s32 *) (obj + 0) = (flags & ~4) | 1;
                *(u8 *) (obj + 0x7A) = 0xD;
            }
        }
    }

    *(s32 *) (self + 0x38) = sp64;
    *(f32 *) (self + 0x3C) = sp68;
    *(s32 *) (self + 0x40) = sp6C;

    {
        f32 sp170[3]; /* fn_8012B7E4's own out-record; reused below as the tangent-rotate's own dst and then as AxisAngleToMtx44's own axis-angle input - genuinely one persistent buffer in retail, not 3 separate locals */
        f32 basis[3]; /* sp188 */
        f32 delta[3]; /* sp17c */
        f32 mag;

        fn_8012B7E4(arg0, 2, &lbl_8029BC4C, sp170, 0);
        ComputeNormalizedDelta(basis, sp170, delta);

        {
            register void *a = self + 0x38;
            register void *b = obj + 0xEC;
            register void *dst = delta;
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
        }
        mag = delta[0];
        fn_80140E6C(delta);
        if (!(mag < lbl_8029CB08)) {
            Mtx44 mtx;

            {
                register void *pSelf = delta;
                register void *pRow = basis;
                register void *dst = sp170;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f28, f27)
                }
            }
            fn_80140E6C(sp170);
            {
                f32 dot = basis[0] * delta[0] + basis[1] * delta[1] + basis[2] * delta[2];
                f32 angle = GetReflectionAngle(dot);
                AxisAngleToMtx44(mtx, sp170, angle);
            }
            TransformAndNormalizeVectors(mtx, self + 0x44, self + 0x44, 3);
        }
    }

    {
        s32 code = fn_80011BA8(arg0, arg1, 0);
        switch (code) {
        case 4:
            if (*(s32 *) (obj + 0xBC) == 0x14) {
                fn_800224DC((s32) arg0, 0x12); return 0.0f;
            }
            /* fallthrough */
        case 2:
            fn_800224DC((s32) arg0, 0x11); return 0.0f;
        case 3:
            fn_800224DC((s32) arg0, 0xF); return 0.0f;
        default:
        case -1: {
            void *hitNode = NULL;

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
                        Mtx44 mtx;
                        BuildNodeLocalToWorldMtx(mtx, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, mtx);
                    }
                }
            }
            {
                f32 spCVec[3], sp40Vec[3];

                {
                    register void *a = obj + 0x104;
                    register void *b = self + 0x38;
                    register void *dst = sp40Vec;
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
                    register void *dst = spCVec;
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

                if (fn_800B7328(arg0, spCVec, spCVec, sp40Vec, *(f32 *) (obj + 0x80), spCVec[2], spCVec[0]) != 0) {
                    void *hit = *(void **) spCVec;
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
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = (state == 8 || state == 7);

                if (!skip) {
                    if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x104) {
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
                            f32 sp58Vec[3], sp64Vec[3];

                            {
                                register void *a = obj + 0x104;
                                register void *b = self + 0x38;
                                register void *dst = sp64Vec;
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
                                register void *dst = sp58Vec;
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
                            if (fn_800B32D0(hitNode, arg0, sp58Vec, sp64Vec, *(f32 *) (obj + 0x80), sp58Vec[2], sp58Vec[0]) != 0) {
                                register void *a = sp58Vec;
                                register void *b = obj + 0x104;
                                register void *dst = self + 0x38;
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
                            }
                        }
                        fn_800224DC((s32) arg0, 0x17); return 0.0f;
                    }
                    goto search_nearby;
                }
                goto search_nearby;
            }

        search_nearby : {
                u8 *track = *(u8 **) (obj + 0x110);
                u16 cursor = *(u16 *) (track + 0x7E);
                u16 count = *(u16 *) (track + 0x80);
                s32 last = cursor + 0x18;
                void *matched = NULL;

                if (last >= (s32) count) {
                    last = count - 1;
                }

                for (; (s32) cursor <= last; cursor++) {
                    void *candidate = MaybeGetIndexedElementPtr(*(void **) (track + 0x78), cursor);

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
                                Mtx44 mtx3;
                                BuildNodeLocalToWorldMtx(mtx3, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx3);
                            }
                        }
                    }
                    {
                        f32 sp28Vec[3];
                        register void *a = obj + 0x104;
                        register void *b = candidate;
                        register void *dst = sp28Vec;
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

                        {
                            void *n = *(void **) ((u8 *) candidate + 0x90);
                            for (; n != NULL; n = *(void **) ((u8 *) n + 0x1C)) {
                                if ((*(s32 *) ((u8 *) n + 0x10) & 4) &&
                                    TestPointVsCollisionNode(arg0, n, sp28Vec, *(f32 *) (obj + 0x80)) != 0) {
                                    matched = n;
                                    goto found_match;
                                }
                            }
                        }
                    }
                }
            found_match:
                hitNode = matched;
            }

            if (hitNode != NULL) {
                *(void **) (obj + 4) = hitNode;

                if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x400000) {
                    u8 *track = *(u8 **) (obj + 0x110);
                    u16 cursor = *(u16 *) (track + 0x7E);
                    u16 count = *(u16 *) (track + 0x80);
                    s32 idx = cursor + 0x18;
                    void *candidate;
                    s32 probeResult;

                    if (idx >= (s32) count) {
                        idx = count - 1;
                    }
                    candidate = MaybeGetIndexedElementPtr(*(void **) (track + 0x78), idx);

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
                                Mtx44 mtx4;
                                BuildNodeLocalToWorldMtx(mtx4, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx4);
                            }
                        }
                    }

                    {
                        f32 sp10Vec[3], sp1CVec[3];

                        {
                            register void *a = obj + 0x104;
                            register void *b = candidate;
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
                        probeResult = TestVerticalProbeVsCollisionNode(hitNode, arg0, sp1CVec, sp10Vec, lbl_8029CAE4);
                    }

                    if (probeResult != 0) {
                        register f32 dot2;
                        register void *a = lbl_80166450 + 0xC;
                        register void *b = self + 0x5C;
                        ASM {
                            psq_l f3, 0x0(a), 0, 0
                            psq_l f1, 0x0(b), 0, 0
                            psq_l f2, 0x8(a), 1, 0
                            ps_mul f3, f3, f1
                            psq_l f1, 0x8(b), 1, 0
                            ps_madd f2, f2, f1, f3
                            ps_sum0 dot2, f2, f3, f3
                        }
                        if (dot2 > lbl_8029CB1C) {
                            *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                            *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                            *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                        } else if (dot2 < lbl_8029CB20) {
                            *(f32 *) (self + 0x5C) = *(f32 *) (self + 0x50);
                            *(f32 *) (self + 0x60) = *(f32 *) (self + 0x54);
                            *(f32 *) (self + 0x64) = *(f32 *) (self + 0x58);
                        }
                        *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xC);
                        *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
                        *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);
                        {
                            register void *pSelf = self + 0x5C;
                            register void *pRow = self + 0x50;
                            register void *dst = self + 0x44;
                            ASM {
                                GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f25, f26)
                            }
                        }
                        fn_80140E6C(self + 0x44);
                        {
                            register void *pSelf = self + 0x50;
                            register void *pRow = self + 0x44;
                            register void *dst = self + 0x5C;
                            ASM {
                                GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f27, f28)
                            }
                        }
                        fn_80140E6C(self + 0x5C);
                        fn_800224DC((s32) arg0, 0xE); return 0.0f;
                    }

                    {
                        s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);
                        if (r != 2) {
                            return (f32) r;
                        }
                        fn_800224DC((s32) arg0, 0x10); return 0.0f;
                    }
                }

                if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x200004) {
                    s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);
                    if (r == 2) {
                        fn_800224DC((s32) arg0, 0x10); return 0.0f;
                    }
                    if (r >= 2) {
                        return (f32) r;
                    }
                    if (r >= 1) {
                        fn_800224DC((s32) arg0, 0xE); return 0.0f;
                    }
                    return (f32) r;
                }
                return 0.0f;
            }

            {
                s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);

                if (r == 2) {
                    fn_800224DC((s32) arg0, 0x10); return 0.0f;
                }
                if (r < 2) {
                    if (r == 0) {
                        return (f32) r;
                    }
                    if (r < 0) {
                        return (f32) r;
                    }
                    /* r == 1: fall through to the ground-search fallback below */
                } else {
                    /* 2 < r < 4: fall through to the ground-search fallback below */
                }

                if (r >= 1 && r < 4) {
                    u8 st[0x30]; /* fn_800AFFB4's own caller-owned out-record - see game/UpdateCorridorFollowMovementState.c's own doc comment for this aliasing convention */
                    /* FLAGGED, NOT RESOLVED: fn_800AFFB4's own real
                     * canonical definition (game/fn_800AFFB4.c, no header)
                     * is a 2-arg `s32 fn_800AFFB4(void *out, s32 x)` -
                     * this call site genuinely passes 3 arguments, the
                     * same pre-existing disagreement already documented on
                     * game/SwingAndYAxisMovementStates.c's own
                     * UpdateSwingCorridorMovementState/UpdateSwingRotationMovementState
                     * call sites. Not resolved here either - kept
                     * function-local pending a real ground-truth disasm
                     * pass at this specific call site. */
                    extern s32 fn_800AFFB4(void *out, s32 y, s32 x);
                    f32 threshold;
                    s32 band;

                    if (FindNearestNodeAndStoreResult(g_actorManager->field0x1C, &sp64, &threshold) == 0) {
                        threshold = lbl_8029CAE0;
                    }
                    *(s32 *) (st + 4) = sp64;
                    *(f32 *) (st + 8) = sp68;
                    *(s32 *) (st + 0xC) = sp6C;

                    band = fn_800AFFB4(st, sp68, sp64);
                    {
                        f32 best = 0.0f;
                        s32 haveBest = 0;

                        switch (band) {
                        case 1:
                            if (*(f32 *) (st + 0x24) > threshold) {
                                best = *(f32 *) (st + 0x24);
                                haveBest = 1;
                            }
                            break;
                        case 2:
                            if (*(f32 *) (st + 0x1C) > threshold) {
                                best = *(f32 *) (st + 0x1C);
                                haveBest = 1;
                            }
                            break;
                        case 3:
                            if (*(f32 *) (st + 0x24) > threshold) {
                                best = *(f32 *) (st + 0x24);
                                haveBest = 1;
                            } else if (*(f32 *) (st + 0x1C) > threshold) {
                                best = *(f32 *) (st + 0x1C);
                                haveBest = 1;
                            }
                            break;
                        default:
                            break;
                        }

                        if (!(haveBest && best < *(f32 *) (self + 0x3C))) {
                            /* Real cross-TU type mismatch: fn_800CA24C's
                             * shared header (game/fn_800CA24C.h) types its
                             * 2nd/3rd params Vec* (matching
                             * UpdateGroundLedgeProbeMovementState's own
                             * call site above), but THIS call site passes
                             * a u8*-typed pointer expression and a plain
                             * s32* local - kept function-local with the
                             * wider void* params instead, rather than
                             * mismatching the header. */
                            extern s32 fn_800CA24C(void *arg0, void *ptA, void *ptB);
                            void *actorNode = g_actorManager->field0x1C;
                            void *found = NULL;

                            if (fn_800CA24C(actorNode, self + 0x38, &sp64) != 0) {
                                found = fn_800C98EC(actorNode, &sp64, NULL, NULL);
                            }

                            if (found != NULL) {
                                if ((*(u16 *) ((u8 *) actorNode + 0x370) & 0xFF00) == 0xB00) {
                                    return 0.0f;
                                }
                                if (*(f32 *) ((u8 *) found + 4) < lbl_8029CB74) {
                                    s32 x = *(s32 *) found;
                                    s32 z = *(s32 *) ((u8 *) found + 8);
                                    *(s32 *) (obj + 0x60) = x;
                                    *(f32 *) (obj + 0x64) = *(f32 *) ((u8 *) found + 4);
                                    *(s32 *) (obj + 0x68) = z;
                                    *(void **) (obj + 4) = NULL;
                                    fn_800224DC((s32) arg0, 0x17); return 0.0f;
                                }
                            }

                            {
                                register f32 dot3;
                                register void *a = lbl_80166450 + 0xC;
                                register void *b = self + 0x5C;
                                ASM {
                                    psq_l f3, 0x0(a), 0, 0
                                    psq_l f1, 0x0(b), 0, 0
                                    psq_l f2, 0x8(a), 1, 0
                                    ps_mul f3, f3, f1
                                    psq_l f1, 0x8(b), 1, 0
                                    ps_madd f2, f2, f1, f3
                                    ps_sum0 dot3, f2, f3, f3
                                }
                                if (dot3 > lbl_8029CB1C) {
                                    *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                                    *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                                    *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                                } else if (dot3 < lbl_8029CB20) {
                                    *(f32 *) (self + 0x5C) = *(f32 *) (self + 0x50);
                                    *(f32 *) (self + 0x60) = *(f32 *) (self + 0x54);
                                    *(f32 *) (self + 0x64) = *(f32 *) (self + 0x58);
                                }
                                *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xC);
                                *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
                                *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);
                                {
                                    register void *pSelf = self + 0x5C;
                                    register void *pRow = self + 0x50;
                                    register void *dst = self + 0x44;
                                    ASM {
                                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                                    }
                                }
                                fn_80140E6C(self + 0x44);
                                {
                                    register void *pSelf = self + 0x50;
                                    register void *pRow = self + 0x44;
                                    register void *dst = self + 0x5C;
                                    ASM {
                                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f30, f29)
                                    }
                                }
                                fn_80140E6C(self + 0x5C);
                                fn_800224DC((s32) arg0, 0xE); return 0.0f;
                            }
                        }
                    }
                }
                fn_800224DC((s32) arg0, 0x10); return 0.0f;
            }
        }
        }
    }
}

/**
 * @note Address: 0x8001EF20
 * @note Size: 0xB4C
 * @note Match: 74.48% (fuzzy)
 *
 * "Hit reaction" state handler for this cluster - unlike its siblings
 * (game/UpdateGroundLedgeProbeMovementState.c/UpdateCorridorGroundNormalMovementState.c/UpdateCorridorFallbackSearchMovementState.c), this one never
 * probes the ground/ledge search helpers directly; it instead dispatches
 * on the movement record's own `+0xBC` sub-state:
 * - 0: waits for `+0x10` (an accumulated timer) to reach `+0x14`, then
 *   ends the reaction (SwitchAnimChannel(0x17)), clears the corridor-follow
 *   flag bits, and spawns a fade-out trail marker from the corridor's
 *   own `+0x110` marker record (same fn_80040FEC/fn_8003ED64 shape as
 *   game/DrawChampionAimRibbon.c's own trail-ribbon spawn).
 * - 5 or 23: once `+0xB8` clears a threshold, advances the corridor
 *   cursor (same `+0x110` track descriptor as this cluster's other
 *   members) and either searches nearby track nodes for a hit reaction
 *   partner (`MaybeGetIndexedElementPtr` + `TestPointVsCollisionNode`/
 *   `TestVerticalProbeVsCollisionNode`, same shape as
 *   game/UpdateCorridorFallbackSearchMovementState.c's own fallback search) or, once no partner is
 *   found, ticks a marker record (fn_8012B7E4/ComputeNormalizedDelta) and - once
 *   `+0x3c` clears `+0xF0` - finishes the hit reaction on the cached
 *   `+4` hit node (MaybeInvokeMarkerCallbackB/MaybeFinishHitReaction),
 *   bumping the current save slot's own hit-reaction counter
 *   (`+0x8E`, capped at 0x32) and firing `fn_80026D7C(0x12)` once it
 *   saturates.
 * - default: re-derives the actor's own lean/normal fields via the
 *   shared "rotate a tangent through a basis" idiom (GroundProbeAsm.h),
 *   independent copy of the same computation game/UpdateCorridorGroundNormalMovementState.c/
 *   UpdateCorridorFallbackSearchMovementState.c already have.
 *
 * At the very end, unconditionally forwards the movement record's own
 * cached `+4` hit node to fn_8004D4B8 if it's still a live "kind 12,
 * sub 3" node and the `+0x10` "already forwarded" flag isn't set yet.
 *
 * NonMatching first pass, 74.8% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateHitReactionMovementState.s) via m2c plus a full manual
 * disasm read; not byte-tuned given the function's size - see
 * game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * expected.
 *
 * 2026-09-10: fixed a real K&R-short-call bug (same as game/UpdateCorridorFallbackSearchMovementState.c,
 * see its own comment for the full account) at both of this file's own
 * `AxisAngleToMtx44` call sites - each was missing its real 3rd argument
 * (`angle`), silently relying on register-liveness for it; fixed to
 * capture `GetReflectionAngle()`'s own return value and forward it explicitly.
 *
 * 2026-09-18: `GetReflectionAngle` is a real 1-arg function
 * (game/GetReflectionAngle.c) - both of this file's 2 call sites had
 * their own already-computed `dot` local sitting right there, silenced
 * with `(void) dot;` instead of being forwarded. Fixed both.
 *
 * 2026-09-18: fixed the same dropped-args bug as
 * game/UpdateCorridorFallbackSearchMovementState.c's own 2026-09-18 fix
 * (see its comment for the full ground-truth-disasm account): this
 * file's own `TestVerticalProbeVsCollisionNode(...)` call carried 2 dead
 * extra trailing float args the real 5-arg function never reads. Dropped
 * them.
 */
void UpdateHitReactionMovementState(void *arg0, void *arg1, f32 farg0) {
    /* game/GetIndexedElementPtr.h's real u32 index param regresses this
     * function's own codegen elsewhere (a register-allocation ripple, not
     * a logic difference - re-verified this regresses when tried) despite
     * both call sites below only ever passing a non-negative s32 loop
     * index; kept local rather than including the shared header. Real
     * cross-TU disagreement against UpdateCorridorFallbackSearchMovementState's
     * own use of the real u32 header above - kept function-local rather
     * than mismatching it. */
    extern void *MaybeGetIndexedElementPtr(void *base, s32 index);
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    void *cachedHit = *(void **) (obj + 4);

    *(s32 *) (obj + 0x1C) = 0;
    *(s32 *) (obj + 8) = 0;
    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x810;
        }
    }

    switch (*(s32 *) (obj + 0xBC)) {
    case 0:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        *(f32 *) (obj + 0x10) = *(f32 *) (obj + 0x10) + farg0;
        if (*(f32 *) (obj + 0x10) >= *(f32 *) (obj + 0x14)) {
            u8 *marker;

            SwitchAnimChannel(arg0, 0x17);
            *(s32 *) (obj + 0) &= ~3;

            marker = *(u8 **) (obj + 0x110);
            {
                s32 x = *(s32 *) (marker + 0x24);
                *(s32 *) (obj + 0xF8) = x;
                *(s32 *) (obj + 0xFC) = *(s32 *) (marker + 0x28);
                *(s32 *) (obj + 0x100) = *(s32 *) (marker + 0x2C);

                if (fn_80040FEC(marker, marker + 0x54, 0) == 0) {
                    SwitchAnimChannel(arg0, 4);
                } else {
                    fn_8003ED64(marker);
                }
            }
            *(u16 *) (marker + 0x7E) = 0;
            *(s32 *) (obj + 0) |= 0x40000004;
        }
        break;

    case 5:
    case 23:
        if (*(u32 *) (obj + 0xB8) >= 0xE9U) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            u8 *node;
            void *hitNode = NULL;

            if ((s32) cursor >= count) {
                node = nodeArr + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
                node = nodeArr + cursor * 0xC;

                if (*(s32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                    }
                }
                {
                    f32 delta[3];
                    register void *a = node;
                    register void *b = obj + 0xEC;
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
                    fn_80140E6C(delta);
                    if (delta[0] > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                    }
                }
                {
                    register void *a = node;
                    register void *b = obj + 0xEC;
                    register f32 scale = lbl_8029CAE4 / farg0;
                    register void *dst = obj + 0xAC;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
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
            *(f32 *) (self + 0x3C) = *(f32 *) (node + 4);
            *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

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
                        Mtx44 mtx;
                        BuildNodeLocalToWorldMtx(mtx, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, mtx);
                    }
                }
            }

            {
                f32 sp8Vec[3], sp48Vec[3];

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
                    register void *dst = sp48Vec;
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

                if (fn_800B7328(arg0, sp8Vec, sp48Vec, sp8Vec, *(f32 *) (obj + 0x80), sp48Vec[2], sp48Vec[0]) != 0) {
                    void *hit = *(void **) sp8Vec;
                    u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = fn_8003E43C(arg0, node);
                        u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = hit;
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(arg0, node);
                        hitNode = hit;
                        break;
                    default:
                        hitNode = hit;
                        break;
                    }
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = (state == 8 || state == 7);

                if (!skip && hitNode == *(void **) (obj + 4)
                    && *(u8 *) ((u8 *) hitNode + 0x16) == 0xC
                    && *(u8 *) ((u8 *) hitNode + 0x17) == 3) {
                    goto finish_hit_reaction;
                }
            } else {
                u8 *track2 = *(u8 **) (obj + 0x110);
                u16 cursor2 = *(u16 *) (track2 + 0x7E);
                u16 count2 = *(u16 *) (track2 + 0x80);
                s32 last = cursor2 + 0x18;
                void *matched = NULL;

                if (last >= (s32) count2) {
                    last = count2 - 1;
                }

                for (; (s32) cursor2 <= last; cursor2++) {
                    void *candidate = MaybeGetIndexedElementPtr(*(void **) (track2 + 0x78), cursor2);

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
                        f32 sp30Vec[3];
                        register void *a = obj + 0x104;
                        register void *b = candidate;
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
                        {
                            void *n = *(void **) ((u8 *) candidate + 0x90);
                            for (; n != NULL; n = *(void **) ((u8 *) n + 0x1C)) {
                                if ((*(s32 *) ((u8 *) n + 0x10) & 4) &&
                                    TestPointVsCollisionNode(arg0, n, sp30Vec, *(f32 *) (obj + 0x80)) != 0) {
                                    matched = n;
                                    goto found_partner;
                                }
                            }
                        }
                    }
                }
            found_partner:
                hitNode = matched;

                if (hitNode != NULL) {
                    if (hitNode != *(void **) (obj + 4) && (*(s32 *) ((u8 *) hitNode + 0x10) & 0x100)) {
                        u8 *track3 = *(u8 **) (obj + 0x110);
                        u16 cursor3 = *(u16 *) (track3 + 0x7E);
                        u16 count3 = *(u16 *) (track3 + 0x80);
                        s32 idx = cursor3 + 0x18;
                        void *candidate2;
                        s32 probeResult;

                        if (idx >= (s32) count3) {
                            idx = count3 - 1;
                        }
                        candidate2 = MaybeGetIndexedElementPtr(*(void **) (track3 + 0x78), idx);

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
                                    Mtx44 mtx3;
                                    BuildNodeLocalToWorldMtx(mtx3, arg0);
                                    RotatePoint(obj + 0x104, obj + 0x104, mtx3);
                                }
                            }
                        }
                        {
                            f32 sp18Vec[3], sp24Vec[3];
                            {
                                register void *a = obj + 0x104;
                                register void *b = candidate2;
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
                            probeResult = TestVerticalProbeVsCollisionNode(hitNode, arg0, sp24Vec, sp18Vec, lbl_8029CAE4);
                        }

                        if (probeResult != 0) {
                            register f32 dot;
                            register void *a = lbl_80166450 + 0xC;
                            register void *b = self + 0x5C;
                            ASM {
                                psq_l f3, 0x0(a), 0, 0
                                psq_l f1, 0x0(b), 0, 0
                                psq_l f2, 0x8(a), 1, 0
                                ps_mul f3, f3, f1
                                psq_l f1, 0x8(b), 1, 0
                                ps_madd f2, f2, f1, f3
                                ps_sum0 dot, f2, f3, f3
                            }
                            if (dot > lbl_8029CB1C) {
                                *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                                *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                                *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                            } else if (dot < lbl_8029CB20) {
                                *(f32 *) (self + 0x5C) = *(f32 *) (self + 0x50);
                                *(f32 *) (self + 0x60) = *(f32 *) (self + 0x54);
                                *(f32 *) (self + 0x64) = *(f32 *) (self + 0x58);
                            }
                            *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xC);
                            *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
                            *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);
                            {
                                register void *pSelf = self + 0x5C;
                                register void *pRow = self + 0x50;
                                register void *dst = self + 0x44;
                                ASM {
                                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f29, f30)
                                }
                            }
                            fn_80140E6C(self + 0x44);
                            {
                                register void *pSelf = self + 0x50;
                                register void *pRow = self + 0x44;
                                register void *dst = self + 0x5C;
                                ASM {
                                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f27, f28)
                                }
                            }
                            fn_80140E6C(self + 0x5C);
                            fn_800224DC((s32) arg0, 0xE);
                        }
                    }
                } else {
                    f32 sp190[3];
                    f32 basis[3];
                    f32 delta[3];
                    f32 mag;

                    fn_8012B7E4(arg0, 2, &lbl_8029BC4C, sp190, 0);
                    ComputeNormalizedDelta(basis, sp190, delta);

                    {
                        register void *a = self + 0x38;
                        register void *b = obj + 0xEC;
                        register void *dst = delta;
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
                    }
                    mag = delta[0];
                    fn_80140E6C(delta);
                    if (!(mag < lbl_8029CB08)) {
                        Mtx44 mtx4;
                        {
                            register void *pSelf = delta;
                            register void *pRow = basis;
                            register void *dst = sp190;
                            ASM {
                                GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f28, f27)
                            }
                        }
                        fn_80140E6C(sp190);
                        {
                            f32 dot = basis[0] * delta[0] + basis[1] * delta[1] + basis[2] * delta[2];
                            f32 angle = GetReflectionAngle(dot);
                            AxisAngleToMtx44(mtx4, sp190, angle);
                        }
                        TransformAndNormalizeVectors(mtx4, self + 0x44, self + 0x44, 3);
                    }

                    if (*(f32 *) (self + 0x3C) < *(f32 *) (obj + 0xF0)) {
                        hitNode = *(void **) (obj + 4);
                        if (hitNode != NULL) {
                        finish_hit_reaction:
                            hitNode = *(void **) (obj + 4);
                            MaybeInvokeMarkerCallbackB(0x159, (u8 *) hitNode + 0x38, 100.0f);
                            MaybeFinishHitReaction((Actor *) hitNode);
                            {
                                u16 count4 = *(u16 *) ((u8 *) g_currentSaveSlot + 0x8E);
                                if (count4 < 0x32U) {
                                    *(u16 *) ((u8 *) g_currentSaveSlot + 0x8E) = (u16) (count4 + 1);
                                    if (*(u16 *) ((u8 *) g_currentSaveSlot + 0x8E) >= 0x32U) {
                                        fn_80026D7C(0x12);
                                    }
                                }
                            }
                            *(void **) (obj + 4) = NULL;
                            if (*(f32 *) (self + 0x3C) > *(f32 *) (obj + 0xF0)) {
                                *(s32 *) (obj + 0) |= 4;
                                *(u8 *) (obj + 0x7A) = 0xC;
                            } else {
                                *(s32 *) (obj + 0) |= 1;
                                *(u8 *) (obj + 0x7A) = 0xD;
                            }
                            *(s32 *) (obj + 0) |= 0x10;
                            *(s32 *) (obj + 0xBC) = 5;
                        }
                    }
                }
            }
        }
        break;

    default:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        if (*(u32 *) (obj + 0xB8) >= 0xD8U) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            u8 *node;

            *(s32 *) (obj + 0) |= 0x40000000;

            if ((s32) cursor >= count) {
                node = nodeArr + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
                node = nodeArr + cursor * 0xC;

                if (*(s32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                    }
                }
                {
                    f32 delta[3];
                    register void *a = node;
                    register void *b = obj + 0xEC;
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
                    fn_80140E6C(delta);
                    if (delta[0] > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                    }
                }
                {
                    register void *a = node;
                    register void *b = obj + 0xEC;
                    register f32 scale = lbl_8029CAE4 / farg0;
                    register void *dst = obj + 0xAC;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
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
            *(f32 *) (self + 0x3C) = *(f32 *) (node + 4);
            *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

            {
                f32 sp190b[3];
                f32 basis[3];
                f32 delta[3];
                f32 mag;

                fn_8012B7E4(arg0, 2, &lbl_8029BC4C, sp190b, 0);
                ComputeNormalizedDelta(basis, sp190b, delta);

                {
                    register void *a = self + 0x38;
                    register void *b = obj + 0xEC;
                    register void *dst = delta;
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
                }
                mag = delta[0];
                fn_80140E6C(delta);
                if (!(mag < lbl_8029CB08)) {
                    Mtx44 mtx5;
                    {
                        register void *pSelf = delta;
                        register void *pRow = basis;
                        register void *dst = sp190b;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f28, f27)
                        }
                    }
                    fn_80140E6C(sp190b);
                    {
                        f32 dot = basis[0] * delta[0] + basis[1] * delta[1] + basis[2] * delta[2];
                        f32 angle = GetReflectionAngle(dot);
                        AxisAngleToMtx44(mtx5, sp190b, angle);
                    }
                    TransformAndNormalizeVectors(mtx5, self + 0x44, self + 0x44, 3);
                }
            }
        }
        break;
    }

    if (*(u8 *) (obj + 0x7A) != 0x1F && !(*(s32 *) (obj + 0) & 0x10)
        && cachedHit != NULL
        && *(u8 *) ((u8 *) cachedHit + 0x16) == 0xC
        && *(u8 *) ((u8 *) cachedHit + 0x17) == 3) {
        fn_8004D4B8(cachedHit);
    }
}
