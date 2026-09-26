#include <dolphin/types.h>
#include "m2c_macros.h"
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include "game/Message.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"

/**
 * @note Address: 0x80033380
 * @note Size: 0x1070
 * @note Match: 82.01% (fuzzy)
 *
 * Binds a text atlas texture and TEV state from `actor`'s extra-data block
 * (offsets 0x48/0x4C/0x58/0x60 - 4 blend-range floats), then draws one of
 * two GX_TRIANGLES meshes read out of `widget` (chosen by widget+0xC's low
 * bit and 0x80 bit), writing vertex position/height/index words straight to
 * the GX FIFO (0xCC008000) rather than through the normal GX vertex API.
 * Each source record's height field (+0x4 of a 0x14- or 0x18-byte stride
 * array starting at widget+0x30) is run through a repeated clamp/lerp: a
 * height <= 0 maps to a blend factor of 0, a height <= the per-actor "lo"
 * bound (extraData+0x58) is divided by that bound, a height within [lo, 15)
 * is inverse-lerped to it, and anything else is 0 - the result scales the
 * per-actor X/Z slope coefficients (extraData+0x48/0x4C) added onto each
 * record's own base X/Z, while the height itself becomes the Y coordinate.
 * Real widget/record field names and the exact visual purpose (a UI meter
 * or terrain-style displacement mesh, going by the shape of the math) are
 * unconfirmed - m2c-derived control flow and field offsets are verified
 * against the real disassembly, but local names are still raw placeholders.
 */
