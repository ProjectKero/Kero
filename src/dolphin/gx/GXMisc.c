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

/* __GXSetVAT: writes the 8 dirty VAT slots' A/B/C registers (real BP groups
 * 0x70-0x77/0x80-0x87/0x90-0x97), then clears the dirty mask. Verified via
 * m2c + direct disasm (store widths confirmed u8,u8,u32 per register).
 *
 * Real SDK match confirmed against ac-decomp's src/static/dolphin/gx/
 * GXAttr.c: loop counter is `u8 i`, not `s32` - the s32 version compiled
 * a whole extra manual-loop-vs-... mismatch (28/65 raw diffs incl. a
 * bound-check shape difference); switching to u8 (matching real source
 * exactly) dropped it to 15/39, now instruction-count-identical to
 * retail. Remaining 15-word residual is a pure 3-way register-role
 * rotation (retail: r9=zero-extended loop index, r10=__GXData pointer,
 * r11=running byte offset into the vat arrays; this compile picks
 * r9=pointer, r10=offset, r11=index) - tried reproducing the real
 * macro's own dead `regAddr` local (GX_WRITE_SOME_REG4 computes but
 * never uses `regAddr = addr`) in case MWCC's allocator were sensitive
 * to it, no effect (cleanly dead-code-eliminated).
 *
 * 2026-09-11: TRUE 100% MATCH. Ran decomp-permuter (-j 20, genetic,
 * real GC/1.2.5n compile.sh, isolated single-function base.c) - found
 * the fix in under 2 minutes: writing the loop-index shift as
 * `1 << (unsigned int) i` instead of `1 << i` (a no-op cast - `i`
 * already promotes to `int` in the shift either way) retargets MWCC's
 * register allocator onto retail's exact r9/r10/r11 role assignment.
 * Confirmed via `elfutil.py rawdiff`: IDENTICAL. Semantically-empty
 * perturbation, no confirmed real-source basis - flagged per this
 * project's "load-bearing but artificial" convention, not presented as
 * plausible hand-written C. */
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
 * also confirmed. */
void GXSetMisc(GXMiscToken token, u32 val) {
    if (token == GX_MT_NULL) {
        return;
    }
    if (token == GX_MT_XF_FLUSH) {
        __GXData->vNum = (u16) val;
        __GXData->vNumNot = (u16) !__GXData->vNum;
        __GXData->bpSentNot = 1;
        if (__GXData->vNum != 0) {
            __GXData->dirtyState |= 8;
        }
        return;
    }
    if (token == GX_MT_DL_SAVE_CONTEXT) {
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
extern GXFifoObj *GPFifo; /* dolphin/gx/GXFifo.c's own global, no shared extern in GXFifo.h */

/* Was misleadingly named `fn_800EAD88` - that address is actually
 * `GXGetGPFifo` (a different real function, confirmed via symbols.txt),
 * so this local `static` helper's real address/identity is still
 * unconfirmed. Renamed to avoid implying a false identity. What it reads
 * is confirmed though: `lbl_8029C4DC` is real `GPFifo` (dolphin/gx/GXFifo.c,
 * the same global GXGetGPFifo returns) - not just an anonymous s32, so
 * this helper is checking "is the active GX FIFO object set", not some
 * unrelated abort-gate flag. Kept as a `!= 0` null check rather than
 * retyped to GXFifoObj* since that's all this call site ever does with
 * it. */
static s32 MaybeGetAbortWaitGate(void) {
    return (s32) GPFifo;
}

/* __GXAbort: confirmed real SDK match (tww/ac-decomp's GXMisc.c - the PI
 * register offset 0xCC003018 and wait thresholds 200/20 clocks match
 * __GXAbort's real body exactly). This build additionally has a leading
 * "wait for the MI hardware status at __memReg+0x4E/+0x50 to stop changing"
 * preamble that neither reference decomp's __GXAbort has - guarded by
 * dlSaveContext and MaybeGetAbortWaitGate(), a real per-SDK-version
 * extension, not invented. */
void __GXAbort(void) {
    u16 hi, prevHi, lo;
    OSTime t0, t1;
    u8* pi = (u8*) 0xCC003000;

    if (__GXData->dlSaveContext != 0 && MaybeGetAbortWaitGate() != 0) {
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

    if (__GXData->dlSaveContext != 0 && MaybeGetAbortWaitGate() != 0) {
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
