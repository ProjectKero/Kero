#include <dolphin/types.h>
#include "dolphin/vec.h"
#include "game/fn_800CA310.h"
#include "game/fn_800C99F0.h"
#include "game/GroundProbeAsm.h"
#include "game/ComputeTriangleNormal.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029F120; /* 0.0f - see game/fn_800C99F0.c's own extern comment */
extern const f32 lbl_8029F130; /* 1e-7f - near-parallel/edge-cross-product epsilon, see game/fn_800C99F0.c's own extern comment */
extern const f32 lbl_8029F134; /* -1e-7f - segment parameter `t`'s own lower bound (~0.0f with slack) */
extern const f32 lbl_8029F138; /* ~1.0000001f - segment parameter `t`'s own upper bound (~1.0f with slack) */
extern const u8 lbl_8029BDE0[8]; /* see game/fn_800C99F0.c's own extern comment */

/* Same file-local ps_abs idiom as game/fn_800C99F0.c's own PsAbs - fresh
 * copy per that file's own established per-file convention. */
static f32 PsAbs(register f32 x) {
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs x, x
    }
#endif // clang-format on
    return x;
}

/* Same vertex-position lookup idiom as game/fn_800C99F0.c's own
 * (file-local) GetVertexPos. */
static f32 *GetVertexPos(u8 *vertexTable, u8 idx) {
    return (f32 *) (vertexTable + (u32) idx * 0x24);
}

