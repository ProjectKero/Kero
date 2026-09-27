#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/GetTexCacheEntryPtr.h"
#include "game/SetChannelMtx.h"
#include "game/BuildRotationMatrices.h"
#include <dolphin/gx.h>
#include "game/GetReflectionAngle.h"
#include "game/MtxRowConcat.h"
#include "game/TransformPoint.h"
#include "game/Vec3NormalizeH.h"
#include "game/MessageChannelParams.h"

/* Shared render/message-channel state blob - see game/RenderPipelineState.c's
 * own comment on g_renderState (the same object, g_renderState). This
 * file is the OTHER "fn_80130930" (real address 0x80130930) - NOT to be
 * confused with game/DrawEngineFlush.c's MaybeFlushChannelState, which
 * sits at a similar-looking but different address (0x8012F734). Found
 * while tracing what calls fn_80130930 (game/DrawEngineFlush.c's own
 * fn_8013069C, which passes &g_renderState as arg0 - confirmed via raw
 * disasm at its own call site, not guessed). */

/* real body at 0x80132290 - see game/SetChannelMtx.c: `colorPtr` is
 * actually a full Mtx44, not a color. Declared in game/SetChannelMtx.h. */
extern const f32 lbl_8029FDC0;
extern Mtx44 lbl_8025EC40;

extern const f32 lbl_8029FDC8;
extern const f32 lbl_8029FDD8;
extern const f32 lbl_8029FDDC;

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Real span 0x801317B4-0x801317D8. Computes a dot-product-style gate
 * value from a normalized 3-float direction (dir[0..1] paired, dir[2]
 * scalar - the output of TransformPoint+fn_80140E6C) against one row of a
 * camera-relative matrix (mtxRow[0..1] paired, mtxRow[2] scalar) -
 * ps_mul + ps_madd + ps_sum0 chain, real Gekko paired-single SIMD m2c
 * can't decode. Hand-transcribed directly from disasm (not derived) -
 * `register f32 ps_N` locals let MWCC's own allocator pick the physical
 * f-regs, matching the project's existing asm-block idiom (see
 * dolphin/gx/GXTransform.c's WriteProjPS and neighbors). Caller compares
 * the f32 result against lbl_8029FDC8 in plain C. */
static f32 ComputeReflectionGate(register f32 *dir, register f32 *mtxRow) {
    register f32 ps_1, ps_2, ps_3, ps_4;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l   ps_1, 0(dir), 0, 0
        psq_l   ps_4, 8(dir), 1, 0
        psq_l   ps_3, 0(mtxRow), 0, 0
        psq_l   ps_2, 8(mtxRow), 1, 0
        ps_mul  ps_1, ps_1, ps_3
        ps_madd ps_4, ps_4, ps_2, ps_1
        ps_sum0 ps_1, ps_4, ps_1, ps_1
    }
#endif // clang-format on
    return ps_1;
}

/* Real span 0x801317E0-0x80131810 (the RENDER_OPTION_..gated body,
 * entered only when ComputeReflectionGate's result compares below
 * lbl_8029FDC8). Computes a 3-float reflection-style output (out[0]
 * single, out[1..2] paired - AxisAngleToMtx44's own real input shape) from
 * the same direction vector and matrix row as the gate check - reloads
 * mtxRow itself (f3 in the real disasm is NOT live across the real
 * function-call boundary between the gate check and this body in
 * retail's own single-function version; safe to reload here since
 * that's the exact same source data, unchanged in between). Real Gekko
 * paired-single SIMD (ps_merge10/ps_muls0/ps_msub/ps_merge11/
 * ps_merge01/ps_neg), hand-transcribed directly from disasm. */
static void ComputeReflectionVectors(register f32 *dir, register f32 *mtxRow, register f32 *out) {
    register f32 ps_0, ps_2, ps_3, ps_4, ps_30, ps_31;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs        ps_30, 8(dir)
        psq_l      ps_3, 0(mtxRow), 0, 0
        ps_merge10 ps_0, ps_3, ps_3
        psq_l      ps_4, 0(dir), 0, 0
        ps_mul     ps_30, ps_3, ps_30
        lfs        ps_31, 8(mtxRow)
        ps_muls0   ps_2, ps_3, ps_4
        ps_msub    ps_30, ps_4, ps_31, ps_30
        ps_msub    ps_4, ps_4, ps_0, ps_2
        ps_merge11 ps_2, ps_30, ps_30
        ps_merge01 ps_4, ps_30, ps_4
        psq_st     ps_2, 0(out), 1, 0
        ps_neg     ps_4, ps_4
        psq_st     ps_4, 4(out), 0, 0
    }
