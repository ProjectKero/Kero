#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include <dolphin/mtx.h>
#include <dolphin/gx.h>
#include "game/DrawChampionAimRibbon.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/Vec3NormalizeH.h"
#include "game/FloatSplitUtil.h"
#include "game/AlignedVec4.h"
#include "game/UnitAxes.h"
#include <stdlib.h>
#include "game/CollectAabbNodesAlongClippedSegment.h"
#include "game/Actor.h"
#include "game/SweepContact.h"
#include "game/Scene.h"
#include "game/SweepQuery.h"
#include "game/CollectSweepHits.h"
#include "game/CollectNodeSweepContacts.h"
#include "game/CollectSweepPathNodes.h"
#include "game/AlignedMtx44.h"
#include "game/BuildAabbCorners.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/DolphinRuntimeState.h"
#include "game/MtxRowConcat.h"
#include "game/NarrowSortedRange.h"
#include "game/SegmentHitsPolygon.h"
#include "game/ShapeRecord.h"
#include "game/TransformPoint.h"
#include "game/fabsf.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/NodeTouchesSweepPath.h"
#include "game/CollectSweepQueryNodes.h"
#include "game/TestAabbAgainstFrustum.h"
#include "game/TestPointWithinScaledRadiusOfAabb.h"
#include "game/TestSphereVsOrientedBoxNode.h"
#include "game/TransformPoints.h"
#include "game/BuildRotationMatrices.h"
#include "game/GameState.h"
#include "game/IndexedElementArray.h"
#include "game/LerpVec3.h"
#include "game/NormalizeVec3Into.h"
#include "game/OctreeCollision.h"
#include "game/RotatePoint.h"
#include "game/FindLowestNodeBottom.h"
#include "game/SegmentHitsPlane.h"
#include "game/SimulateProjectileLanding.h"
#include "game/FindProjectileGroundHits.h"
#include "game/SinCosPoly.h"
#include "game/CalcProjectileRange.h"
#include "game/FastSqrt.h"






/* This TU's own literal-pool copies of shared constant VALUES (each already
 * has an identically-VALUED sibling declared elsewhere under a different
 * name/address - e.g. kFloatOne in game/Mtx44Identity.c - but retail keeps a
 * SEPARATE per-translation-unit .sdata2 slot per real MWCC literal-pooling
 * behavior, confirmed by reading the raw bytes at each of these addresses
 * directly out of the retail DOL). */

/* Real 3x3 identity matrix (confirmed via raw retail .data bytes: rows
 * (1,0,0)/(0,1,0)/(0,0,1), 1 trailing 0.0f pad float to round out the real
 * 0x28-byte object) - this function only ever reads row[1] (the Y axis) out
 * of it, for the cross(YAxis, delta) perpendicular calc below. */

/* Not yet decompiled elsewhere (real address 0x80141740, size 0x150) - real
 * 2-pointer-argument shape confirmed via direct disasm at its own entry
 * (dereferences params4[0]/[1]/[2]/[3], all 4 slots, not just 1): looks like
 * a gradient/HSV-style color sampler (params4 = {t, 1.0f, 1.0f, 0.0f} at
 * every call site here, only the first slot varies per vertex). */

/**
 * @note Address: 0x8003E8FC
 * @note Size: 0x468
 * @note Match: 92.01% (fuzzy)
 *
 * User-confirmed real visual identity (2026-09-06): this draws the rainbow
 * shot-AIMING preview ribbon - visible only while actively aiming a shot,
 * and no longer rendered once the frog/ball is launched. This matches the
 * call-site gate at `*(ctx+4) & 0x40000000` (LevelStateUpdate.c:438 and
 * its StrokePlay/AttractMode siblings), which builds up the underlying
 * `trail` IndexedElementArray (ctx+0x480) frame-by-frame while set and
 * resets it to empty the instant it clears - i.e. that bit is very likely
 * "IsAiming", not "shot in flight" as an earlier draft of this comment
 * assumed. Where that bit actually gets set/cleared (which per-state
 * handler enters/exits the aiming sub-state) is NOT yet located - grep
 * for LevelPhaseHandler table entries touching `ctx + 4` for the
 * next lead. If confirmed, this function (and the ctx+4 field itself)
 * should be renamed accordingly instead of kept as DrawChampionAimRibbon.
 *
 * Champion mode's fading motion-trail RIBBON draw helper, called once per
 * frame from all 3 mode updates (LevelStateUpdate.c/LevelStateUpdateStrokePlay.c/
 * LevelStateUpdateAttractMode.c) as `DrawChampionAimRibbon(ctx + 0x300, ...)` - a
 * DIFFERENT sub-record than the `trail` IndexedElementArray passed to the
 * sibling DrawChampionTrailMarkerDecal right before it (this one reads its own point-history
 * array via `widget->0x78->0x14`, count via `widget->0x78->8`). `flag` (2nd
 * arg) is genuinely dead - confirmed via disasm, r4 is clobbered before ever
 * being read.
 *
 * If the point-history record exists and has count > 0 points: sets a
 * fixed additive-blend, no-cull, unlit render state (`Mtx44Identity`/
 * `SetChannelMtx(0, ...)`, `BindTextTexture(-1)`, a 1-stage TEV preset via
 * `SetVtxAttr`), then draws ONE `GX_TRIANGLESTRIP` of
 * `count * 2` vertices, walking the point array BACKWARD (from the newest
 * recorded point down to index 0). Per point: samples a gradient color via
 * the still-unnamed `HsvToRgb` (real 4-float input `{t, 1.0f, 1.0f,
 * 0.0f}`, only `t` varies - a scrolling phase that decrements by 0.005f
 * every vertex and wraps +1.0f below 0), quantizes it to RGB bytes via the
 * same `g_colorQuantizeScale255`+GQR2 idiom as
 * game/ActorEventHandlerCluster_8002866C.c's `OpStoreQuantizedColorByFlag`,
 * then OVERWRITES the alpha byte with a separate fade value
 * (`255.0f * fadeFraction`, `fadeFraction` starting at 0.25f and stepping
 * by `0.25f/count` each vertex - a real precomputed-once-per-call step, not
 * a per-vertex division: an earlier m2c-only draft mistakenly recomputed
 * `0.25f/count` every iteration). For every point except the very last
 * (array index 0, i.e. when only 1 point remains to process) computes a
 * fresh perpendicular-to-travel-direction vector (`perp`) via
 * `cross(YAxis, delta)` where `delta = point[i-1] - point[i]` and `YAxis`
 * is row[1] of the shared `g_unitAxes` identity-matrix constant - the
 * SAME real Gekko paired-single cross-product shuffle idiom as
 * game/ComputeTriangleNormal.c (`ps_merge10`/`ps_msub`/`ps_merge11`/
 * `ps_merge01`/`ps_neg`, hand-transcribed directly from disasm, m2c cannot
 * decode it) - then normalizes it in place via the already-landed
 * `NormalizeVec3`. On the LAST point, `perp` is genuinely left as whatever
 * the PREVIOUS iteration computed (retail simply skips the block; the
 * stack slot is never re-cleared) - a real, confirmed retail quirk
 * reproduced here via a loop-scoped local rather than "fixed", and the
 * corresponding UNINITIALIZED-if-count==1 case is left as-is too (no real
 * caller is known to pass a 1-point trail). Each point then emits 2 strip
 * vertices (`point + perp*outerScale`, `point + perp*innerScale`, real
 * `-0.125f`/`0.125f` constants - i.e. a ribbon `0.25f` units wide centered
 * on the point) via 2 more small `ps_madds0` asm islands, each followed by
 * plain `GXPosition3f32`/`GXColor4u8` calls (the real retail FIFO writes,
 * confirmed identical shape via disasm) sharing the SAME quantized+faded
 * color for both vertices of a point.
 *
 * Confirmed via full ground-truth disasm (build/GKREB2/asm/auto_01_8003B620_text.s
 * covers this address) - m2c itself failed outright (the same
 * `clrlwi`/`subfic`/`stwux` dynamic stack-realignment prologue class
 * documented on game/DrawPlayerMarkerBillboard.c, m2c's parser can't model it; MWCC
 * generates this automatically here too, purely from saving f22-f31 to the
 * stack - no manual prologue asm needed). NonMatching, first cut - real
 * control flow/field offsets/every asm island's instruction sequence
 * confirmed field-for-field via disasm; not yet raw_bytes_match-verified
 * given the size, and the register/stack-slot allocation around the
 * GXPosition3f32/GXColor4u8 FIFO-write tails is not expected to land exact
 * on a first pass (same class of residual as game/DrawOffsetQuad.c's own
 * documented siblings).
 */