/**
 * @note Address: 0x800CA310
 * @note Size: 0xBD0
 * @note Match: 53.64% (fuzzy)
 *
 * Real ground/ledge-probe search fn_800CAEE0's own candidate-list walk
 * calls per node - confirmed via full ground-truth disasm cross-check
 * (0x800CA310-0x800CAEE0). Unlike game/fn_800C99F0.c's own nearest-plane
 * search (a static query `point`), this is a real RAY/SEGMENT-vs-plane
 * intersection search: `ptA` and `delta` (`ptB - ptA`, computed once by
 * the caller) together define a segment, and each candidate
 * GroundProbePlaneRecord (game/fn_800C99F0.h - same struct/array-offsets
 * as fn_800C99F0.c/fn_800CB3FC.c: `node+0x4c`/count `node+0x48` as
 * triangles, `node+0x50`/count `node+0x4a` as quads, vertex table at
 * `node+0x2d4`) is tested by solving for the segment parameter `t` where
 * the segment crosses that record's own plane
 * (`t = -(d + dot(normal,ptA)) / dot(normal,delta)`, see
 * GROUND_PROBE_DOT_NORMAL_DELTA/GROUND_PROBE_RAY_PLANE_T_FINISH in game/
 * GroundProbeAsm.h), rejecting near-parallel segments
 * (`|dot(normal,delta)| < lbl_8029F130`), backfacing planes
 * (`dot(normal,delta) > 0.0f`), and out-of-segment-range hits
 * (`t` outside `[lbl_8029F134, lbl_8029F138]`, i.e. `[0,1]` with a small
 * epsilon slack) before ever computing the actual hit point or testing
 * it against the record's own shape. Accepts the FIRST candidate whose
 * hit point (`ptA + t*delta`) lands inside its shape - no running-best
 * comparison, matching fn_800CAEE0.c's own already-landed doc comment.
 *
 * On any success, writes the real ray/segment HIT POINT (`ptA+t*delta`,
 * a genuine `Vec`, not a distance) into `*outHit` and returns a pointer
 * to the winning GroundProbePlaneRecord - see this file's own header for
 * why `outHit` is `Vec *`, not the originally-guessed `f32 *`. Returns
 * NULL if no candidate in either array is hit.
 *
 * The point-in-shape tests (dominant-axis-drop + lbl_8029BDE0 winding-
 * sign-flip, same idiom as game/fn_800C99F0.c's own TestPointInTriangle/
 * TestPointInQuad, confirmed structurally identical here) are written
 * INLINE per call site rather than factored into shared helper functions
 * - per this exact cluster's own established lesson (game/fn_800CB3FC.c's
 * own doc comment: a shared boolean-returning helper materializes its
 * result into a GPR and branches on THAT instead of branching directly
 * off the underlying `fcmpo`, unlike retail's own flat per-edge branches).
 * Confirmed again this session the hard way: an earlier attempt factoring
 * these (plus the ray/segment-vs-plane math) into `static` helper
 * functions compiled correctly but left EVERY one of them out-of-line
 * (real `bl`, none inlined - this function is simply too large for any of
 * them to individually clear MWCC's `-inline auto` size threshold, unlike
 * fn_800C99F0.c's own much smaller single-call-site helpers), scoring only
 * 46.93% and a 0x83c-byte compiled size vs retail's real 0xbd0. Switching
 * to this fully-inlined-per-call-site version (keeping only the tiny
 * PsAbs/GetVertexPos as `static`, which DO clear the inline threshold)
 * raised that to 53.64% and 0xa0c bytes, and this port's own real
 * callee-save footprint (f21-f31, 11 FPRs) now matches retail's own real
 * prologue exactly - a strong signal the overall shape/register pressure
 * is right even though the remaining ~46% raw-byte residual (likely
 * instruction-scheduling/local-variable-ordering, not further logic bugs)
 * wasn't chased further this session. NOTE: these tests use the OPPOSITE
 * polarity from fn_800C99F0.c's own
 * TestPointInTriangle/TestPointInQuad - retail's real branch here is
 * `ble <continue-to-next-edge>` / falls through to reject, i.e. an edge
 * only fails the point when its cross-product term is STRICTLY GREATER
 * than the epsilon (fn_800C99F0.c's own tests instead fail when `<=`) -
 * confirmed genuinely different, not a transcription slip, likely a
 * consequence of this file's own hit point being a ray/segment
 * intersection (`ptA + t*delta`) rather than fn_800C99F0's own
 * `point - dist*normal` projection, which can flip the effective winding
 * seen by the shared lbl_8029BDE0 axis-selection idiom.
 *
 * The SECOND (quad) array's own search additionally retries via 2 ad-hoc
 * sub-triangles when its main 4-edge quad test fails, gated on
 * `GroundProbePlaneRecord::quadFallbackFlags` bit 0 (see that field's own
 * doc comment in game/fn_800C99F0.h) - each retry re-derives a real flat
 * sub-triangle normal via game/ComputeTriangleNormal.c (same convention
 * as game/fn_800CB3FC.c's own GROUND_PROBE_QUAD_HEIGHT) and re-solves the
 * whole ray/segment-vs-plane intersection against THAT ad-hoc plane
 * (GROUND_PROBE_DOT_BUF_DELTA + GROUND_PROBE_RAY_TRI_T_FINISH) rather
 * than the quad record's own (averaged, non-planar-safe) stored normal -
 * confirmed via disasm: first retry is triangle (v1,v2,v3)
 * (0x800CA8EC's own `ComputeTriangleNormal(buf,v1,v2,v3)` call), second
 * is triangle (v3,v0,v1) i.e. the same {v0,v1,v3} triangle rotated
 * (0x800CABA0's own `ComputeTriangleNormal(buf,v3,v0,v1)` call). A
 * sub-triangle's own ray/segment-vs-plane rejection (near-parallel/
 * backface/out-of-range) falls through to trying the SECOND sub-triangle
 * rather than abandoning the candidate outright; only the second
 * sub-triangle's own rejection (or either sub-triangle's own failed edge
 * test) actually moves on to the next candidate - confirmed via disasm
 * control flow (0x800CA988/0x800CA998 both branch to 0x800CABA0, the
 * second retry's own entry, not the loop's `continue`).
 *
 * NonMatching first pass - real struct/algorithm/control-flow all
 * confirmed via full ground-truth disasm cross-check of every real
 * branch in this function, not assumed from m2c's own initial guess (in
 * particular, `outHit`'s real `Vec*` type and the 2 sub-triangle
 * retries' own vertex order/shared-vertex choice were only found this
 * way). Given this function's real size (0xBD0, ~756 instructions) and
 * its 4 separate hand-transcribed paired-single asm-block call sites
 * (2 macro pairs, game/GroundProbeAsm.h) each reserving several FPRs
 * across the WHOLE function per kero_asm_block_register_reservation_leak,
 * a large register/stack-slot-numbering residual is expected and was not
 * chased byte-for-byte this session - the priority was getting the real
 * struct/algorithm/control-flow shape right first, per this project's
 * own standing rule.
 */
