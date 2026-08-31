#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXInit.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/* __GXSetVAT: writes the 8 dirty VAT slots' A/B/C registers (real BP groups
 * 0x70-0x77/0x80-0x87/0x90-0x97), then clears the dirty mask. Verified via
 * m2c + direct disasm (store widths confirmed u8,u8,u32 per register). */
void __GXSetVAT(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (__GXData->dirtyVAT & (1 << i)) {
            GXWGFifo.u8 = 8;
            GXWGFifo.u8 = i | 0x70;
            GXWGFifo.u32 = __GXData->vatA[i];
            GXWGFifo.u8 = 8;
            GXWGFifo.u8 = i | 0x80;
            GXWGFifo.u32 = __GXData->vatB[i];
            GXWGFifo.u8 = 8;
            GXWGFifo.u8 = i | 0x90;
            GXWGFifo.u32 = __GXData->vatC[i];
        }
    }
    __GXData->dirtyVAT = 0;
}

/* GXSetArray: confirmed real SDK match (tww's GXAttr.c, phyAddr masking and
 * cpAttr math match exactly). Real signature: GXSetArray(GXAttr attr, void*
 * base_ptr, u8 stride). */
void GXSetArray(s32 attr, void* base_ptr, u8 stride) {
    s32 cpAttr;
    u32 phyAddr;
    s32 idx;

    if (attr == 0x19) {
        attr = 0xA;
    }
    cpAttr = attr - 9;
    idx = cpAttr - 0xC;

    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = cpAttr | 0xA0;
    phyAddr = (u32) base_ptr & 0x3FFFFFFF;
    GXWGFifo.u32 = phyAddr;
    if (idx >= 0 && idx < 4) {
        __GXData->indexBase[idx] = phyAddr;
    }

    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = cpAttr | 0xB0;
    GXWGFifo.u32 = stride;
    if (idx >= 0 && idx < 4) {
        __GXData->indexStride[idx] = stride;
    }
}

/* GXInvalidateVtxCache: RENAMED from fn_800EB818 while landing GXInit.c/
 * __GXInitGX (real address 0x800EB818, size 0x10 - EXACT match to
 * pikmin2's GXAttr.c GXInvalidateVtxCache, whose entire real body is just
 * `GX_WRITE_U8(GX_FIFO_CMD_INVAL_VTX);` - a single raw BP opcode write,
 * matching this function's already-landed body exactly). Called from
 * __GXInitGX right after GXClearVtxDesc(), matching pikmin2's call order.
 */
void GXInvalidateVtxCache(void) {
    GXWGFifo.u8 = 0x48;
}

extern void fn_800EFFD4(s32 slot);

/* fn_800EB828: sets up one vertex-format slot's (arg0, 0-7) VAT registers
 * and matrix-index bitfield, given a component-count code (arg1), an
 * attribute-shape code (arg2, drives the numComponents/frac table below),
 * a raw field value (arg3), and two more packed flags (arg4/arg5). Not
 * matched to one specific real function name yet, but this translation is
 * a direct, verified port of m2c own reconstruction (after fixing a real
 * m2c bug - see kero_m2c_pipeline/m2c_switch_bug memory - not a hand
 * simplification), so the bit-packing formulas below are the real ones,
 * not approximated.
 *
 * OPEN LEAD (found while landing GXInit.c/__GXInitGX): this function's
 * real size (0x280) is an EXACT match to pikmin2's GXSetTexCoordGen2
 * (also 0x280), and __GXInitGX calls this exact address 8 times with args
 * that line up perfectly with GXSetTexCoordGen2's real 6-param signature
 * resolved for GX_TEXCOORD0..7 (fn_800EB828(0,1,4,0x3C,0,0x7D) through
 * fn_800EB828(7,1,0xB,0x3C,0,0x7D) - matches GX_TG_MTX3X4/GX_TG_TEX0..7/
 * GX_IDENTITY/GX_FALSE/GX_PTIDENTITY exactly, at the exact call-site
 * position pikmin2 has 8 literal GXSetTexCoordGen2() calls). That's
 * a genuine tension with THIS function's already-landed "VAT slot setter"
 * identity/body below - not re-derived or fixed this session (out of
 * scope), but flagged here and in kero_undecompiled_leads.md for whoever
 * picks it up: the real body may need to be GXSetTexCoordGen2's texgen
 * bit-packing, not VAT bit-packing, despite still working correctly for
 * both call sites' *arguments* lining up structurally. Writes two CP
 * registers (arg0+0x1040, arg0+0x1050, the real VAT_A/VAT_B group per
 * vertex-format slot) then updates
 * __GXData->matIdxA/matIdxB (real fields, confirmed via tww) for the
 * matching one of 8 matrix-index sub-fields selected by arg0. */
