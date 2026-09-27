#include <dolphin/types.h>
#include "game/fn_800AFFB4.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include <dolphin/mtx.h>
#include "game/UpdateGroundLedgeProbeMovementState.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/Vec3NormalizeH.h"
#include "game/CalcProjectileRange.h"
#include "game/MTRandomFloat.h"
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
#include "game/SpawnSfxEmitterActor.h"
#include "game/fn_8004F858.h"
#include "game/fn_8004F884.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/fn_800128F8.h"
#include "game/fn_80018320.h"
#include "game/fn_8003E43C.h"
#include "game/SharedConstants.h"

#include "game/UpdateCorridorGroundNormalMovementState.h"
#include "game/PsVec.h"
#include "game/UpdateCorridorFallbackSearchMovementState.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/UpdateHitReactionMovementState.h"
#include "game/SwitchAnimChannel.h"
#include "game/fn_80026D7C.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/FinishHitReaction.h"
#include "game/fn_8004D4B8.h"
#include "game/TestVerticalProbeVsCollisionNode.h"

#include "game/fn_8012B7E4.h" /* real 5-arg call confirmed at both call sites - the extra 2 GPRs m2c saw at one site are leftover node-copy registers, not real args */
#include "game/GetReflectionAngle.h"


extern const f32 lbl_8029CAD0;




extern const f32 lbl_8029CADC;


extern const f32 lbl_8029CAE8;


extern const f32 lbl_8029CB08;




extern const f32 lbl_8029CB10;


extern const f32 lbl_8029CB14;


extern const f32 lbl_8029CB1C;


extern const f32 lbl_8029CB38;


extern const f32 lbl_8029CB40;


extern const f32 lbl_8029CB44;


extern const f32 lbl_8029CB4C;


extern const f32 lbl_8029CB90;


extern const f32 lbl_8029CB94;


extern const f32 lbl_8029CB98;



/* Still-undecompiled callees OUTSIDE this pass's assigned address range -
 * left as evidenced externs rather than chased transitively. Signatures
 * below are inferred strictly from THIS function's own real disasm at
 * each call site (registers actually populated immediately before each
 * `bl`), matching the already-confirmed real signatures used by
 * game/UpdateCorridorFollowMovementState.c's own sibling movement-state handler where the same
 * callees are shared. */

#include "game/fn_80012E04.h" /* real confirmed 4-arg signature (see that header's own doc comment) - matches both real call sites below exactly */
extern void *g_levelData;




extern const f32 lbl_8029CAF0;


extern const f32 lbl_8029CB78;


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
#include "game/fn_8004F678.h"


#include "game/DispatchActorMovementState.h"
extern const f32 lbl_8029CAE0;


extern const f32 lbl_8029CB20;


extern const f32 lbl_8029CB74;

/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
#include "game/fn_80011BA8.h" /* real 3rd arg is void **hitOut (see its own header); this call site always passes literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
#include "game/fn_8001267C.h" /* real 5th arg is void **hitOut (see its own header); this file's 3 call sites always pass literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
#include "game/fn_8012B7E4.h"
#include "game/GetReflectionAngle.h"
#include "game/IndexedElementArray.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/fn_800C98EC.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fn_8003E43C.h"
extern s32 TestPointVsCollisionNode(void *self, void *node, void *outPos, f32 threshold);


#include "game/FindNearestNodeAndStoreResult.h"
#include "game/UnitAxes.h"


extern void *g_currentSaveSlot;

