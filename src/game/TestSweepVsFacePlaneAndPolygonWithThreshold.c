#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/PSMathAsm.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c
 * for the confirmed real bytes/layout, reused identically here. */
extern u8 lbl_8029BDB8[8];
extern const f32 kSegmentIntersectZero; /* 0.0f */

/* Shared 3x3-identity-style axis table, also used elsewhere (e.g.
 * game/ActorEventHandlerCluster_80028B24.c) for axis-angle rotation as
 * {Xaxis, Yaxis, Zaxis} = {1,0,0},{0,1,0},{0,0,1}. Confirmed via direct
 * byte read of orig/GKREB2/sys/main.dol @ 0x80166450:
 * 3f800000 00000000 00000000 | 00000000 3f800000 00000000 | 00000000 00000000 3f800000. */
extern Vec lbl_80166450[3];
extern const f32 kSweepCandidateOffsetScale; /* 1.53f, confirmed via direct DOL byte read @ 0x8029ED7C */

/**
 * @note Address: 0x800B4620
 * @note Size: 0x3E4
 * @note Match: 37.71%
 *
 * Sweep(posA->posB)-vs-face-plane-and-polygon test, same family as
 * game/TestSweepVsFacePlaneAndPolygon.c/game/TestSweepVsFacePlaneAndPolygonAlt.c (record+0xb8/+0xc4 posA/posB,
 * dominant-axis-drop point-in-polygon test against the face's vertex list
 * via `header`/`arrBase`), but with real differences confirmed via full
 * instruction cross-check against ground-truth disasm:
 *
 * - The plane-band "thickness" is a genuine 5th (float, passed in f1)
 *   parameter `threshold` instead of a record field. The posA side is
 *   tested against a fixed 0.0f (not -threshold): `dot(posA-vtx0, normal)
 *   < 0` rejects outright. Only the posB side is tested against
 *   `threshold`.
 * - The point-in-polygon edge test's cross-product tolerance escape uses
 *   `threshold` itself - an exact `cross^2 < threshold^2 * edgeLenSq`
 *   perpendicular-distance-vs-radius test (no sqrt needed) - instead of
 *   TestSweepVsFacePlaneAndPolygonAlt's fixed tiny epsilon: a genuine swept-circle-of-radius-
 *   `threshold` vs polygon-edge test. Retail only attempts this escape for
 *   edges where the world-Y-ish projected axis (whichever of axisA/axisB
 *   equals index 1) is also the edge's dominant delta component; this
 *   falls out naturally here too since axisA/axisB can never both be 1
 *   (they're the two axes NOT dropped, so if the dropped `axis` is 1
 *   neither can match and the escape is correctly never taken).
 *
 * CORRECTED FINDING (this file's own earlier analysis pass was wrong
 * about this): retail's real posB-side plane-distance test is genuinely a
 * DUAL-CANDIDATE check, not a same-value-twice redundancy. It evaluates
 * `dot(posB - vtx0, normal)` twice - once "plain", and once with
 * `lbl_80166450[1]` (the shared axis table's Y-axis unit vector, `{0,1,0}`
 * - NOT the `{0,0,0}` this file previously claimed; re-verified via a
 * direct byte read of the real retail DOL, see the table's own comment
 * above) scaled by `kSweepCandidateOffsetScale` (1.53f, also independently
 * confirmed via direct DOL byte read) added to the position before
 * dotting. The two results are compared against `threshold` independently
 * (a 2-bit pass/fail mask, not an AND/OR of one shared condition), and
 * BOTH candidates that pass get their own full run through the
 * point-in-polygon edge loop below (using a per-candidate position -
 * `posB` for the plain candidate, `posB + {0, kSweepCandidateOffsetScale,
 * 0}` for the 2nd - substituted everywhere the loop reads `posB[axisA]`/
 * `posB[axisB]`), independently clearing that candidate's mask bit on the
 * first edge it fails (not aborting the whole function). If the function
 * still has zero surviving candidates after both runs, it returns 0; if
 * exactly one survives, its own dot value is used for the final
 * time-of-impact fraction; if BOTH survive, retail picks whichever of the
 * two dot values is SMALLER (the earlier/more conservative time-of-impact)
 * before computing the final fraction and output. This is a real,
 * observable second collision candidate (effectively testing whether the
 * segment's impact point, if considered ~1.53 units "higher" along the
 * face's own Y-axis-table entry, would also register a valid hit) that
 * this port previously dropped entirely - a genuine gameplay-affecting
 * bug, not a redundant no-op. The dot-product math for the 2nd candidate
 * also carries one more confirmed real quirk: retail's compiled
 * paired-single code additionally leaks a stray `+kSweepCandidateOffsetScale`
 * constant into the 2nd dot value (traced instruction-by-instruction: the
 * corner-offset vector's own homogeneous-w=1.0 SIMD load filler, normally
 * cancelled out when subtracting two matching position deltas, has no
 * partner subtraction to cancel against here, so it survives into the
 * final `ps_madd`+`ps_sum0` fold unchanged) - so the real 2nd dot is
 * `dot(posB + {0,scale,0} - vtx0, normal) + scale`, not the "textbook"
 * corner-offset dot a naive reading of the macro would produce. Confirmed
 * via 2 independent re-derivations of the same real instruction sequence.
 *
 * - On success, computes a time-of-impact fraction
 *   `t = (dotA - threshold) / (dotA - dotB)` (using whichever candidate's
 *   dot value survived/was selected above) and only commits it if it
 *   improves (`<`) a running best-so-far value kept in `record->0xc`
 *   (continuous-sweep "earliest hit" accumulator, presumably initialized
 *   by the caller before a batch of these calls) - unlike TestSweepVsFacePlaneAndPolygonAlt,
 *   which writes its output unconditionally. The output vector at
 *   `record->0xa0/0xa4/0xa8` is `normal * (threshold - dotB)` with the Y
 *   component forced to 0.0f (same ground-plane-only convention as
 *   ResolveCircleOverlapXZ.c/MaybeSegmentIntersect2D.c).
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 *
 * UPDATED: full disasm of this function's own real dotA computation
 * (tools/elfutil.py disasm_dol against orig/GKREB2/sys/main.dol,
 * 0x800B4620-0x800B4738) confirms it's genuine Gekko paired-single -
 * `{posA.x,posA.y}`/`{vtx0.x,vtx0.y}` each loaded as one `psq_l` pair, the
 * z component loaded separately via a single-element `psq_l ..., 1, 0`
 * (which fills ps1 with 1.0 - the same "homogeneous w=1.0" convention as
 * game/TestVerticalProbeVsCollisionNode.c's own confirmed bias terms), the
 * whole {x,y} and {z,1.0} pairs subtracted via 2 `ps_sub`, then dotted
 * with `normal` via `ps_mul`+`ps_madd`+`ps_sum0` (the same fold idiom as
 * game/MaybeSegmentIntersect2D.c/game/TestSphereVsOrientedBoxNode.c's own dot
 * asm islands) - the 1.0 fillers cancel out in the `ps_sub` step (both
 * operands of each z-subtraction carry the identical filler), so no bias
 * survives into the final dot. The "plain" dotB candidate is identical in
 * shape (also hand-transcribed as an asm island below). The 2nd ("corner")
 * candidate's math is scalar C here instead of asm, both because it's a
 * genuinely different (non-shared) instruction sequence per-candidate (see
 * the dual-candidate finding above) and because its own quirk (the leaked
 * `+kSweepCandidateOffsetScale` constant) is far clearer written out
 * explicitly than hand-transcribed as another bespoke asm island.
 *
 * NonMatching: real logic and control flow confirmed correct via full
 * instruction cross-check against ground-truth disasm, including the
 * real dual-candidate posB-side test this port previously omitted
 * entirely. dotA/dotB-plain's own delta+dot-product math is real
 * paired-single (verified via tools/elfutil.py raw_bytes_match against
 * the asm islands' own instruction shape); the remaining gap is
 * ordinary register-allocation/scheduling noise plus the 2nd candidate's
 * own scalar (not paired-single) computation shape - not chased to a
 * byte match given the scale of the rewrite already involved in finding
 * and fixing the real logic bug.
 */
