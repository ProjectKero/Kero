#include "game/BlendVertexSkinningWeights.h" // IWYU pragma: keep
#include "game/SkinnedMeshEntry.h" // IWYU pragma: keep
#include "game/PersistentGameState.h" // IWYU pragma: keep

/**
 * @note Address: 0x8012B604
 * @note Size: 0x1E0
 * @note Match: 100%
 *
 * Skins `self`'s points into `positions` and writes their bounding box to
 * `outBounds` (min xyz, then max xyz). Past `self`'s `vertexCount` local
 * positions is a blend stream: per point a u16 influence count, then that
 * many {u16 boneIndex; s16 weight} pairs, the weight fixed point with 14
 * fraction bits (read through GQR6). Each point is the weighted sum of
 * `g_boneMatrices[boneIndex]` applied to its local position. Hand-written
 * paired-single code (the influence loop unrolled by two).
 */
#ifdef __MWERKS__ // clang-format off
asm void BlendVertexSkinningWeights(SkinnedMeshEntry *entry, f32 *outBounds, Vec *positions) {
    // clang-format off
    nofralloc
    lhz        r0, 0x0(r3)
    lis        r6, 0xe07
    addi       r9, r3, 0x10
    mulli      r0, r0, 0xc
    addi       r6, r6, 0xe07
    add        r8, r3, r0
    mtspr      GQR6, r6
    la         r6, g_emptyBoundsSeed(r0)
    psq_l      f2, 0x0(r6), 0, 0
    li         r10, 0x0
    psq_l      f0, 0x8(r6), 0, 0
    addi       r8, r8, 0x10
    ps_mr      f3, f2
    ps_mr      f1, f0
    lis        r6, g_boneMatrices@ha
    addi       r6, r6, g_boneMatrices@l
    b          L_8012B7C4
L_8012B648:
    lhz        r7, 0x0(r8)
    ps_sub     f4, f4, f4
    ps_sub     f5, f5, f5
    addi       r8, r8, 0x2
    cmpwi      r7, 0x0
    ble        L_8012B790
    srwi.      r0, r7, 1
    mtctr      r0
    beq        L_8012B72C
L_8012B66C:
    lhz        r0, 0x0(r8)
    psq_l      f6, 0x0(r9), 0, 0
    slwi       r0, r0, 6
    add        r11, r6, r0
    psq_l      f7, 0x0(r11), 0, 0
    psq_l      f9, 0x30(r11), 0, 0
    psq_l      f8, 0x8(r11), 0, 0
    psq_l      f11, 0x38(r11), 0, 0
    ps_madds0  f7, f7, f6, f9
    psq_l      f9, 0x10(r11), 0, 0
    ps_madds0  f8, f8, f6, f11
    psq_l      f10, 0x18(r11), 0, 0
    ps_madds1  f7, f9, f6, f7
    psq_l      f9, 0x20(r11), 0, 0
    psq_l      f11, 0x28(r11), 0, 0
    ps_madds1  f8, f10, f6, f8
    psq_l      f6, 0x8(r9), 1, 0
    ps_madds0  f7, f9, f6, f7
    ps_madds0  f8, f11, f6, f8
    psq_l      f6, 0x2(r8), 1, 6
    lhz        r0, 0x4(r8)
    ps_madds0  f4, f7, f6, f4
    slwi       r0, r0, 6
    ps_madds0  f5, f8, f6, f5
    add        r11, r6, r0
    psq_l      f6, 0x0(r9), 0, 0
    psq_l      f7, 0x0(r11), 0, 0
    psq_l      f9, 0x30(r11), 0, 0
    psq_l      f8, 0x8(r11), 0, 0
    psq_l      f11, 0x38(r11), 0, 0
    ps_madds0  f7, f7, f6, f9
    psq_l      f9, 0x10(r11), 0, 0
    ps_madds0  f8, f8, f6, f11
    psq_l      f10, 0x18(r11), 0, 0
    ps_madds1  f7, f9, f6, f7
    psq_l      f9, 0x20(r11), 0, 0
    psq_l      f11, 0x28(r11), 0, 0
    ps_madds1  f8, f10, f6, f8
    psq_l      f6, 0x8(r9), 1, 0
    ps_madds0  f7, f9, f6, f7
    ps_madds0  f8, f11, f6, f8
    psq_l      f6, 0x6(r8), 1, 6
    addi       r8, r8, 0x8
    ps_madds0  f4, f7, f6, f4
    ps_madds0  f5, f8, f6, f5
    bdnz       L_8012B66C
    andi.      r7, r7, 0x1
    beq        L_8012B790
L_8012B72C:
    mtctr      r7
L_8012B730:
    lhz        r0, 0x0(r8)
    psq_l      f6, 0x0(r9), 0, 0
    slwi       r0, r0, 6
    add        r11, r6, r0
    psq_l      f7, 0x0(r11), 0, 0
    psq_l      f9, 0x30(r11), 0, 0
    psq_l      f8, 0x8(r11), 0, 0
    psq_l      f11, 0x38(r11), 0, 0
    ps_madds0  f7, f7, f6, f9
    psq_l      f9, 0x10(r11), 0, 0
    ps_madds0  f8, f8, f6, f11
    psq_l      f10, 0x18(r11), 0, 0
    ps_madds1  f7, f9, f6, f7
    psq_l      f9, 0x20(r11), 0, 0
    psq_l      f11, 0x28(r11), 0, 0
    ps_madds1  f8, f10, f6, f8
    psq_l      f6, 0x8(r9), 1, 0
    ps_madds0  f7, f9, f6, f7
    ps_madds0  f8, f11, f6, f8
    psq_l      f6, 0x2(r8), 1, 6
    addi       r8, r8, 0x4
    ps_madds0  f4, f7, f6, f4
    ps_madds0  f5, f8, f6, f5
    bdnz       L_8012B730
L_8012B790:
    ps_sub     f6, f0, f4
    psq_st     f4, 0x0(r5), 0, 0
    ps_sub     f7, f1, f5
    addi       r9, r9, 0xc
    psq_st     f5, 0x8(r5), 1, 0
    addi       r5, r5, 0xc
    ps_sel     f0, f6, f4, f0
    addi       r10, r10, 0x1
    ps_sel     f1, f7, f5, f1
    ps_sub     f6, f2, f4
    ps_sub     f7, f3, f5
    ps_sel     f2, f6, f2, f4
    ps_sel     f3, f7, f3, f5
L_8012B7C4:
    lhz        r0, 0x0(r3)
    cmpw       r10, r0
    blt        L_8012B648
    psq_st     f0, 0x0(r4), 0, 0
    psq_st     f1, 0x8(r4), 1, 0
    psq_st     f2, 0xc(r4), 0, 0
    psq_st     f3, 0x14(r4), 1, 0
    blr
    // clang-format on
}
#else // clang-format on
/**
 * @note Match: 100%
 */
