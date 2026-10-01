#include <dolphin/types.h>
#include "game/fn_800343F8.h"
#include "m2c_macros.h"
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include "game/Message.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"

/**
 * @note Address: 0x800343F8
 * @note Size: 0xFD4
 * @note Match: 76.41% (fuzzy)
 *
 * Binds a text atlas texture and TEV state from `actor`'s extra-data block,
 * then draws one of two GX_TRIANGLES meshes read out of `widget` (same
 * flag-bit selection and array layout as fn_80033380, its immediately
 * preceding sibling). Each source record's (x, z) position (offsets 0x0/
 * 0x8 of the same 0x14- or 0x18-byte stride array) is compared against a
 * fixed center point (extraData+0x48/0x4C) to compute a radial "dimple"
 * falloff: dx = |x - centerX| * 3.3333333, dz = |z - centerZ| * 3.3333333;
 * outside the square dx > 2.3 || dz > 2.3 the displacement is 0, otherwise
 * it is extraData+0x60 * (2.3 - dx) * (2.3 - dz), subtracted from the
 * record's own base Y before the vertex is written straight to the GX FIFO
 * (0xCC008000). Real widget/record field names and the exact visual
 * purpose (going by the shape of the math, a localized dent/impact-crater
 * deformation of an otherwise flat mesh) are unconfirmed - m2c-derived
 * control flow and field offsets are verified against the real
 * disassembly, but local names are still raw placeholders.
 */