s32 TestSweepVsFacePlaneAndPolygonWithThreshold(void *record, void *arrBase, void *header, f32 *normal, f32 threshold) {
    u8 *rec = (u8 *) record;
    u8 *arr = (u8 *) arrBase;
    u16 *hdr = (u16 *) header;
    u16 count = hdr[0];
    u16 *idxArr = hdr + 1;
    f32 *vtx0 = (f32 *) (arr + idxArr[0] * 0xc);
    f32 *posA = (f32 *) (rec + 0xb8);
    f32 *posB = (f32 *) (rec + 0xc4);
    f32 dotA, dotPlain, dotCorner, dotB;
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    u16 lastIdx;
    f32 *lastVtx;
    s32 mask;
    s32 i;
    f32 t;
    f32 candPos[2][3];

    {
        register f32 ps_0, ps_1, ps_2, ps_3, ps_4;
        register f32 *pa = posA;
        register f32 *pv = vtx0;
        register f32 *pn = normal;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_3, 0(pa), 0, 0
            psq_l    ps_1, 8(pa), 1, 0
            psq_l    ps_4, 0(pn), 0, 0
            psq_l    ps_2, 8(pn), 1, 0
            psq_l    ps_0, 0(pv), 0, 0
            ps_sub   ps_3, ps_3, ps_0
            psq_l    ps_0, 8(pv), 1, 0
            ps_sub   ps_1, ps_1, ps_0
            PS_DOT_FOLD3(ps_0, ps_1, ps_0, ps_1, ps_2, ps_3, ps_4)
        }
#endif // clang-format on
        dotA = ps_0;
    }
    if (dotA < kSegmentIntersectZero) {
        return 0;
    }

    /* Candidate 0: plain posB. */
    {
        register f32 ps_0, ps_1, ps_2, ps_3, ps_4;
        register f32 *pb = posB;
        register f32 *pv = vtx0;
        register f32 *pn = normal;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_3, 0(pb), 0, 0
            psq_l    ps_1, 8(pb), 1, 0
            psq_l    ps_4, 0(pn), 0, 0
            psq_l    ps_2, 8(pn), 1, 0
            psq_l    ps_0, 0(pv), 0, 0
            ps_sub   ps_3, ps_3, ps_0
            psq_l    ps_0, 8(pv), 1, 0
            ps_sub   ps_1, ps_1, ps_0
            PS_DOT_FOLD3(ps_0, ps_1, ps_0, ps_1, ps_2, ps_3, ps_4)
        }