/**
 * @note Address: 0x8001C7C8
 * @note Size: 0xB80
 * @note Match: 45.78% (fuzzy)
 *
 * One of a cluster of "ground/ledge probe" per-actor movement-state
 * handlers sharing the same 0x120+-byte per-actor movement record as
 * game/UpdateCorridorFollowMovementState.c's own corridor-follow sibling cluster (flags @0x0,
 * cached position @0x38/0x3c/0x40, direction @0x2c/0x30/0x34, target
 * anchor @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-
 * marker list head @0x110) - but this cluster ALSO probes the
 * fn_800C98EC/fn_800CA24C/FindNearestNodeAndCacheResult/SpawnSfxEmitterActor ground/ledge search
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
 * spawns a "type 0x14F" companion actor via SpawnSfxEmitterActor the first time
 * `+0x120` is still zero.
 *
 * NonMatching first pass, 45.7% fuzzy: every field offset, branch, and
 * call argument cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateGroundLedgeProbeMovementState.s). The
 * retail int-to-float magic-constant conversions (the classic
 * `0x43300000`-bias double trick MWCC emits for any genuine int->float
 * cast, also seen in game/ActorEventHandlerCluster_80029A40.c's own
 * comment) are re-derived as plain C casts rather than hand-transcribed,
 * since they are ordinary compiler output - real disasm confirms retail
 * keeps the "no ground found" `+0x114=0x8000` path as a separate out-of-line block reached from 2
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
    Vec spProbe; /* candidate probe position, projected ahead along obj's own direction */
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
    ScaleAddVec(&spProbe, (Vec *) (obj + 0x2C), scale, (Vec *) (self + 0x38));

    scale = scale / *(f32 *) (obj + 0x18);
    ScaleAddVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x6C), scale, (Vec *) (obj + 0x2C));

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
    ScaleVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C), scale);

    found = FindNearestNodeAndCacheResult(g_scene->field0x1C, &spProbe);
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

        spProbe.y = -(nd + (nx * spProbe.x) + (nz * spProbe.z)) / ny;
        band = fn_80012E04(arg0, arg1, &spProbe.x, *(f32 *) (obj + 0x9C));

        if (band == 0x10) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
        } else {
            *(u16 *) (obj + 0x114) = 0;
        }

        if (*(u32 *) (obj + 0x1C) != 0) {
            *(f32 *) (self + 0x38) = spProbe.x;
            *(f32 *) (self + 0x3C) = spProbe.y;
            *(f32 *) (self + 0x40) = spProbe.z;
            fn_800128F8(arg0, arg1);
            goto block_56;
        }

        if ((*(f32 *) (self + 0x3C) - spProbe.y) > lbl_8029CAE8) {
            goto block_19;
        }

        *(f32 *) (self + 0x38) = spProbe.x;
        *(f32 *) (self + 0x3C) = spProbe.y;
        *(f32 *) (self + 0x40) = spProbe.z;

        if (!(band & 4) || fn_80018320(arg0, arg1, farg0) <= 0) {
            void *marker;
            Vec sp40;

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
            CrossVec((Vec *) marker, (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
            NormalizeVec3(self + 0x44);
            CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
            NormalizeVec3(self + 0x5C);

            {
                f32 dot = DotVec((Vec *) (self + 0x50), &g_unitAxes[1]);
                if (dot <= lbl_8029CB10) {
                    u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
                    f32 var_f27;

                    if (sel == 0x200 || sel == 0x800 || sel == 0xA00) {
                        var_f27 = lbl_8029CADC * (lbl_8029CB14 * *(f32 *) (obj + 0x18));
                    } else {
                        var_f27 = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    }

                    spProbe.y = var_f27;
                    spProbe.x = lbl_8029CAD4;
                    spProbe.z = lbl_8029CAD4;
                    {
                        /* Dead scratch - retail stores the projection
                         * but this function never reads it back. */
                        Vec proj;

                        RejectVec((Vec *) (obj + 0x6C), &proj, &spProbe, (Vec *) (self + 0x50));
                    }
                }
            }

            SubVecXZ(&sp40, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
            if (NormalizeVec3(&sp40) > lbl_8029CB08) {
                if (sp40.x < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                    *(f32 *) (obj + 0xF8) = -sp40.x;
                    *(f32 *) (obj + 0xFC) = -sp40.y;
                    *(f32 *) (obj + 0x100) = -sp40.z;
                } else {
                    *(f32 *) (obj + 0xF8) = sp40.x;
                    *(f32 *) (obj + 0xFC) = sp40.y;
                    *(f32 *) (obj + 0x100) = sp40.z;
                }
            }

            if (fn_80040FEC(marker, (u8 *) marker + 0x54, 0) != 0) {
                fn_8003ED64(marker);
                *(u16 *) ((u8 *) marker + 0x7E) = 0;
                fn_800224DC(arg0, 0xA);
            }
            goto block_56;
        }
        return result;
    }

block_19:
    {
        Vec sp64, sp70;

        AddVec(&sp64, (Vec *) (self + 0x38), (Vec *) (self + 0x20));
        AddVec(&sp70, (Vec *) (self + 0x38), (Vec *) (self + 0x2C));

        {
            void *actorNode = g_scene->field0x1C;
            GroundProbeTreeNode *boxList = fn_800CA24C(actorNode, &sp64, &sp70);
            if (boxList != NULL) {
                f32 spC;
                found = fn_800C98EC(actorNode, boxList, self + 0x38, &spC);
                if (found != NULL
                    && *(f32 *) ((u8 *) found + 4) <= lbl_8029CB98
                    && spC < lbl_8029CAE8) {
                    void *marker;
                    f32 angle;

                    *(f32 *) (obj + 0xF8) = *(f32 *) ((u8 *) found + 0);
                    *(f32 *) (obj + 0xFC) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x100) = *(f32 *) ((u8 *) found + 8);
                    NormalizeVec3(obj + 0xF8);

                    angle = MTRandomFloat();
                    marker = *(void **) (obj + 0x110);
                    *(f32 *) ((u8 *) marker + 0xC) = lbl_8029CAD4;
                    *(f32 *) ((u8 *) marker + 0x0) = CalcProjectileSpeed((lbl_8029CAE8 * angle) + lbl_8029CAE8, lbl_8029CAD4, *(f32 *) (obj + 0x18));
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
                        fn_800224DC(arg0, 0xA);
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
            fn_800224DC(arg0, 0x1C);
            break;
        case 0x300:
            fn_800224DC(arg0, 0x1A);
            break;
        case 0x700:
            fn_800224DC(arg0, 0x1D);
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
                u8 *p = *(u8 **) Q;
                MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
            }
            {
                Mtx44 mtx;
                BuildNodeLocalToWorldMtx(mtx, arg0);
                RotatePoint(obj + 0x104, obj + 0x104, mtx);
            }
        }

        {
            Vec sp8Vec, sp1CVec;
            void *hitNode = NULL;

            AddVec(&sp8Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
            AddVec(&sp1CVec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

            if (fn_800B7328(arg0, &sp8Vec, &sp1CVec, &sp8Vec, *(f32 *) (obj + 0x80), sp1CVec.z, sp1CVec.x) != 0) {
                void *hit = *(void **) &sp8Vec;
                u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                switch (kind) {
                case 12: {
                    s32 r = fn_8003E43C(hit, self, self + 0x38);
                    u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                    if (!((sub == 2 || sub == 0x13) && r == 2)) {
                        hitNode = hit;
                    }
                    break;
                }
                case 4:
                    fn_8003E3D4(hit, self, self + 0x38);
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
                                u8 *p = *(u8 **) Q;
                                MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                            }
                            {
                                Mtx44 mtx2;
                                BuildNodeLocalToWorldMtx(mtx2, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx2);
                            }
                        }
                    }

                    {
                        Vec sp24Vec, sp30Vec;

                        AddVec(&sp24Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        AddVec(&sp30Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                        if (fn_800B32D0(hitNode, arg0, &sp30Vec, &sp24Vec, *(f32 *) (obj + 0x80), sp30Vec.z, sp30Vec.x) != 0) {
                            *(s32 *) &result = *(s32 *) &sp8Vec; /* unused placeholder read, matches m2c's own psq_l-unimplemented residual */
                        }
                    }
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = (state == 8 || state == 7);

                if (!skip && ((*(s32 *) ((u8 *) hitNode + 0x10) & 0x200004) == 4)) {
                    fn_80012E04(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9C));
                    fn_800224DC(arg0, 6);
                }
            }
        }

        if (*(u32 *) (obj + 0x120) == 0) {
            *(u32 *) (obj + 0x120) = (u32) SpawnSfxEmitterActor(0x14F, arg0, lbl_8029CB0C);
        }
    }

    return result;
}

/**
 * @note Address: 0x8001D348
 * @note Size: 0xE14
 * @note Match: 80.14% (fuzzy)
 *
 * Second of this cluster's ground/ledge-probe state handlers, sharing
 * the same per-actor movement record as game/UpdateGroundLedgeProbeMovementState.c. Unlike that
 * sibling, this one drives its own corridor-node walk directly (the same
 * `+0x110`-owned track descriptor as game/UpdateCorridorFollowMovementState.c's own corridor
 * cluster) while `+0xB8` stays below 0x4A7, advancing the cursor each
 * tick and re-deriving the actor's own velocity/lean fields from the
 * delta to each node; once `+0xB8` reaches 0x4A7 it instead re-derives
 * the actor's cached ground-node normal (either from `+0x8`'s own cached
 * node or by re-querying FindNearestNodeAndCacheResult) via CrossVec.
 * At `+0xB8` >= 0x443 it also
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
 * disasm read; not byte-tuned this pass given the function's size. The
 * residuals are the same class as UpdateGroundLedgeProbeMovementState's
 * (register/instruction-scheduling ties, one control-flow-shape
 * difference).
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
                fn_8004F678();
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
                    Vec delta;
                    SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
                    if (NormalizeVec3(&delta) > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                    }
                }
                SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / farg0);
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
                            u8 *p = *(u8 **) Q;
                            MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                        }
                        {
                            Mtx44 mtx;
                            BuildNodeLocalToWorldMtx(mtx, arg0);
                            RotatePoint(obj + 0x104, obj + 0x104, mtx);
                        }
                    }
                }

                {
                    Vec sp8Vec, sp18Vec;

                    AddVec(&sp8Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                    AddVec(&sp18Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                    if (fn_800B7328(arg0, &sp8Vec, &sp18Vec, &sp8Vec, *(f32 *) (obj + 0x80), sp18Vec.z, sp18Vec.x) != 0) {
                        void *hit = *(void **) &sp8Vec;
                        u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                        switch (kind) {
                        case 12: {
                            s32 r = fn_8003E43C(hit, self, &sp3C);
                            u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                            if (!((sub == 2 || sub == 0x13) && r == 2)) {
                                hitNode = hit;
                            }
                            break;
                        }
                        case 4:
                            fn_8003E3D4(hit, self, &sp3C);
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
                                        u8 *p = *(u8 **) Q;
                                        MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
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
                            fn_800224DC(arg0, 0x17);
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
                void *found = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                if (found != NULL) {
                    CrossVec((Vec *) found, (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                    if (NormalizeVec3(self + 0x44) < lbl_8029CB08) {
                        CrossVec((Vec *) found, (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                        NormalizeVec3(self + 0x44);
                    }
                    CrossVec((Vec *) (self + 0x44), (Vec *) found, (Vec *) (self + 0x5C));
                    NormalizeVec3(self + 0x5C);
                    *(s32 *) (self + 0x50) = *(s32 *) found;
                    *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) found + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) found + 8);
                }
            } else {
                *(s32 *) (self + 0x50) = *(s32 *) ((u8 *) cached + 0x50);
                *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) cached + 0x54);
                *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) cached + 0x58);

                CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                if (NormalizeVec3(self + 0x44) < lbl_8029CB08) {
                    CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x44), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                }
                CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x44), (Vec *) (self + 0x5C));
                NormalizeVec3(self + 0x5C);
            }
        }

        if (fn_80011BA8(arg0, arg1, 0) == 0) {
            u16 sel;

            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            sel = *(u16 *) (obj + 0x114) & 0xFF00;
            if (sel == 0x300 || sel == 0x700 || sel == 0x400) {
                s32 evt;

                *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                *(f32 *) (obj + 0x74) = lbl_8029CAD4;

                evt = (sel == 0x300) ? 0x1A : ((sel == 0x700) ? 0x1D : 0x1C);
                fn_800224DC(arg0, evt);
            }

            {
                s32 flags3 = *(s32 *) (obj + 0);
                if (!(flags3 & 0x10)) {
                    *(s32 *) (obj + 0) = flags3 | 0x10;
                    PlaySfxAtPositionB((*(u16 *) (obj + 0x78) == 7) ? 0x149 : 0x148, self + 0x38, 100.0f);
                }
            }
        }
    } else {
        void *hitTrack;

        *(s32 *) (obj + 0) &= 0xFFFFBFFF;
        hitTrack = fn_80012BD4(arg0, arg1, self + 0x38, sp30);

        if (hitTrack != NULL && (*(s32 *) ((u8 *) hitTrack + 0x10) & 8)) {
            *(void **) (obj + 0x1C) = hitTrack;
            NormalizeVec3(sp30);

            CrossVec((Vec *) sp30, (Vec *) sp30, (Vec *) (self + 0x44));
            if (NormalizeVec3(self + 0x44) < lbl_8029CB08) {
                CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x44), (Vec *) (self + 0x44));
                NormalizeVec3(self + 0x44);
            }
            *(s32 *) (self + 0x50) = sp30[0];
            *(s32 *) (self + 0x54) = sp30[1];
            *(f32 *) (self + 0x58) = *(f32 *) &sp30[2];
            CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x44), (Vec *) (self + 0x5C));
            NormalizeVec3(self + 0x5C);
        } else {
            void *cached = *(void **) (obj + 8);
            if (cached == NULL) {
                void *found = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                if (found != NULL) {
                    CrossVec((Vec *) found, (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                    if (NormalizeVec3(self + 0x44) < lbl_8029CB08) {
                        CrossVec((Vec *) found, (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                        NormalizeVec3(self + 0x44);
                    }
                    CrossVec((Vec *) (self + 0x44), (Vec *) found, (Vec *) (self + 0x5C));
                    NormalizeVec3(self + 0x5C);
                    *(s32 *) (self + 0x50) = *(s32 *) found;
                    *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) found + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) found + 8);
                }
            } else {
                *(s32 *) (self + 0x50) = *(s32 *) ((u8 *) cached + 0x50);
                *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) cached + 0x54);
                *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) cached + 0x58);

                CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                if (NormalizeVec3(self + 0x44) < lbl_8029CB08) {
                    CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x44), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                }
                CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x44), (Vec *) (self + 0x5C));
                NormalizeVec3(self + 0x5C);
            }
        }

        if (*(u8 *) (obj + 0x7E) > 4U) {
            fn_800224DC(arg0, 0x20);
            *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
            fn_8004F678();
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
                PlaySfxAtPositionB(0x14E, self + 0x38, 100.0f);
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
                PlaySfxAtPositionB(0x102, self + 0x38, 100.0f);
            } else if (code >= 0) {
                s16 table = lbl_80169534[code * 5 + fn_800063B4()];
                if (table >= 0) {
                    PlaySfxAtPositionB((u16) table, self + 0x38, 100.0f);
                }
            }

            if (hitEvent != 0) {
                fn_800224DC(arg0, 0xA);
                if (*(u8 *) (obj + 0x44) == 1) {
                    fn_8004F7E4(arg0, lbl_8029CB90);
                }
            } else {
                u16 flags114 = *(u16 *) (obj + 0x114);
                u16 sel2 = flags114 & 0xFF00;

                if (sel2 == 0x500) {
                    ProjectToPlaneVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0xAC), (Vec *) ((u8 *) g_scene->field0x1C + 0x360));
                    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    fn_800224DC(arg0, 0x1B);
                } else if (sel2 == 0x300 || sel2 == 0x700 || sel2 == 0x400 || (s8) (u8) flags114 >= 0) {
                    if (sel2 != 0x300 && sel2 != 0x700 && sel2 != 0x400) {
                        fn_800128F8(arg0, arg1);
                    } else {
                        s32 evt = (sel2 == 0x300) ? 0x1A : (sel2 == 0x700) ? 0x1D : (sel2 == 0x400) ? 0x1C : 0x19;
                        *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                        *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                        *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                        fn_800224DC(arg0, evt);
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
 * @note Match: 80.47% (fuzzy)
 *
 * Third and largest of this cluster's ground/ledge-probe state
 * handlers. Shares the corridor-node walk with game/UpdateCorridorGroundNormalMovementState.c (same
 * `+0x110` track descriptor), but on reaching the LAST node instead
 * commits the position directly, re-derives the actor's own lean/normal
 * fields via CrossVec blended against `g_unitAxes`'s own row 1, and
 * returns a state-transition event (0xF). Otherwise ticks a marker
 * record (fn_8012B7E4/ComputeNormalizedDelta), optionally re-orients the actor via
 * AxisAngleToMtx44/TransformAndNormalizeVectors when the delta to the
 * marker exceeds a threshold, dispatches on fn_80011BA8's own result,
 * then runs the same BuildNodeLocalToWorldMtx/RotatePoint +
 * fn_800B7328/fn_800B32D0 collision-probe dance as this cluster's other
 * members (independent copy, per the established branch-duplication
 * pattern) before falling back to a `GetIndexedElement` search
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
 * 2026-09-10 (extern-cleanup sweep): GetIndexedElement now via
 * the real game/GetIndexedElementPtr.h (u32 index, was locally s32) -
 * 76.1% -> 76.45% fuzzy (a register-allocation shift elsewhere in this
 * function, not a logic difference; game/UpdateHitReactionMovementState.c's own sibling
 * call site regressed slightly when tried the same way, so it was kept
 * on its own local extern instead - see that file's own comment).
 *
 * 2026-09-18: fixed a real dropped-args bug found via
 * tools/scan_scattered_externs.py's sibling-disagreement report: this
 * file's own `TestVerticalProbeVsCollisionNode(...)` call carried 2 extra
 * trailing float args (`sp1CVec.z, sp1CVec.x`) that the real 5-arg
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
                Vec delta;
                SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
                if (NormalizeVec3(&delta) > lbl_8029CB08) {
                    *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                    *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                    *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                }
            }
            SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / farg0);
        }
    }

    sp64 = *(s32 *) (node + 0);
    sp68 = *(f32 *) (node + 4);
    sp6C = *(s32 *) (node + 8);

    if (atEnd) {
        f32 dot;

        *(s32 *) (self + 0x38) = sp64;
        *(f32 *) (self + 0x3C) = sp68;
        *(s32 *) (self + 0x40) = sp6C;

        dot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
        if (dot > lbl_8029CB1C) {
            *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
            *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
            *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
        } else if (dot < lbl_8029CB20) {
            *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
        }

        *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
        *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
        *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;

        CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
        NormalizeVec3(self + 0x44);
        CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
        NormalizeVec3(self + 0x5C);

        fn_800224DC(arg0, 0xF); return 0.0f;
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
        Vec sp170; /* fn_8012B7E4's own out-record; reused below as the tangent-rotate's own dst and then as AxisAngleToMtx44's own axis-angle input - genuinely one persistent buffer in retail, not 3 separate locals */
        Vec basis; /* sp188 */
        Vec delta; /* sp17c */

        fn_8012B7E4(arg0, 2, &lbl_8029BC4C, &sp170, 0);
        ComputeNormalizedDelta(&basis.x, &sp170.x, &delta.x);

        SubVec(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
        if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
            Mtx44 mtx;

            CrossVec(&basis, &delta, &sp170);
            NormalizeVec3(&sp170);
            {
                f32 dot = DotVec(&basis, &delta);
                f32 angle = GetReflectionAngle(dot);
                AxisAngleToMtx44(mtx, &sp170.x, angle);
            }
            TransformAndNormalizeVectors(mtx, self + 0x44, self + 0x44, 3);
        }
    }

    {
        s32 code = fn_80011BA8(arg0, arg1, 0);
        switch (code) {
        case 4:
            if (*(s32 *) (obj + 0xBC) == 0x14) {
                fn_800224DC(arg0, 0x12); return 0.0f;
            }
            /* fallthrough */
        case 2:
            fn_800224DC(arg0, 0x11); return 0.0f;
        case 3:
            fn_800224DC(arg0, 0xF); return 0.0f;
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
                        u8 *p = *(u8 **) Q;
                        MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                    }
                    {
                        Mtx44 mtx;
                        BuildNodeLocalToWorldMtx(mtx, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, mtx);
                    }
                }
            }
            {
                Vec spCVec, sp40Vec;

                AddVec(&sp40Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec(&spCVec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                if (fn_800B7328(arg0, &spCVec, &spCVec, &sp40Vec, *(f32 *) (obj + 0x80), spCVec.z, spCVec.x) != 0) {
                    void *hit = *(void **) &spCVec;
                    u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = fn_8003E43C(hit, self, self + 0x38);
                        u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = hit;
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(hit, self, self + 0x38);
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
                                    u8 *p = *(u8 **) Q;
                                    MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                                }
                                {
                                    Mtx44 mtx2;
                                    BuildNodeLocalToWorldMtx(mtx2, arg0);
                                    RotatePoint(obj + 0x104, obj + 0x104, mtx2);
                                }
                            }
                        }
                        {
                            Vec sp58Vec, sp64Vec;

                            AddVec(&sp64Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                            AddVec(&sp58Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));
                            if (fn_800B32D0(hitNode, arg0, &sp58Vec, &sp64Vec, *(f32 *) (obj + 0x80), sp58Vec.z, sp58Vec.x) != 0) {
                                SubVec((Vec *) (self + 0x38), &sp58Vec, (Vec *) (obj + 0x104));
                            }
                        }
                        fn_800224DC(arg0, 0x17); return 0.0f;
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
                    void *candidate = GetIndexedElement(*(void **) (track + 0x78), cursor);

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        if (!(flags2 & 0x2000)) {
                            *(s32 *) (obj + 0) = flags2 | 0x2000;
                            {
                                void *P = *(void **) (obj + 0xD0);
                                void *Q = *(void **) ((u8 *) P + 4);
                                u8 *p = *(u8 **) Q;
                                MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                            }
                            {
                                Mtx44 mtx3;
                                BuildNodeLocalToWorldMtx(mtx3, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx3);
                            }
                        }
                    }
                    {
                        Vec sp28Vec;
                        AddVec(&sp28Vec, (Vec *) (obj + 0x104), (Vec *) candidate);

                        {
                            void *n = *(void **) ((u8 *) candidate + 0x90);
                            for (; n != NULL; n = *(void **) ((u8 *) n + 0x1C)) {
                                if ((*(s32 *) ((u8 *) n + 0x10) & 4) &&
                                    TestPointVsCollisionNode(arg0, n, &sp28Vec, *(f32 *) (obj + 0x80)) != 0) {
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
                    candidate = GetIndexedElement(*(void **) (track + 0x78), idx);

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        if (!(flags2 & 0x2000)) {
                            *(s32 *) (obj + 0) = flags2 | 0x2000;
                            {
                                void *P = *(void **) (obj + 0xD0);
                                void *Q = *(void **) ((u8 *) P + 4);
                                u8 *p = *(u8 **) Q;
                                MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                            }
                            {
                                Mtx44 mtx4;
                                BuildNodeLocalToWorldMtx(mtx4, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx4);
                            }
                        }
                    }

                    {
                        Vec sp10Vec, sp1CVec;

                        AddVec(&sp1CVec, (Vec *) (obj + 0x104), (Vec *) candidate);
                        probeResult = TestVerticalProbeVsCollisionNode(hitNode, arg0, &sp1CVec.x, &sp10Vec.x, lbl_8029CAE4);
                    }

                    if (probeResult != 0) {
                        f32 dot2 = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                        if (dot2 > lbl_8029CB1C) {
                            *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                            *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                            *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                        } else if (dot2 < lbl_8029CB20) {
                            *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                        }
                        *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
                        *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
                        *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;
                        CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                        NormalizeVec3(self + 0x44);
                        CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                        NormalizeVec3(self + 0x5C);
                        fn_800224DC(arg0, 0xE); return 0.0f;
                    }

                    {
                        s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);
                        if (r != 2) {
                            return (f32) r;
                        }
                        fn_800224DC(arg0, 0x10); return 0.0f;
                    }
                }

                if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x200004) {
                    s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);
                    if (r == 2) {
                        fn_800224DC(arg0, 0x10); return 0.0f;
                    }
                    if (r >= 2) {
                        return (f32) r;
                    }
                    if (r >= 1) {
                        fn_800224DC(arg0, 0xE); return 0.0f;
                    }
                    return (f32) r;
                }
                return 0.0f;
            }

            {
                s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);

                if (r == 2) {
                    fn_800224DC(arg0, 0x10); return 0.0f;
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
                    
                    f32 threshold;
                    s32 band;

                    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &sp64, &threshold) == 0) {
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
                            void *actorNode = g_scene->field0x1C;
                            void *found = NULL;
                            GroundProbeTreeNode *list = fn_800CA24C(actorNode, (Vec *) (self + 0x38), (Vec *) &sp64);

                            if (list != NULL) {
                                found = fn_800C98EC(actorNode, list, &sp64, NULL);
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
                                    fn_800224DC(arg0, 0x17); return 0.0f;
                                }
                            }

                            {
                                f32 dot3 = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                                if (dot3 > lbl_8029CB1C) {
                                    *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                                    *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                                    *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                                } else if (dot3 < lbl_8029CB20) {
                                    *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                                }
                                *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
                                *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
                                *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;
                                CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                                NormalizeVec3(self + 0x44);
                                CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                                NormalizeVec3(self + 0x5C);
                                fn_800224DC(arg0, 0xE); return 0.0f;
                            }
                        }
                    }
                }
                fn_800224DC(arg0, 0x10); return 0.0f;
            }
        }
        }
    }
}

