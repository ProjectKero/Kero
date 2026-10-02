#include <dolphin/types.h>
#include "game/TransformPoints.h"
#include "game/TestSweepVsFacePlaneAndPolygonAlt.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/Scene.h"
#include "game/SweepQueryContext.h"
#include "game/AlignedMtx44.h"
#include "game/TestSweepVsFaceMesh.h"
#include "game/PsVec.h"

/* game/TestSweepVsFacePlaneAndPolygonAlt.c, now decompiled - note its own 2nd/4th params are
 * the face index list and face normal respectively, i.e. `face`/`faceNormal`
 * play SWAPPED roles here versus AccumulateSweepAgainstFaceRecordList.c's call into TestSweepVsFacePlaneAndPolygon. */

/**
 * @note Address: 0x800B3C44
 * @note Size: 0x108
 * @note Match: 100% (fuzzy)
 *
 * Sibling of game/AccumulateSweepAgainstFaceRecordList.c - same walk over
 * a collision face mesh's normals and length-prefixed face index lists,
 * but calls TestSweepVsFacePlaneAndPolygonAlt per face instead of
 * TestSweepVsFacePlaneAndPolygon, and returns as soon as any face matches (no
 * accumulation pass). If `shape` is NULL, uses `b`'s own shape (its
 * `+0x14` u16 indexes g_scene->shapeTable) - otherwise uses it
 * directly, so callers can either pass a resolved shape or let this
 * function resolve one from a record. Builds an orientation matrix from
 * `b` via BuildNodeWorldToLocalMtx, transforms `ctx->srcPoints[2]` into
 * `ctx->transformedPoints[2]` via the confirmed 4-arg TransformPoints,
 * then stores their delta (transformedPoints[1] - transformedPoints[0])
 * into `ctx->delta` - the same real `SweepQueryContext` (see
 * include/game/SweepQueryContext.h) every other consumer in this
 * cluster shares; `a` here is built the same way by an as-yet-
 * unidentified caller. Matching (verified via elfutil.py rawdiff: obj vs
 * src IDENTICAL) - converting the raw offset casts to real
 * `SweepQueryContext*` field access reproduces the exact same bytes,
 * confirmed 2026-09-19, PROVIDED the parameter itself is retyped
 * directly (`SweepQueryContext *ctx`) rather than kept as `void*` with a
 * separate `u8*` alias local - the alias costs a real extra `mr`
 * register copy retail doesn't have (see the register-tiebreak skill's
 * own parameter-vs-local retype lever). Fixed 2026-09-04 from a genuine 36-diff/4-byte-short
 * residual (target 264 bytes, base 260) via two real source-shape
 * changes, not a register-tie-break perturbation: (1) `faceNormal`/`face` are
 * computed from one shared `tmp = vertices + vertexCount` temporary
 * (`faceNormal = tmp; face = tmp + normalCount;`) instead of `face` being
 * computed from `faceNormal` directly - retail keeps the pre-`faceNormal` sum
 * alive in its own register and copies it into `faceNormal`'s register with an extra `mr`,
 * which is exactly the missing instruction/4 bytes; (2) the loop is a
 * `while` with `i++` written as its own statement between `faceNormal++`
 * and `face += ...` (not a `for`'s implicit increment), matching
 * retail's real relative order of those two independent updates.
 * Once the codegen shape matched, the remaining register-permutation
 * diffs (shape/i/face/faceNormal all sharing r26-r30 in a different order)
 * resolved by reordering the local declarations to `faceNormal, face,
 * vertices, i` - MWCC assigns saved registers r26-r31 by first-use scan
 * order over that list, and this ordering happens to reproduce retail's
 * exact assignment (vertices=r28 was already stable across every
 * permutation tried; shape/i/face/faceNormal were not).
 */
s32 TestSweepVsFaceMesh(SweepQueryContext *ctx, Actor *b, ShapeRecord *shape) {
    u8 *b1 = (u8 *) b;
    Vec *faceNormal;
    u16 *face;
    Vec *vertices;
    s32 i;
    AlignedMtx44 mtx;

    if (shape == NULL) {
        ShapeTable *table = g_scene->shapeTable;
        u16 idx = *(u16 *) (b1 + 0x14);
        shape = table->entries[idx].shape;
    }

    BuildNodeWorldToLocalMtx(mtx.m, b1);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);

    SubVec(&ctx->delta, &ctx->transformedPoints[1], &ctx->transformedPoints[0]);

    vertices = shape->faceMesh.vertices;
    {
        Vec *tmp = vertices + shape->faceMesh.vertexCount;
        faceNormal = tmp;
        face = (u16 *) (tmp + shape->faceMesh.normalCount);
    }

    i = 0;
    while (i < shape->faceMesh.faceCount) {
        u16 len;

        if (TestSweepVsFacePlaneAndPolygonAlt(ctx, face, vertices, faceNormal) != 0) {
            return 1;
        }

        len = *face;
        faceNormal++;
        i++;
        face += len + 1;
    }

    return 0;
}
