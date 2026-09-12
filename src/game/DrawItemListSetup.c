#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/GetTexCacheEntryPtr.h"
#include "game/SetChannelMtx.h"
#include "game/BuildRotationMatrices.h"
#include <dolphin/gx/GXTexture.h>
#include "game/GetReflectionAngle.h"
#include "game/MtxRowConcat.h"
#include "game/TransformPoint.h"
#include "game/Vec3NormalizeH.h"
#include "game/MessageChannelParams.h"

/* Shared render/message-channel state blob - see game/RenderPipelineState.c's
 * own comment on g_renderState (the same object, lbl_8029A810). This
 * file is the OTHER "fn_80130930" (real address 0x80130930) - NOT to be
 * confused with game/DrawEngineFlush.c's MaybeFlushChannelState, which
 * sits at a similar-looking but different address (0x8012F734). Found
 * while tracing what calls fn_80130930 (game/DrawEngineFlush.c's own
 * fn_8013069C, which passes &lbl_8029A810 as arg0 - confirmed via raw
 * disasm at its own call site, not guessed). */
extern u8 lbl_8029A810[0x1420];

/* real body at 0x80132290 - see game/SetChannelMtx.c: `colorPtr` is
 * actually a full Mtx44, not a color. Declared in game/SetChannelMtx.h. */
extern f32 lbl_8029FDC0;
extern Mtx44 lbl_8025EC40;

/* real 2-arg signature (base, texCacheIndex) confirmed via disasm -
 * returns base + texCacheIndex*0x40 + 8, a tiny slot-pointer helper
 * (real address 0x8012DA30, size 0x14). Declared in
 * game/GetTexCacheEntryPtr.h. */
/* real 3-arg signature (dst, base, src) confirmed via disasm; now landed
 * for real - see game/MtxRowConcat.c (a 4x4 row*matrix multiply). */
extern f32 lbl_8029FDC8;
extern f32 lbl_8029FDD8;
extern f32 lbl_8029FDDC;

 /* was fn_801404E0, now landed - see game/TransformPoint.c */
/* real signature confirmed via game/GetReflectionAngle.c - true
 * 100% landed there already (return kHalfPi - fn_801405CC()) under
 * its numeric placeholder name; takes no args. CONFIRMED sink: its
 * return value (f1) passes straight through as AxisAngleToMtx44's own real
 * 3rd argument (angle) - found while decompiling AxisAngleToMtx44 itself
 * and seeing it forward an unread f1 straight into SinCosPoly with no
 * intervening write; this call site was missing that argument entirely
 * (the classic K&R dead-register trap), now fixed. */