void DrawChampionAimRibbon(MotionSweep *sweep, s32 flag) {
    IndexedElementArray *rec = sweep->path;

    if (rec != NULL) {
        s32 count = rec->count;

        if (count > 0) {
            Vec *points = (Vec *) rec->data;
            Vec *cur = &points[count - 1];
            Mtx44 mtx;
            AlignedVec4 params; /* real 2nd arg to HsvToRgb - only params.v[0] varies per vertex */
            f32 fadeFrac;
            f32 fadeStep;
            Vec perp; /* deliberately left uninitialized across the LAST vertex - see top comment */
            s32 i;
            register f32 quantScale; /* g_colorQuantizeScale255, a real psq_l PAIR (both lanes 255.0f, but loaded as one instruction, not a broadcast) */
            register f32 alphaScale; /* 255.0f */
            register f32 tStep; /* 0.005f */
            register f32 zero; /* 0.0f */
            register Vec *axes = g_unitAxes; /* the cross product below picks axes[1] (Y) by displacement */

            /* Real retail statement order (confirmed via disasm/objdiff):
             * the point-array pointer is computed FIRST, then this whole
             * render-state setup block runs, and ONLY AFTER IT RETURNS does
             * retail compute fadeStep/params.v/nverts - not before, as an
             * earlier draft of this file had it (that ordering compiled but
             * scheduled the whole fade-step float block ahead of the setup
             * calls instead of after, a real, avoidable statement-order
             * mismatch, not just a register tiebreak). */
            Mtx44Identity(mtx);
            SetChannelMtx(0, mtx);
            SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0U);
            SetRenderOption(RENDER_OPTION_CULL_MODE, 0U);
            BindTextTexture(-1);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_TYPE, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
            SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
            SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 3);
            SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 3);
            SetChannelParams(0, 0xF, 0, 0, 0, 1);
            SetChannelParams(2, 0xF, 0, 0, 0, 1);
            ClearVtxDesc(0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
            SetTexCoordGenCount(0);
            SetTevOrder(0, 0xFF, 0xFF, 4);
            FlushChannelState();

            params.v[1] = 1.0f;
            params.v[2] = 1.0f;
            params.v[0] = sweep->ribbonHue;
            params.v[3] = 0.0f;
            fadeStep = 0.25f / (f32) count; /* real single fdivs, computed once after the setup calls */
            fadeFrac = 0.25f;
            alphaScale = 255.0f;
            tStep = 0.005f;
            zero = 0.0f;

            /* These 4 constants are read on EVERY vertex but never change -
             * retail loads each ONCE here (persisting in a callee-saved FPR
             * across the whole loop, safe across the HsvToRgb/
             * NormalizeVec3 calls inside it) rather than reloading every
             * iteration; matched here via `register` locals declared
             * outside the loop and referenced (not reloaded) inside it. */
            {
                register f32 *scalep = g_colorQuantizeScale255;
                asm {
                    psq_l quantScale, 0(scalep), 0, 0
                }
            }

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, count * 2);

            for (i = count; i > 0; i--) {
                f32 color4[4];
                u8 rgba[4];
                u8 finalColor[4];

                HsvToRgb(color4, params.v);

                /* Quantize color4*{255,255} to bytes via GQR2 - same
                 * established idiom as
                 * game/ActorEventHandlerCluster_8002866C.c's
                 * OpStoreQuantizedColorByFlag, just fed directly from a
                 * real 4-float array instead of 3 loose floats + a padded
                 * 4th. */
                {
                    register f32 ps0, ps1;
                    register f32 *outp = color4;
                    register u8 *dst = rgba;
                    asm {
                        psq_l ps0, 0(outp), 0, 0
                        psq_l ps1, 8(outp), 0, 0
                        ps_mul ps0, ps0, quantScale
                        ps_mul ps1, ps1, quantScale
                        psq_st ps0, 0(dst), 0, 2
                        psq_st ps1, 2(dst), 0, 2
                    }
                }

                *(u32 *) finalColor = *(u32 *) rgba;
                finalColor[3] = (u8) (s32) (alphaScale * fadeFrac); /* alpha = 255.0f * fadeFrac */

                if (i > 1) {
                    /* delta = point[i-2] - point[i-1] (prevVec - curVec in
                     * this backward walk), perp = cross(YAxis, delta),
                     * normalized in place below - real Gekko paired-single
                     * cross-product shuffle, SAME idiom as
                     * game/ComputeTriangleNormal.c's own (ps_merge10/
                     * ps_msub/ps_merge11/ps_merge01/ps_neg), m2c cannot
                     * decode it. */
                    Vec delta_scratch; /* real retail spill/reload-broadcast slot for delta.z */
                    register Vec *curv = cur;
                    register Vec *scratch = &delta_scratch;
                    register Vec *perpOut = &perp;
                    register f32 ps0, ps1, ps2, ps3, ps4, ps5;
                    asm {
                        psq_l ps2, -4(curv), 1, 0
                        psq_l ps0, 8(curv), 1, 0
                        psq_l ps3, -0xc(curv), 0, 0
                        psq_l ps1, 0(curv), 0, 0
                        ps_sub ps2, ps2, ps0
                        lfs ps4, 0x14(axes)
                        ps_sub ps3, ps3, ps1
                        psq_l ps5, 0xc(axes), 0, 0
                        psq_st ps2, 8(scratch), 1, 0
                        ps_merge10 ps0, ps3, ps3
                        lfs ps2, 8(scratch)
                        ps_mul ps4, ps3, ps4
                        psq_st ps3, 0(scratch), 0, 0
                        ps_muls0 ps1, ps3, ps5
                        ps_msub ps4, ps5, ps2, ps4
                        ps_msub ps5, ps5, ps0, ps1
                        ps_merge11 ps1, ps4, ps4
                        ps_merge01 ps5, ps4, ps5
                        psq_st ps1, 0(perpOut), 1, 0
                        ps_neg ps5, ps5
                        psq_st ps5, 4(perpOut), 0, 0
                    }
                    NormalizeVec3(&perp);
                }

                {
                    /* outer strip vertex: point + perp*outerScale */
                    register Vec *curv = cur;
                    register Vec *perpv = &perp;
                    register f32 outerScale = -0.125f;
                    register f32 ps0, ps1, ps2;
                    Vec outerPos;
                    register f32 *outp = (f32 *) &outerPos;
                    asm {
                        psq_l ps2, 0(perpv), 0, 0
                        psq_l ps0, 0(curv), 0, 0
                        psq_l ps1, 8(perpv), 1, 0
                        ps_madds0 ps2, ps2, outerScale, ps0
                        psq_l ps0, 8(curv), 1, 0
                        ps_madds0 ps1, ps1, outerScale, ps0
                        psq_st ps2, 0(outp), 0, 0
                        psq_st ps1, 8(outp), 1, 0
                    }
                    GXPosition3f32(outerPos.x, outerPos.y, outerPos.z);
                    GXColor4u8(finalColor[0], finalColor[1], finalColor[2], finalColor[3]);
                }

                {
                    /* inner strip vertex: point + perp*innerScale */
                    register Vec *curv = cur;
                    register Vec *perpv = &perp;
                    register f32 innerScale = 0.125f;
                    register f32 ps0, ps1, ps2;
                    Vec innerPos;
                    register f32 *innp = (f32 *) &innerPos;
                    asm {
                        psq_l ps2, 0(perpv), 0, 0
                        psq_l ps0, 0(curv), 0, 0
                        psq_l ps1, 8(perpv), 1, 0
                        ps_madds0 ps2, ps2, innerScale, ps0
                        psq_l ps0, 8(curv), 1, 0
                        ps_madds0 ps1, ps1, innerScale, ps0
                        psq_st ps2, 0(innp), 0, 0
                        psq_st ps1, 8(innp), 1, 0
                    }
                    GXPosition3f32(innerPos.x, innerPos.y, innerPos.z);
                    GXColor4u8(finalColor[0], finalColor[1], finalColor[2], finalColor[3]);
                }

                {
                    f32 t = params.v[0] - tStep;
                    if (t < zero) {
                        t += 1.0f;
                    }
                    params.v[0] = t;
                }
                fadeFrac += fadeStep;
                cur--;
            }
            GXEnd();

            SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0U);
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2U);
        }
    }
}