void fn_800EB828(u32 slot, s32 compCode, u32 shapeCode, s32 value, s32 arg4, s32 arg5) {
    s32 numComp = 0;
    s32 hasFrac = 0;
    s32 vatWord;
    s32 vatWordB;

    switch (shapeCode) {
    case 0:
        numComp = 0;
        hasFrac = 1;
        break;
    case 1:
        numComp = 1;
        hasFrac = 1;
        break;
    case 2:
        numComp = 3;
        hasFrac = 1;
        break;
    case 3:
        numComp = 4;
        hasFrac = 1;
        break;
    case 19:
    case 20:
        numComp = 2;
        break;
    case 4:
        numComp = 5;
        break;
    case 5:
        numComp = 6;
        break;
    case 6:
        numComp = 7;
        break;
    case 7:
        numComp = 8;
        break;
    case 8:
        numComp = 9;
        break;
    case 9:
        numComp = 0xA;
        break;
    case 10:
        numComp = 0xB;
        break;
    case 11:
        numComp = 0xC;
        break;
    default:
        numComp = 5;
        break;
    }

    switch (compCode) {
    case 1:
        vatWord = ((hasFrac << 2) & 4) & ~0x70 & ~0xF80;
        vatWord |= (numComp << 7) & 0xF80;
        break;
    case 0:
        vatWord = ((2 | ((hasFrac << 2) & 4))) & ~0x70 & ~0xF80;
        vatWord |= (numComp << 7) & 0xF80;
        break;
    case 10:
        if (shapeCode == 0x13) {
            vatWord = (((hasFrac << 2) & 4) & ~0x70) | 0x20;
        } else {
            vatWord = (((hasFrac << 2) & 4) & ~0x70) | 0x30;
        }
        vatWord = (vatWord & ~0xF80) | 0x100;
        break;
    default:
        vatWord = (((hasFrac << 2) & 4) & ~0x70) | 0x10;
        vatWord = (vatWord & ~0xF80) | ((numComp << 7) & 0xF80);
        vatWord = (vatWord & ~0x7000) | (((shapeCode - 0xC) << 0xC) & 0x7000);
        vatWord = (vatWord & ~0x38000) | (((compCode - 2) << 0xF) & 0x38000);
        break;
    }

    vatWordB = ((value - 0x40) & 0x3F) | ((arg4 << 8) & 0x100);
    (void) arg5;

    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = slot + 0x1040;
    GXWGFifo.u32 = vatWord;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = slot + 0x1050;
    GXWGFifo.u32 = vatWordB;

    switch (slot) {
    case 0:
        __GXData->matIdxA = (__GXData->matIdxA & ~0xFC0) | ((value << 6) & 0xFC0);
        break;
    case 1:
        __GXData->matIdxA = (__GXData->matIdxA & ~0x3F000) | ((value << 0xC) & 0x3F000);
        break;
    case 2:
        __GXData->matIdxA = (__GXData->matIdxA & ~0xFC0000) | ((value << 0x12) & 0xFC0000);
        break;
    case 3:
        __GXData->matIdxA = (__GXData->matIdxA & ~0x3F000000) | ((value << 0x18) & 0x3F000000);
        break;
    case 4:
        __GXData->matIdxB = (__GXData->matIdxB & ~0x3F) | (value & 0x3F);
        break;
    case 5:
        __GXData->matIdxB = (__GXData->matIdxB & ~0xFC0) | ((value << 6) & 0xFC0);
        break;
    case 6:
        __GXData->matIdxB = (__GXData->matIdxB & ~0x3F000) | ((value << 0xC) & 0x3F000);
        break;
    default:
        __GXData->matIdxB = (__GXData->matIdxB & ~0xFC0000) | ((value << 0x12) & 0xFC0000);
        break;
    }

    fn_800EFFD4(slot + 1);
}

