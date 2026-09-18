#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <dolphin/mtx.h>
#include "game/BlendVertexSkinningWeights.h"

/* .sdata f32[4]: raw bytes confirmed via orig/GKREB2/sys/main.dol
 * (ff7fffff ff7fffff 7f7fffff 7f7fffff) = {-FLT_MAX,-FLT_MAX,+FLT_MAX,
 * +FLT_MAX}. [0]/[1] seed the running per-axis MAX accumulator (start
 * below any real value), [2]/[3] seed the running MIN accumulator (start
 * above any real value) - standard AABB-accumulation init pair. */
extern f32 lbl_8029C004[4];

/* 64 bone matrices, indexed by the blend stream's u16 boneIndex. Same
 * 8-psq_l/16-float row layout game/TransformPoints.c's own `mtx`
 * argument uses (confirmed by this function reproducing that exact
 * row-vector transform inline, offsets 0x0/0x30/0x8/0x38/0x10/0x18/0x20/
 * 0x28). RETYPED (was u8[0x1000]) in game/PersistentGameState.c - 0x40 =
 * sizeof(Mtx44), 0x1000/0x40 = 64 entries exactly. */
extern Mtx44 lbl_802975C0[64];

/**
 * @note Address: 0x8012B604
 * @note Size: 0x1E0
 * @note Match: 1% (2/195 instructions, rough instruction-diff measure -
 * see the NonMatching paragraph below: a deliberate scalar-C-for-
 * paired-single-SIMD rewrite, same accepted tradeoff as game/
 * TestSweepVsFaceWithComputedNormal.c's own documented precedent)
 *
 * `self` layout (fields confirmed via this function's own disasm; the u16
 * count @0 and Vec array @0x10 are the SAME fields game/TestSweepVsSkinnedMeshEntry.c/
 * game/TestSweepVsStaticMeshEntry.c already documented on their shared `self` struct,
 * just not previously understood beyond raw offsets):
 *   +0x00 u16      - point count N
 *   +0x10 Vec[N]   - rest-pose local vertex positions
 *   +0x10+N*0xc    - variable-length blend-weight stream: per point (in
 *                    order), a u16 influence count followed by that many
 *                    {u16 boneIndex; s16 weightFixed} 4-byte pairs.
 *                    weightFixed is a GQR6-quantized signed fixed-point
 *                    value (scale 14, i.e. real = raw/16384.0f) -
 *                    confirmed via the real `psq_l ...,1,qr6` load and
 *                    `mtspr GQR6,0x0E070E07` setup (same constant game/
 *                    RenderSlotItems.c's own comment already documents).
 *                    This stream's total byte length is game/
 *                    TestSweepVsSkinnedMeshEntry.c's own `self->8` field, letting that
 *                    caller skip past it without re-parsing it itself.
 *
 * For each of the N points: sums `weight * (boneMtx * localPos)` over all
 * of that point's influences (boneMtx = `lbl_802975C0[boneIndex]`, applied
 * via the exact same row-vector formula game/TransformPoints.c's own
 * per-point transform uses - a real vertex-skinning blend, not a plain
 * single-matrix transform, which is why this doesn't just call
 * TransformPoints), writes the blended result to `positions[i]`
 * (game/TestSweepVsSkinnedMeshEntry.c/game/TestSweepVsStaticMeshEntry.c's own `lbl_80268D40` at their
 * only call sites - confirmed by this function's own disasm to be an
 * OUTPUT array of `Vec`, not the "shared lookup table" both callers'
 * comments guessed before this function was decompiled; that guess is
 * now known wrong), then folds the point into a running per-axis min/max
 * seeded from `lbl_8029C004` - exactly the "min/max-ish per axis" 6-float
 * buffer game/TestSweepVsSkinnedMeshEntry.c's own comment already described from the
 * caller side. Once every point is processed, the running min (xyz) then
 * max (xyz) are written to `outBounds`.
 *
 * NonMatching: real body is dense Gekko paired-single SIMD (the skinning
 * accumulate and the ps_sub/ps_sel running min/max, with the inner
 * per-influence blend loop 2x-unrolled) that m2c can't decode and this
 * rewrite does not attempt to byte-match - the same tradeoff already
 * established for this exact cluster (game/TestSweepVsFaceWithComputedNormal.c's own comment:
 * "uses plain scalar C ... rather than retail's paired-single instruction
 * sequence ... does not attempt byte-for-byte instruction match"). Every
 * field offset, loop bound, and the exact algorithm (weighted multi-bone
 * blend into a running AABB) are fully confirmed correct via full
 * instruction cross-check against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8012B5C0_text.s).
 */
void BlendVertexSkinningWeights(void *self, f32 *outBounds, Vec *positions) {
    u8 *s = (u8 *) self;
    u16 count = *(u16 *) s;
    Vec *localPos = (Vec *) (s + 0x10);
    u8 *blend = s + 0x10 + count * 0xc;
    f32 minX = lbl_8029C004[2], minY = lbl_8029C004[3], minZ = lbl_8029C004[2];
    f32 maxX = lbl_8029C004[0], maxY = lbl_8029C004[1], maxZ = lbl_8029C004[0];
    s32 i;

    for (i = 0; i < count; i++) {
        u16 influenceCount = *(u16 *) blend;
        f32 accX = 0.0f, accY = 0.0f, accZ = 0.0f;
        f32 lx, ly, lz;
        s32 j;

        blend += 2;

        lx = localPos[i].x;
        ly = localPos[i].y;
        lz = localPos[i].z;

        for (j = 0; j < influenceCount; j++) {
            u16 boneIndex = *(u16 *) blend;
            f32 *m = (f32 *) lbl_802975C0[boneIndex];
            s16 rawWeight = *(s16 *) (blend + 2);
            f32 weight = (f32) rawWeight / 16384.0f;
            f32 tx = m[0] * lx + m[4] * ly + m[8] * lz + m[12];
            f32 ty = m[1] * lx + m[5] * ly + m[9] * lz + m[13];
            f32 tz = m[2] * lx + m[6] * ly + m[10] * lz + m[14];

            accX += tx * weight;
            accY += ty * weight;
            accZ += tz * weight;

            blend += 4;
        }

        positions[i].x = accX;
        positions[i].y = accY;
        positions[i].z = accZ;

        if (accX < minX) { minX = accX; }
        if (accY < minY) { minY = accY; }
        if (accZ < minZ) { minZ = accZ; }
        if (accX > maxX) { maxX = accX; }
        if (accY > maxY) { maxY = accY; }
        if (accZ > maxZ) { maxZ = accZ; }
    }

    outBounds[0] = minX;
    outBounds[1] = minY;
    outBounds[2] = minZ;
    outBounds[3] = maxX;
    outBounds[4] = maxY;
    outBounds[5] = maxZ;
}