/* Appends the contacts of the sweep with the nodes of `list` that its path
 * passes to the sweep's contact list. */
static inline void CollectSweepContacts(MotionSweep *sweep, Actor *list, Vec *points) {
    s16 apexStep = sweep->apexStep;
    u16 count = sweep->pathCount;
    Actor *node;

    if (CollectAabbNodesAlongClippedSegment(&g_sweepQuery, list, &points[0].x, &(points + count)[-1].x)) {
        BuildSweepQueryToLocal(&g_sweepQuery, 0.0f, 1.0f);
        for (node = g_sweepQuery.hits; node != NULL; node = node->resultNext) {
            s32 added = CollectNodeSweepContacts(&g_sweepQuery, node, points, count, apexStep, &sweep->contacts[sweep->contactCount]);

            if (added > 0) {
                sweep->contactCount += added;
                node->flags |= SWEEP_NODE_FLAG_CONTACT;
            }
        }
    }
}

/**
 * @note Address: 0x8003ED64
 * @note Size: 0x3C8
 * @note Match: 100% (fuzzy)
 *
 * Collects what the sweep along `sweep->path` hits. Clears the contact mark
 * (0x80000) on every live pool node of type above 2, has CollectSweepPathNodes find
 * the nodes it touches, then for each of the scene's two collision-node lists
 * (field0x18, then field0x14) finds the nodes the path's segment (first to
 * last point) passes, builds the query's world-to-frame matrix on first use
 * (the transpose of its axes, moved by -origin), and appends what
 * CollectNodeSweepContacts reports for each node to the contact list, marking the node.
 * The contacts are then sorted. Returns 0 (at once when there is no path).
 */
s32 CollectSweepHits(MotionSweep *sweep) {
    u8 *pool;
    Actor *node;
    s32 i;
    Vec *points;

    sweep->touchedNodes = NULL;
    sweep->contactCount = 0;
    if (sweep->path == NULL) {
        return 0;
    }
    pool = (u8 *) g_scene->actorPool;
    node = (Actor *) pool;
    /* `node` walks from the pool header, 0x10 bytes before slots[i], so
     * +0x26/+0x20 are slots[i].type/.flags (the typed walk changes the
     * addressing). */
    for (i = 0; i < ((ActorPool *) pool)->highWater; i++) {
        if (*(u8 *) ((u8 *) node + 0x26) > 2) {
            *(u32 *) ((u8 *) node + 0x20) &= ~SWEEP_NODE_FLAG_CONTACT;
        }
        node = (Actor *) ((u8 *) node + 0x80);
    }
    points = GetIndexedElementData(sweep->path);
    CollectSweepPathNodes(sweep, points, 0, sweep->pathCount);
    CollectSweepContacts(sweep, g_scene->field0x18, points);
    CollectSweepContacts(sweep, g_scene->field0x14, points);
    if (sweep->contactCount > 1) {
        qsort(sweep->contacts, sweep->contactCount, sizeof(SweepContact), CompareSweepContacts);
    }
    return 0;
}

