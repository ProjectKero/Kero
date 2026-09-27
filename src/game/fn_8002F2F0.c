#include <dolphin/types.h>
#include "game/fn_8002F2F0.h"

extern f32 lbl_8029C004[4]; /* -FLT_MAX x4, shared "empty AABB" seed - same
                              * constant game/BlendVertexSkinningWeights.c's
                              * own running min/max fold already documents
                              * (including its "min side stays stuck at
                              * -FLT_MAX forever" quirk, reproduced here too
                              * since that file confirms it's retail's real,
                              * accepted behaviour, not a transcription bug). */

/**
 * @note Address: 0x8002F2F0
 * @note Size: 0x1B4
 * @note Match: 3% (7/215 instructions, rough instruction-diff measure -
 * see the NonMatching paragraph below: a deliberate scalar-C-for-
 * paired-single-SIMD rewrite, same accepted tradeoff as game/
 * BlendVertexSkinningWeights.c's own documented precedent)
 *
 * First-time decompile of a previously fully-unclaimed gap. Only caller is
 * game/RenderSlotItems.c's MaybeFlushRenderSlotItems, which passes a raw
 * pointer (cast to `s32`) as `a`, and 2 parallel per-record vertex arrays
 * (`b`/`c`, the "current" and "target" states of the same render-slot item)
 * plus a blend factor `d` in `[0, 1]`.
 *
 * At the extremes (`d <= 0.0f` / `d >= 1.0f`), skips the blend entirely and
 * just returns a pointer to `b`'s or `c`'s own vertex array (`+0x30`) - no
 * write to `a` happens in either case, and the caller only ever uses the
 * return value as an opaque "draw handle" (see its own `fn_8002F2F0` call
 * site comment), never dereferences it, so this project treats it as an
 * `s32` per the header's existing signature rather than switching it to a
 * real pointer type.
 *
 * Otherwise, blends every vertex of `b`'s and `c`'s own `+0x30` array
 * (count from `b`'s own `+0x1c` u16, re-read fresh every iteration - same
 * "never cache a live count" idiom as game/UpdateCorridorFollowMovementStates.c)
 * into the buffer at `a`: each vertex is a Vec3 float position (`+0x0`)
 * plus a Vec3 packed-s16-fixed14 normal (`+0xc`, GQR6-quantized scale 14,
 * i.e. `real = raw / 16384.0f` - same encoding
 * game/BlendVertexSkinningWeights.c's own `weightFixed` already documents,
 * confirmed via the identical `mtspr GQR6, 0x0E070E07` setup in this
 * function's only caller, RenderSlotItems.c's MaybeFlushRenderSlotItems).
 * Both fields use the exact same `a + t * (b - a)` lerp. Every blended
 * position is also folded into a running AABB (seeded from
 * `lbl_8029C004`, min/max per axis) written back into `b`'s own header at
 * `+0x0` (min) / `+0x10` (max) once the loop finishes - `b` is mutated in
 * place as a side effect, `a`'s buffer is the only place the blended
 * per-vertex data itself ends up.
 *
 * `b->0xc` bit 0x2 selects one of 2 near-identical unrolled loop bodies:
 * clear -> 0x14-byte stride, position+normal only; set -> 0x18-byte
 * stride, same position+normal blend PLUS a verbatim 4-byte int copied
 * from `+0x14` (untouched, not blended) - real meaning of that extra
 * field and the stride-selector bit are not independently confirmed.
 *
 * NonMatching first pass: control flow/field offsets/callee-free math
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8002F2F0_text.s). The min/max fold is
 * written as plain scalar C (not transcribed as inline paired-single asm)
 * per the same established tradeoff game/BlendVertexSkinningWeights.c's
 * own doc comment already uses for this exact idiom - not expected to
 * byte-match on its own.
 */
s32 fn_8002F2F0(s32 a, void *b, void *c, f32 d) {
    u8 *bb = (u8 *) b;
    u8 *cc = (u8 *) c;

    if (d <= 0.0f) {
        return (s32) (bb + 0x30);
    }
    if (d >= 1.0f) {
        return (s32) (cc + 0x30);
    }

    {
        u8 *dst = (u8 *) a;
        u8 *srcA = bb + 0x30;
        u8 *srcB = cc + 0x30;
        s32 stride = (*(u16 *) (bb + 0xc) & 2) ? 0x18 : 0x14;
        f32 minX = lbl_8029C004[2], minY = lbl_8029C004[3], minZ = lbl_8029C004[2];
        f32 maxX = lbl_8029C004[0], maxY = lbl_8029C004[1], maxZ = lbl_8029C004[0];
        s32 i;

        for (i = 0; i < (s32) *(u16 *) (bb + 0x1c); i++) {
            f32 posX = *(f32 *) (srcA + 0x0);
            f32 posY = *(f32 *) (srcA + 0x4);
            f32 posZ = *(f32 *) (srcA + 0x8);
            f32 tgtX = *(f32 *) (srcB + 0x0);
            f32 tgtY = *(f32 *) (srcB + 0x4);
            f32 tgtZ = *(f32 *) (srcB + 0x8);
            f32 lerpX = posX + d * (tgtX - posX);
            f32 lerpY = posY + d * (tgtY - posY);
            f32 lerpZ = posZ + d * (tgtZ - posZ);
            f32 nrmAX = *(s16 *) (srcA + 0xc) / 16384.0f;
            f32 nrmAY = *(s16 *) (srcA + 0xe) / 16384.0f;
            f32 nrmAZ = *(s16 *) (srcA + 0x10) / 16384.0f;
            f32 nrmBX = *(s16 *) (srcB + 0xc) / 16384.0f;
            f32 nrmBY = *(s16 *) (srcB + 0xe) / 16384.0f;
            f32 nrmBZ = *(s16 *) (srcB + 0x10) / 16384.0f;
            f32 lerpNX = nrmAX + d * (nrmBX - nrmAX);
            f32 lerpNY = nrmAY + d * (nrmBY - nrmAY);
            f32 lerpNZ = nrmAZ + d * (nrmBZ - nrmAZ);

            *(f32 *) (dst + 0x0) = lerpX;
            *(f32 *) (dst + 0x4) = lerpY;
            *(f32 *) (dst + 0x8) = lerpZ;
            *(s16 *) (dst + 0xc) = (s16) (lerpNX * 16384.0f);
            *(s16 *) (dst + 0xe) = (s16) (lerpNY * 16384.0f);
            *(s16 *) (dst + 0x10) = (s16) (lerpNZ * 16384.0f);

            if (stride == 0x18) {
                *(s32 *) (dst + 0x14) = *(s32 *) (srcA + 0x14);
            }

            if (lerpX < minX) { minX = lerpX; }
            if (lerpY < minY) { minY = lerpY; }
            if (lerpZ < minZ) { minZ = lerpZ; }
            if (lerpX > maxX) { maxX = lerpX; }
            if (lerpY > maxY) { maxY = lerpY; }
            if (lerpZ > maxZ) { maxZ = lerpZ; }

            dst += stride;
            srcA += stride;
            srcB += stride;
        }

        *(f32 *) (bb + 0x0) = minX;
        *(f32 *) (bb + 0x4) = minY;
        *(f32 *) (bb + 0x8) = minZ;
        *(f32 *) (bb + 0x10) = maxX;
        *(f32 *) (bb + 0x14) = maxY;
        *(f32 *) (bb + 0x18) = maxZ;
    }

    return a;
}