s32 fn_800343F8(CollisionNode *node, void *item) {
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f3;
    s32 var_r0;
    u16 temp_r0;
    u16 temp_r29_2;
    u16 temp_r29_3;
    u16 temp_r30_2;
    u16 temp_r31;
    u16 temp_r31_2;
    u16 temp_r31_3;
    u16 temp_r3;
    u16 var_ctr;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *var_r29;
    u8 *var_r30;

    temp_r5 = M2C_FIELD(node, void **, 0x74);
    temp_f29 = M2C_FIELD(temp_r5, f32 *, 0x60);
    temp_f30 = M2C_FIELD(temp_r5, f32 *, 0x48);
    temp_f31 = M2C_FIELD(temp_r5, f32 *, 0x4C);
    BindTextTexture((s32) M2C_FIELD(item, u16 *, 0xE));
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1U, 1U, 4U, 0U);
    SetVtxAttr(0, 0xA, 3U, 0U, 3U, 0U);
    temp_r3 = M2C_FIELD(item, u16 *, 0xC);
    if (!(temp_r3 & 1) || (temp_r3 & 0x80)) {
        temp_r28 = (u8 *) item + 0x30;
        temp_r30 = temp_r28 + (M2C_FIELD(item, u16 *, 0x1C) * 0x14);
        FlushChannelState();
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        if (M2C_FIELD(item, u16 *, 0xC) & 1) {
            temp_r29 = temp_r30 + (M2C_FIELD(item, u16 *, 0x28) * 4);
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA4, 0xAU);
            GXSetArray(GX_VA_TEX0, temp_r30, 4U);
            temp_r30_2 = M2C_FIELD(temp_r29, u16 *, 0);
            temp_r31 = M2C_FIELD(temp_r29, u16 *, 2);
            var_r29 = temp_r29 + 4;
            if ((s32) temp_r30_2 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r30_2 * 3);
                var_ctr = temp_r30_2;
                if ((s32) temp_r30_2 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f0 = temp_f6 - temp_f30;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f1 = (10.0f / 3.0f) * var_f0;
                        var_f0 = temp_f7 - temp_f31;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f0;
                        var_r0 = 0;
                        if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = 0.0f;
                        } else {
                            var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f0 = temp_f6 - temp_f30;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f1 = (10.0f / 3.0f) * var_f0;
                        var_f0 = temp_f7 - temp_f31;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f0;
                        var_r0 = 0;
                        if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = 0.0f;
                        } else {
                            var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f0 = temp_f6 - temp_f30;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f1 = (10.0f / 3.0f) * var_f0;
                        var_f0 = temp_f7 - temp_f31;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f0;
                        var_r0 = 0;
                        if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = 0.0f;
                        } else {
                            var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 8);
                        temp_r0 = M2C_FIELD(var_r29, u16 *, 0xA);
                        var_r29 += 0xC;
                        *(u16 *)0xCC008000 = temp_r0;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                GXEnd();
            }
            if ((s32) temp_r31 > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, temp_r31 * 4);
                var_ctr = temp_r31;
                if ((s32) temp_r31 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 8);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0xA);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0xC) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0xC);
                        temp_r0 = M2C_FIELD(var_r29, u16 *, 0xE);
                        var_r29 += 0x10;
                        *(u16 *)0xCC008000 = temp_r0;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                GXEnd();
            }
        } else {
            temp_r31_2 = M2C_FIELD(temp_r30, u16 *, 0);
            temp_r29_2 = M2C_FIELD(temp_r30, u16 *, 2);
            var_r30 = temp_r30 + 4;
            if ((s32) temp_r31_2 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r31_2 * 3);
                var_ctr = temp_r31_2;
                if ((s32) temp_r31_2 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f0 = temp_f6 - temp_f30;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f1 = (10.0f / 3.0f) * var_f0;
                        var_f0 = temp_f7 - temp_f31;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f0;
                        var_r0 = 0;
                        if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = 0.0f;
                        } else {
                            var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f0 = temp_f6 - temp_f30;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f1 = (10.0f / 3.0f) * var_f0;
                        var_f0 = temp_f7 - temp_f31;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f0;
                        var_r0 = 0;
                        if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = 0.0f;
                        } else {
                            var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f0 = temp_f6 - temp_f30;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f1 = (10.0f / 3.0f) * var_f0;
                        var_f0 = temp_f7 - temp_f31;
                        if (var_f0 < 0.0f) {
                            var_f0 = -var_f0;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f0;
                        var_r0 = 0;
                        if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = 0.0f;
                        } else {
                            var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                        *(f32 *)0xCC008000 = temp_f7;
                        temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                        var_r30 += 6;
                        *(u16 *)0xCC008000 = temp_r0;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                GXEnd();
            }
            if ((s32) temp_r29_2 > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, temp_r29_2 * 4);
                var_ctr = temp_r29_2;
                if ((s32) temp_r29_2 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                        var_f3 = temp_f6 - temp_f30;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                        temp_f4 = (10.0f / 3.0f) * var_f3;
                        var_f3 = temp_f7 - temp_f31;
                        if (var_f3 < 0.0f) {
                            var_f3 = -var_f3;
                        }
                        temp_f8 = (10.0f / 3.0f) * var_f3;
                        var_r0 = 0;
                        if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f3 = 0.0f;
                        } else {
                            var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                        }
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                        *(f32 *)0xCC008000 = temp_f7;
                        temp_r0 = M2C_FIELD(var_r30, u16 *, 6);
                        var_r30 += 8;
                        *(u16 *)0xCC008000 = temp_r0;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                GXEnd();
            }
        }
    } else {
        temp_r28 = (u8 *) item + 0x30;
        temp_r30 = temp_r28 + (M2C_FIELD(item, u16 *, 0x1C) * 0x18);
        SetVtxAttr(0, 0xD, 3U, 1U, 3U, 0xAU);
        FlushChannelState();
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        GXSetArray(GX_VA_TEX0, temp_r28 + 0x14, 0x14U);
        temp_r29_3 = M2C_FIELD(temp_r30, u16 *, 0);
        temp_r31_3 = M2C_FIELD(temp_r30, u16 *, 2);
        var_r30 = temp_r30 + 4;
        if ((s32) temp_r29_3 > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r29_3 * 3);
            var_ctr = temp_r29_3;
            if ((s32) temp_r29_3 > 0) {
                do {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = M2C_FIELD(temp_r4, f32 *, 4) - var_f0;
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = M2C_FIELD(temp_r4, f32 *, 4) - var_f0;
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = M2C_FIELD(temp_r4, f32 *, 4) - var_f0;
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                    var_r30 += 6;
                    *(f32 *)0xCC008000 = temp_r0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
            GXEnd();
        }
        if ((s32) temp_r31_3 > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, temp_r31_3 * 4);
            var_ctr = temp_r31_3;
            if ((s32) temp_r31_3 > 0) {
                do {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 6);
                    temp_r0 = M2C_FIELD(var_r30, u16 *, 6);
                    var_r30 += 8;
                    *(u16 *)0xCC008000 = temp_r0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
            GXEnd();
        }
    }
    return 0;
}
