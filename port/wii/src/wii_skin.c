/* SkinShapePrimitive with the game's own paired-single loop.
 *
 * The game skins its characters on the CPU, every vertex of every frame,
 * in paired singles. tools/psasm.py can't carry those pairs from one asm
 * block to the next (GCC would drop their second halves between them), so
 * the Wii build otherwise runs this function's plain C version, which
 * costs a few times as much. This is the same loop as ShapeSkinning.c's
 * asm blocks, in one asm statement so the pairs stay in registers. */
#include "game/MathConstants.h"
#include "game/ModelExtraData.h"
#include "game/ShapeRecord.h"
#include "game/ShapeSkinning.h"

ShapeSkinVertex *__wrap_SkinShapePrimitive(ParsedBlobHeader *model, ModelExtraData *slot, ShapePrimitive *prim,
                                           Vec *bounds) {
    ShapeSkinVertex *src = (ShapeSkinVertex *) prim->vertices;
    ShapeSkinVertex *start = slot->vertexCursor;
    ShapeSkinVertex *dst = start;
    u32 left = prim->vertexCount;
    u16 *stream;
    u32 count, offset;
    f32 *bone;

    (void) model;
    slot->vertexCursor = start + prim->vertexCount;
    if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
        stream = (u16 *) ((u8 *) (src + prim->vertexCount) + prim->uvCount * 4);
    } else {
        stream = (u16 *) (src + prim->vertexCount);
    }

    /* f1/f2 hold the box's max (xy, z), f3/f4 its min, f5-f8 the vertex's
     * position and normal; GQR6 reads and writes s16 with 14 fraction
     * bits. */
    __asm__ volatile(
        "mtspr    918, %[gqr]\n"
        "psq_l    1, 0(%[seed]), 0, 0\n"
        "psq_l    3, 8(%[seed]), 0, 0\n"
        "ps_mr    2, 1\n"
        "ps_mr    4, 3\n"
        "cmpwi    %[left], 0\n"
        "beq      9f\n"
        "1:\n"
        "lhz      %[count], 0(%[stream])\n"
        "addi     %[stream], %[stream], 2\n"
        "ps_sub   5, 5, 5\n"
        "ps_sub   6, 6, 6\n"
        "ps_sub   7, 7, 7\n"
        "ps_sub   8, 8, 8\n"
        "cmpwi    %[count], 0\n"
        "beq      3f\n"
        "2:\n"
        "lhz      %[offset], 0(%[stream])\n"
        "slwi     %[offset], %[offset], 6\n"
        "add      %[bone], %[bones], %[offset]\n"
        "psq_l    11, 0(%[bone]), 0, 0\n"
        "psq_l    12, 8(%[bone]), 0, 0\n"
        "psq_l    13, 0x10(%[bone]), 0, 0\n"
        "psq_l    0, 0x18(%[bone]), 0, 0\n"
        "psq_l    14, 0x30(%[bone]), 0, 0\n"
        "psq_l    15, 0x38(%[bone]), 0, 0\n"
        "psq_l    16, 0(%[src]), 0, 0\n"
        "psq_l    17, 0xc(%[src]), 0, 6\n"
        "ps_madds0 9, 11, 16, 14\n"
        "ps_madds0 10, 12, 16, 15\n"
        "psq_l    14, 0x20(%[bone]), 0, 0\n"
        "ps_muls0 11, 11, 17\n"
        "psq_l    15, 0x28(%[bone]), 0, 0\n"
        "ps_muls0 12, 12, 17\n"
        "ps_madds1 9, 13, 16, 9\n"
        "ps_madds1 10, 0, 16, 10\n"
        "psq_l    16, 8(%[src]), 1, 0\n"
        "ps_madds1 11, 13, 17, 11\n"
        "ps_madds1 12, 0, 17, 12\n"
        "psq_l    17, 0x10(%[src]), 1, 6\n"
        "ps_madds0 9, 14, 16, 9\n"
        "ps_madds0 10, 15, 16, 10\n"
        "ps_madds0 11, 14, 17, 11\n"
        "ps_madds0 12, 15, 17, 12\n"
        "psq_l    16, 2(%[stream]), 1, 6\n"
        "ps_madds0 5, 9, 16, 5\n"
        "ps_madds0 6, 10, 16, 6\n"
        "ps_madds0 7, 11, 16, 7\n"
        "ps_madds0 8, 12, 16, 8\n"
        "addi     %[stream], %[stream], 4\n"
        "addic.   %[count], %[count], -1\n"
        "bne      2b\n"
        "3:\n"
        "psq_st   5, 0(%[dst]), 0, 0\n"
        "psq_st   6, 8(%[dst]), 1, 0\n"
        "psq_st   7, 0xc(%[dst]), 0, 6\n"
        "psq_st   8, 0x10(%[dst]), 1, 6\n"
        "ps_sub   18, 3, 5\n"
        "ps_sub   19, 4, 6\n"
        "ps_sel   3, 18, 5, 3\n"
        "ps_sel   4, 19, 6, 4\n"
        "ps_sub   18, 1, 5\n"
        "ps_sub   19, 2, 6\n"
        "ps_sel   1, 18, 1, 5\n"
        "ps_sel   2, 19, 2, 6\n"
        "addi     %[src], %[src], 0x14\n"
        "addi     %[dst], %[dst], 0x14\n"
        "addic.   %[left], %[left], -1\n"
        "bne      1b\n"
        "9:\n"
        "psq_st   3, 0(%[out]), 0, 0\n"
        "psq_st   4, 8(%[out]), 1, 0\n"
        "psq_st   1, 0xc(%[out]), 0, 0\n"
        "psq_st   2, 0x14(%[out]), 1, 0\n"
        : [src] "+b"(src), [dst] "+b"(dst), [stream] "+b"(stream), [left] "+r"(left), [count] "=&r"(count),
          [offset] "=&r"(offset), [bone] "=&b"(bone)
        : [gqr] "r"(0x0E070E07u), [seed] "b"(g_emptyBoundsSeed), [bones] "r"(g_boneMatrices), [out] "b"(bounds)
        : "cr0", "memory", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12",
          "fr13", "fr14", "fr15", "fr16", "fr17", "fr18", "fr19");
    return start;
}