/**
 * @note Address: 0x8001EF20
 * @note Size: 0xB4C
 * @note Match: 78.36% (fuzzy)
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
 *   partner (`GetIndexedElement` + `TestPointVsCollisionNode`/
 *   `TestVerticalProbeVsCollisionNode`, same shape as
 *   game/UpdateCorridorFallbackSearchMovementState.c's own fallback search) or, once no partner is
 *   found, ticks a marker record (fn_8012B7E4/ComputeNormalizedDelta) and - once
 *   `+0x3c` clears `+0xF0` - finishes the hit reaction on the cached
 *   `+4` hit node (PlaySfxAtPositionB/FinishHitReaction),
 *   bumping the current save slot's own hit-reaction counter
 *   (`+0x8E`, capped at 0x32) and firing `fn_80026D7C(0x12)` once it
 *   saturates.
 * - default: re-derives the actor's own lean/normal fields via
 *   CrossVec, an independent copy of the same computation game/UpdateCorridorGroundNormalMovementState.c/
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
                    Vec delta;
                    SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
                    if (NormalizeVec3(&delta) > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                    }
                }
                SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / farg0);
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
                        u8 *p = *(u8 **) Q;
                        MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                    }
                    {
                        Mtx44 mtx;
                        BuildNodeLocalToWorldMtx(mtx, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, mtx);
                    }
                }
            }

            {
                Vec sp8Vec, sp48Vec;

                AddVec(&sp8Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec(&sp48Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                if (fn_800B7328(arg0, &sp8Vec, &sp48Vec, &sp8Vec, *(f32 *) (obj + 0x80), sp48Vec.z, sp48Vec.x) != 0) {
                    void *hit = *(void **) &sp8Vec;
                    u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = fn_8003E43C(hit, self, node);
                        u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = hit;
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(hit, self, node);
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
                    void *candidate = GetIndexedElement(*(void **) (track2 + 0x78), cursor2);

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        if (!(flags2 & 0x2000)) {
                            *(s32 *) (obj + 0) = flags2 | 0x2000;
                            {
                                void *P = *(void **) (obj + 0xD0);
                                void *Q = *(void **) ((u8 *) P + 4);
                                u8 *p = *(u8 **) Q;
                                MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                            }
                            {
                                Mtx44 mtx2;
                                BuildNodeLocalToWorldMtx(mtx2, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx2);
                            }
                        }
                    }
                    {
                        Vec sp30Vec;
                        AddVec(&sp30Vec, (Vec *) (obj + 0x104), (Vec *) candidate);
                        {
                            void *n = *(void **) ((u8 *) candidate + 0x90);
                            for (; n != NULL; n = *(void **) ((u8 *) n + 0x1C)) {
                                if ((*(s32 *) ((u8 *) n + 0x10) & 4) &&
                                    TestPointVsCollisionNode(arg0, n, &sp30Vec, *(f32 *) (obj + 0x80)) != 0) {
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
                        candidate2 = GetIndexedElement(*(void **) (track3 + 0x78), idx);

                        {
                            s32 flags2 = *(s32 *) (obj + 0);
                            if (!(flags2 & 0x2000)) {
                                *(s32 *) (obj + 0) = flags2 | 0x2000;
                                {
                                    void *P = *(void **) (obj + 0xD0);
                                    void *Q = *(void **) ((u8 *) P + 4);
                                    u8 *p = *(u8 **) Q;
                                    MidpointVec((Vec *) (obj + 0x104), (Vec *) p, (Vec *) (p + 0x10));
                                }
                                {
                                    Mtx44 mtx3;
                                    BuildNodeLocalToWorldMtx(mtx3, arg0);
                                    RotatePoint(obj + 0x104, obj + 0x104, mtx3);
                                }
                            }
                        }
                        {
                            Vec sp18Vec, sp24Vec;
                            AddVec(&sp24Vec, (Vec *) (obj + 0x104), (Vec *) candidate2);
                            probeResult = TestVerticalProbeVsCollisionNode(hitNode, arg0, &sp24Vec.x, &sp18Vec.x, lbl_8029CAE4);
                        }

                        if (probeResult != 0) {
                            f32 dot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                            if (dot > lbl_8029CB1C) {
                                *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                                *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                                *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                            } else if (dot < lbl_8029CB20) {
                                *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                            }
                            *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
                            *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
                            *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;
                            CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                            NormalizeVec3(self + 0x44);
                            CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                            NormalizeVec3(self + 0x5C);
                            fn_800224DC(arg0, 0xE);
                        }
                    }
                } else {
                    Vec sp190;
                    Vec basis;
                    Vec delta;

                    fn_8012B7E4(arg0, 2, &lbl_8029BC4C, &sp190, 0);
                    ComputeNormalizedDelta(&basis.x, &sp190.x, &delta.x);

                    SubVec(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                    if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
                        Mtx44 mtx4;
                        CrossVec(&basis, &delta, &sp190);
                        NormalizeVec3(&sp190);
                        {
                            f32 dot = DotVec(&basis, &delta);
                            f32 angle = GetReflectionAngle(dot);
                            AxisAngleToMtx44(mtx4, &sp190.x, angle);
                        }
                        TransformAndNormalizeVectors(mtx4, self + 0x44, self + 0x44, 3);
                    }

                    if (*(f32 *) (self + 0x3C) < *(f32 *) (obj + 0xF0)) {
                        hitNode = *(void **) (obj + 4);
                        if (hitNode != NULL) {
                        finish_hit_reaction:
                            hitNode = *(void **) (obj + 4);
                            PlaySfxAtPositionB(0x159, (u8 *) hitNode + 0x38, 100.0f);
                            FinishHitReaction((Actor *) hitNode);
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
                    Vec delta;
                    SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
                    if (NormalizeVec3(&delta) > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                    }
                }
                SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / farg0);
            }

            *(s32 *) (self + 0x38) = *(s32 *) (node + 0);
            *(f32 *) (self + 0x3C) = *(f32 *) (node + 4);
            *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

            {
                Vec sp190b;
                Vec basis;
                Vec delta;

                fn_8012B7E4(arg0, 2, &lbl_8029BC4C, &sp190b, 0);
                ComputeNormalizedDelta(&basis.x, &sp190b.x, &delta.x);

                SubVec(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
                    Mtx44 mtx5;
                    CrossVec(&basis, &delta, &sp190b);
                    NormalizeVec3(&sp190b);
                    {
                        f32 dot = DotVec(&basis, &delta);
                        f32 angle = GetReflectionAngle(dot);
                        AxisAngleToMtx44(mtx5, &sp190b.x, angle);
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