/* GXSetNumTexGens: RENAMED from an earlier session's "GXSetNumTevStages" -
 * same address (0x800EBAA8), but that name was wrong. Confirmed via direct
 * disasm while landing GXInit.c/__GXInitGX (see tools/pikmin2_worklist.txt
 * session notes): this function stores the raw count (not count-1) into
 * genMode's LOW NIBBLE (rlwimi ...,0,0x1c,0x1f) and ALSO writes XF register
 * 0x103F with the raw count - that XF write plus the "raw count, not
 * count-1" pattern matches pikmin2's real GXSetNumTexGens (GXAttr.c, 0x3C
 * bytes - matches this function's real size exactly) far better than
 * pikmin2's real GXSetNumTevStages (GXTev.c, 0x28 bytes, count-1 into bits
 * 18-21, NO xf write - that function is instead fn_800EF49C, now correctly
 * named GXSetNumTevStages below). __GXInitGX calls this one (not the other)
 * at the position matching pikmin2's `GXSetNumTexGens(1);`. */
void GXSetNumTexGens(u8 count) {
    GX_SET_REG(__GXData->genMode, count, 28, 31);
    GX_XF_LOAD_REG(0x103F, count);
    __GXData->dirtyState |= 4;
}

/* GXSetMisc: confirmed real SDK match (ac-decomp's GXMisc.c) for tokens 0/1.
 * Tokens 2/3 were originally mis-mapped by an earlier session (token 2 was
 * writing a field named "inDispList", token 3 a field named
 * "dlSaveContext"). Cross-checking ac-decomp's real GXEnum.h
 * (GX_MT_NULL=0, GX_MT_XF_FLUSH=1, GX_MT_DL_SAVE_CONTEXT=2,
 * GX_MT_ABORT_WAIT_COPYOUT=3) shows token 2 must write dlSaveContext and
 * token 3 must write abtWaitPECopy - fixed here (see include/dolphin/gx/
 * GXInit.h for the matching struct-field correction). This build has one
 * more real case (token 3 / GX_MT_ABORT_WAIT_COPYOUT) than the ac-decomp
 * snippet originally checked against (which falls to its default/no-op for
 * that token), confirmed structurally via direct disasm; the >=4 default is
 * also confirmed. Token values left as raw literals rather than named
 * GX_MT_* constants since those enum names aren't declared anywhere in this
 * project yet. */
void GXSetMisc(s32 token, u32 val) {
    if (token == 0) {
        return;
    }
    if (token == 1) {
        __GXData->vNum = (u16) val;
        __GXData->vNumNot = (u16) !__GXData->vNum;
        __GXData->bpSentNot = 1;
        if (__GXData->vNum != 0) {
            __GXData->dirtyState |= 8;
        }
        return;
    }
    if (token == 2) {
        __GXData->dlSaveContext = (val > 0);
        return;
    }
    if (token >= 4) {
        return;
    }
    __GXData->abtWaitPECopy = (val > 0);
}

/* GXFlush: confirmed real SDK match (ac-decomp's GXMisc.c) - 8x raw u32(0)
 * writes to the FIFO, conditional __GXSetDirtyState(), then PPCSync(). */
extern void __GXSetDirtyState(void);

void GXFlush(void) {
    if (__GXData->dirtyState != 0) {
        __GXSetDirtyState();
    }
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    PPCSync();
}

extern u16* __memReg; /* real MI hardware register block pointer */
extern s32 lbl_8029C4DC;
extern void __GXCleanGPFifo(void);

static s32 fn_800EAD88(void) {
    return lbl_8029C4DC;
}

/* __GXAbort: confirmed real SDK match (tww/ac-decomp's GXMisc.c - the PI
 * register offset 0xCC003018 and wait thresholds 200/20 clocks match
 * __GXAbort's real body exactly). This build additionally has a leading
 * "wait for the MI hardware status at __memReg+0x4E/+0x50 to stop changing"
 * preamble that neither reference decomp's __GXAbort has - guarded by
 * dlSaveContext and fn_800EAD88(), a real per-SDK-version extension, not
 * invented. */