GroundProbePlaneRecord *fn_800CA310(void *node, Vec *ptA, Vec *delta, Vec *outHit) {
    u8 *self = (u8 *) node;
    u8 *vertexTable = *(u8 **) (self + 0x2d4);
    u8 *recA;
    u8 *recB;
    s32 i, count;

    count = *(u16 *) (self + 0x48);
    recA = *(u8 **) (self + 0x4c);
    for (i = 0; i < count; i++, recA += 0x20) {
        GroundProbePlaneRecord *r = (GroundProbePlaneRecord *) recA;
        f32 *v0, *v1, *v2;
        f32 *proj;
        Vec projVec;
        f32 t;
        s32 axis, axisA, axisB;
        f32 anx, any, anz;

        {
            register void *pDelta = (void *) delta;
            register void *pRecord = (void *) r;
            register f32 dotND, normXY, scratch, normZW;
            f32 dnd;

            ASM {
                GROUND_PROBE_DOT_NORMAL_DELTA(pDelta, pRecord, dotND, normXY, scratch, normZW)
            }
            dnd = dotND;

            if (PsAbs(dnd) < lbl_8029F130) {
                continue;
            }
            if (dnd > lbl_8029F120) {
                continue;
            }

            {
                register void *pPtA = (void *) ptA;
                register f32 tt, s1, s2;

                ASM {
                    GROUND_PROBE_RAY_PLANE_T_FINISH(pPtA, pRecord, dotND, tt, normXY, normZW, s1, s2)
                }

                if (tt < lbl_8029F134) {
                    continue;
                }
                if (tt > lbl_8029F138) {
                    continue;
                }
                t = tt;
            }
        }

        v0 = GetVertexPos(vertexTable, r->vtxIndex[0]);
        v1 = GetVertexPos(vertexTable, r->vtxIndex[1]);
        v2 = GetVertexPos(vertexTable, r->vtxIndex[2]);

        projVec.x = ptA->x + t * delta->x;
        projVec.y = ptA->y + t * delta->y;
        projVec.z = ptA->z + t * delta->z;
        proj = (f32 *) &projVec;

        anx = PsAbs(r->normal.x);
        any = PsAbs(r->normal.y);
        anz = PsAbs(r->normal.z);
        if (anx > any) {
            axis = (anx <= anz) ? 2 : 0;
        } else {
            axis = (any <= anz) ? 2 : 1;
        }
        if (((f32 *) &r->normal)[axis] > lbl_8029F120) {
            axisA = lbl_8029BDE0[axis * 2 + 0];
            axisB = lbl_8029BDE0[axis * 2 + 1];
        } else {
            axisA = lbl_8029BDE0[axis * 2 + 1];
            axisB = lbl_8029BDE0[axis * 2 + 0];
        }

        /* edge v2->v0 vs (proj - v2) */
        if ((v0[axisA] - v2[axisA]) * (proj[axisB] - v2[axisB]) -
            (v0[axisB] - v2[axisB]) * (proj[axisA] - v2[axisA]) > lbl_8029F130) {
            continue;
        }
        /* edge v0->v1 vs (proj - v0) */
        if ((v1[axisA] - v0[axisA]) * (proj[axisB] - v0[axisB]) -
            (v1[axisB] - v0[axisB]) * (proj[axisA] - v0[axisA]) > lbl_8029F130) {
            continue;
        }
        /* edge v1->v2 vs (proj - v1) */
        if ((v2[axisA] - v1[axisA]) * (proj[axisB] - v1[axisB]) -
            (v2[axisB] - v1[axisB]) * (proj[axisA] - v1[axisA]) > lbl_8029F130) {
            continue;
        }

        *outHit = projVec;
        return r;
    }

    count = *(u16 *) (self + 0x4a);
    recB = *(u8 **) (self + 0x50);
    for (i = 0; i < count; i++, recB += 0x20) {
        GroundProbePlaneRecord *r = (GroundProbePlaneRecord *) recB;
        f32 *v0, *v1, *v2, *v3;
        f32 *proj;
        Vec projVec;
        f32 t;
        s32 axis, axisA, axisB;
        f32 anx, any, anz;
        s32 quadFailed;

        {
            register void *pDelta = (void *) delta;
            register void *pRecord = (void *) r;
            register f32 dotND, normXY, scratch, normZW;
            f32 dnd;

            ASM {
                GROUND_PROBE_DOT_NORMAL_DELTA(pDelta, pRecord, dotND, normXY, scratch, normZW)
            }
            dnd = dotND;

            if (PsAbs(dnd) < lbl_8029F130) {
                continue;
            }
            if (dnd > lbl_8029F120) {
                continue;
            }

            {
                register void *pPtA = (void *) ptA;
                register f32 tt, s1, s2;

                ASM {
                    GROUND_PROBE_RAY_PLANE_T_FINISH(pPtA, pRecord, dotND, tt, normXY, normZW, s1, s2)
                }

                if (tt < lbl_8029F134) {
                    continue;
                }
                if (tt > lbl_8029F138) {
                    continue;
                }
                t = tt;
            }
        }

        v0 = GetVertexPos(vertexTable, r->vtxIndex[0]);
        v1 = GetVertexPos(vertexTable, r->vtxIndex[1]);
        v2 = GetVertexPos(vertexTable, r->vtxIndex[2]);
        v3 = GetVertexPos(vertexTable, r->vtxIndex[3]);

        projVec.x = ptA->x + t * delta->x;
        projVec.y = ptA->y + t * delta->y;
        projVec.z = ptA->z + t * delta->z;
        proj = (f32 *) &projVec;

        anx = PsAbs(r->normal.x);
        any = PsAbs(r->normal.y);
        anz = PsAbs(r->normal.z);
        if (anx > any) {
            axis = (anx <= anz) ? 2 : 0;
        } else {
            axis = (any <= anz) ? 2 : 1;
        }
        if (((f32 *) &r->normal)[axis] > lbl_8029F120) {
            axisA = lbl_8029BDE0[axis * 2 + 0];
            axisB = lbl_8029BDE0[axis * 2 + 1];
        } else {
            axisA = lbl_8029BDE0[axis * 2 + 1];
            axisB = lbl_8029BDE0[axis * 2 + 0];
        }

        quadFailed = 0;
        {
            f32 *verts[4];
            f32 *prev;
            s32 k;

            verts[0] = v0;
            verts[1] = v1;
            verts[2] = v2;
            verts[3] = v3;
            prev = v3;

            for (k = 0; k < 2 && !quadFailed; k++) {
                f32 *next = verts[k * 2];

                if ((next[axisA] - prev[axisA]) * (proj[axisB] - prev[axisB]) -
                    (next[axisB] - prev[axisB]) * (proj[axisA] - prev[axisA]) > lbl_8029F130) {
                    quadFailed = 1;
                    break;
                }
                prev = next;
                next = verts[k * 2 + 1];

                if ((next[axisA] - prev[axisA]) * (proj[axisB] - prev[axisB]) -
                    (next[axisB] - prev[axisB]) * (proj[axisA] - prev[axisA]) > lbl_8029F130) {
                    quadFailed = 1;
                    break;
                }
                prev = next;
            }
        }

        if (!quadFailed) {
            *outHit = projVec;
            return r;
        }

        if (r->quadFallbackFlags & 1) {
            Vec buf;
            f32 *bufN = (f32 *) &buf;
            s32 hitSub = 0;

            ComputeTriangleNormal(&buf, v1, v2, v3);

            {
                register void *pDelta = (void *) delta;
                register void *pBuf = (void *) &buf;
                register f32 dotND, bufXY, scratch, bufZW;
                f32 dnd;

                ASM {
                    GROUND_PROBE_DOT_BUF_DELTA(pDelta, pBuf, dotND, bufXY, scratch, bufZW)
                }
                dnd = dotND;

                if (!(PsAbs(dnd) < lbl_8029F130) && !(dnd > lbl_8029F120)) {
                    register void *pPtA = (void *) ptA;
                    register void *pV1 = (void *) v1;
                    register f32 tt, ra, rb, rc, rd;

                    ASM {
                        GROUND_PROBE_RAY_TRI_T_FINISH(pPtA, pV1, dotND, tt, bufXY, bufZW, ra, rb, rc, rd)
                    }

                    if (tt >= lbl_8029F134 && tt <= lbl_8029F138) {
                        projVec.x = ptA->x + tt * delta->x;
                        projVec.y = ptA->y + tt * delta->y;
                        projVec.z = ptA->z + tt * delta->z;

                        anx = PsAbs(bufN[0]);
                        any = PsAbs(bufN[1]);
                        anz = PsAbs(bufN[2]);
                        if (anx > any) {
                            axis = (anx <= anz) ? 2 : 0;
                        } else {
                            axis = (any <= anz) ? 2 : 1;
                        }
                        if (bufN[axis] > lbl_8029F120) {
                            axisA = lbl_8029BDE0[axis * 2 + 0];
                            axisB = lbl_8029BDE0[axis * 2 + 1];
                        } else {
                            axisA = lbl_8029BDE0[axis * 2 + 1];
                            axisB = lbl_8029BDE0[axis * 2 + 0];
                        }

                        if (!((v1[axisA] - v3[axisA]) * (proj[axisB] - v3[axisB]) -
                              (v1[axisB] - v3[axisB]) * (proj[axisA] - v3[axisA]) > lbl_8029F130) &&
                            !((v2[axisA] - v1[axisA]) * (proj[axisB] - v1[axisB]) -
                              (v2[axisB] - v1[axisB]) * (proj[axisA] - v1[axisA]) > lbl_8029F130) &&
                            !((v3[axisA] - v2[axisA]) * (proj[axisB] - v2[axisB]) -
                              (v3[axisB] - v2[axisB]) * (proj[axisA] - v2[axisA]) > lbl_8029F130)) {
                            hitSub = 1;
                        }
                    }
                }
            }

            if (!hitSub) {
                ComputeTriangleNormal(&buf, v3, v0, v1);

                {
                    register void *pDelta = (void *) delta;
                    register void *pBuf = (void *) &buf;
                    register f32 dotND, bufXY, scratch, bufZW;
                    f32 dnd;

                    ASM {
                        GROUND_PROBE_DOT_BUF_DELTA(pDelta, pBuf, dotND, bufXY, scratch, bufZW)
                    }
                    dnd = dotND;

                    if (!(PsAbs(dnd) < lbl_8029F130) && !(dnd > lbl_8029F120)) {
                        register void *pPtA = (void *) ptA;
                        register void *pV0 = (void *) v0;
                        register f32 tt, ra, rb, rc, rd;

                        ASM {
                            GROUND_PROBE_RAY_TRI_T_FINISH(pPtA, pV0, dotND, tt, bufXY, bufZW, ra, rb, rc, rd)
                        }

                        if (tt >= lbl_8029F134 && tt <= lbl_8029F138) {
                            projVec.x = ptA->x + tt * delta->x;
                            projVec.y = ptA->y + tt * delta->y;
                            projVec.z = ptA->z + tt * delta->z;

                            anx = PsAbs(bufN[0]);
                            any = PsAbs(bufN[1]);
                            anz = PsAbs(bufN[2]);
                            if (anx > any) {
                                axis = (anx <= anz) ? 2 : 0;
                            } else {
                                axis = (any <= anz) ? 2 : 1;
                            }
                            if (bufN[axis] > lbl_8029F120) {
                                axisA = lbl_8029BDE0[axis * 2 + 0];
                                axisB = lbl_8029BDE0[axis * 2 + 1];
                            } else {
                                axisA = lbl_8029BDE0[axis * 2 + 1];
                                axisB = lbl_8029BDE0[axis * 2 + 0];
                            }

                            if (!((v3[axisA] - v1[axisA]) * (proj[axisB] - v1[axisB]) -
                                  (v3[axisB] - v1[axisB]) * (proj[axisA] - v1[axisA]) > lbl_8029F130) &&
                                !((v0[axisA] - v3[axisA]) * (proj[axisB] - v3[axisB]) -
                                  (v0[axisB] - v3[axisB]) * (proj[axisA] - v3[axisA]) > lbl_8029F130) &&
                                !((v1[axisA] - v0[axisA]) * (proj[axisB] - v0[axisB]) -
                                  (v1[axisB] - v0[axisB]) * (proj[axisA] - v0[axisA]) > lbl_8029F130)) {
                                hitSub = 1;
                            }
                        }
                    }
                }
            }

            if (hitSub) {
                *outHit = projVec;
                return r;
            }
        }
    }

    return NULL;
}