s32 fn_80033380(void *actor, void *widget) {
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f0;
    f32 var_f2;
    f32 var_f4;
    f32 var_f6;
    s32 var_r0;
    u16 temp_r0;
    u16 temp_r29_2;
    u16 temp_r29_3;
    u16 temp_r30_2;
    u16 temp_r31;
    u16 temp_r3;
    u16 var_ctr;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r30_3;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *var_r29;
    u8 *var_r30;

    temp_r5 = M2C_FIELD(actor, void **, 0x74);
    temp_f31 = M2C_FIELD(temp_r5, f32 *, 0x60);
    temp_f30 = M2C_FIELD(temp_r5, f32 *, 0x48);
    temp_f29 = M2C_FIELD(temp_r5, f32 *, 0x4C);
    temp_f28 = M2C_FIELD(temp_r5, f32 *, 0x58);
    BindTextTexture((s32) M2C_FIELD(widget, u16 *, 0xE));
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1U, 1U, 4U, 0U);
    MaybeSetTevStageParam(0, 0xA, 3U, 0U, 3U, 0U);
    temp_r3 = M2C_FIELD(widget, u16 *, 0xC);
    if (!(temp_r3 & 1) || (temp_r3 & 0x80)) {
        temp_r28 = (u8 *) widget + 0x30;
        temp_r30 = temp_r28 + (M2C_FIELD(widget, u16 *, 0x1C) * 0x14);
        MaybeFlushChannelState();
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        if (M2C_FIELD(widget, u16 *, 0xC) & 1) {
            temp_r29 = temp_r30 + (M2C_FIELD(widget, u16 *, 0x28) * 4);
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA4, 0xAU);
            GXSetArray(GX_VA_TEX0, temp_r30, 4U);
            temp_r30_2 = M2C_FIELD(temp_r29, u16 *, 0);
            temp_r31 = M2C_FIELD(temp_r29, u16 *, 2);
            var_r29 = temp_r29 + 4;
            if ((s32) temp_r30_2 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (temp_r30_2 * 3));
                temp_f5 = 15.0f - temp_f28;
                var_ctr = temp_r30_2;
                if ((s32) temp_r30_2 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f6 <= 0.0f) {
                            var_f4 = 0.0f;
                        } else {
                            if (temp_f6 <= temp_f28) {
                                var_f0 = temp_f6 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f0 = (15.0f - temp_f6) / temp_f5;
                                } else {
                                    var_f0 = 0.0f;
                                }
                            }
                            var_f4 = temp_f31 * var_f0;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f6 <= 0.0f) {
                            var_f4 = 0.0f;
                        } else {
                            if (temp_f6 <= temp_f28) {
                                var_f0 = temp_f6 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f0 = (15.0f - temp_f6) / temp_f5;
                                } else {
                                    var_f0 = 0.0f;
                                }
                            }
                            var_f4 = temp_f31 * var_f0;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f6 <= 0.0f) {
                            var_f4 = 0.0f;
                        } else {
                            if (temp_f6 <= temp_f28) {
                                var_f0 = temp_f6 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f0 = (15.0f - temp_f6) / temp_f5;
                                } else {
                                    var_f0 = 0.0f;
                                }
                            }
                            var_f4 = temp_f31 * var_f0;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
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
                GXBegin(GX_QUADS, GX_VTXFMT0, (temp_r31 * 4) & 0xFFFC);
                temp_f1 = 15.0f - temp_f28;
                var_ctr = temp_r31;
                if ((s32) temp_r31 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 8);
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0xA);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0xC) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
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
            temp_r31 = M2C_FIELD(temp_r30, u16 *, 0);
            temp_r29_2 = M2C_FIELD(temp_r30, u16 *, 2);
            var_r30 = temp_r30 + 4;
            if ((s32) temp_r31 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (temp_r31 * 3));
                temp_f5 = 15.0f - temp_f28;
                var_ctr = temp_r31;
                if ((s32) temp_r31 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f6 <= 0.0f) {
                            var_f4 = 0.0f;
                        } else {
                            if (temp_f6 <= temp_f28) {
                                var_f0 = temp_f6 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f0 = (15.0f - temp_f6) / temp_f5;
                                } else {
                                    var_f0 = 0.0f;
                                }
                            }
                            var_f4 = temp_f31 * var_f0;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f6 <= 0.0f) {
                            var_f4 = 0.0f;
                        } else {
                            if (temp_f6 <= temp_f28) {
                                var_f0 = temp_f6 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f0 = (15.0f - temp_f6) / temp_f5;
                                } else {
                                    var_f0 = 0.0f;
                                }
                            }
                            var_f4 = temp_f31 * var_f0;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                        temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f6 <= 0.0f) {
                            var_f4 = 0.0f;
                        } else {
                            if (temp_f6 <= temp_f28) {
                                var_f0 = temp_f6 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f0 = (15.0f - temp_f6) / temp_f5;
                                } else {
                                    var_f0 = 0.0f;
                                }
                            }
                            var_f4 = temp_f31 * var_f0;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f6;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                        temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                        var_r30 += 6;
                        *(u16 *)0xCC008000 = temp_r0;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                GXEnd();
            }
            if ((s32) temp_r29_2 > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, (temp_r29_2 * 4) & 0xFFFC);
                temp_f1 = 15.0f - temp_f28;
                var_ctr = temp_r29_2;
                if ((s32) temp_r29_2 > 0) {
                    do {
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                        *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                        temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x14);
                        temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                        if (temp_f7 <= 0.0f) {
                            var_f6 = 0.0f;
                        } else {
                            if (temp_f7 <= temp_f28) {
                                var_f2 = temp_f7 / temp_f28;
                            } else {
                                var_r0 = 0;
                                if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                    var_r0 = 1;
                                }
                                if (var_r0 != 0) {
                                    var_f2 = (15.0f - temp_f7) / temp_f1;
                                } else {
                                    var_f2 = 0.0f;
                                }
                            }
                            var_f6 = temp_f31 * var_f2;
                        }
                        *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                        *(f32 *)0xCC008000 = temp_f7;
                        *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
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
        temp_r28 = (u8 *) widget + 0x30;
        temp_r30_3 = temp_r28 + (M2C_FIELD(widget, u16 *, 0x1C) * 0x18);
        MaybeSetTevStageParam(0, 0xD, 3U, 1U, 3U, 0xAU);
        MaybeFlushChannelState();
        GXSetArray(GX_VA_POS, temp_r28, 0x14U);
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        GXSetArray(GX_VA_TEX0, temp_r28 + 0x14, 0x14U);
        temp_r29_3 = M2C_FIELD(temp_r30_3, u16 *, 0);
        temp_r31 = M2C_FIELD(temp_r30_3, u16 *, 2);
        var_r30 = temp_r30_3 + 4;
        if ((s32) temp_r29_3 > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (temp_r29_3 * 3));
            temp_f5 = 15.0f - temp_f28;
            var_ctr = temp_r29_3;
            if ((s32) temp_r29_3 > 0) {
                do {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0);
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0);
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0);
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                    var_r30 += 6;
                    *(f32 *)0xCC008000 = temp_r0;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
            GXEnd();
        }
        if ((s32) temp_r31 > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, (temp_r31 * 4) & 0xFFFC);
            temp_f1 = 15.0f - temp_f28;
            var_ctr = temp_r31;
            if ((s32) temp_r31 > 0) {
                do {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x18);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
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