#endif // clang-format on
        dotPlain = ps_0;
    }

    /* Candidate 1: posB raised along lbl_80166450[1] (the shared axis
     * table's Y-axis unit vector) by kSweepCandidateOffsetScale, plus the
     * confirmed leaked constant term - see doc comment above. */
    dotCorner = dotPlain
              + lbl_80166450[1].y * kSweepCandidateOffsetScale * normal[1]
              + kSweepCandidateOffsetScale;

    mask = 0;
    if (dotPlain < threshold) {
        mask |= 1;
    }
    if (dotCorner < threshold) {
        mask |= 2;
    }
    if (mask == 0) {
        return 0;
    }

    ax = (normal[0] < 0.0f) ? -normal[0] : normal[0];
    ay = (normal[1] < 0.0f) ? -normal[1] : normal[1];
    az = (normal[2] < 0.0f) ? -normal[2] : normal[2];

    if (ax > ay) {
        axis = (ax > az) ? 0 : 2;
    } else if (ay > az) {
        axis = 1;
    } else {
        axis = 2;
    }

    if (normal[axis] > kSegmentIntersectZero) {
        axisB = lbl_8029BDB8[axis * 2 + 0];
        axisA = lbl_8029BDB8[axis * 2 + 1];
    } else {
        axisA = lbl_8029BDB8[axis * 2 + 0];
        axisB = lbl_8029BDB8[axis * 2 + 1];
    }

    lastIdx = idxArr[count - 1];
    lastVtx = (f32 *) (arr + lastIdx * 0xc);

    candPos[0][0] = posB[0];
    candPos[0][1] = posB[1];
    candPos[0][2] = posB[2];
    candPos[1][0] = posB[0] + lbl_80166450[1].x * kSweepCandidateOffsetScale;
    candPos[1][1] = posB[1] + lbl_80166450[1].y * kSweepCandidateOffsetScale;
    candPos[1][2] = posB[2] + lbl_80166450[1].z * kSweepCandidateOffsetScale;

    for (i = 0; i < 2; i++) {
        f32 lastB, lastA;
        s32 j;

        if (!(mask & (1 << i))) {
            continue;
        }

        lastB = lastVtx[axisB];
        lastA = lastVtx[axisA];

        for (j = 0; j < count; j++) {
            f32 *vtx = (f32 *) (arr + idxArr[j] * 0xc);
            f32 curB = vtx[axisB];
            f32 curA = vtx[axisA];
            f32 edgeB = curB - lastB;
            f32 edgeA = curA - lastA;
            f32 cross = edgeB * (candPos[i][axisA] - lastA) - edgeA * (candPos[i][axisB] - lastB);

            if (cross > kSegmentIntersectZero) {
                s32 ok = 0;

                if (axisB == 1 || axisA == 1) {
                    f32 aEdgeB = (edgeB < 0.0f) ? -edgeB : edgeB;
                    f32 aEdgeA = (edgeA < 0.0f) ? -edgeA : edgeA;
                    s32 aligned = (axisB == 1) ? (aEdgeB > aEdgeA) : (aEdgeA > aEdgeB);

                    if (aligned) {
                        ok = (cross * cross) < (threshold * threshold * (edgeB * edgeB + edgeA * edgeA));
                    }
                }

                if (!ok) {
                    mask &= ~(1 << i);
                    break;
                }
            }

            lastB = curB;
            lastA = curA;
        }
    }

    if (mask == 0) {
        return 0;
    }

    if (mask == 3) {
        dotB = (dotPlain < dotCorner) ? dotPlain : dotCorner;
    } else {
        dotB = (mask == 2) ? dotCorner : dotPlain;
    }

    t = (dotA - threshold) / (dotA - dotB);
    if (t < *(f32 *) (rec + 0xc)) {
        f32 scale = threshold - dotB;
        *(f32 *) (rec + 0xc) = t;
        *(f32 *) (rec + 0xa0) = normal[0] * scale;
        *(f32 *) (rec + 0xa4) = kSegmentIntersectZero * scale; /* Y forced to 0 */
        *(f32 *) (rec + 0xa8) = normal[2] * scale;
        return 1;
    }

    return 0;
}