/* real body at 0x80142474 - see game/AxisAngleToMtx44.c (a Rodrigues'-
 * formula axis+angle to rotation-matrix builder). */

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
     * sites: 2 MaybeSetChannelParams(..., 0x7F, ...) calls' `lwz r9/r6,
     * 0(r30)` va_arg reads, and 2 MaybeSetChannelParams(..., 0x18, ...)
     * calls' own `lwz r6, 0(r30)`) - a packed GXColor default fed to
     * MaybeSetChannelParams's own matColor-default vararg slot (bit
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

/* One entry in the per-channel-color-source scan table starting at
 * lbl_8029A810+0x1D8, stride sizeof(this) - real field layout only
 * partially confirmed; NOT the same table as game/MessageChannelParams.c's
 * own +0x4D8 record (different stride, different offsets). */
typedef struct ChanColorSource {
    u16 type;   /* +0x0 - 1/2/3 select different accumulation paths below */
    u16 flags;  /* +0x2 */
    u8 pad4[0x18];
    s32 unk1C;  /* +0x1C - accumulated into the litColorMask total */
    u8 pad20[0x60 - 0x20];
} ChanColorSource; /* 0x60 bytes */

/**
 * @note Address: 0x8013148C
 * @note Size: 0x4B4
 *
 * Per-item texture-object setup (GXInitTexObjWrapMode/GXInitTexObjLOD,
 * marking base+0x6E8/+0x1170 dirty when they change - the same table
 * MaybeFlushChannelState's own GXLoadTexObj loop reads, game/
 * DrawEngineFlush.c) plus a texGen-mode dispatch on item->texGenMode's high
 * nibble: 0x20 is a real no-op; 0 writes a static TexCoordGenRecord
 * (mode=0x3C, disabled/GX_TG_MTX3x4-shaped, value=lo-nibble+4) and clears
 * the item's pending-color bit (+0x6EB); 0x10/0x30 compute a
 * reflection-based channel color (real Gekko paired-single math, hand-
 * transcribed from disasm - see ComputeReflectionGate/
 * ComputeReflectionVectors's own comments) and a dynamic TexCoordGenRecord
 * (mode=1, shape/value packed from texGenId). Called from fn_80130930
 * once per draw-item, feeding lbl_8029A810+0x6F4/+0xB14. Not yet called
 * from any landed file besides fn_80130930 (game/DrawItemListSetup.c
 * itself). UPDATED: the whole-function stack-frame-STRATEGY gap
 * previously documented here is now understood and mostly fixed - the
 * `color[16]` local in the 0x10/0x30 texGen case needs real 16-byte
 * alignment (`__attribute__((aligned(16)))`), which is what makes MWCC
 * emit retail's dynamic realignment prologue (`clrlwi/subfic/stwux`)
 * instead of a plain static `stwu` frame; the file's own `extra_cflags`
 * also needed `-use_lmw_stmw on` to get retail's inline `stmw` register
 * save instead of a `_savegpr_N` runtime-helper call. A separate real
 * bug was also found and fixed: the `*(void **) (base + 0x116C)` texture-
 * cache-pointer read used the `base` parameter, but retail's relocation
 * at that exact instruction targets `lbl_8029A810` directly (confirmed
 * via raw_bytes_match's relocation-target comparison) - reads
 * `lbl_8029A810 + 0x116C` unconditionally instead (always the same
 * address at every real call site regardless) - that field is now named
 * RenderState.texCacheBase (include/game/RenderPipelineState.h).
 * raw_bytes_match now
 * 244/319 instructions differ (was 258) with the prologue strategy
 * fully matching; the remaining gap is retail preserving `itemIndex`
 * across the `GetTexCacheEntryPtr` call via one fewer callee-saved
 * register than this compile uses (retail's `stmw` starts at r27, ours
 * at r26) - not yet identified how retail avoids needing a persistent
 * register for it. fn_801405A4's real argument register usage is also
 * still unconfirmed (called with no explicit r3/r4 setup at its one
 * real call site).
 */
s32 fn_8013148C(u8 *base, s32 itemIndex, DrawItemRecord *item, s16 texGenId, DrawItemList *list) {
    void *texObj = GetTexCacheEntryPtr(((RenderState *) lbl_8029A810)->texCacheBase, item->unk8);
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
    {
        void **texHandleSlot = (void **) (base + itemIndex * 4 + 0x1170);

        if (changed != 0 || *texHandleSlot != texObj) {
            *(u8 *) (base + 0x6E8) |= (u8) (1 << itemIndex);
            *(void **) (base + itemIndex * 4 + 0x1170) = texObj;
        }
    }

    mode = item->texGenMode;
    hiNibble = mode & 0xF0;
    loNibble = mode & 0xF;
    switch (hiNibble) {
    case 0x20:
        break;
    case 0: {
        u8 pendingMask = ((RenderState *) base)->unk6EB;
        s32 bit = 1 << itemIndex;
        u8 *texGen = base + itemIndex * 4 + 0xB14;

        if (pendingMask & bit) {
            ((RenderState *) base)->unk6EB = (u8) (pendingMask & ~bit);
        }
        if (*(s32 *) texGen != 0 || texGen[1] != loNibble + 4 || texGen[2] != 0x3C || texGen[3] != 0xFF) {
            *(s32 *) texGen = 0;
            texGen[1] = (u8) (loNibble + 4);
            texGen[2] = 0x3C;
            texGen[3] = 0xFF;
            *(u8 *) (base + 0x6E9) |= (u8) bit;
        }
        break;
    }
    case 0x30:
    case 0x10: {
        s32 bit = 1 << itemIndex;
        f32 color[16] __attribute__((aligned(16)));
        u8 *texGen = (base + ((2 * itemIndex) * 2)) + 0xB14;
        s32 texGenBase;

        ((RenderState *) base)->unk6EB |= (u8) bit;
        if (((RenderState *) base)->dirtyChannelMask & 3) {
            fn_801402A8(base + 0x80, base, base + 0x40);
        }
        memcpy(color, base + 0x80, 0x40);
        color[12] = lbl_8029FDC0;
        color[13] = lbl_8029FDC0;
        color[14] = lbl_8029FDC0;
        if (list->unk1C & 0x2000) {
            f32 dir[3];

            TransformPoint(dir, base + 0x1410, base + 0x80);
            fn_80140E6C(dir);
            if (ComputeReflectionGate(dir, lbl_8025EC40[2]) < lbl_8029FDC8) {
                f32 reflectRaw[3];
                Mtx44 reflected;
                f32 angle;

                ComputeReflectionVectors(dir, lbl_8025EC40[2], reflectRaw);
                angle = fn_801405A4();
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

        texGenBase = itemIndex * 3;
        if (*(s32 *) texGen != 0 || texGen[1] != 1 || texGen[2] != texGenBase + 0x1E || (texGen[3] & 0x7F) != texGenBase + 0x40 || ((texGen[3] >> 7) & 1) != 1) {
            *(s32 *) texGen = 0;
            texGen[1] = 1;
            texGen[2] = (u8) (texGenBase + 0x1E);
            texGen[3] = (u8) ((texGenBase + 0x40) | 0x80);
            *(u8 *) (base + 0x6E9) |= (u8) bit;
        }
        break;
    }
    }
    return itemIndex;
}

/**
 * @note Address: 0x80130930
 * @note Size: 0xB5C
 *
 * A per-frame "configure the draw-item list's render/channel/slot state"
 * pass - called from game/DrawEngineFlush.c's fn_8013069C whenever the
 * active draw target changes (arg0 always == &lbl_8029A810 at every real
 * call site, but kept as a real parameter matching the ABI - m2c's own
 * `arg0->` dereferences throughout this function's body suggest retail's
 * source parameterized it, not hardcoded the global). Iterates a
 * DrawItemList (up to 8 real items): items of type 0x16 get an
 * indirect-texture-matrix record (lbl_8029A810+0x1044, stride 0x1C - the
 * same table MaybeFlushChannelState's own GXSetIndTexMtx loop, +0x1042
 * mask, consumes) built from their unk18/1C/20/24 floats; all other
 * items get MaybeSetSlotOption color/blend calls plus a TEV-stage-table
 * update via the still-unidentified fn_8013148C (feeding
 * lbl_8029A810+0x6F4's dirty/texCoord/texMap/channel fields directly -
 * see game/DrawEngineFlush.c's TevStageRecord). Also seeds newly-lit
 * channel colors (+0x6EB mask -> SetChannelMtx) with a small
 * default TexCoordGen entry, and applies the list's own blend-factor/
 * flag bits via SetRenderOption(0x13/0x14/0x1B/0xF/0x19/0x18/0x103)
 * + MaybeSetChannelParams.
 *
 * First attempt: a deliberately literal, variable-for-variable port of
 * the m2c decompile (kept m2c's own var_rXX/temp_rXX naming rather than
 * renaming into a cleaner-looking but riskier restructure - this
 * function has enough real pointer-arithmetic reuse across 5 different
 * incrementing cursors that a first pass at renaming introduced 2 real
 * bugs, caught by re-deriving against the raw m2c output; kept literal
 * instead). Many `unkXXX` fields' GX-level meaning isn't independently
 * confirmed beyond "these feed MaybeSetSlotOption/SetRenderOption/
 * MaybeSetChannelParams" - see kero_maybeflushchannelstate memory for
 * the broader picture this function feeds into.
 *
 * REAL BUG found and fixed 2026-09-06 (first real diff against retail -
 * this function had never actually been checked): all 4 of this
 * function's own `MaybeSetChannelParams(..., 0x7F, ...)`/`(..., 0x18,
 * ...)` calls were passing the WRONG varargs. `MaybeSetChannelParams`
 * is a real varargs function (game/MessageChannelParams.c) whose
 * fieldMask selects how many optional u8/u32 arguments follow; with
 * fieldMask 0x7F that's 7 required varargs, but this function's calls
 * only supplied 5-6, silently leaving MaybeSetChannelParams reading
 * uninitialized stack/register garbage for the missing slots (a real,
 * shipped-game-affecting correctness bug, not a decomp-only cosmetic
 * gap). Ground-truth disasm (each call's own `lwz r9/r6, 0(r30)` +
 * `stw r8, 8(r1)`) pinned down the real missing pieces: the leading
 * `var_r5`/`var_r15` vararg, and a genuinely NEW confirmed
 * DrawItemList field at offset 0 (now `defaultChanColor`) that several
 * calls need as their matColor-default vararg - a DIFFERENT field from
 * `unk18` (offset 0x18), which an earlier draft had wrongly
 * substituted in its place at all 4 call sites. `unk18` itself was
 * also mistyped `f32` (fixed to `u32`, a packed GXColor never actually
 * converted from a float - confirmed via its own real
 * SetRenderOption(TEV_COLOR0_ALIAS,...) call site using a plain `lwz`,
 * never `lfs`). Fixing these closed several real correctness gaps;
 * fuzzy match improved 77.9% -> 80.4%. The remaining ~700-word raw
 * diff is overwhelmingly register-allocation/scheduling noise (this
 * function has an enormous number of live pointer cursors across a
 * ~450-line body) - not yet chased instruction-by-instruction given
 * the scale; a genuinely open, low-priority cleanup target.
 */
void fn_80130930(u8 *arg0, DrawItemList *arg1) {
    s32 sp8;
    ChanColorSource *var_r7;
    u8 *var_r17;
    u8 *var_r27;
    u8 *var_r28;
    f32 temp_f2, temp_f3, temp_f4, temp_f5;
    s32 temp_r0_2;
    s32 temp_r19;
    s32 temp_r3_2, temp_r3_6;
    s32 temp_r4_2;
    s32 var_r15, var_r15_2;
    s32 var_r16_2;
    s32 var_r18, var_r18_2;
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
    u8 *temp_r3_3, *temp_r3_7;
    u8 *temp_r4;
    u8 *temp_r4_3;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r6, *temp_r6_2;
    u8 *var_r17_2;
    DrawItemRecord *var_r22;
    u8 *var_r4_2;

    var_r8 = 2;
    var_r5 = 0;
    var_r16 = 0;
    var_r7 = (ChanColorSource *) (arg0 + 0x1D8);
    var_r15 = 0;
    *(u8 *) (arg0 + 0x1CC) = 1;
    temp_r17 = ((arg1->unk1C & 0x800) | 0x1000) != 0;
    if (((RenderState *) arg0)->lightingEnabled != 0) {
        var_r6 = ((RenderState *) arg0)->lightRequestMask;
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
        var_r7 = (ChanColorSource *) ((u8 *) var_r7 + 0x60);
    }
    if (var_r5 != 0) {
        sp8 = var_r8;
        MaybeSetChannelParams(0, 0x7F, var_r5, 0U, var_r16, temp_r17, arg1->defaultChanColor, 2U, sp8);
        if (var_r15 != 0) {
            sp8 = 1;
            MaybeSetChannelParams(1, 0x7F, var_r15, 0U, var_r16, temp_r17, arg1->defaultChanColor, 1, sp8);
        }
    } else if (var_r15 != 0) {
        sp8 = 1;
        MaybeSetChannelParams(0, 0x7F, var_r15, 0U, var_r16, temp_r17, arg1->defaultChanColor, 1, sp8);
    } else {
        MaybeSetChannelParams(0, 1, 0);
        MaybeSetChannelParams(2, 1, 0);
        if (temp_r17 == 1) {
            MaybeSetChannelParams(0, 8, 1);
        }
    }

    var_r26 = 0;
    var_r31 = 0;
    /* +0x1040 is a u8 (indirect-stage bitmask), not s32 - see
     * game/DrawEngineFlush.c's own fn_8013069C/MaybeFlushChannelState
     * comments; confirmed real via that file's own disasm (stb, not stw). */
    *(u8 *) (arg0 + 0x1040) = 0;
    var_r20 = 0;
    var_r23 = 0;
    var_r24 = 0;
    var_r15_2 = 0;
    if (arg1->itemCount == 0) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
        if (*(u8 *) (arg0 + 0x6E7) != 0) {
            *(u8 *) (arg0 + 0x6E7) = 0;
            ((RenderState *) arg0)->pendingRenderFlags |= 0x100000;
        }
        *(u32 *) (arg0 + 0x1170) = 0;
        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 3U);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 3U);
        /* +0x70C/+0x70D/+0x709/+0x70A/+0x70B are all just stage 0's own
         * TevStageRecord fields (0x6F4+0x18/0x19/0x15/0x16/0x17 -
         * indMaskA/indMaskB/texCoord/texMap/channel, include/game/
         * DrawEngineFlush.h), addressed here via raw computed offsets
         * instead of `((TevStageRecord*)(arg0+0x6F4))[0].xxx` - see game/
         * MessageTextureCache.c's own BindTextTexture, which does the
         * identical +0x70C/+0x70D shuffle. */
        if (*(u8 *) (arg0 + 0x70D) != 0) {
            *(u8 *) (arg0 + 0x70C) = *(u8 *) (arg0 + 0x70D);
            *(u8 *) (arg0 + 0x70D) = 0;
        }
        if (*(u8 *) (arg0 + 0x709) != 0xFF || *(u8 *) (arg0 + 0x70A) != 0xFF || *(u8 *) (arg0 + 0x70B) != 4) {
            *(u8 *) (arg0 + 0x709) = 0xFF;
            *(u8 *) (arg0 + 0x70A) = 0xFF;
            *(u8 *) (arg0 + 0x70B) = 4;
            *(u8 *) (arg0 + 0x6E4) |= 1;
            *(u8 *) (arg0 + 0x708) |= 0x10;
        }
        if (!(arg1->unk1C & 0x1800)) {
            var_r31 = 1;
        }
        var_r25 = 1;
        *(u8 *) (arg0 + 0x6EA) = 0;
    } else {
        var_r18 = 0;
        var_r22 = arg1->items;
        var_r16_2 = 0;
        var_r28 = arg0;
        var_r17 = arg0 + 0 * 0x1C;
        var_r27 = arg0;
        var_r25 = 0;
        while (var_r26 < arg1->itemCount) {
            var_r21 = 0xFF;
            if (var_r22->type == 0x16) {
                temp_r0_2 = 1 << var_r23;
                temp_r4 = var_r28 + var_r16_2 + 0x714;
                if (!(*(u8 *) (var_r28 + 0x70D) & temp_r0_2) || temp_r4[0] != 0 || temp_r4[1] != 7 || temp_r4[2] != var_r23 + 1 || temp_r4[3] != 0 || temp_r4[4] != 0 || temp_r4[5] != 0 || temp_r4[6] != 0 || temp_r4[7] != 0) {
                    temp_r5 = arg0 + var_r18;
                    temp_r5[0x70C] |= (u8) temp_r0_2;
                    temp_r5[0x70D] |= (u8) temp_r0_2;
                    temp_r4[0] = 0;
                    temp_r4[1] = 7;
                    temp_r4[2] = (u8) (var_r23 + 1);
                    temp_r4[3] = 0;
                    temp_r4[4] = 0;
                    temp_r4[5] = 0;
                    temp_r4[6] = 0;
                    temp_r4[7] = 0;
                }
                temp_r4_2 = var_r23 + 1;
                *(u8 *) (arg0 + 0x1040) |= (u8) temp_r0_2;
                temp_f2 = var_r22->unk18;
                temp_f5 = -var_r22->unk24;
                temp_f3 = var_r22->unk20;
                temp_f4 = var_r22->unk1C;
                var_r4_2 = NULL;
                if (temp_r4_2 != 4 && temp_r4_2 != 8) {
                    if (temp_r4_2 > 0 && temp_r4_2 < 4) {
                        var_r4_2 = var_r17 + 0x1044;
                    } else if (temp_r4_2 >= 8 && temp_r4_2 < 0xC) {
                        var_r4_2 = arg0 + (var_r23 - 2) * 0x1C + 0x1044;
                    } else if (temp_r4_2 >= 4 && temp_r4_2 < 8) {
                        var_r4_2 = arg0 + (var_r23 - 1) * 0x1C + 0x1044;
                    }
                }
                if (var_r4_2 != NULL) {
                    if (*(s8 *) (var_r4_2 + 0x18) != 0) {
                        *(s8 *) (var_r4_2 + 0x18) = 0;
                        *(u16 *) (arg0 + 0x1042) |= (u16) temp_r0_2;
                    }
                    if (*(f32 *) (var_r4_2 + 0) != temp_f2 || *(f32 *) (var_r4_2 + 4) != temp_f3 || *(f32 *) (var_r4_2 + 8) != lbl_8029FDC0 || *(f32 *) (var_r4_2 + 0xC) != temp_f4 || *(f32 *) (var_r4_2 + 0x10) != temp_f5 || *(f32 *) (var_r4_2 + 0x14) != lbl_8029FDC0) {
                        *(u16 *) (arg0 + 0x1042) |= (u16) temp_r0_2;
                        *(f32 *) (var_r4_2 + 0) = temp_f2;
                        *(f32 *) (var_r4_2 + 4) = temp_f3;
                        *(f32 *) (var_r4_2 + 8) = lbl_8029FDC0;
                        *(f32 *) (var_r4_2 + 0xC) = temp_f4;
                        *(f32 *) (var_r4_2 + 0x10) = temp_f5;
                        *(f32 *) (var_r4_2 + 0x14) = lbl_8029FDC0;
                    }
                }
                temp_r3_2 = fn_8013148C(arg0, var_r26, var_r22, (s8) var_r24, arg1);
                temp_r5_2 = var_r27 + 0x1140;
                if (*(u8 *) (var_r27 + 0x1140) != var_r24 || temp_r5_2[1] != var_r24) {
                    ((RenderState *) arg0)->pendingRenderFlags |= (0x400000 << var_r23);
                    *(u8 *) (var_r27 + 0x1140) = (u8) var_r24;
                    temp_r5_2[1] = (u8) var_r24;
                }
                temp_r6 = var_r27 + 0x1140;
                if (*(u16 *) (var_r27 + 0x1142) != 0 || temp_r6[3] != 0) {
                    ((RenderState *) arg0)->pendingRenderFlags |= (0x400000 << var_r23);
                    temp_r6[2] = 0;
                    temp_r6[3] = 0;
                }
                if (var_r20 < temp_r3_2) {
                    var_r20 = temp_r3_2;
                }
                var_r26 += 1;
                var_r17 += 0x1C;
                var_r27 += 4;
                var_r23 += 1;
                var_r24 += 1;
                var_r16_2 += 8;
                if (var_r26 >= arg1->itemCount) {
                    break;
                }
                var_r22 = (DrawItemRecord *) ((u8 *) var_r22 + 0x28);
                goto handle_item;
            } else {
handle_item:
                temp_r3_3 = var_r28 + 0x6F4;
                temp_r0_3 = *(u8 *) (var_r28 + 0x70D);
                if (temp_r0_3 != 0) {
                    temp_r3_3[0x18] = temp_r0_3;
                    temp_r3_3[0x19] = 0;
                }
                if (var_r22->type == 0) {
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 4U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2U);
                    MaybeSetSlotOption(var_r25, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 1U);
                    if (var_r25 == 0) {
                        var_r21 = 4;
                        if (!(arg1->unk1C & 0x1800)) {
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
                        if (!(arg1->unk1C & 0x1800)) {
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
                        if (!(arg1->unk1C & 0x1800)) {
                            var_r31 |= 2;
                        }
                    }
                    if (temp_r3_5 == 3 || var_r22->unk6 == 3) {
                        var_r15_2 = 1;
                    }
                }
                if (var_r22->unk8 >= 0) {
                    temp_r3_6 = fn_8013148C(arg0, var_r26, var_r22, (s8) var_r24, arg1);
                    temp_r4_3 = var_r28 + 0x6F4;
                    if (*(u8 *) (var_r28 + 0x709) != var_r24 || temp_r4_3[0x16] != var_r24 || temp_r4_3[0x17] != var_r21) {
                        temp_r4_3[0x15] = (u8) var_r24;
                        temp_r4_3[0x16] = (u8) var_r24;
                        temp_r4_3[0x17] = (u8) var_r21;
                        *(u16 *) (arg0 + 0x6E4) |= (1 << var_r25);
                        temp_r4_3[0x14] |= 0x10;
                    }
                    if (var_r20 < temp_r3_6) {
                        var_r20 = temp_r3_6;
                    }
                    var_r24 += 1;
                } else {
                    temp_r3_7 = var_r28 + 0x6F4;
                    if (*(u8 *) (var_r28 + 0x709) != 0xFF || temp_r3_7[0x16] != 0xFF || temp_r3_7[0x17] != var_r21) {
                        temp_r3_7[0x15] = 0xFF;
                        temp_r3_7[0x16] = 0xFF;
                        temp_r3_7[0x17] = (u8) var_r21;
                        *(u16 *) (arg0 + 0x6E4) |= (1 << var_r25);
                        temp_r3_7[0x14] |= 0x10;
                    }
                }
                var_r28 += 0x40;
                var_r18 += 0x40;
                var_r25 += 1;
                var_r26 += 1;
                var_r22 = (DrawItemRecord *) ((u8 *) var_r22 + 0x28);
            }
        }
        if (*(u8 *) (arg0 + 0x6E7) != var_r24) {
            *(u8 *) (arg0 + 0x6E7) = (u8) var_r24;
            ((RenderState *) arg0)->pendingRenderFlags |= 0x100000;
        }
        *(s8 *) (arg0 + 0x6EA) = (s8) (var_r20 + 1);
    }
    if (var_r25 < 0x10) {
        MaybeSetSlotOption(var_r25, SLOT_OPTION_COLOR_PRESET, 1U);
        MaybeSetSlotOption(var_r25, SLOT_OPTION_ALPHA_PRESET, 1U);
    }
    var_r18_2 = var_r24 * 4;
    var_r21_2 = var_r24;
    var_r20_2 = ((RenderState *) arg0)->unk6EB;
    var_r17_2 = arg0 + var_r18_2;
    while (var_r21_2 < 8) {
        if (*(u32 *) (var_r17_2 + 0x1170) == 0) {
            *(u32 *) (arg0 + var_r18_2 + 0x1170) = 0;
            *(u8 *) (arg0 + 0x6E8) |= (u8) (1 << var_r21_2);
        }
        temp_r19 = 1 << var_r21_2;
        if (var_r20_2 & temp_r19) {
            SetChannelMtx(var_r21_2 + 6, lbl_8025EC40);
            SetChannelMtx(var_r21_2 + 0x10, lbl_8025EC40);
            temp_r6_2 = var_r17_2 + 0xB14;
            if (*(u32 *) (var_r17_2 + 0xB14) != 0 || temp_r6_2[1] != 4 || temp_r6_2[2] != 0x3C || temp_r6_2[3] != 0xFF) {
                *(u32 *) (var_r17_2 + 0xB14) = 0;
                temp_r6_2[1] = 4;
                temp_r6_2[2] = 0x3C;
                temp_r6_2[3] = 0xFF;
                *(u8 *) (arg0 + 0x6E9) |= (u8) temp_r19;
            }
            var_r20_2 &= (u8) ~temp_r19;
        }
        var_r17_2 += 4;
        var_r18_2 += 4;
        var_r21_2 += 1;
    }
    ((RenderState *) arg0)->unk6EB = var_r20_2;
    if (var_r15_2 != 0) {
        SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, arg1->unk18);
    }
    if (arg1->unk1C & 0x10) {
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        var_r4_3 = arg1->blendFactors >> 4;
        if (var_r4_3 == 0) {
            var_r4_3 = 4;
        }
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, var_r4_3);
        var_r4_4 = arg1->blendFactors & 0xF;
        if (var_r4_4 == 0) {
            var_r4_4 = 5;
        }
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, var_r4_4);
        if (!(arg1->unk1C & 0x400)) {
            var_r31 |= 2;
        }
    } else {
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    }
    if (arg1->unk1C & 0x20) {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        if (!(arg1->unk1C & 0x400)) {
            var_r31 |= 2;
        }
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 0);
    } else {
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
    }
    if (var_r31 & 1) {
        MaybeSetChannelParams(0, 0x18, 0, arg1->defaultChanColor);
    }
    if (var_r31 & 2) {
        MaybeSetChannelParams(2, 0x18, 0, arg1->defaultChanColor);
    }
}