#endif // clang-format on
}


/* One item in a DrawItemList's items array - real field layout only
 * partially confirmed (this function only reads the fields below; the
 * ~0xE-byte gap and remaining tail are unconfirmed). */
typedef struct DrawItemRecord {
    u8 type;   /* +0x0 - 0x16 selects the indirect-texture-matrix path below; 0 vs nonzero also branches the slot color setup */
    u8 unk1;   /* +0x1 - src blend-ish factor slot A when type != 0 */
    u8 unk2;   /* +0x2 - dst blend-ish factor slot A when type != 0 */
    u8 pad3;
    u8 unk4;   /* +0x4 - second mode byte, same shape as type/unk1/unk2 for a 2nd slot pair */
    u8 unk5;   /* +0x5 */
    u8 unk6;   /* +0x6 */
    u8 pad7;
    s16 unk8;  /* +0x8 - signed, >=0 selects an active-texgen path; ALSO the real 2nd param to GetTexCacheEntryPtr's texture lookup */
    u8 padA;
    u8 texGenMode; /* +0xB - hi-nibble dispatch (0x20 no-op / 0 static / 0x10,0x30 reflection), confirmed via fn_8013148C */
    u8 padC;
    u8 wrapS;      /* +0xD - GXInitTexObjWrapMode's own param, confirmed via fn_8013148C */
    u8 wrapT;      /* +0xE */
    u8 magFilt;    /* +0xF - GXInitTexObjLOD's own param, confirmed via fn_8013148C */
    u8 minFilt;    /* +0x10 */
    u8 pad11;
    u8 maxAniso;   /* +0x12 - GXInitTexObjLOD's real maxAniso arg. Was mislabeled `lodBias` - fn_8013148C's
                    * GXInitTexObjLOD call site had swapped this field with `lodBias` below (args 4-6 vs
                    * 7-9 were passed as two whole swapped groups) - a real bug, confirmed and fixed via
                    * ground-truth disasm at the real call site (0x801315a0-0x801315b8): retail loads
                    * `lfs f1,0x14(item)`/`lfs f2,0x18(tex)`.../`lbz r8,0x12(item)` in that exact order,
                    * not the field order this file previously used. */
    u8 pad13;
    f32 lodBias;   /* +0x14 - GXInitTexObjLOD's real (float) lodBias arg. Was mislabeled `lodParam` - see
                    * `maxAniso` above for the real call-site evidence. */
    f32 unk18; /* +0x18 - indirect-texture-matrix source data (see the type==0x16 path below) */
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} DrawItemRecord; /* 0x28 bytes */

/* The list descriptor itself - real field layout only partially
 * confirmed; offset 4 through 0x18 unconfirmed/unused here. */
typedef struct DrawItemList {
    /* CONFIRMED via fn_80130930's own real disasm (3 separate real call
     * sites: 2 SetChannelParams(..., 0x7F, ...) calls' `lwz r9/r6,
     * 0(r30)` va_arg reads, and 2 SetChannelParams(..., 0x18, ...)
     * calls' own `lwz r6, 0(r30)`) - a packed GXColor default fed to
     * SetChannelParams's own matColor-default vararg slot (bit
     * 0x10, record+9) whenever a channel gets (re)configured. An
     * earlier draft had wrongly substituted `unk18` (a genuinely
     * DIFFERENT field, see below) at all 4 of these call sites - a real
     * missing/wrong-field bug, not a register-allocation residual. */
    u32 defaultChanColor;
    u8 pad4[0x18 - 4];
    /* CONFIRMED real u32 (packed GXColor), NOT f32 - retail's own
     * SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, ...) call site
     * loads this via a plain `lwz`, never `lfs`/any float-conversion
     * instruction (ground-truth disasm at 0x8013135c). An earlier draft
     * had this typed `f32` and cast the read with `(u32)`, which
     * compiles to a real (and wrong) float-to-int numeric conversion
     * instead of retail's simple integer load. */
    u32 unk18;              /* +0x18 - fed to SetRenderOption(0x3C, ...) (tevColorCache[0]) when any item's slot 2/6 field == 3 */
    u16 unk1C;              /* +0x1C - flags, tested against 0x10/0x20/0x400/0x800/0x1000/0x1800 */
    u8 itemCount;           /* +0x1E */
    u8 blendFactors;        /* +0x1F - packed nibbles: >>4 = blendSrcFactor default, &0xF = blendDstFactor default */
    DrawItemRecord *items;  /* +0x20 */
} DrawItemList;