void BlendVertexSkinningWeights(SkinnedMeshEntry *entry, f32 *outBounds, Vec *positions) {
    u16 *stream = (u16 *) &entry->positions[entry->vertexCount];
    Vec boundsMin;
    Vec boundsMax;
    s32 i;

    boundsMax.x = boundsMax.z = g_emptyBoundsSeed[0];
    boundsMax.y = g_emptyBoundsSeed[1];
    boundsMin.x = boundsMin.z = g_emptyBoundsSeed[2];
    boundsMin.y = g_emptyBoundsSeed[3];
    for (i = 0; i < entry->vertexCount; i++) {
        Vec *local = &entry->positions[i];
        s32 count = *stream++;
        Vec pos;
        s32 j;

        pos.x = pos.y = pos.z = 0.0f;
        for (j = 0; j < count; j++) {
            f32 (*m)[4] = g_boneMatrices[stream[0]];
            f32 w = (s16) stream[1] / 16384.0f;

            pos.x += (m[3][0] + m[0][0] * local->x + m[1][0] * local->y + m[2][0] * local->z) * w;
            pos.y += (m[3][1] + m[0][1] * local->x + m[1][1] * local->y + m[2][1] * local->z) * w;
            pos.z += (m[3][2] + m[0][2] * local->x + m[1][2] * local->y + m[2][2] * local->z) * w;
            stream += 2;
        }
        positions[i] = pos;
        if (boundsMin.x - pos.x >= 0.0f) boundsMin.x = pos.x;
        if (boundsMin.y - pos.y >= 0.0f) boundsMin.y = pos.y;
        if (boundsMin.z - pos.z >= 0.0f) boundsMin.z = pos.z;
        if (!(boundsMax.x - pos.x >= 0.0f)) boundsMax.x = pos.x;
        if (!(boundsMax.y - pos.y >= 0.0f)) boundsMax.y = pos.y;
        if (!(boundsMax.z - pos.z >= 0.0f)) boundsMax.z = pos.z;
    }
    outBounds[0] = boundsMin.x;
    outBounds[1] = boundsMin.y;
    outBounds[2] = boundsMin.z;
    outBounds[3] = boundsMax.x;
    outBounds[4] = boundsMax.y;
    outBounds[5] = boundsMax.z;
}
#endif
