#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>

/**
 * @note Address: 0x800ECFE8
 * @note Size: 0x14
 *
 * True 100% - real body is GX_SET_REG(gx->cpDisp, gamma, 23, 24), matching
 * pikmin2's GXFrameBuf.c exactly. Was an unconfirmed sweep placeholder
 * (fn_800ECFE8, raw M2C_FIELD offset access) before being identified while
 * landing GXInit.c/__GXInitGX.
 */
void GXSetDispCopyGamma(GXGamma gamma) {
    GX_SET_REG(__GXData->cpDisp, gamma, 23, 24);
}

/**
 * @note Address: 0x800ECFFC
 * @note Size: 0x168
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXCopyDisp, EXCEPT for the
 * `newDest`/`GX_SET_REG(reg, newDest >> 5, 11, 31)` step: pikmin2's source
 * uses the friendly macro form, but retail's actual compiled code proves
 * the `& 0x3FFFFFFF` mask is dead (the subsequent 21-bit GX_SET_REG window
 * discards those bits regardless) and folds the mask+shift+insert into a
 * single `rlwimi reg, dest, 27, 11, 31` directly off the raw pointer -
 * real Nintendo SDK source apparently hand-wrote this bitfield insert via
 * `__rlwimi` with a manually pre-rotated shift amount (32-5=27) instead of
 * going through the macro. Confirmed via direct objdump comparison of
 * obj/GXFrameBuf.o's real instruction (`elfutil.py diff`'s column labels
 * are unreliable here - see verify-disasm-before-trusting memory). This
 * dropped GXCopyDisp from 46 raw diffs (with a real 4-byte length
 * mismatch) to 16, fuzzy_match 89.7%. Remaining 16 diffs are purely the
 * established __GXData-load-scheduling gap (SDA base load point differs),
 * not a logic or instruction-selection bug.
 */
void GXCopyDisp(void *dest, GXBool doClear) {
    u32 reg;
    GXBool check;

    if (doClear) {
        reg = __GXData->zmode;
        GX_SET_REG(reg, 1, 31, 31);
        GX_SET_REG(reg, 7, 28, 30);
        GX_BP_LOAD_REG(reg);

        reg = __GXData->cmode0;
        GX_SET_REG(reg, 0, 31, 31);
        GX_SET_REG(reg, 0, 30, 30);
        GX_BP_LOAD_REG(reg);
    }

    check = GX_FALSE;
    if ((doClear || (__GXData->peCtrl & 0x7) == 3) && (__GXData->peCtrl >> 6 & 0x1) == 1) {
        check = GX_TRUE;
        reg = __GXData->peCtrl;
        GX_SET_REG(reg, 0, 25, 25);
        GX_BP_LOAD_REG(reg);
    }

    GX_BP_LOAD_REG(__GXData->cpDispSrc);
    GX_BP_LOAD_REG(__GXData->cpDispSize);
    GX_BP_LOAD_REG(__GXData->cpDispStride);

    reg = 0;
    reg = __rlwimi(reg, (u32)dest, 27, 11, 31);
    GX_SET_REG(reg, 0x4B, 0, 7);
    GX_BP_LOAD_REG(reg);

    GX_SET_REG(__GXData->cpDisp, doClear, 20, 20);
    GX_SET_REG(__GXData->cpDisp, 1, 17, 17);
    GX_SET_REG(__GXData->cpDisp, 0x52, 0, 7);
    GX_BP_LOAD_REG(__GXData->cpDisp);

    if (doClear) {
        GX_BP_LOAD_REG(__GXData->zmode);
        GX_BP_LOAD_REG(__GXData->cmode0);
    }

    if (check) {
        GX_BP_LOAD_REG(__GXData->peCtrl);
    }

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800ED164
 * @note Size: 0x18C
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXCopyTex, same `__rlwimi`
 * hand-fold fix as GXCopyDisp above (see its comment) for the
 * `newDest >> 5` bitfield-pack step. fuzzy_match 91.1%; remaining 16 diffs
 * are the established __GXData-load-scheduling gap, not this bitfield bug.
 */
void GXCopyTex(void *dest, GXBool doClear) {
    u32 reg;
    u32 reg2;
    GXBool check;

    if (doClear) {
        reg = __GXData->zmode;
        GX_SET_REG(reg, 1, 31, 31);
        GX_SET_REG(reg, 7, 28, 30);
        GX_BP_LOAD_REG(reg);

        reg = __GXData->cmode0;
        GX_SET_REG(reg, 0, 31, 31);
        GX_SET_REG(reg, 0, 30, 30);
        GX_BP_LOAD_REG(reg);
    }

    check = GX_FALSE;
    reg2 = __GXData->peCtrl;
    if (__GXData->cpTexZ && (reg2 & 0x7) != 3) {
        check = GX_TRUE;
        GX_SET_REG(reg2, 3, 29, 31);
    }

    if ((doClear || (reg2 & 0x7) == 3) && (reg2 >> 6 & 0x1) == 1) {
        check = GX_TRUE;
        GX_SET_REG(reg2, 0, 25, 25);
    }

    if (check) {
        GX_BP_LOAD_REG(reg2);
    }

    GX_BP_LOAD_REG(__GXData->cpTexSrc);
    GX_BP_LOAD_REG(__GXData->cpTexSize);
    GX_BP_LOAD_REG(__GXData->cpTexStride);

    reg = 0;
    reg = __rlwimi(reg, (u32)dest, 27, 11, 31);
    GX_SET_REG(reg, 0x4B, 0, 7);
    GX_BP_LOAD_REG(reg);

    GX_SET_REG(__GXData->cpTex, doClear, 20, 20);
    GX_SET_REG(__GXData->cpTex, 0, 17, 17);
    GX_SET_REG(__GXData->cpTex, 0x52, 0, 7);
    GX_BP_LOAD_REG(__GXData->cpTex);

    if (doClear) {
        GX_BP_LOAD_REG(__GXData->zmode);
        GX_BP_LOAD_REG(__GXData->cmode0);
    }

    if (check) {
        GX_BP_LOAD_REG(__GXData->peCtrl);
    }

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800ED2F0
 * @note Size: 0x38
 *
 * Real logic 100% - direct port of pikmin2's real GXFrameBuf.c
 * GXClearBoundingBox. NOT byte-matched: the __GXData-load-scheduling gap
 * (same not-per-function-closable -O4 class as GXSetClipMode/GXSetNumChans/
 * GXSetFieldMask - see kero_mwcc_typedef_register_alloc memory) - retail
 * loads __GXData right after the function's first instruction (word offset
 * 4) into a register that stays live across both GX_BP_LOAD_REG calls, our
 * compile defers the same load until immediately before the final
 * bpSentNot write (word offset 0x2c) - confirmed via direct disasm; an
 * earlier version of this comment had the direction backwards. Isolated
 * into its own decomp-permuter target and run for 9,000+ iterations
 * unattended (target.o assembled from the dtk asm dump so the permuter
 * scores against just this symbol) - never found a candidate better than
 * the current source's own score, same negative outcome as the much more
 * thoroughly investigated GXSetClipMode (see that function's comment in
 * GXTransform.c for the full method and the ~70 hand variants that were
 * also tried there and apply equally to this shape). MERGED 2026-09-02
 * from the former GXFrameBuf_3.c once it became address-contiguous with
 * this file.
 */
void GXClearBoundingBox(void) {
    GX_BP_LOAD_REG(0x550003FF);
    GX_BP_LOAD_REG(0x560003FF);
    __GXData->bpSentNot = 0;
}