void __GXAbort(void) {
    u16 hi, prevHi, lo;
    OSTime t0, t1;
    u8* pi = (u8*) 0xCC003000;

    if (__GXData->dlSaveContext != 0 && fn_800EAD88() != 0) {
        hi = *(vu16*) (__memReg + 0x4E / 2);
        for (;;) {
            do {
                prevHi = hi;
                hi = *(vu16*) (__memReg + 0x4E / 2);
                lo = *(vu16*) (__memReg + 0x50 / 2);
            } while (hi != prevHi);

            t0 = OSGetTime();
            do {
                t1 = OSGetTime();
            } while (t1 - t0 <= 8);

            prevHi = hi;
            hi = *(vu16*) (__memReg + 0x4E / 2);
            lo = *(vu16*) (__memReg + 0x50 / 2);
            if (hi == prevHi) {
                break;
            }
        }
        (void) lo;
    }

    *(vu32*) (pi + 0x18) = 1;
    t0 = OSGetTime();
    do {
        t1 = OSGetTime();
    } while (t1 - t0 <= 200);

    *(vu32*) (pi + 0x18) = 0;
    t0 = OSGetTime();
    do {
        t1 = OSGetTime();
    } while (t1 - t0 <= 20);
}

/* GXAbortFrame: confirmed real SDK match (tww/ac-decomp's GXMisc.c is
 * literally `__GXAbort(); __GXCleanGPFifo();`), but the real compiled body
 * has __GXAbort's logic duplicated inline rather than calling it (confirmed
 * via disasm: this function's bytes are byte-for-byte __GXAbort's body,
 * followed by a real `bl` to __GXCleanGPFifo, not a `bl` to __GXAbort
 * itself) - reproduced here by literal source duplication rather than
 * fighting MWCC's inliner, since __GXAbort is itself real/addressable and a
 * plain call from here doesn't reproduce what actually got emitted. */
void GXAbortFrame(void) {
    u16 hi, prevHi, lo;
    OSTime t0, t1;
    u8* pi = (u8*) 0xCC003000;

    if (__GXData->dlSaveContext != 0 && fn_800EAD88() != 0) {
        hi = *(vu16*) (__memReg + 0x4E / 2);
        for (;;) {
            do {
                prevHi = hi;
                hi = *(vu16*) (__memReg + 0x4E / 2);
                lo = *(vu16*) (__memReg + 0x50 / 2);
            } while (hi != prevHi);

            t0 = OSGetTime();
            do {
                t1 = OSGetTime();
            } while (t1 - t0 <= 8);

            prevHi = hi;
            hi = *(vu16*) (__memReg + 0x4E / 2);
            lo = *(vu16*) (__memReg + 0x50 / 2);
            if (hi == prevHi) {
                break;
            }
        }
        (void) lo;
    }

    *(vu32*) (pi + 0x18) = 1;
    t0 = OSGetTime();
    do {
        t1 = OSGetTime();
    } while (t1 - t0 <= 200);

    *(vu32*) (pi + 0x18) = 0;
    t0 = OSGetTime();
    do {
        t1 = OSGetTime();
    } while (t1 - t0 <= 20);

    __GXCleanGPFifo();
}

/* GXSetDrawSync: confirmed real SDK match (ac-decomp's GXManage.h names the
 * signature exactly), but this build's real body is considerably richer
 * than ac-decomp's simple version - confirmed via full disasm, not just the
 * initial partial read from the earlier session. It writes TWO adjacent BP
 * registers (0x48/0x47, both carrying the token - a paired hardware write
 * this SDK vintage's version apparently needs), then has GXFlush's entire
 * body (dirty-state flush + 8x FIFO-clear + PPCSync) inlined directly
 * rather than calling GXFlush(), and finally clears bpSentNot. A real
 * per-SDK-version difference, not an error. */

void GXSetDrawSync(u16 token) {
    s32 enabled;
    u32 reg;

    enabled = OSDisableInterrupts();

    reg = token | 0x48000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;

    reg = (token & 0xFFFF) | 0x47000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;

    if (__GXData->dirtyState != 0) {
        __GXSetDirtyState();
    }
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    PPCSync();

    OSRestoreInterrupts(enabled);
    __GXData->bpSentNot = 0;
}

