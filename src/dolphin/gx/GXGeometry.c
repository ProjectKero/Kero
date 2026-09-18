#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXAttr.h>
#include <dolphin/gx/GXMisc.h>
#include <dolphin/gx/GXIntrinsics.h>
#include <dolphin/gx/GXBump.h>

/* MERGED 2026-09-04 from the former GXGeometry_2.c (real address 0x800EC30C,
 * size 0x80) once it became address-contiguous with this file's own GXBegin
 * claim (0x800EC38C immediately follows it) - pure file-fusion, re-verified
 * raw_bytes_match-identical after the merge. __GXUpdateBPMask (pikmin2) is a
 * real no-op in this retail build, confirmed via disasm: its call slot here
 * is a literal blr-only stub. Real identity confirmed 2026-09-12 (pikmin2's
 * own GXBump.c defines it, real address/size match) - was landed earlier
 * under dtk's own auto-assigned placeholder name (Nop_800EED08.c) before
 * that confirmation; now fused into dolphin/gx/GXBump.c under its real
 * name. */
void __GXSetDirtyState(void) {
    u32 dirtyFlags = __GXData->dirtyState;

    if (dirtyFlags & 1) {
        __GXSetSUTexRegs();
    }
    if (dirtyFlags & 2) {
        __GXUpdateBPMask();
    }
    if (dirtyFlags & 4) {
        __GXSetGenMode();
    }
    if (dirtyFlags & 8) {
        __GXSetVCD();
    }
    if (dirtyFlags & 0x10) {
        __GXSetVAT();
    }
    if (dirtyFlags & 0x18) {
        __GXCalculateVLim();
    }

    __GXData->dirtyState = 0;
}

/**
 * @note Address: 0x800EC38C
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGeometry.c GXBegin, true 100%. Prepended
 * here since contiguous with __GXSendFlushPrim below. Previously a
 * game-specific hedge "MaybeReserveDrawSpace" until confirmed via disasm.
 */
void __GXSendFlushPrim(void);

/* Real body duplicated here as a file-local static (distinct from the real,
 * externally-callable __GXSetDirtyState defined above) since retail's
 * GXBegin inlines this whole body at its call site (-inline auto, same-TU
 * only) rather than making a real function call - matches pikmin2's own
 * real source structure, where __GXSetDirtyState is defined in GXGeometry.c
 * itself and GXBegin's own inlined copy is a separate compiled instance.
 * Renamed from the real function's own name (which it shadowed before this
 * file's merge with GXGeometry_2.c) to avoid a same-TU redefinition - a
 * static function's source-level name never appears in relocations or
 * affects compiled bytes, so this rename is a pure no-op for the object's
 * actual content. */
static void __GXSetDirtyStateInlined(void) {
    u32 dirtyFlags = __GXData->dirtyState;

    if (dirtyFlags & 1) {
        __GXSetSUTexRegs();
    }
    if (dirtyFlags & 2) {
        __GXUpdateBPMask();
    }
    if (dirtyFlags & 4) {
        __GXSetGenMode();
    }
    if (dirtyFlags & 8) {
        __GXSetVCD();
    }
    if (dirtyFlags & 0x10) {
        __GXSetVAT();
    }
    if (dirtyFlags & 0x18) {
        __GXCalculateVLim();
    }

    __GXData->dirtyState = 0;
}

void GXBegin(GXPrimitive type, GXVtxFmt fmt, u16 vertNum) {
    if (__GXData->dirtyState) {
        __GXSetDirtyStateInlined();
    }

    if (GX_CHECK_FLUSH()) {
        __GXSendFlushPrim();
    }

    GX_WRITE_U8(fmt | type);
    GX_WRITE_U16(vertNum);
}

/**
 * @note Address: 0x800EC45C
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGeometry.c __GXSendFlushPrim. Contiguous
 * with GXBegin above. Real logic 100% correct - remaining gap is a pure
 * register-allocation difference: retail reuses vNum's own register to
 * compute `sz` (overwriting it), forcing a fresh reload of vNum for the
 * GX_WRITE_U16 call below; our compile keeps vNum cached in its original
 * register and computes `sz` into a separate one, needing no reload. Tried
 * hoisting vNum into an explicit local first - no change - not chased
 * further.
 */
void __GXSendFlushPrim(void) {
    u32 i;
    u32 sz = __GXData->vNum * __GXData->vLim;

    GX_WRITE_U8(0x98);
    GX_WRITE_U16(__GXData->vNum);

    for (i = 0; i < sz; i += 4) {
        GX_WRITE_U32(0);
    }

    __GXData->bpSentNot = GX_TRUE;
}

/**
 * @note Address: 0x800EC4E4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetLineWidth. Prepended
 * here since contiguous with GXSetPointSize below.
 */
void GXSetLineWidth(u8 width, GXTexOffset offsets) {
    GX_SET_REG(__GXData->lpSize, width, 24, 31);
    GX_SET_REG(__GXData->lpSize, offsets, 13, 15);

    GX_BP_LOAD_REG(__GXData->lpSize);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EC524
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetPointSize. Contiguous
 * with GXSetLineWidth above.
 */
void GXSetPointSize(u8 size, GXTexOffset offsets) {
    GX_SET_REG(__GXData->lpSize, size, 16, 23);
    GX_SET_REG(__GXData->lpSize, offsets, 10, 12);

    GX_BP_LOAD_REG(__GXData->lpSize);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EC564
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGeometry.c GXEnableTexOffsets.
 * Contiguous with GXSetPointSize above.
 */
void GXEnableTexOffsets(GXTexCoordID coord, GXBool line, GXBool point) {
    GX_SET_REG(__GXData->suTs0[coord], line, 13, 13);
    GX_SET_REG(__GXData->suTs0[coord], point, 12, 12);

    GX_BP_LOAD_REG(__GXData->suTs0[coord]);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EC5AC
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetCullMode (front/back
 * swapped, matching pikmin2's own real body exactly). Prepended here since
 * contiguous with this file's existing __GXSetGenMode claim.
 */
void GXSetCullMode(GXCullMode mode) {
    switch (mode) {
    case 1: /* GX_CULL_FRONT */
        mode = 2; /* GX_CULL_BACK */
        break;
    case 2: /* GX_CULL_BACK */
        mode = 1; /* GX_CULL_FRONT */
        break;
    }

    GX_SET_REG(__GXData->genMode, mode, 16, 17);
    __GXData->dirtyState |= 4;
}

/**
 * @note Address: 0x800EC5F0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXGeometry.c GXSetCoPlanar. Contiguous
 * with GXSetCullMode above.
 */
void GXSetCoPlanar(GXBool enable) {
    GX_SET_REG(__GXData->genMode, enable, 12, 12);
    GX_BP_LOAD_REG(0xFE080000);
    GX_BP_LOAD_REG(__GXData->genMode);
}

void __GXSetGenMode(void) {
    GX_BP_LOAD_REG(__GXData->genMode);
    __GXData->bpSentNot = GX_FALSE;
}
