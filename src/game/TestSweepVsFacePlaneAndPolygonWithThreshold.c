#include <dolphin/types.h>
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

/**
 * @note Address: 0x800B4620
 * @note Size: 0x3E4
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
 * - On success, computes a time-of-impact fraction
 *   `t = (dotA - threshold) / (dotA - dotB)` and only commits it if it
 *   improves (`<`) a running best-so-far value kept in `record->0xc`
 *   (continuous-sweep "earliest hit" accumulator, presumably initialized
 *   by the caller before a batch of these calls) - unlike TestSweepVsFacePlaneAndPolygonAlt,
 *   which writes its output unconditionally. The output vector at
 *   `record->0xa0/0xa4/0xa8` is `normal * (threshold - dotB)` with the Y
 *   component forced to 0.0f (same ground-plane-only convention as
 *   fn_800B44E8.c/MaybeSegmentIntersect2D.c).
 * - Retail computes the posB-side plane distance via a shared paired-
 *   single macro parameterized by a per-corner offset vector read from a
 *   small rodata table at 0x80166450 - the macro is evaluated TWICE (once
 *   "plain", once with the corner offset added) and the result
 *   mask-tested per corner/candidate. This call site's corner offset is
 *   the table's {0.0f, 0.0f, 0.0f} entry (confirmed against the real
 *   rodata bytes), so both evaluations are always numerically identical -
 *   this rewrite computes the shared value once instead. Not a logic
 *   change: the retail redundancy is real but always a no-op at this
 *   call site (both mask bits always end up equal, so failing one
 *   candidate's polygon test always means the other identical candidate
 *   would fail too - returning 0 immediately here instead of finishing
 *   the redundant 2nd evaluation is behaviorally identical).
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 *
 * UPDATED: full disasm of this function's own real dotA/dotB computation
 * (tools/elfutil.py disasm_dol against orig/GKREB2/sys/main.dol,
 * 0x800B4620-0x800B4738) confirms both are genuine Gekko paired-single -
 * `{posA.x,posA.y}`/`{posB.x,posB.y}` and `{vtx0.x,vtx0.y}` each loaded as
 * one `psq_l` pair, the z component loaded separately via a single-element
 * `psq_l ..., 1, 0` (which fills ps1 with 1.0 - the same "homogeneous
 * w=1.0" convention as game/TestVerticalProbeVsCollisionNode.c's own confirmed bias terms), the
 * whole {x,y} and {z,1.0} pairs subtracted via 2 `ps_sub`, then dotted
 * with `normal` via `ps_mul`+`ps_madd`+`ps_sum0` (the same fold idiom as
 * game/MaybeSegmentIntersect2D.c/game/TestSphereVsOrientedBoxNode.c's own dot-product
 * asm islands) - the 1.0 fillers cancel out in the `ps_sub` step (both
 * operands of each z-subtraction carry the identical filler), so no bias
 * survives into the final dot. Both blocks hand-transcribed as asm
 * islands below (m2c can't decode ps_* math - see
 * kero_ps_math_asm_blocks memory), matching this project's established
 * convention.
 *
 * The "fold idiom" shared with those 2 files is specifically the minimal
 * 3-instruction `ps_mul`+`ps_madd`+`ps_sum0` horizontal-dot core, not the
 * full delta+dot block above: direct disasm cross-check (tools/elfutil.py
 * disasm_dol) confirms MaybeSegmentIntersect2D.c/TestSphereVsOrientedBoxNode.c's own dot
 * instances dot 2 ALREADY-AVAILABLE vectors directly (no preceding
 * `ps_sub` delta step), while both of THIS function's dot blocks compute
 * `dot(pos-vtx0, normal)` (2 `ps_sub`s first) - and this function's own
 * dotA delta is additionally kept live and reused by dotB's corner-offset
 * macro (see above), a cross-block register dependency a real standalone
 * shared function call couldn't reproduce. Confirmed NOT one common
 * callable function across the 3 files: left as 3 separate hand-
 * transcribed asm islands, each matching its own file's real instruction
 * order exactly (see game/HubTransitionUpdate.c's ScaleBoxAboutCenterAndDraw
 * comment for a directly-tested example of this same class of "looks
 * shareable, isn't" gotcha with a real MWCC compile+rebuild).
 *
 * The dotB side's real retail code is MORE than just this dot product,
 * though: retail's real posB-side plane-distance macro (see this file's
 * own note above) evaluates the SAME dot product TWICE - once "plain"
 * (posB itself) and once with a per-corner offset vector (read from the
 * shared rodata table at 0x80166450) added in via an extra `ps_madds0`
 * before the dot - then builds a 2-bit mask from comparing BOTH candidate
 * dots against `threshold`, and that mask (not a single pass/fail bit)
 * is what actually drives the point-in-polygon loop below: retail
 * re-evaluates the SAME per-corner-offset macro for EVERY polygon vertex
 * inside the loop (the real source of the loop's own `ps_madds0`
 * instructions at what's now `0x34(r1)`/`0x3c(r1)` in the disasm) and
 * clears whichever mask bit's candidate fails, only committing an output
 * once at least one candidate bit survives the whole loop. Confirmed via
 * direct disasm that THIS call site's corner-offset table entry really is
 * `{0.0f, 0.0f, 0.0f}` (matching the real rodata bytes), so the 2
 * candidates are always numerically identical here - the mask logic
 * always resolves to "both bits agree", which is exactly why a single
 * evaluation (kept below, now via the same real paired-single dot-product
 * instructions retail itself uses) is behaviorally identical to retail's
 * real dual-candidate machinery at this call site, without needing to
 * reproduce that machinery's own stack layout/mask bookkeeping (a
 * genuinely different, larger control-flow shape, not just an
 * instruction-selection gap - left as a documented, not-chased residual;
 * the point-in-polygon loop's own cross-product/tolerance-escape logic
 * past this point was already confirmed correct scalar C independently
 * of this).
 *
 * NonMatching: real logic and control flow confirmed correct via full
 * instruction cross-check against ground-truth disasm. dotA/dotB's own
 * delta+dot-product math is now real paired-single (verified via
 * tools/elfutil.py raw_bytes_match against the two asm islands' own
 * instruction shape); the remaining gap is the dual-candidate corner-
 * offset macro/mask machinery described above (a real, larger structural
 * difference, not chased) plus ordinary register-allocation/scheduling
 * noise in the surrounding scalar code.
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
    f32 dotA, dotB;
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    f32 lastB, lastA;
    u16 lastIdx;
    f32 *lastVtx;
    s32 i;
    f32 t;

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

    /* Real retail dotB is this same dot product evaluated TWICE (plain +
     * a per-corner rodata-table offset) with the 2 results mask-tested -
     * see this file's own top comment. This call site's corner offset is
     * confirmed {0,0,0}, so both evaluations are always numerically
     * identical; only the single (now real-paired-single) evaluation is
     * reproduced here. */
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
        dotB = ps_0;
    }
    if (dotB >= threshold) {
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
    lastB = lastVtx[axisB];
    lastA = lastVtx[axisA];

    for (i = 0; i < count; i++) {
        f32 *vtx = (f32 *) (arr + idxArr[i] * 0xc);
        f32 curB = vtx[axisB];
        f32 curA = vtx[axisA];
        f32 edgeB = curB - lastB;
        f32 edgeA = curA - lastA;
        f32 cross = edgeB * (posB[axisA] - lastA) - edgeA * (posB[axisB] - lastB);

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
                return 0;
            }
        }

        lastB = curB;
        lastA = curA;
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