/**
 * @note Address: 0x8003F12C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * qsort comparator for the contacts of a motion sweep (CollectSweepHits): orders
 * them by their first field.
 */
int CompareSweepContacts(const void *a, const void *b) {
    return ((const SweepContact *) a)->key - ((const SweepContact *) b)->key;
}

/* The index of the last of the `count` points of `path` that does not run
 * beyond distance `z` along the query's path axis (the last when `z` is past
 * the end of the query, the first when it is before the start). The index is
 * guessed from `z`'s share of the length of the query and walked into
 * place. */
static inline s32 PathIndexBefore(SweepQuery *query, Vec *path, s32 count, f32 z) {
    Vec rel;
    Vec *walk;
    s32 i;

    if (0.0f > z) {
        return 0;
    }
    if (z > query->frameMax.z) {
        return count - 1;
    }
    i = (s32) (((f32) count * z) / query->frameMax.z);
    walk = path + i;
    SubVec(&rel, walk, path);
    if (DotVec((Vec *) query->axes[2], &rel) < z) {
        while (TRUE) {
            i++;
            walk++;
            if (i >= count) {
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) < z)) {
                break;
            }
        }
        i--;
    } else if (DotVec((Vec *) query->axes[2], &rel) > z) {
        while (TRUE) {
            i--;
            walk--;
            if (i < 0) {
                i = 0;
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) > z)) {
                break;
            }
        }
    }
    return i;
}

/* The same for the first point that reaches `z`. */
static inline s32 PathIndexAfter(SweepQuery *query, Vec *path, s32 count, f32 z) {
    Vec rel;
    Vec *walk;
    s32 i;

    if (z > query->frameMax.z) {
        return count - 1;
    }
    if (z < 0.0f) {
        return 0;
    }
    i = (s32) (((f32) count * z) / query->frameMax.z);
    walk = path + i;
    SubVec(&rel, walk, path);
    if (DotVec((Vec *) query->axes[2], &rel) < z) {
        while (TRUE) {
            i++;
            walk++;
            if (i >= count) {
                i = count - 1;
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) < z)) {
                break;
            }
        }
    } else if (DotVec((Vec *) query->axes[2], &rel) > z) {
        while (TRUE) {
            i--;
            walk--;
            if (i < 0) {
                break;
            }
            SubVec(&rel, walk, path);
            if (!(DotVec((Vec *) query->axes[2], &rel) > z)) {
                break;
            }
        }
        i++;
    }
    return i;
}

/* Whether `segment` (in the mesh's frame) crosses a face of the collision face
 * mesh `mesh`; the first face it crosses leaves the point in `segment->hit`. */
static inline BOOL SegmentHitsFaceMesh(Segment *segment, ShapeFaceMesh *mesh) {
    Vec *vertices = mesh->vertices;
    Vec *normal = vertices + mesh->vertexCount;
    u16 *face = (u16 *) (normal + mesh->normalCount);
    s32 faceIndex;
    s32 i;

    for (faceIndex = 0; faceIndex < mesh->faceCount; faceIndex++) {
        s32 count = face[0];

        for (i = 0; i < count; i++) {
            g_polygonScratch[i] = vertices[face[1 + i]];
        }
        face += count + 1;
        if (SegmentHitsPolygon(segment, count, g_polygonScratch, normal) != 0) {
            return TRUE;
        }
        normal++;
    }
    return FALSE;
}

/**
 * @note Address: 0x8003F13C
 * @note Size: 0x10B8
 * @note Match: 87.49% (fuzzy)
 *
 * The contacts of the sweep along the `count` points of `path` with `node`, a
 * collision face mesh, written to `out` (one per leg that crosses it, at
 * most two); returns how many. Only the part of the path beside the node is
 * looked at: its box corners in the query's frame give the first and last
 * points along the path, and the corners' heights narrow that further
 * (NarrowSortedRange; the first corner's height is left out of that, as it is
 * in retail). With the whole stretch before the arc's apex it
 * tests the chord from the first point to the apex and then the one from the
 * apex to the last; otherwise the chord from the first to the last, and when
 * that misses each leg in turn until one crosses. A contact records the
 * leg's first point index, the node and the point on the node, in the world.
 *
 * NonMatching: written with the PsVec helpers; the paired-single sequences
 * and register use differ.
 */
