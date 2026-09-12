/* Real Dolphin SDK file (dolphin/ar/ar.c) - confirmed via pikmin2's
 * identically-built copy (see kero_pikmin2_sdk_match memory): Kero's own
 * __ARVersion string, read directly out of the retail DOL at 0x80259880,
 * is byte-identical to pikmin2's ("<< Dolphin SDK - AR\trelease build: Nov
 * 26 2003 05:19:42 (0x2301) >>"), NOT tww's/ac-decomp's differently-dated
 * build - so pikmin2's ar.c is the correct reference here, not just the
 * project-wide default.
 *
 * ARRegisterDMACallback (was fn_800DFF78, previously landed generically in
 * dolphin/ai/ai_800DFF78.c with its real identity left "reopened" - see
 * that file's own former comment) is confirmed AR's own function after
 * all: its storage word (__AR_Callback / lbl_8029C440) is the SAME address
 * ARInit itself explicitly clears to NULL, directly disproving the old
 * "distinct global, unclear owner" concern.
 *
 * ARStartDMA (was fn_800DFFBC) and ARInit (was fn_800E00AC) fill the
 * 436-byte gap 0x800DFFBC-0x800E0170 between the old ai_800DFF78.c split
 * and game/sweep/sweep_800E0170.c - missed by the usual dolphin/-to-
 * dolphin/ adjacency filter since one neighbor was a game/sweep/ file
 * (see kero_data_gap_sweep_2026_09_12 memory). Their compiled sizes (0xF0/
 * 0xC4) match pikmin2's ARStartDMA/ARInit exactly, and their disasm
 * matches pikmin2's source line-for-line: no ASSERTMSGLINE calls (tww/
 * ac-decomp's later SDK build has them; this release build's __ARVersion
 * confirms the earlier, assert-free pikmin2-matching build).
 *
 * ARGetDMAStatus/ARAlloc (present in pikmin2 immediately around these
 * functions) do NOT appear as their own addresses in this range - not
 * chased further, consistent with this project's established "unused SDK
 * helper, dead-stripped" pattern seen elsewhere in this same audio
 * cluster (e.g. CARDProbe/CARDCheckAsync). __ARHandler (fn_800E0180) and
 * __ARChecksize (fn_800E01F8) are real, address/size-confirmed
 * (0x78/0x17F4, matching pikmin2 exactly) but still undecompiled - kept as
 * local externs pending a future pass, not renamed here to avoid touching
 * symbols.txt for functions this pass doesn't actually implement.
 */
#include <dolphin/types.h>
#include <dolphin/ar.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>

char* __ARVersion = "<< Dolphin SDK - AR\trelease build: Nov 26 2003 05:19:42 (0x2301) >>";

/* Real static layout confirmed via ARRegisterDMACallback's/ARInit's own
 * stores, matching pikmin2's declaration order exactly:
 *   ARCallback __AR_Callback;   (0x8029C440, confirmed)
 *   u32        __AR_Size;              (0x8029C444, position-only, still lbl_)
 *   u32        __AR_InternalSize;      (0x8029C448, position-only, still lbl_)
 *   u32        __AR_ExpansionSize;     (0x8029C44C, position-only, still lbl_)
 *   u32        __AR_StackPointer; (0x8029C450, confirmed)
 *   u32        __AR_FreeBlocks;  (0x8029C454, confirmed)
 *   u32*       __AR_BlockLength; (0x8029C458, confirmed)
 *   vs32       __AR_init_flag;   (0x8029C45C, confirmed)
 * Backing storage lives in game/OSInternalStateGap4b.c per this project's
 * established convention for confirmed globals inside that shared .sbss
 * blob (same pattern as ai.c's __AIS_Callback/__AID_Callback etc). The
 * middle 3 (__AR_Size/__AR_InternalSize/__AR_ExpansionSize) are only
 * written by the still-undecompiled __ARChecksize - not renamed here. */