/**
 * @note Address: 0x8013148C
 * @note Size: 0x4B4
 * @note Match: 76.10% (fuzzy)
 *
 * Per-item texture-object setup (GXInitTexObjWrapMode/GXInitTexObjLOD,
 * then texObjHandles[itemIndex] + its texObjDirtyMask bit when either
 * changed - the table MaybeFlushChannelState's own GXLoadTexObj loop
 * reads) plus a texGen-mode dispatch on item->texGenMode's high nibble:
 * 0x20 is a real no-op; 0 writes a static texGens[] entry (value=0x3C,
 * mode=0xFF disabled, shapeCode=lo-nibble+4) and clears the item's
 * unk6EB pending bit; 0x10/0x30 compute a reflection-based texture
 * matrix (real Gekko paired-single math, hand-transcribed from disasm -
 * see ComputeReflectionGate/ComputeReflectionVectors's own comments) and
 * a dynamic texGens[] entry (shapeCode=1, value/mode packed from
 * itemIndex). Called from fn_80130930 once per draw-item.
 *
 * Retail addresses texCacheBase and texGens/texGenDirtyMask through
 * g_renderState directly, but everything else through the `rs` param.
 * The `color[16]` local in the 0x10/0x30 case needs real 16-byte
 * alignment, which is what makes MWCC emit retail's dynamic realignment
 * prologue (`clrlwi/subfic/stwux`). Known remaining gap: retail keeps
 * `itemIndex` live across the GetTexCacheEntryPtr call with one fewer
 * callee-saved register (its `stmw` starts at r27, ours at r26).
 */