s32 CollectNodeSweepContacts(SweepQuery *query, Actor *node, Vec *path, u16 count, s16 apexStep, SweepContact *out) {
    Vec corners[8];
    AlignedMtx44 nodeToWorld;
    AlignedMtx44 nodeToQuery;
    AlignedMtx44 toNode;
    Segment segment;
    Vec hit;
    ShapeRecord *shape;
    f32 low;
    f32 high;
    f32 lowest;
    f32 highest;
    s32 first;
    s32 last;
    s32 found;
    s32 i;

    BuildNodeLocalToWorldMtx(nodeToWorld.m, node);
    ConcatMtx44(nodeToQuery.m, nodeToWorld.m, query->toLocal);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, nodeToQuery.m);
    low = corners[0].z;
    high = low;
    lowest = 3.4028235e+38f;
    highest = -3.4028235e+38f;
    for (i = 1; i < 8; i++) {
        if (low > corners[i].z) {
            low = corners[i].z;
        }
        if (high < corners[i].z) {
            high = corners[i].z;
        }
    }
    first = PathIndexBefore(query, path, count, low);
    last = PathIndexAfter(query, path, count, high);
    if (first == last) {
        return 0;
    }
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, nodeToWorld.m);
    for (i = 1; i < 8; i++) {
        if (lowest > corners[i].y) {
            lowest = corners[i].y;
        }
        if (highest < corners[i].y) {
            highest = corners[i].y;
        }
    }
    if (NarrowSortedRange((KeyedElement *) path, &first, &last, lowest, highest) == 0) {
        return 0;
    }
    shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
    BuildNodeWorldToLocalMtx(toNode.m, node);
    if (first < apexStep && apexStep > last) {
        found = 0;
        TransformPoint(&segment.origin, &path[first], toNode.m);
        TransformPoint(&segment.delta, &path[apexStep], toNode.m);
        SubVec(&segment.delta, &segment.delta, &segment.origin);
        if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
            hit = segment.hit;
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            found = 1;
            out->key = first;
            out->node = node;
            out++;
        }
        TransformPoint(&segment.origin, &path[apexStep], toNode.m);
        TransformPoint(&segment.delta, &path[last], toNode.m);
        SubVec(&segment.delta, &segment.delta, &segment.origin);
        if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
            hit = segment.hit;
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            found++;
            out->key = first;
            out->node = node;
        }
        return found;
    }
    TransformPoint(&segment.origin, &path[first], toNode.m);
    TransformPoint(&segment.delta, &path[last], toNode.m);
    SubVec(&segment.delta, &segment.delta, &segment.origin);
    if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
        hit = segment.hit;
        TransformPoint(&out->position, &hit, nodeToWorld.m);
        out->key = first;
        out->node = node;
        return 1;
    }
    for (i = first; i < last; i++) {
        TransformPoint(&segment.origin, &path[i], toNode.m);
        TransformPoint(&segment.delta, &path[i + 1], toNode.m);
        SubVec(&segment.delta, &segment.delta, &segment.origin);
        if (SegmentHitsFaceMesh(&segment, &shape->faceMesh)) {
            hit = segment.hit;
            TransformPoint(&out->position, &hit, nodeToWorld.m);
            out->key = i;
            out->node = node;
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x800401F4
 * @note Size: 0x1C8
 * @note Match: 100% (fuzzy)
 *
 * Narrows the range [*lo, *hi] of `elements` (sorted by key) to the part
 * whose keys reach between `a` and `b` (a <= b). When the first key is below
 * `a`, the range is cut down to start at the last element not above `a`
 * and end at the first one above `b`; when it is entirely below `a` it is
 * cut from the far end instead. When the first key is above `b` the same is
 * done downwards. Returns whether the range is still non-empty; with the
 * first key between `a` and `b` nothing changes and it returns 1.
 */
BOOL NarrowSortedRange(KeyedElement *elements, s32 *lo, s32 *hi, f32 a, f32 b) {
    s32 first = *lo;
    s32 last = *hi;
    f32 key = elements[first].key;
    s32 i;
    s32 j;

    if (key < a) {
        if (elements[last].key > a) {
            for (i = first + 1; i < last; i++) {
                if (elements[i].key > a) {
                    break;
                }
            }
            first = i - 1;
            for (j = i; j < last; j++) {
                if (elements[j].key > b) {
                    break;
                }
            }
            if (j < last) {
                last = j;
            }
        } else {
            for (i = last - 1; i > first; i--) {
                if (elements[i].key > a) {
                    break;
                }
            }
            last = i + 1;
            for (j = i; j > first; j--) {
                if (elements[j].key > b) {
                    break;
                }
            }
            if (j > first) {
                first = j;
            }
        }
    } else if (key > b) {
        for (i = first + 1; i < last; i++) {
            if (elements[i].key < b) {
                break;
            }
        }
        first = i - 1;
        for (j = i; j < last; j++) {
            if (elements[j].key < a) {
                break;
            }
        }
        if (j < last) {
            last = j;
        }
    } else {
        return TRUE;
    }
    *lo = first;
    *hi = last;
    return first < last;
}

/**
 * @note Address: 0x800403BC
 * @note Size: 0x288
 * @note Match: 93.64% (fuzzy)
 *
 * Intersects the segment with the polygon's plane: it must head into the
 * front (a segment that is parallel, or leaves the front, misses) and reach
 * the plane before its end. The point it reaches is stored in `segment->hit`.
 * That point is then rejected if all the vertices lie on one side of it along
 * some axis, and otherwise checked against every edge: it must not be on the
 * outer side of any edge that is long enough to have one.
 *
 * NonMatching: float register numbering (retail keeps the zero constant out of
 * the register that survives the vertex loop, and reloads it inside).
 */
s32 SegmentHitsPolygon(Segment *segment, s32 count, Vec *vertices, Vec *normal) {
    f32 facing;
    f32 t;
    s32 sides;
    s32 i;
    Vec *v;
    Vec *prev;

    facing = DotVec(&segment->delta, normal);
    if (fabsf(facing) < 1e-07f) {
        return 0;
    }
    if (facing > 0.0f) {
        return 0;
    }
    t = -(-DotVec(normal, vertices) + DotVec(&segment->origin, normal)) / facing;
    if (t <= 0.0f || t >= 1.0f) {
        return 0;
    }
    ScaleAddVec(&segment->hit, &segment->delta, t, &segment->origin);

    sides = 0x3F;
    v = vertices;
    for (i = 0; i < count; i++, v++) {
        f32 d;

        d = v->x - segment->hit.x;
        if (fabsf(d) < 1e-07f) {
            sides &= ~3;
        } else if (d < 0.0f) {
            sides &= ~1;
        } else {
            sides &= ~2;
        }
        d = v->y - segment->hit.y;
        if (fabsf(d) < 1e-07f) {
            sides &= ~0xC;
        } else if (d < 0.0f) {
            sides &= ~4;
        } else {
            sides &= ~8;
        }
        d = v->z - segment->hit.z;
        if (fabsf(d) < 1e-07f) {
            sides &= ~0x30;
        } else if (d < 0.0f) {
            sides &= ~0x10;
        } else {
            sides &= ~0x20;
        }
    }
    if (sides != 0) {
        return 0;
    }

    v = vertices;
    prev = vertices + (count - 1);
    for (i = 0; i < count; i++, prev = v, v++) {
        Vec toHit;
        Vec edge;
        Vec cross;

        SubVec(&toHit, &segment->hit, prev);
        SubVec(&edge, v, prev);
        CrossVec(&toHit, &edge, &cross);
        if (!(DotVec(&cross, &cross) < 1e-07f)) {
            if (DotVec(&cross, normal) < -1e-07f) {
                return 0;
            }
        }
    }
    return 1;
}

/**
 * @note Address: 0x80040644
 * @note Size: 0x3D0
 * @note Match: 97.04% (fuzzy)
 *
 * Builds g_sweepQuery for the part of `path` from `first`: its frame has the
 * horizontal direction from the first point to the last as axes[2], up as
 * axes[1] and the cross of the two as axes[0]; `frameMin`/`frameMax` get the
 * extent of the points in it (zero to the path's horizontal length along
 * axes[2], and across and up from the first point), and the box and origin
 * the first point, grown to hold every other. A path with no horizontal
 * length is left alone. CollectSweepQueryNodes then finds the nodes in the box; each one
 * that NodeTouchesSweepPath says the path touches is moved onto `sweep->touchedNodes`
 * and marked.
 *
 * NonMatching: register numbering (retail's loop and frame setup use r4/r7
 * where this uses r5/r8, and a different float register for zero).
 */
s32 CollectSweepPathNodes(MotionSweep *sweep, Vec *path, s32 first, s32 count) {
    Vec *dir = (Vec *) g_sweepQuery.axes[2];
    Vec *start = path + first;
    Vec *point;
    Vec rel;
    f32 length;
    s32 i;
    Actor *node;

    length = ComputeNormalizedXZDelta(dir, start, &(path + count)[-1]);
    if (length < 1e-07f) {
        return 0;
    }
    *(Vec *) g_sweepQuery.axes[1] = g_unitAxes[1];
    CrossVec((Vec *) g_sweepQuery.axes[1], dir, (Vec *) g_sweepQuery.axes[0]);
    g_sweepQuery.frameMax.y = g_sweepQuery.frameMax.x = g_sweepQuery.frameMin.z = g_sweepQuery.frameMin.y = g_sweepQuery.frameMin.x = 0.0f;
    g_sweepQuery.frameMax.z = length;
    g_sweepQuery.origin = g_sweepQuery.boxMin = g_sweepQuery.boxMax = *start;
    g_sweepQuery.hasToLocal = 0;

    point = path + (first + 1);
    for (i = first + 1; i < count; i++, point++) {
        f32 across;

        SubVec(&rel, point, start);
        across = g_sweepQuery.axes[2][2] * rel.x - dir->x * rel.z;
        if (g_sweepQuery.frameMax.x < across) {
            g_sweepQuery.frameMax.x = across;
        } else if (g_sweepQuery.frameMin.x > across) {
            g_sweepQuery.frameMin.x = across;
        }
        if (g_sweepQuery.frameMax.y < rel.y) {
            g_sweepQuery.frameMax.y = rel.y;
        } else if (g_sweepQuery.frameMin.y > rel.y) {
            g_sweepQuery.frameMin.y = rel.y;
        }
        if (g_sweepQuery.boxMin.x > point->x) {
            g_sweepQuery.boxMin.x = point->x;
        }
        if (g_sweepQuery.boxMin.y > point->y) {
            g_sweepQuery.boxMin.y = point->y;
        }
        if (g_sweepQuery.boxMin.z > point->z) {
            g_sweepQuery.boxMin.z = point->z;
        }
        if (g_sweepQuery.boxMax.x < point->x) {
            g_sweepQuery.boxMax.x = point->x;
        }
        if (g_sweepQuery.boxMax.y < point->y) {
            g_sweepQuery.boxMax.y = point->y;
        }
        if (g_sweepQuery.boxMax.z < point->z) {
            g_sweepQuery.boxMax.z = point->z;
        }
    }

    if (CollectSweepQueryNodes(&g_sweepQuery)) {
        BuildSweepQueryToLocal(&g_sweepQuery, 0.0f, 1.0f);

        count -= first;
        node = g_sweepQuery.hits;
        while (node != NULL) {
            if (NodeTouchesSweepPath(&g_sweepQuery, node, start, count)) {
                Actor *next = node->resultNext;

                node->resultNext = sweep->touchedNodes;
                sweep->touchedNodes = node;
                node->flags |= SWEEP_NODE_FLAG_CONTACT;
                node = next;
            } else {
                node = node->resultNext;
            }
        }
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x80040A14
 * @note Size: 0x5D8
 * @note Match: 92.79% (fuzzy)
 *
 * Whether `node` touches the part of the swept path that lies beside it. The
 * node's box corners are taken into the query's frame (the node's
 * local-to-world matrix times the query's toLocal); their extent along the
 * path (axes[2]) picks the first and last of the `count` path points to
 * look at, found by guessing an index from the extent's share of the path's
 * length and walking along until the points' distances along the path
 * straddle it. The points between give the path's extent across and above
 * the node, and the distances along the path of the two end points replace
 * the node's. That box is the one handed to the node's own test: the point
 * test for shape kind 2, the box-corner tests (after turning its corners
 * back to the world with toWorld) for the others.
 *
 * NonMatching: register numbering (retail's saved registers run query, node,
 * path, count from r28; this has count in r28).
 */
s32 NodeTouchesSweepPath(SweepQuery *query, Actor *node, Vec *path, s32 count) {
    Vec corners[8];
    AlignedMtx44 mtx;
    Vec box[2];
    Vec zRel;
    Vec rel;
    Vec startRel;
    Vec endRel;
    s32 i;
    s32 first;
    s32 last;
    Vec *walk;
    Vec *point;
    f32 z;

    BuildNodeLocalToWorldMtx(mtx.m, node);
    ConcatMtx44(mtx.m, mtx.m, query->toLocal);
    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, mtx.m);
    box[0].y = box[0].x = 3.4028235e+38f;
    box[0].z = corners[0].z;
    box[1].y = box[1].x = -3.4028235e+38f;
    box[1].z = corners[0].z;
    walk = &corners[1];
    for (i = 0; i < 7; i++, walk++) {
        if (box[0].z > walk->z) {
            box[0].z = walk->z;
        }
        if (box[1].z < walk->z) {
            box[1].z = walk->z;
        }
    }

    z = box[0].z;
    if (0.0f > z) {
        first = 0;
    } else if (z > query->frameMax.z) {
        first = count - 1;
    } else {
        first = (s32) (((f32) count * z) / query->frameMax.z);
        walk = path + first;
        SubVec(&startRel, walk, path);
        if (DotVec((Vec *) query->axes[2], &startRel) < z) {
            while (TRUE) {
                first++;
                walk++;
                if (first >= count) {
                    break;
                }
                SubVec(&startRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &startRel) < z)) {
                    break;
                }
            }
            first--;
        } else if (DotVec((Vec *) query->axes[2], &startRel) > z) {
            while (TRUE) {
                first--;
                walk--;
                if (first < 0) {
                    first = 0;
                    break;
                }
                SubVec(&startRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &startRel) > z)) {
                    break;
                }
            }
        }
    }

    z = box[1].z;
    if (z > query->frameMax.z) {
        last = count - 1;
    } else if (z < 0.0f) {
        last = 0;
    } else {
        last = (s32) (((f32) count * z) / query->frameMax.z);
        walk = path + last;
        SubVec(&endRel, walk, path);
        if (DotVec((Vec *) query->axes[2], &endRel) < z) {
            while (TRUE) {
                last++;
                walk++;
                if (last >= count) {
                    last = count - 1;
                    break;
                }
                SubVec(&endRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &endRel) < z)) {
                    break;
                }
            }
        } else if (DotVec((Vec *) query->axes[2], &endRel) > z) {
            while (TRUE) {
                last--;
                walk--;
                if (last < 0) {
                    break;
                }
                SubVec(&endRel, walk, path);
                if (!(DotVec((Vec *) query->axes[2], &endRel) > z)) {
                    break;
                }
            }
            last++;
        }
    }

    point = path + first;
    walk = point;
    for (i = first; i <= last; i++, walk++) {
        f32 across;

        SubVec(&rel, walk, path);
        across = query->axes[2][2] * rel.x - query->axes[2][0] * rel.z;
        if (box[0].x > across) {
            box[0].x = across;
        }
        if (box[1].x < across) {
            box[1].x = across;
        }
        if (box[0].y > rel.y) {
            box[0].y = rel.y;
        }
        if (box[1].y < rel.y) {
            box[1].y = rel.y;
        }
    }
    SubVec(&zRel, point, path);
    box[0].z = DotVec((Vec *) query->axes[2], &zRel);
    point = path + last;
    SubVec(&zRel, point, path);
    box[1].z = DotVec((Vec *) query->axes[2], &zRel);

    if ((node->flags & 3) != 2) {
        Vec *out = query->frameCorners;

        out[0].x = box[0].x;
        out[0].y = box[1].y;
        out[0].z = box[1].z;
        out[1].x = box[1].x;
        out[1].y = box[1].y;
        out[1].z = box[1].z;
        out[2].x = box[1].x;
        out[2].y = box[1].y;
        out[2].z = box[0].z;
        out[3].x = box[0].x;
        out[3].y = box[1].y;
        out[3].z = box[0].z;
        out[4].x = box[0].x;
        out[4].y = box[0].y;
        out[4].z = box[1].z;
        out[5].x = box[1].x;
        out[5].y = box[0].y;
        out[5].z = box[1].z;
        out[6].x = box[1].x;
        out[6].y = box[0].y;
        out[6].z = box[0].z;
        out[7].x = box[0].x;
        out[7].y = box[0].y;
        out[7].z = box[0].z;
        TransformPoints(query->toWorld, out, out, 8);
    }

    switch (node->flags & 3) {
    case 0:
    case 1:
        return TestAabbAgainstFrustum(node, query->frameCorners);
    case 3:
        return TestSphereVsOrientedBoxNode(node, query->frameCorners);
    case 2:
        return TestPointWithinScaledRadiusOfAabb(node, box, query->toLocal);
    default:
        return 0;
    }
}

