#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXMisc.h>
#include <dolphin/gx/GXTransform.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXIntrinsics.h>
#include <dolphin/gx/GXFifo.h>

/* __GXSetVAT: writes the 8 dirty VAT slots' A/B/C registers (real BP
 * groups 0x70-0x77/0x80-0x87/0x90-0x97), then clears the dirty mask.
 *
 * The `(unsigned int)` cast on the loop-index shift is a load-bearing
 * but artificial byte-match perturbation - a no-op (`i` already
 * promotes to `int` in the shift either way) that retargets MWCC's
 * register allocator onto retail's exact register-role assignment; no
 * confirmed real-source basis.
 *
 * @note Match: 100% (fuzzy)
 */
void __GXSetVAT(void) {
    u8 i;
    for (i = 0; i < 8; i++) {
        if (__GXData->dirtyVAT & (1 << (unsigned int) i)) {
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
void GXSetArray(GXAttr attr, void* base_ptr, u8 stride) {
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

/* GXSetTexCoordGen2: identity confirmed - exact size match (0x280) to
 * pikmin2's real GXSetTexCoordGen2, exact 6-param signature match, and
 * __GXInitGX's 8 call sites match pikmin2's own 8 literal
 * GXSetTexCoordGen2() calls for GX_TEXCOORD0..7 exactly. Definitively
 * settled by the register addresses this function writes: `slot+0x1040`
 * and `slot+0x1050` are literally `GX_XF_REG_TEX0+id` and
 * `GX_XF_REG_DUALTEX0+id` (pikmin2 GXEnum.h) - the real per-texcoord-slot
 * texgen-control and dual-tex-matrix-control XF registers, not CP/VAT
 * registers as an earlier reading of this disasm assumed.
 *
 * The bit-packing below is a byte-verified (via m2c against Kero's own
 * disasm) reconstruction, not a re-derivation of pikmin2's real
 * named-field logic (which switches on `type`/`src` and builds the XF word
 * from PROJTYPE/INPUTFORM/TEXGENTYPE/SRCROW/BUMPSRC* sub-fields) - it's
 * structured as a `shapeCode`-driven table instead. It reproduces
 * retail's actual bytes for all 8 of __GXInitGX's real calls, but hasn't
 * been independently confirmed to generalize to arguments outside that
 * set the way pikmin2's field-named formula would. `arg0`=id (GXTexCoordID),
 * `value`=texMtxIdx, the final switch(slot) sets the matching matIdxA/B
 * sub-field (TEXCOORD0-3 in matIdxA, TEXCOORD4-7 in matIdxB, matching
 * pikmin2's own GX_XF_MTXIDX0_TEX0-3/GX_XF_MTXIDX1_TEX4-7 field split)
 * via the confirmed-real shared __GXSetMatrixIndex(slot+1) helper - Kero's
 * real build factors this into a shared function where pikmin2's own
 * decompiled source shows it inlined; not a contradiction, just a real
 * difference in how the two SDK builds structured the same behavior. */
void GXSetTexCoordGen2(GXTexCoordID slot, GXTexGenType compCode, GXTexGenSrc shapeCode, u32 value, GXBool arg4, u32 arg5) {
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

    __GXSetMatrixIndex(slot + 1);
}

/* GXSetNumTexGens (0x800EBAA8): confirmed via direct disasm while landing
 * GXInit.c/__GXInitGX - this function stores the raw count (not count-1)
 * into genMode's LOW NIBBLE (rlwimi ...,0,0x1c,0x1f) and ALSO writes XF
 * register 0x103F with the raw count - that XF write plus the "raw count,
 * not count-1" pattern matches pikmin2's real GXSetNumTexGens (GXAttr.c,
 * 0x3C bytes - matches this function's real size exactly), not pikmin2's
 * GXSetNumTevStages (GXTev.c, 0x28 bytes, count-1 into bits 18-21, NO xf
 * write - that function is fn_800EF49C here, correctly named
 * GXSetNumTevStages in dolphin/gx/GXTev.c). __GXInitGX calls this one at
 * the position matching pikmin2's `GXSetNumTexGens(1);`. */
void GXSetNumTexGens(u8 count) {
    GX_SET_REG(__GXData->genMode, count, 28, 31);
    GX_XF_LOAD_REG(0x103F, count);
    __GXData->dirtyState |= 4;
}

/* GXSetMisc: dispatches a GXMiscToken to the matching __GXData control
 * flag - XF_FLUSH sets vNum/vNumNot (+bpSentNot, +dirtyState bit 3 when
 * non-zero), DL_SAVE_CONTEXT stores dlSaveContext,
 * ABORT_WAIT_COPYOUT stores abtWaitPECopy; NULL and unknown tokens are
 * no-ops.
 *
 * @note Match: 100% (fuzzy)
 */
void GXSetMisc(GXMiscToken token, u32 val) {
    switch (token) {
    case GX_MT_XF_FLUSH:
        __GXData->vNum = val;
        __GXData->vNumNot = !__GXData->vNum;
        __GXData->bpSentNot = 1;
        if (__GXData->vNum != 0) {
            __GXData->dirtyState |= 8;
        }
        break;
    case GX_MT_DL_SAVE_CONTEXT:
        __GXData->dlSaveContext = (val != 0);
        break;
    case GX_MT_ABORT_WAIT_COPYOUT:
        __GXData->abtWaitPECopy = (val != 0);
        break;
    case GX_MT_NULL:
        break;
    default:
        break;
    }
}

/* GXFlush: confirmed real SDK match (ac-decomp's GXMisc.c) - 8x raw u32(0)
 * writes to the FIFO, conditional __GXSetDirtyState(), then PPCSync(). */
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

extern void* __memReg; /* real MI hardware register block pointer (GXInit.c) */

/* GX_GET_MEM_REG: the real SDK macro (lives in __gx.h in the 2004 SDK;
 * Kero's Nov 2003 build predates that header), kept file-local like
 * GXInit.c's copy. Offsets are in u16 units: 0x27/0x28 = bytes 0x4E/0x50
 * of the MI register block (the PE copy counter hi/lo). */
#define GX_GET_MEM_REG(offset) (*(volatile u16*)((volatile u16*)(__memReg) + (offset)))

/* __GXAbortWait: real SDK helper (dolsdk2004's is byte-identical in
 * structure). `static inline` is load-bearing: Kero's MWCC 1.2.5n does NOT
 * auto-inline plain `static` helpers of this size (confirmed: it emits real
 * out-of-line copies + bls) but DOES honor `static inline` - the 2003
 * retail object has no such symbol, everything inlined. clocks/4:
 * OSGetTime ticks at a quarter of the PE clock, so 32/200/20 clocks become
 * 8/50/5 tick thresholds (retail's li 8 / 0x32 / 5). */
static inline void __GXAbortWait(u32 clocks) {
    OSTime time0;
    OSTime time1;

    time0 = OSGetTime();
    do {
        time1 = OSGetTime();
    } while (time1 - time0 <= (clocks / 4));
}

/* __GXReadMEMCounterU32: real SDK helper (dolsdk2004 has it as static
 * inline in __gx.h). Tearing-safe read of the PE copy counter split across
 * MI bytes 0x4E (hi) / 0x50 (lo): re-read hi until two consecutive hi
 * samples agree, so the hi/lo pair can't straddle a tick boundary. 2003
 * loop body order is hi-then-lo (the 2004 SDK's is lo-then-hi; volatile
 * loads keep source order in codegen, retail disasm confirms hi-then-lo).
 * `static inline` for the same inlining reason as __GXAbortWait above. */
static inline u32 __GXReadMEMCounterU32(u32 regAddrL, u32 regAddrH) {
    u32 ctrH0;
    u32 ctrH1;
    u32 ctrL;

    ctrH0 = GX_GET_MEM_REG(regAddrH);
    do {
        ctrH1 = ctrH0;
        ctrH0 = GX_GET_MEM_REG(regAddrH);
        ctrL = GX_GET_MEM_REG(regAddrL);
    } while (ctrH0 != ctrH1);

    return (ctrH0 << 0x10) | ctrL;
}

/* __GXAbort: real SDK match (dolsdk2004's __GXAbort is structurally
 * identical: abtWaitPECopy gate + GXGetGPFifo null check, then the
 * "wait for the PE copy counter to stop advancing" preamble - the 2003
 * form of dolsdk2004's __GXAbortWaitPECopyDone - then two PI update
 * register (__PIRegs[0x18/4], 0xCC003018) writes bracketed by 200/20
 * clock waits).
 *
 * @note Match: 97.75% (fuzzy)
 * Residual: a register-allocation tie in the inlined
 * __GXReadMEMCounterU32 - the or/mr placement of the counter's hi/lo or
 * is swapped between the two reads (retail or's directly into the
 * loop-compare register on the first read, this compile or's into a
 * scratch then moves; the opposite on the second read), shifting the
 * bytes in between. Same tie-break class as __GXSetVAT above.
 */
void __GXAbort(void) {
    u32 peCnt0;
    u32 peCnt1;

    if (__GXData->abtWaitPECopy && GXGetGPFifo() != NULL) {
        peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
        do {
            peCnt1 = peCnt0;
            __GXAbortWait(32);
            peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
        } while (peCnt0 != peCnt1);
    }

    __PIRegs[0x18 / 4] = 1;
    __GXAbortWait(200);
    __PIRegs[0x18 / 4] = 0;
    __GXAbortWait(20);
}

/* GXAbortFrame: the 2003 retail body is byte-for-byte __GXAbort's body
 * (same prologue, same inlined preamble/waits) followed by a single real
 * `bl` to __GXCleanGPFifo - NOT a call to __GXAbort plus dolsdk2004's
 * post-abort block (__GXInitRevisionBits/dirtyState=0/GXFlush are absent
 * in this build). Reproduced by literal source duplication of __GXAbort's
 * body, since a plain call to __GXAbort doesn't reproduce what the retail
 * compiler emitted.
 *
 * @note Match: 97.77% (fuzzy)
 * Residual: same register-allocation tie as __GXAbort above.
 */
void GXAbortFrame(void) {
    u32 peCnt0;
    u32 peCnt1;

    if (__GXData->abtWaitPECopy && GXGetGPFifo() != NULL) {
        peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
        do {
            peCnt1 = peCnt0;
            __GXAbortWait(32);
            peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
        } while (peCnt0 != peCnt1);
    }

    __PIRegs[0x18 / 4] = 1;
    __GXAbortWait(200);
    __PIRegs[0x18 / 4] = 0;
    __GXAbortWait(20);

    __GXCleanGPFifo();
}

/* GXSetDrawSync: writes the token to two adjacent BP registers
 * (0x48/0x47 - a paired hardware write this SDK vintage needs), then
 * inlines GXFlush's entire body (dirty-state flush + 8x FIFO-clear +
 * PPCSync) directly rather than calling it, and finally clears
 * bpSentNot.
 *
 * @note Match: 100% (fuzzy)
 */
void GXSetDrawSync(u16 token) {
    s32 enabled;
    u32 reg;

    enabled = OSDisableInterrupts();

    reg = token | 0x48000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;

    reg = __rlwimi(reg, token, 0, 16, 31);
    GXWGFifo.u8 = 0x61;
    reg = __rlwimi(reg, 0x47, 24, 0, 7);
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

/* GXDrawDone: real source is two separate functions (GXSetDrawDone /
 * GXWaitDrawDone, called together) that the retail compiler folded
 * together. DrawDone/DrawDoneQueue are real SDK globals; GXSetDrawDone
 * calls GXFlush() between its BP write and clearing DrawDone.
 *
 * @note Match: 100% (fuzzy)
 */
extern u8 DrawDone;
extern OSThreadQueue DrawDoneQueue;

static void GXSetDrawDone(void) {
    BOOL enabled;
    u32 reg;

    enabled = OSDisableInterrupts();
    reg = 0x45000002;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    GXFlush();
    DrawDone = 0;
    OSRestoreInterrupts(enabled);
}

static void GXWaitDrawDone(void) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    while (!DrawDone) {
        OSSleepThread(&DrawDoneQueue);
    }
    OSRestoreInterrupts(enabled);
}

void GXDrawDone(void) {
    GXSetDrawDone();
    GXWaitDrawDone();
}

/* GXSetDrawSyncCallback/GXTokenInterruptHandler/GXSetDrawDoneCallback/
 * GXFinishInterruptHandler: real addresses 0x800EC108/0x800EC14C/
 * 0x800EC1D4/0x800EC218, direct ports of pikmin2's real GXMisc.c bodies.
 * TokenCB/DrawDoneCB are real confirmed SDK statics (same pattern as
 * DrawDone/DrawDoneQueue above). */
static GXDrawSyncCallback TokenCB;
static GXDrawDoneCallback DrawDoneCB;

GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback callback) {
    GXDrawSyncCallback prevCB;
    BOOL interrupts;

    prevCB = TokenCB;
    interrupts = OSDisableInterrupts();
    TokenCB = callback;
    OSRestoreInterrupts(interrupts);
    return prevCB;
}

void GXTokenInterruptHandler(__OSInterrupt interrupt, OSContext *context) {
    u16 token;
    OSContext exceptContext;
    u32 reg;

    token = GX_GET_PE_REG(7);

    if (TokenCB) {
        OSClearContext(&exceptContext);
        OSSetCurrentContext(&exceptContext);
        TokenCB(token);
        OSClearContext(&exceptContext);
        OSSetCurrentContext(context);
    }

    reg = GX_GET_PE_REG(5);
    GX_SET_REG(reg, 1, 29, 29);
    GX_SET_PE_REG(5, reg);
}

GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback callback) {
    GXDrawDoneCallback prevCB;
    BOOL interrupts;

    prevCB = DrawDoneCB;
    interrupts = OSDisableInterrupts();
    DrawDoneCB = callback;
    OSRestoreInterrupts(interrupts);
    return prevCB;
}

void GXFinishInterruptHandler(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptContext;
    u32 reg;

    reg = GX_GET_PE_REG(5);
    GX_SET_REG(reg, 1, 28, 28);
    GX_SET_PE_REG(5, reg);

    DrawDone = GX_TRUE;

    if (DrawDoneCB) {
        OSClearContext(&exceptContext);
        OSSetCurrentContext(&exceptContext);
        DrawDoneCB();
        OSClearContext(&exceptContext);
        OSSetCurrentContext(context);
    }

    OSWakeupThread(&DrawDoneQueue);
}

/* GXPokeAlphaMode: confirmed real SDK match (ac-decomp's GXMisc.c, exact
 * `reg = (func<<8)|threshold; ((u16 *)__peReg)[3] = reg;` match). */
void GXPokeAlphaMode(GXCompare func, u8 threshold) {
    ((u16 *)__peReg)[3] = (u16) ((func << 8) | threshold);
}

/* GXPokeAlphaRead/GXPokeAlphaUpdate/GXPokeBlendMode/GXPokeColorUpdate/
 * GXPokeDstAlpha/GXPokeDither/GXPokeZMode: direct ports of pikmin2's real
 * GXMisc.c bodies (byte-identical SDK, see kero_pikmin2_sdk_match memory).
 * All are plain PE-register pokes via the same __peReg[] array GXPokeAlphaMode
 * already uses - real addresses 0x800EBFF8-0x800EC108, contiguous with this
 * file's existing claim, confirmed via symbols.txt. */
void GXPokeAlphaRead(GXAlphaReadMode mode) {
    u32 reg = 0;
    GX_SET_REG(reg, mode, 30, 31);
    GX_SET_REG(reg, 1, 29, 29);
    ((u16 *)__peReg)[4] = (u16) reg;
}

void GXPokeAlphaUpdate(GXBool doUpdate) {
    u32 reg = ((u16 *)__peReg)[1];
    GX_SET_REG(reg, doUpdate, 27, 27);
    ((u16 *)__peReg)[1] = (u16) reg;
}

void GXPokeBlendMode(GXBlendMode mode, GXBlendFactor srcFactor, GXBlendFactor destFactor, GXLogicOp op) {
    u32 reg = ((u16 *)__peReg)[1];
    GX_SET_REG(reg, (mode == 1) || (mode == 3), 31, 31);
    GX_SET_REG(reg, (mode == 3), 20, 20);
    GX_SET_REG(reg, (mode == 2), 30, 30);
    GX_SET_REG(reg, op, 16, 19);
    GX_SET_REG(reg, srcFactor, 21, 23);
    GX_SET_REG(reg, destFactor, 24, 26);
    GX_SET_REG(reg, 0x41, 0, 7);
    ((u16 *)__peReg)[1] = (u16) reg;
}

void GXPokeColorUpdate(GXBool doUpdate) {
    u32 reg = ((u16 *)__peReg)[1];
    GX_SET_REG(reg, doUpdate, 28, 28);
    ((u16 *)__peReg)[1] = (u16) reg;
}

void GXPokeDstAlpha(GXBool doEnable, u8 alpha) {
    u32 reg = 0;
    GX_SET_REG(reg, alpha, 24, 31);
    GX_SET_REG(reg, doEnable, 23, 23);
    ((u16 *)__peReg)[2] = (u16) reg;
}

void GXPokeDither(GXBool doDither) {
    u32 reg = ((u16 *)__peReg)[1];
    GX_SET_REG(reg, doDither, 29, 29);
    ((u16 *)__peReg)[1] = (u16) reg;
}

void GXPokeZMode(GXBool doCompare, GXCompare func, GXBool doUpdate) {
    u32 reg = 0;
    GX_SET_REG(reg, doCompare, 31, 31);
    GX_SET_REG(reg, func, 28, 30);
    GX_SET_REG(reg, doUpdate, 27, 27);
    ((u16 *)__peReg)[0] = (u16) reg;
}

/* real Kero name is DrawDoneQueue, not pikmin2's FinishQueue (confirmed via
 * diff_symbol - a genuine naming difference, not a mistake); already a
 * known symbol (0x8029C504) from earlier project work, left unclaimed here
 * so it keeps resolving via the retail passthrough blob. */
void __GXPEInit(void) {
    u32 reg;

    __OSSetInterruptHandler(__OS_INTERRUPT_PI_PE_TOKEN, GXTokenInterruptHandler);
    __OSSetInterruptHandler(__OS_INTERRUPT_PI_PE_FINISH, GXFinishInterruptHandler);

    OSInitThreadQueue(&DrawDoneQueue);

    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_PE_TOKEN);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_PE_FINISH);

    reg = GX_GET_PE_REG(5);
    GX_SET_REG(reg, 1, 29, 29);
    GX_SET_REG(reg, 1, 28, 28);
    GX_SET_REG(reg, 1, 31, 31);
    GX_SET_REG(reg, 1, 30, 30);
    GX_SET_PE_REG(5, reg);
}