s32 fn_8013148C(RenderState *rs, s32 itemIndex, DrawItemRecord *item, s16 texGenId, DrawItemList *list) {
    void *texObj = GetTexCacheEntryPtr(g_renderState.texCacheBase, item->unk8);
    u8 *tex = (u8 *) texObj;
    u8 wrapS = item->wrapS;
    u8 wrapT = item->wrapT;
    s32 changed = 0;
    u8 mode;
    s32 hiNibble, loNibble;

    (void) list;
    if (((tex[6] >> 4) & 0xF) != wrapS || (tex[6] & 0xF) != wrapT) {
        tex[6] = (u8) ((tex[6] & ~0xF0) | ((wrapS << 4) & 0xF0));
        tex[6] = (u8) ((tex[6] & ~0xF) | (wrapT & 0xF));
        GXInitTexObjWrapMode((GXTexObj *) (tex + 0x20), wrapS, wrapT);
        changed = 1;
    }
    if (tex[0x10] != item->minFilt || tex[0x11] != item->magFilt || *(f32 *) (tex + 0x1C) != item->lodBias || tex[0x12] != item->maxAniso) {
        u8 *lodBiasAddr = tex + 0x1C;

        tex[0x10] = item->minFilt;
        tex[0x11] = item->magFilt;
        *(f32 *) lodBiasAddr = item->lodBias;
        tex[0x12] = item->maxAniso;
        GXInitTexObjLOD((GXTexObj *) (tex + 0x20), item->minFilt, item->magFilt, *(f32 *) (tex + 0x14), *(f32 *) (tex + 0x18), item->lodBias, tex[0x13], tex[7], item->maxAniso);
        changed = 1;
    }
    if (changed != 0 || rs->texObjHandles[itemIndex] != (u32) texObj) {
        rs->texObjDirtyMask |= (u8) (1 << itemIndex);
        rs->texObjHandles[itemIndex] = (u32) texObj;
    }

    mode = item->texGenMode;
    hiNibble = mode & 0xF0;
    loNibble = mode & 0xF;
    switch (hiNibble) {
    case 0x20:
        break;
    case 0: {
        u8 pendingMask = rs->unk6EB;
        s32 bit = 1 << itemIndex;
        TexCoordGenRecord *texGen;

        if (pendingMask & bit) {
            rs->unk6EB = (u8) (pendingMask & ~bit);
        }
        texGen = &g_renderState.texGens[itemIndex];
        if (texGen->compCode != 0 || texGen->shapeCode != loNibble + 4 || texGen->value != 0x3C || texGen->mode != 0xFF) {
            texGen->compCode = 0;
            texGen->shapeCode = (u8) (loNibble + 4);
            texGen->value = 0x3C;
            texGen->mode = 0xFF;
            g_renderState.texGenDirtyMask |= (u8) bit;
        }
        break;
    }
    case 0x30:
    case 0x10: {
        s32 bit = 1 << itemIndex;
        f32 color[16] __attribute__((aligned(16)));
        TexCoordGenRecord *texGen;
        s32 texGenBase;

        rs->unk6EB |= (u8) bit;
        if (rs->dirtyChannelMask & 3) {
            fn_801402A8(rs->chanMtx[2], rs->chanMtx[0], rs->chanMtx[1]);
        }
        memcpy(color, rs->chanMtx[2], sizeof(Mtx44));
        color[12] = lbl_8029FDC0;
        color[13] = lbl_8029FDC0;
        color[14] = lbl_8029FDC0;
        if (list->unk1C & 0x2000) {
            f32 dir[3];
            f32 gate;

            TransformPoint(dir, &rs->unk1410, rs->chanMtx[2]);
            fn_80140E6C(dir);
            gate = ComputeReflectionGate(dir, lbl_8025EC40[2]);
            if (gate < lbl_8029FDC8) {
                f32 reflectRaw[3];
                Mtx44 reflected;
                f32 angle;

                ComputeReflectionVectors(dir, lbl_8025EC40[2], reflectRaw);
                angle = GetReflectionAngle(gate);
                AxisAngleToMtx44(reflected, reflectRaw, angle);
                fn_801402A8(color, color, reflected);
            }
        }
        SetChannelMtx(itemIndex + 6, (f32 (*)[4]) color);

        memset(color, 0, 0x40);
        color[0] = lbl_8029FDD8;
        color[5] = lbl_8029FDDC;
        color[12] = lbl_8029FDD8;
        color[13] = lbl_8029FDD8;
        color[14] = lbl_8029FDC8;
        color[15] = lbl_8029FDC8;
        SetChannelMtx(itemIndex + 0x10, (f32 (*)[4]) color);

        texGen = &g_renderState.texGens[itemIndex];
        texGenBase = itemIndex * 3;
        if (texGen->compCode != 0 || texGen->shapeCode != 1 || texGen->value != texGenBase + 0x1E || (texGen->mode & 0x7F) != texGenBase + 0x40 || ((texGen->mode >> 7) & 1) != 1) {
            texGen->compCode = 0;
            texGen->shapeCode = 1;
            texGen->value = (u8) (texGenBase + 0x1E);
            texGen->mode = (u8) ((texGenBase + 0x40) | 0x80);
            g_renderState.texGenDirtyMask |= (u8) bit;
        }
        break;
    }
    }
    return itemIndex;
}