/**
 * @note Address: 0x80040FEC
 * @note Size: 0x624
 * @note Match: 99.06% (fuzzy)
 *
 * Launches the arc as FindProjectileGroundHits does (heading tipped up by
 * `angle`, `speed`, gravity and the sideways acceleration), plus the extra
 * acceleration when asked, and marches it in steps of 1/120 s. A step whose
 * segment ends at or below the ground of a leaf it meets is a landing: when
 * the path is kept, the earlier points of the path (up to four back) must
 * not already have crossed the ground plane there (SegmentHitsPlane), else
 * the segment is tested against the leaf's faces (SegmentHitsLeafFaces) for the
 * exact point. A step below the world's floor lands too, at the point
 * between the step's ends that is level with the ground under its start
 * (LerpVec3 by the two heights above and below it).
 *
 * NonMatching: register numbering (retail keeps the plane, the delta's address
 * and the crossing flag in registers of their own, two more saved registers).
 */
s32 SimulateProjectileLanding(MotionSweep *sweep, Vec *landing, BOOL useExtraAccel) {
    Vec vel;
    Vec accel;
    Vec cur;
    Vec next;
    Vec prev;
    Vec axis;
    Vec side;
    Vec hitPoint;
    Vec delta;
    f32 dist;
    f32 floorHeight;
    AlignedMtx44 mtx;
    OctreeRoot *world;
    Plane *plane;
    OctreeNode *leaf;
    s32 step;
    f32 zero;
    f32 minFall;
    f32 height;

    if (sweep->path != NULL) {
        sweep->path->count = 0;
    }
    cur = sweep->origin;
    prev = sweep->origin;
    NormalizeVec3Into(&vel, &sweep->anchor);
    side.x = sweep->anchor.z;
    side.y = 0.0f;
    side.z = -sweep->anchor.x;
    NormalizeVec3(&side);
    ScaleVec(&side, &side, sweep->sideAccel);
    CrossVec(&g_unitAxes[1], &vel, &axis);
    AxisAngleToMtx44(mtx.m, &axis, sweep->angle);
    RotatePoint(&vel, &vel, mtx.m);
    ScaleVec(&vel, &vel, sweep->speed);
    accel.x = side.x;
    accel.y = -9.81f * sweep->gravityScale;
    accel.z = side.z;
    if (useExtraAccel) {
        s32 mode;

        if (g_levelData->flags & 0x08000000) {
            mode = -1;
        } else {
            mode = g_levelData->activeItem;
        }
        if (mode != 0x10) {
            ScaleAddVec(&accel, &sweep->extraAccel, sweep->gravityScale * sweep->unk14, &accel);
        }
    }
    world = g_scene->octree;
    floorHeight = FindLowestNodeBottom();
    height = floorHeight;
    if (world->node.min.y > height) {
        world->node.min.y = height;
    }

    sweep->apexStep = -1;
    plane = &world->cachedPlane;
    minFall = -40.0f;
    step = 0;
    sweep->touchedNodes = NULL;
    zero = 0.0f;
    sweep->contactCount = 0;
    sweep->landed = 0;
    sweep->pathCount = 0;
    while (TRUE) {
        if (sweep->path != NULL) {
            Vec *slot;

            if (step < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = cur;
            }
        }
        ScaleAddVec(&next, &vel, 0.008333334f, &cur);
        ScaleAddVec(&vel, &accel, 0.008333334f, &vel);
        if (vel.y < minFall) {
            vel.y = minFall;
        }
        if (vel.y < zero && sweep->apexStep == -1) {
            sweep->apexStep = step;
        }

        if (!(next.y < world->node.min.y)) {
            leaf = CollectLeavesInBox(world, &prev, &next);
            if (leaf == NULL) {
                goto advance;
            }
            if (!(FindClosestGroundPlane(world, leaf, &next, &floorHeight) && next.y <= floorHeight)) {
                goto faces;
            }
            if (sweep->path != NULL) {
                s8 crossed = 0;
                s32 j;

                for (j = 0; j < step && j < 4; j++) {
                    Vec *point = GetIndexedElement(sweep->path, step - j);

                    if (point != NULL) {
                        SubVec(&delta, &next, point);
                        if (SegmentHitsPlane(plane, point, &delta, NULL)) {
                            crossed = 1;
                            break;
                        }
                    }
                }
                if (!crossed) {
                    goto faces;
                }
            }
            sweep->landingNormal = plane->normal;
            sweep->landed = 1;
        }
        if (FindNearestNodeAndStoreResult(world, &cur, &dist)) {
            f32 above = fabsf(dist - cur.y);
            f32 below = fabsf(floorHeight - next.y);

            LerpVec3(landing, &cur, &next, above / (above + below));
        } else {
            *landing = cur;
        }
        if (sweep->path != NULL) {
            Vec *slot;

            if (step + 1 < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step + 1);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = *landing;
            }
        }
        if (sweep->path != NULL) {
            sweep->pathCount = sweep->path->count;
        }
        return 1;
    faces:
        if (SegmentHitsLeafFaces(world, leaf, &cur, &next, &hitPoint)) {
            sweep->landingNormal = plane->normal;
            sweep->landed = 1;
            *landing = hitPoint;
            if (sweep->path != NULL) {
                Vec *slot;

                if (step + 1 < (s32) sweep->path->count) {
                    slot = GetIndexedElement(sweep->path, step + 1);
                } else {
                    slot = PushIndexedElement(sweep->path);
                }
                if (slot != NULL) {
                    *slot = *landing;
                }
            }
            if (sweep->path != NULL) {
                sweep->pathCount = sweep->path->count;
            }
            return 1;
        }
    advance:
        step++;
        prev = cur;
        cur = next;
    }
}