extern ARCallback __AR_Callback;
extern u32 __AR_StackPointer;
extern u32 __AR_FreeBlocks;
extern u32* __AR_BlockLength;
extern vs32 __AR_init_flag;

extern void fn_800E0180(__OSInterrupt interrupt, OSContext* context); /* __ARHandler, unclaimed */
extern void fn_800E01F8(void);                                       /* __ARChecksize, unclaimed */

/**
 * @note Address: 0x800DFF78 (pikmin2 0x800D2674)
 * @note Size: 0x44
 */
ARCallback ARRegisterDMACallback(ARCallback callback) {
    ARCallback oldCb;
    BOOL enabled;

    oldCb         = __AR_Callback;
    enabled       = OSDisableInterrupts();
    __AR_Callback = callback;
    OSRestoreInterrupts(enabled);
    return oldCb;
}

/**
 * @note Address: 0x800DFFBC (pikmin2 0x800D26F4)
 * @note Size: 0xF0
 */
void ARStartDMA(u32 type, u32 mainmem_addr, u32 aram_addr, u32 length) {
    BOOL enabled;

    enabled = OSDisableInterrupts();

    // Set main mem address
    __DSPRegs[DSP_ARAM_DMA_MM_HI] = (u16)(__DSPRegs[DSP_ARAM_DMA_MM_HI] & ~0x3ff) | (u16)(mainmem_addr >> 16);
    __DSPRegs[DSP_ARAM_DMA_MM_LO] = (u16)(__DSPRegs[DSP_ARAM_DMA_MM_LO] & ~0xffe0) | (u16)(mainmem_addr & 0xffff);

    // Set ARAM address
    __DSPRegs[DSP_ARAM_DMA_ARAM_HI] = (u16)(__DSPRegs[DSP_ARAM_DMA_ARAM_HI] & ~0x3ff) | (u16)(aram_addr >> 16);
    __DSPRegs[DSP_ARAM_DMA_ARAM_LO] = (u16)(__DSPRegs[DSP_ARAM_DMA_ARAM_LO] & ~0xffe0) | (u16)(aram_addr & 0xffff);

    // Set DMA buffer size
    __DSPRegs[DSP_ARAM_DMA_SIZE_HI] = (u16)((__DSPRegs[DSP_ARAM_DMA_SIZE_HI] & ~0x8000) | (type << 15));
    __DSPRegs[DSP_ARAM_DMA_SIZE_HI] = (u16)(__DSPRegs[DSP_ARAM_DMA_SIZE_HI] & ~0x3ff) | (u16)(length >> 16);
    __DSPRegs[DSP_ARAM_DMA_SIZE_LO] = (u16)(__DSPRegs[DSP_ARAM_DMA_SIZE_LO] & ~0xffe0) | (u16)(length & 0xffff);

    OSRestoreInterrupts(enabled);
}

/**
 * @note Address: 0x800E00AC (pikmin2 0x800D284C)
 * @note Size: 0xC4
 */
u32 ARInit(u32* stack_index_addr, u32 num_entries) {
    BOOL old;
    u16 refresh;

    if (__AR_init_flag == TRUE) {
        return __AR_ARAM_USR_BASE_ADDR;
    }

    OSRegisterVersion(__ARVersion);

    old = OSDisableInterrupts();

    __AR_Callback = NULL;

    __OSSetInterruptHandler(__OS_INTERRUPT_DSP_ARAM, fn_800E0180);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_DSP_ARAM);

    __AR_StackPointer = __AR_ARAM_USR_BASE_ADDR;
    __AR_FreeBlocks   = num_entries;
    __AR_BlockLength  = stack_index_addr;

    refresh = (u16)(__DSPRegs[DSP_ARAM_REFRESH] & 0xFF);

    __DSPRegs[DSP_ARAM_REFRESH] = (u16)((__DSPRegs[DSP_ARAM_REFRESH] & ~0xFF) | (refresh & 0xFF));

    fn_800E01F8();

    __AR_init_flag = TRUE;

    OSRestoreInterrupts(old);

    return __AR_StackPointer;
}