/**
 * @note Address: 0x80130930
 * @note Size: 0xB5C
 * @note Match: 83.58% (fuzzy)
 *
 * A per-frame "configure the draw-item list's render/channel/slot state"
 * pass - called from game/DrawEngineFlush.c's fn_8013069C and game/
 * MessageTextureCache.c's BindTextTexture whenever the active draw-item
 * list changes (rs is &g_renderState at every real call site). Iterates a
 * DrawItemList (up to 8 real items): items of type 0x16 get an indMtx[]
 * record (consumed by MaybeFlushChannelState's GXSetIndTexMtx loop via
 * indMtxDirtyMask) built from their unk18/1C/20/24 floats plus a TEV
 * indirect record and indTexOrder[] entry; all other items get
 * MaybeSetSlotOption color/alpha calls plus a tevStages[] texCoord/
 * texMap/channel update. Both paths run fn_8013148C for the item's
 * texture object/texgen. Afterwards clears unused texObjHandles[], seeds
 * each unk6EB-pending slot with an identity texture matrix and a default
 * texGens[] entry, and applies the list's own blend-factor/flag bits via
 * SetRenderOption(0x13/0x14/0x1B/0xF/0x19/0x18/0x103) +
 * SetChannelParams.
 *
 * Variable names still follow the m2c decompile (var_rXX/temp_rXX) - a
 * renaming pass once introduced bugs here. Retail reaches most render
 * state through g_renderState directly; only the light scan, the
 * indStageMask reset, texObjHandles[0], unk1CC/drawListNumTexGens and the
 * fn_8013148C argument go through `rs`.
 *
 * All 4 SetChannelParams(..., 0x7F, ...)/(..., 0x18, ...) calls pass the
 * full vararg set their fieldMask selects (confirmed via each call's own
 * `lwz r9/r6, 0(r30)` + `stw r8, 8(r1)`), including
 * DrawItemList.defaultChanColor as the matColor default.
 */