/**
 * @note Address: 0x80041610
 * @note Size: 0x388
 * @note Match: 99.25% (fuzzy)
 *
 * The arc starts at the sweep's origin with the heading tipped up by `angle`
 * (about the horizontal axis across it) at `speed`. Each step moves it by
 * its velocity, bends the velocity by gravity and the sideways acceleration,
 * and records the point. The first step the velocity points down marks the
 * apex. A step whose segment meets the world (CollectLeavesInBox) and ends at or
 * below the ground there (FindClosestGroundPlane) is a hit: its index is stored, and
 * once the apex has passed the march ends, otherwise it goes on from the
 * step's start. A step below the world's floor ends it with a negative
 * count.
 *
 * NonMatching: float register numbering (the sideways acceleration and the
 * fall limit sit one register apart) and the hit count's register.
 */
s32 FindProjectileGroundHits(MotionSweep *sweep, void *unused, u16 *hitSteps) {
    Vec vel;
    Vec accel;
    Vec pos;
    Vec next;
    Vec axis;
    Vec side;
    f32 floorHeight;
    AlignedMtx44 mtx;
    OctreeRoot *world;
    OctreeNode *leaf;
    s32 hits;
    s32 stored;
    s32 step;
    f32 zero;
    f32 minFall;
    f32 height;

    if (sweep->path != NULL) {
        sweep->path->count = 0;
    }
    pos = sweep->origin;
    NormalizeVec3Into(&vel, &sweep->anchor);
    side.x = sweep->anchor.z;
    side.y = 0.0f;
    side.z = -sweep->anchor.x;
    NormalizeVec3(&side);
    ScaleVec(&side, &side, sweep->sideAccel);
    CrossVec(&g_unitAxes[1], &vel, &axis);
    AxisAngleToMtx44(mtx.m, &axis, sweep->angle);
    RotatePoint(&vel, &vel, mtx.m);
    ScaleVec(&vel, &vel, sweep->speed);
    accel.x = side.x;
    accel.y = -9.81f * sweep->gravityScale;
    accel.z = side.z;
    world = g_scene->octree;
    floorHeight = FindLowestNodeBottom();
    height = floorHeight;
    if (world->node.min.y > height) {
        world->node.min.y = height;
    }

    sweep->apexStep = -1;
    minFall = -40.0f;
    stored = hits = 0;
    sweep->touchedNodes = NULL;
    step = 0;
    zero = 0.0f;
    sweep->pathCount = sweep->landed = sweep->contactCount = 0;
    while (TRUE) {
        if (sweep->path != NULL) {
            Vec *slot;

            if (step < (s32) sweep->path->count) {
                slot = GetIndexedElement(sweep->path, step);
            } else {
                slot = PushIndexedElement(sweep->path);
            }
            if (slot != NULL) {
                *slot = pos;
            }
        }
        ScaleAddVec(&next, &vel, 0.033333335f, &pos);
        ScaleAddVec(&vel, &accel, 0.033333335f, &vel);
        if (vel.y < minFall) {
            vel.y = minFall;
        }
        if (vel.y < zero && sweep->apexStep == -1) {
            sweep->apexStep = step;
        }

        leaf = CollectLeavesInBox(world, &pos, &next);
        if (leaf != NULL && FindClosestGroundPlane(world, leaf, &next, &floorHeight) && next.y <= floorHeight) {
            hits++;
            sweep->landed = 1;
            hitSteps[stored++] = step;
            if (sweep->apexStep >= 0) {
                if (sweep->path != NULL) {
                    sweep->pathCount = sweep->path->count;
                }
                return hits;
            }
        } else {
            if (next.y < world->node.min.y) {
                if (sweep->path != NULL) {
                    sweep->pathCount = sweep->path->count;
                }
                return -hits;
            }
            pos = next;
        }
        step++;
    }
}