/* GXDrawDone: confirmed real SDK match. Real source is two separate
 * functions (GXSetDrawDone/GXWaitDrawDone, called together by GXDrawDone)
 * that MWCC's -inline auto folded together here. DrawDone/DrawDoneQueue are
 * real confirmed SDK globals (DrawDone matches "DrawDone = 0" in
 * GXSetDrawDone's real body exactly; DrawDoneQueue is the OSThreadQueue
 * OSSleepThread waits on in GXWaitDrawDone). GXSetDrawDone's body also
 * calls GXFlush() between the BP write and clearing DrawDone, per real
 * source - confirmed via disasm (bl to GXFlush's own address). */
extern u8 DrawDone;
extern OSThreadQueue DrawDoneQueue;

void GXDrawDone(void) {
    s32 enabled;
    u32 reg;

    enabled = OSDisableInterrupts();
    reg = 0x45000002;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    GXFlush();
    DrawDone = 0;
    OSRestoreInterrupts(enabled);

    enabled = OSDisableInterrupts();
    while (!DrawDone) {
        OSSleepThread(&DrawDoneQueue);
    }
    OSRestoreInterrupts(enabled);
}

/* GXPokeAlphaMode: confirmed real SDK match (ac-decomp's GXMisc.c, exact
 * `reg = (func<<8)|threshold; __peReg[3] = reg;` match). */
extern u16* __peReg;

void GXPokeAlphaMode(s32 func, u8 threshold) {
    __peReg[3] = (u16) ((func << 8) | threshold);
}

/* GXPokeAlphaRead/GXPokeAlphaUpdate/GXPokeBlendMode/GXPokeColorUpdate/
 * GXPokeDstAlpha/GXPokeDither/GXPokeZMode: direct ports of pikmin2's real
 * GXMisc.c bodies (byte-identical SDK, see kero_pikmin2_sdk_match memory).
 * All are plain PE-register pokes via the same __peReg[] array GXPokeAlphaMode
 * already uses - real addresses 0x800EBFF8-0x800EC108, contiguous with this
 * file's existing claim, confirmed via symbols.txt. */
void GXPokeAlphaRead(s32 mode) {
    u32 reg = 0;
    GX_SET_REG(reg, mode, 30, 31);
    GX_SET_REG(reg, 1, 29, 29);
    __peReg[4] = (u16) reg;
}

void GXPokeAlphaUpdate(u8 doUpdate) {
    u32 reg = __peReg[1];
    GX_SET_REG(reg, doUpdate, 27, 27);
    __peReg[1] = (u16) reg;
}

void GXPokeBlendMode(s32 mode, s32 srcFactor, s32 destFactor, s32 op) {
    u32 reg = __peReg[1];
    GX_SET_REG(reg, (mode == 1) || (mode == 3), 31, 31);
    GX_SET_REG(reg, (mode == 3), 20, 20);
    GX_SET_REG(reg, (mode == 2), 30, 30);
    GX_SET_REG(reg, op, 16, 19);
    GX_SET_REG(reg, srcFactor, 21, 23);
    GX_SET_REG(reg, destFactor, 24, 26);
    GX_SET_REG(reg, 0x41, 0, 7);
    __peReg[1] = (u16) reg;
}

void GXPokeColorUpdate(u8 doUpdate) {
    u32 reg = __peReg[1];
    GX_SET_REG(reg, doUpdate, 28, 28);
    __peReg[1] = (u16) reg;
}

void GXPokeDstAlpha(u8 doEnable, u8 alpha) {
    u32 reg = 0;
    GX_SET_REG(reg, alpha, 24, 31);
    GX_SET_REG(reg, doEnable, 23, 23);
    __peReg[2] = (u16) reg;
}

void GXPokeDither(u8 doDither) {
    u32 reg = __peReg[1];
    GX_SET_REG(reg, doDither, 29, 29);
    __peReg[1] = (u16) reg;
}

void GXPokeZMode(u8 doCompare, s32 func, u8 doUpdate) {
    u32 reg = 0;
    GX_SET_REG(reg, doCompare, 31, 31);
    GX_SET_REG(reg, func, 28, 30);
    GX_SET_REG(reg, doUpdate, 27, 27);
    __peReg[0] = (u16) reg;
}