void fn_80130930(RenderState *rs, DrawItemList *list) {
    s32 sp8;
    LightRecord *var_r7;
    f32 temp_f2, temp_f3, temp_f4, temp_f5;
    s32 temp_r0_2;
    s32 temp_r19;
    s32 temp_r3_2, temp_r3_6;
    s32 temp_r4_2;
    s32 var_r15, var_r15_2;
    s32 var_r20;
    s32 var_r21;
    s32 var_r23;
    s32 var_r25;
    s32 var_r26;
    s32 var_r31;
    s32 var_r4;
    s32 var_r4_3, var_r4_4;
    s32 var_r5;
    s32 var_r8;
    s8 var_r21_2;
    s8 var_r24;
    u16 temp_r0;
    u16 temp_r3;
    u32 temp_r17;
    u32 var_r16;
    u8 temp_r0_3, temp_r0_4, temp_r0_5;
    u8 temp_r3_4, temp_r3_5;
    u8 var_r20_2;
    u8 var_r6;
    TevIndirectRecord *temp_r4;
    TexCoordGenRecord *temp_r6_2;
    DrawItemRecord *var_r22;
    IndTexMtxRecord *var_r4_2;

    var_r8 = 2;
    var_r5 = 0;
    var_r16 = 0;
    var_r7 = rs->lights;
    var_r15 = 0;
    rs->unk1CC = 1;
    temp_r17 = ((list->unk1C & 0x800) | 0x1000) != 0;
    if (rs->lightingEnabled != 0) {
        var_r6 = rs->lightRequestMask;
    } else {
        var_r6 = 0;
    }
    var_r4 = 1;
    while (var_r6 != 0 && var_r4 < 0x100) {
        if (var_r6 & var_r4) {
            temp_r3 = var_r7->flags;
            if (temp_r3 & 1) {
                var_r16 += var_r7->unk1C;
            }
            temp_r0 = var_r7->type;
            switch ((s32) temp_r0) {
            case 3:
                if (temp_r3 & 4) {
                    var_r8 = 0;
                }
                var_r5 |= var_r4;
                break;
            case 1:
                var_r5 |= var_r4;
                var_r8 = 1;
                break;
            case 2:
                var_r15 |= var_r4;
                break;
            }
            var_r6 &= ~var_r4;
        }
        var_r4 *= 2;
        var_r7 += 1;
    }
    if (var_r5 != 0) {
        sp8 = var_r8;
        SetChannelParams(0, 0x7F, var_r5, 0U, var_r16, temp_r17, list->defaultChanColor, 2U, sp8);
        if (var_r15 != 0) {
            sp8 = 1;
            SetChannelParams(1, 0x7F, var_r15, 0U, var_r16, temp_r17, list->defaultChanColor, 1, sp8);
        }
    } else if (var_r15 != 0) {
        sp8 = 1;
        SetChannelParams(0, 0x7F, var_r15, 0U, var_r16, temp_r17, list->defaultChanColor, 1, sp8);
    } else {
        SetChannelParams(0, 1, 0);
        SetChannelParams(2, 1, 0);
        if (temp_r17 == 1) {
            SetChannelParams(0, 8, 1);
        }
    }

    var_r26 = 0;
    var_r31 = 0;
    rs->indStageMask = 0;
    var_r20 = 0;
    var_r23 = 0;
    var_r24 = 0;
    var_r15_2 = 0;
    if (list->itemCount == 0) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
        if (g_renderState.numTexGens != 0) {
            g_renderState.numTexGens = 0;
            g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEX_COORD_GEN;
        }
        rs->texObjHandles[0] = 0;
        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 3U);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 3U);
        if (g_renderState.tevStages[0].indMaskB != 0) {
            g_renderState.tevStages[0].indMaskA = g_renderState.tevStages[0].indMaskB;
            g_renderState.tevStages[0].indMaskB = 0;
        }
        if (g_renderState.tevStages[0].texCoord != 0xFF || g_renderState.tevStages[0].texMap != 0xFF || g_renderState.tevStages[0].channel != 4) {
            g_renderState.tevStages[0].texCoord = 0xFF;
            g_renderState.tevStages[0].texMap = 0xFF;
            g_renderState.tevStages[0].channel = 4;
            g_renderState.tevStageDirtyMask |= 1;
            g_renderState.tevStages[0].dirty |= 0x10;
        }
        if (!(list->unk1C & 0x1800)) {
            var_r31 = 1;
        }
        var_r25 = 1;
        rs->drawListNumTexGens = 0;
    } else {
        var_r22 = list->items;
        var_r25 = 0;
        while (var_r26 < list->itemCount) {
            var_r21 = 0xFF;
            if (var_r22->type == 0x16) {
                temp_r0_2 = 1 << var_r23;
                temp_r4 = &g_renderState.tevStages[var_r25].indirects[var_r23];
                if (!(g_renderState.tevStages[var_r25].indMaskB & temp_r0_2) || temp_r4->format != 0 || temp_r4->bias != 7 || temp_r4->mtxId != var_r23 + 1 || temp_r4->sWrap != 0 || temp_r4->tWrap != 0 || temp_r4->doAddPrev != 0 || temp_r4->isIndLOD != 0 || temp_r4->alphaSel != 0) {
                    g_renderState.tevStages[var_r25].indMaskA |= (u8) temp_r0_2;
                    g_renderState.tevStages[var_r25].indMaskB |= (u8) temp_r0_2;
                    temp_r4->format = 0;
                    temp_r4->bias = 7;
                    temp_r4->mtxId = (u8) (var_r23 + 1);
                    temp_r4->sWrap = 0;
                    temp_r4->tWrap = 0;
                    temp_r4->doAddPrev = 0;
                    temp_r4->isIndLOD = 0;
                    temp_r4->alphaSel = 0;
                }
                temp_r4_2 = var_r23 + 1;
                g_renderState.indStageMask |= (u8) temp_r0_2;
                temp_f2 = var_r22->unk18;
                temp_f5 = -var_r22->unk24;
                temp_f3 = var_r22->unk20;
                temp_f4 = var_r22->unk1C;
                var_r4_2 = NULL;
                if (temp_r4_2 != 4 && temp_r4_2 != 8) {
                    if (temp_r4_2 > 0 && temp_r4_2 < 4) {
                        var_r4_2 = &g_renderState.indMtx[var_r23];
                    } else if (temp_r4_2 >= 8 && temp_r4_2 < 0xC) {
                        var_r4_2 = &g_renderState.indMtx[var_r23 - 2];
                    } else if (temp_r4_2 >= 4 && temp_r4_2 < 8) {
                        var_r4_2 = &g_renderState.indMtx[var_r23 - 1];
                    }
                }
                if (var_r4_2 != NULL) {
                    if (var_r4_2->scaleExp != 0) {
                        var_r4_2->scaleExp = 0;
                        g_renderState.indMtxDirtyMask |= (u16) temp_r0_2;
                    }
                    if (var_r4_2->mtx[0][0] != temp_f2 || var_r4_2->mtx[0][1] != temp_f3 || var_r4_2->mtx[0][2] != lbl_8029FDC0 || var_r4_2->mtx[1][0] != temp_f4 || var_r4_2->mtx[1][1] != temp_f5 || var_r4_2->mtx[1][2] != lbl_8029FDC0) {
                        g_renderState.indMtxDirtyMask |= (u16) temp_r0_2;
                        var_r4_2->mtx[0][0] = temp_f2;
                        var_r4_2->mtx[0][1] = temp_f3;
                        var_r4_2->mtx[0][2] = lbl_8029FDC0;
                        var_r4_2->mtx[1][0] = temp_f4;
                        var_r4_2->mtx[1][1] = temp_f5;
                        var_r4_2->mtx[1][2] = lbl_8029FDC0;
                    }
                }
                temp_r3_2 = fn_8013148C(rs, var_r26, var_r22, (s8) var_r24, list);
                if (g_renderState.indTexOrder[var_r23].texCoord != var_r24 || g_renderState.indTexOrder[var_r23].texMap != var_r24) {
                    g_renderState.pendingRenderFlags |= (RENDER_DIRTY_IND_TEX_ORDER0 << var_r23);
                    g_renderState.indTexOrder[var_r23].texCoord = (u8) var_r24;
                    g_renderState.indTexOrder[var_r23].texMap = (u8) var_r24;
                }
                if (g_renderState.indTexOrder[var_r23].sScale != 0 || g_renderState.indTexOrder[var_r23].tScale != 0) {
                    g_renderState.pendingRenderFlags |= (RENDER_DIRTY_IND_TEX_ORDER0 << var_r23);
                    g_renderState.indTexOrder[var_r23].sScale = 0;
                    g_renderState.indTexOrder[var_r23].tScale = 0;
                }
                if (var_r20 < temp_r3_2) {
                    var_r20 = temp_r3_2;
                }
                var_r26 += 1;
                var_r23 += 1;
                var_r24 += 1;
                if (var_r26 >= list->itemCount) {
                    break;
                }
                var_r22 = (DrawItemRecord *) ((u8 *) var_r22 + 0x28);
                goto handle_item;
            } else {
handle_item:
                temp_r0_3 = g_renderState.tevStages[var_r25].indMaskB;
                if (temp_r0_3 != 0) {
                    g_renderState.tevStages[var_r25].indMaskA = temp_r0_3;
                    g_renderState.tevStages[var_r25].indMaskB = 0;
                }
                if (var_r22->type == 0) {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 4U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 1U);
                    if (var_r25 == 0) {
                        var_r21 = 4;
                        if (!(list->unk1C & 0x1800)) {
                            var_r31 |= 1;
                        }
                    }
                } else {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 0U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, var_r22->unk1);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, var_r22->unk2);
                    temp_r3_4 = var_r22->unk1;
                    temp_r0_4 = var_r22->unk2;
                    if (temp_r3_4 == 0 || temp_r0_4 == 0 || (var_r25 == 0 && (temp_r3_4 == 1 || temp_r0_4 == 1))) {
                        var_r21 = 4;
                        if (!(list->unk1C & 0x1800)) {
                            var_r31 |= 1;
                        }
                    }
                    if (temp_r3_4 == 3 || var_r22->unk2 == 3) {
                        var_r15_2 = 1;
                    }
                }
                if (var_r22->unk4 == 0) {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_ALPHA_PRESET, 2U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_ALPHA_TEXA, 2U);
                } else {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_ALPHA_PRESET, 0U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_ALPHA_TEXA, var_r22->unk5);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_ALPHA_APREV, var_r22->unk6);
                    temp_r3_5 = var_r22->unk5;
                    temp_r0_5 = var_r22->unk6;
                    if (temp_r3_5 == 0 || temp_r0_5 == 0 || (var_r25 == 0 && (temp_r3_5 == 1 || temp_r0_5 == 1))) {
                        var_r21 = 4;
                        if (!(list->unk1C & 0x1800)) {
                            var_r31 |= 2;
                        }
                    }
                    if (temp_r3_5 == 3 || var_r22->unk6 == 3) {
                        var_r15_2 = 1;
                    }
                }
                if (var_r22->unk8 >= 0) {
                    temp_r3_6 = fn_8013148C(rs, var_r26, var_r22, (s8) var_r24, list);
                    if (g_renderState.tevStages[var_r25].texCoord != var_r24 || g_renderState.tevStages[var_r25].texMap != var_r24 || g_renderState.tevStages[var_r25].channel != var_r21) {
                        g_renderState.tevStages[var_r25].texCoord = (u8) var_r24;
                        g_renderState.tevStages[var_r25].texMap = (u8) var_r24;
                        g_renderState.tevStages[var_r25].channel = (u8) var_r21;
                        g_renderState.tevStageDirtyMask |= (1 << var_r25);
                        g_renderState.tevStages[var_r25].dirty |= 0x10;
                    }
                    if (var_r20 < temp_r3_6) {
                        var_r20 = temp_r3_6;
                    }
                    var_r24 += 1;
                } else {
                    if (g_renderState.tevStages[var_r25].texCoord != 0xFF || g_renderState.tevStages[var_r25].texMap != 0xFF || g_renderState.tevStages[var_r25].channel != var_r21) {
                        g_renderState.tevStages[var_r25].texCoord = 0xFF;
                        g_renderState.tevStages[var_r25].texMap = 0xFF;
                        g_renderState.tevStages[var_r25].channel = (u8) var_r21;
                        g_renderState.tevStageDirtyMask |= (1 << var_r25);
                        g_renderState.tevStages[var_r25].dirty |= 0x10;
                    }
                }
                var_r25 += 1;
                var_r26 += 1;
                var_r22 = (DrawItemRecord *) ((u8 *) var_r22 + 0x28);
            }
        }
        if (g_renderState.numTexGens != var_r24) {
            g_renderState.numTexGens = (u8) var_r24;
            g_renderState.pendingRenderFlags |= RENDER_DIRTY_TEX_COORD_GEN;
        }
        rs->drawListNumTexGens = (u8) (var_r20 + 1);
    }
    if (var_r25 < 0x10) {
        MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 1U);
        MaybeSetSlotOption(var_r25, SLOT_OPTION_ALPHA_PRESET, 1U);
    }
    var_r21_2 = var_r24;
    var_r20_2 = g_renderState.unk6EB;
    while (var_r21_2 < 8) {
        /* Retail skips the whole slot when its handle is already 0, then
         * re-tests the handle before clearing it (a second branch on the
         * same condition - the fn_801305D8(slot, 0) setter shape). */
        if (g_renderState.texObjHandles[var_r21_2] != 0) {
            if (g_renderState.texObjHandles[var_r21_2] != 0) {
                g_renderState.texObjHandles[var_r21_2] = 0;
                g_renderState.texObjDirtyMask |= (u8) (1 << var_r21_2);
            }
            temp_r19 = 1 << var_r21_2;
            if (var_r20_2 & temp_r19) {
                SetChannelMtx(var_r21_2 + 6, lbl_8025EC40);
                SetChannelMtx(var_r21_2 + 0x10, lbl_8025EC40);
                temp_r6_2 = &g_renderState.texGens[var_r21_2];
                if (temp_r6_2->compCode != 0 || temp_r6_2->shapeCode != 4 || temp_r6_2->value != 0x3C || temp_r6_2->mode != 0xFF) {
                    temp_r6_2->compCode = 0;
                    temp_r6_2->shapeCode = 4;
                    temp_r6_2->value = 0x3C;
                    temp_r6_2->mode = 0xFF;
                    g_renderState.texGenDirtyMask |= (u8) temp_r19;
                }
                var_r20_2 &= (u8) ~temp_r19;
            }
        }
        var_r21_2 += 1;
    }
    g_renderState.unk6EB = var_r20_2;
    if (var_r15_2 != 0) {
        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, list->unk18);
    }
    if (list->unk1C & 0x10) {
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        var_r4_3 = list->blendFactors >> 4;
        if (var_r4_3 == 0) {
            var_r4_3 = 4;
        }
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, var_r4_3);
        var_r4_4 = list->blendFactors & 0xF;
        if (var_r4_4 == 0) {
            var_r4_4 = 5;
        }
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, var_r4_4);
        if (!(list->unk1C & 0x400)) {
            var_r31 |= 2;
        }
    } else {
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    }
    if (list->unk1C & 0x20) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (!(list->unk1C & 0x400)) {
            var_r31 |= 2;
        }
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 0);
    } else {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
    }
    if (var_r31 & 1) {
        SetChannelParams(0, 0x18, 0, list->defaultChanColor);
    }
    if (var_r31 & 2) {
        SetChannelParams(2, 0x18, 0, list->defaultChanColor);
    }
}