/**
 * @note Address: 0x80041998
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * The classic projectile range formula `R = v^2 * sin(2*theta) / g`
 * (here expressed as `2*v^2*sin(-theta)*cos(-theta) / (g*divisor)`,
 * algebraically identical since `2*sin(x)*cos(x) = sin(2x)`).
 * `speed`/`angle` are the launch parameters; `9.81f` is Earth
 * gravity (9.81 m/s^2); `divisor` is a power/drag scale distinct from
 * gravity.
 */
f32 CalcProjectileRange(f32 speed, f32 angle, f32 divisor) {
    f32 sinValue;
    f32 cosValue;

    SinCosPoly(&sinValue, &cosValue, -angle);

    return (cosValue * (sinValue * (2.0f * (speed * speed)))) / (9.81f * divisor);
}

/**
 * @note Address: 0x80041A14
 * @note Size: 0xF4
 *
 * The inverse of CalcProjectileRange: the launch speed that carries a
 * projectile `range` at `angle`, `sqrt(g * range * divisor / sin(2 * -angle))`.
 * Returns 1.0f for (near-)horizontal or vertical angles, where no speed
 * works.
 */
f32 CalcProjectileSpeed(f32 range, f32 angle, f32 divisor) {
    f32 sinValue;
    f32 cosValue;

    SinCosPoly(&sinValue, &cosValue, -angle);
    if (fabsf(sinValue * cosValue) < 1e-07f) {
        return 1.0f;
    }
    {
        f32 numerator = 9.81f * range;
        f32 twoSin = 2.0f * sinValue;

        return FastSqrt((numerator * divisor) / (twoSin * cosValue));
    }
}
