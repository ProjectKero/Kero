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
 * 436-byte gap 0x800DFFBC-0x800E0170 right after the old ai_800DFF78.c
 * split - missed by the usual dolphin/-to-dolphin/ adjacency filter since
 * the far neighbor at the time was a game/sweep/ file (see
 * kero_data_gap_sweep_2026_09_12 memory). Their compiled sizes (0xF0/0xC4)
 * match pikmin2's ARStartDMA/ARInit exactly, and their disasm matches
 * pikmin2's source line-for-line: no ASSERTMSGLINE calls (tww/ac-decomp's
 * later SDK build has them; this release build's __ARVersion confirms the
 * earlier, assert-free pikmin2-matching build).
 *
 * ARGetDMAStatus/ARAlloc (present in pikmin2 immediately around these
 * functions) do NOT appear as their own addresses in this range - not
 * chased further, consistent with this project's established "unused SDK
 * helper, dead-stripped" pattern seen elsewhere in this same audio
 * cluster (e.g. CARDProbe/CARDCheckAsync).
 *
 * ARGetBaseAddress/ARGetSize (0x800E0170/0x800E0178, pikmin2's own next 2
 * functions after ARInit) were already TRUE 100% under m2c_sweep's
 * generic fn_800E0170/fn_800E0178 names in the now-deleted
 * game/sweep/sweep_800E0170.c - graduated into this file (closing the
 * gap that used to force a separate split there) once landing
 * __ARChecksize confirmed their real identities and __AR_Size's role.
 *
 * __ARHandler (was fn_800E0180, 0x78 bytes) and __ARChecksize (was
 * fn_800E01F8, 0x17F4 bytes) are landed: both direct pikmin2 ports,
 * confirmed via m2c against dtk's disasm before hand-porting (see
 * kero_m2c_playbook memory) - __ARHandler's m2c read matched pikmin2's
 * source verbatim. __ARChecksize also matches pikmin2's control-flow
 * shape exactly (same 5-level nested-if ARAM-size probe, same
 * 0xDEADBEEF/0xBAD0BAD0 test pattern, same offset probes), but pikmin2's
 * __ARWriteDMA/__ARReadDMA/__ARWaitForDMA/__ARClearInterrupt helpers -
 * real STANDALONE functions in pikmin2 (__ARClearInterrupt even has its
 * own confirmed address, 0x800D2998) - do NOT exist as separate symbols
 * here: there is no address room for them (__ARHandler's 0x78 bytes end
 * exactly where __ARChecksize begins, 0x800E01F8, with zero gap), and
 * dtk's disasm of __ARChecksize contains no `bl` to anything but
 * memset/DCFlushRange/DCInvalidateRange/PPCSync. This project's build of
 * this same-dated SDK source evidently used more aggressive inlining
 * settings than pikmin2's did (same source release, different per-project
 * optimizer behavior) - all four helpers are written here as `static` and
 * MWCC fully inlines every call site, matching the observed disasm.
 *
 * __AR_Size/__AR_InternalSize/__AR_ExpansionSize (0x8029C444/48/4C) are
 * now confirmed and named: __ARChecksize's landed body writes all three
 * exactly per pikmin2's field roles (running ARAM size accumulator,
 * fixed 0x1000000 internal size, and the detected expansion-pak size).
 */
#include <dolphin/types.h>
#include <dolphin/ar.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include <string.h>

char* __ARVersion = "<< Dolphin SDK - AR\trelease build: Nov 26 2003 05:19:42 (0x2301) >>";

/* Real static layout confirmed via ARRegisterDMACallback's/ARInit's/
 * __ARChecksize's own stores, matching pikmin2's declaration order
 * exactly:
 *   ARCallback __AR_Callback;      (0x8029C440, confirmed)
 *   u32        __AR_Size;          (0x8029C444, confirmed)
 *   u32        __AR_InternalSize;  (0x8029C448, confirmed)
 *   u32        __AR_ExpansionSize; (0x8029C44C, confirmed)
 *   u32        __AR_StackPointer;  (0x8029C450, confirmed)
 *   u32        __AR_FreeBlocks;    (0x8029C454, confirmed)
 *   u32*       __AR_BlockLength;   (0x8029C458, confirmed)
 *   vs32       __AR_init_flag;     (0x8029C45C, confirmed)
 * Backing storage lives in game/OSInternalStateGap4b.c per this project's
 * established convention for confirmed globals inside that shared .sbss
 * blob (same pattern as ai.c's __AIS_Callback/__AID_Callback etc). */
extern ARCallback __AR_Callback;
extern u32 __AR_Size;
extern u32 __AR_InternalSize;
extern u32 __AR_ExpansionSize;
extern u32 __AR_StackPointer;
extern u32 __AR_FreeBlocks;
extern u32* __AR_BlockLength;
extern vs32 __AR_init_flag;

static void __ARHandler(__OSInterrupt interrupt, OSContext* context);
static void __ARWaitForDMA(void);
static void __ARWriteDMA(u32 mmem_addr, u32 aram_addr, u32 length);
static void __ARReadDMA(u32 mmem_addr, u32 aram_addr, u32 length);
static void __ARChecksize(void);
static void __ARClearInterrupt(void);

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

    __OSSetInterruptHandler(__OS_INTERRUPT_DSP_ARAM, __ARHandler);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_DSP_ARAM);

    __AR_StackPointer = __AR_ARAM_USR_BASE_ADDR;
    __AR_FreeBlocks   = num_entries;
    __AR_BlockLength  = stack_index_addr;

    refresh = (u16)(__DSPRegs[DSP_ARAM_REFRESH] & 0xFF);

    __DSPRegs[DSP_ARAM_REFRESH] = (u16)((__DSPRegs[DSP_ARAM_REFRESH] & ~0xFF) | (refresh & 0xFF));

    __ARChecksize();

    __AR_init_flag = TRUE;

    OSRestoreInterrupts(old);

    return __AR_StackPointer;
}

/**
 * @note Address: 0x800E0170 (pikmin2 0x800D2910)
 * @note Size: 0x8
 *
 * Was fn_800E0170 (game/sweep/sweep_800E0170.c, an m2c_sweep auto-landed
 * "constant-0x4000 getter" whose own real identity wasn't confirmed
 * there) - graduated here once __ARChecksize's landing confirmed it's the
 * real, address-contiguous ARGetBaseAddress that pikmin2's ar.c places
 * right after ARInit. Its own real callers remain unconfirmed (see
 * game/sweep/sweep_8011E81C.c's Thunk_8011E81C).
 */
u32 ARGetBaseAddress(void) {
    return __AR_ARAM_USR_BASE_ADDR;
}

/**
 * @note Address: 0x800E0178 (pikmin2 0x800D2918)
 * @note Size: 0x8
 *
 * Was fn_800E0178 (same former sweep file as ARGetBaseAddress above,
 * already reading the real __AR_Size global before it had its name).
 */
u32 ARGetSize(void) {
    return __AR_Size;
}

/**
 * @note Address: 0x800E0180 (pikmin2 0x800D2920)
 * @note Size: 0x78
 */
static void __ARHandler(__OSInterrupt interrupt, OSContext* context) {
    OSContext exceptionContext;
    u16 tmp;

    tmp                           = __DSPRegs[DSP_CONTROL_STATUS];
    tmp                           = (u16)((tmp & ~0x88) | 0x20);
    __DSPRegs[DSP_CONTROL_STATUS] = tmp;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    if (__AR_Callback) {
        (*__AR_Callback)();
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

/* Not confirmed to have its own address in this build - see this file's
 * top comment. Written to match pikmin2's real source; MWCC fully inlines
 * it into __ARChecksize (dtk's disasm shows no `bl` to it). */
static void __ARClearInterrupt(void) {
    u16 tmp;
    tmp                           = __DSPRegs[DSP_CONTROL_STATUS];
    tmp                           = (u16)((tmp & ~0x88) | 0x20);
    __DSPRegs[DSP_CONTROL_STATUS] = tmp;
}

/* Not confirmed to have its own address in this build - see this file's
 * top comment. */
static void __ARWaitForDMA(void) {
    while (__DSPRegs[DSP_CONTROL_STATUS] & 0x200) { }
}

/* Not confirmed to have its own address in this build - see this file's
 * top comment. */
static void __ARWriteDMA(u32 mmem_addr, u32 aram_addr, u32 length) {
    // Main mem address
    __DSPRegs[DSP_ARAM_DMA_MM_HI] = (u16)((__DSPRegs[DSP_ARAM_DMA_MM_HI] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[DSP_ARAM_DMA_MM_LO] = (u16)((__DSPRegs[DSP_ARAM_DMA_MM_LO] & ~0xffe0) | (u16)(mmem_addr & 0xffff));

    // ARAM address
    __DSPRegs[DSP_ARAM_DMA_ARAM_HI] = (u16)((__DSPRegs[DSP_ARAM_DMA_ARAM_HI] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[DSP_ARAM_DMA_ARAM_LO] = (u16)((__DSPRegs[DSP_ARAM_DMA_ARAM_LO] & ~0xffe0) | (u16)(aram_addr & 0xffff));

    // DMA buffer size
    __DSPRegs[DSP_ARAM_DMA_SIZE_HI] = (u16)(__DSPRegs[DSP_ARAM_DMA_SIZE_HI] & ~0x8000);

    __DSPRegs[DSP_ARAM_DMA_SIZE_HI] = (u16)((__DSPRegs[DSP_ARAM_DMA_SIZE_HI] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[DSP_ARAM_DMA_SIZE_LO] = (u16)((__DSPRegs[DSP_ARAM_DMA_SIZE_LO] & ~0xffe0) | (u16)(length & 0xffff));

    __ARWaitForDMA();
    __ARClearInterrupt();
}

/* Not confirmed to have its own address in this build - see this file's
 * top comment. */
static void __ARReadDMA(u32 mmem_addr, u32 aram_addr, u32 length) {
    // Main mem address
    __DSPRegs[DSP_ARAM_DMA_MM_HI] = (u16)((__DSPRegs[DSP_ARAM_DMA_MM_HI] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[DSP_ARAM_DMA_MM_LO] = (u16)((__DSPRegs[DSP_ARAM_DMA_MM_LO] & ~0xffe0) | (u16)(mmem_addr & 0xffff));

    // ARAM address
    __DSPRegs[DSP_ARAM_DMA_ARAM_HI] = (u16)((__DSPRegs[DSP_ARAM_DMA_ARAM_HI] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[DSP_ARAM_DMA_ARAM_LO] = (u16)((__DSPRegs[DSP_ARAM_DMA_ARAM_LO] & ~0xffe0) | (u16)(aram_addr & 0xffff));

    // DMA buffer size
    __DSPRegs[DSP_ARAM_DMA_SIZE_HI] = (u16)(__DSPRegs[DSP_ARAM_DMA_SIZE_HI] | 0x8000);

    __DSPRegs[DSP_ARAM_DMA_SIZE_HI] = (u16)((__DSPRegs[DSP_ARAM_DMA_SIZE_HI] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[DSP_ARAM_DMA_SIZE_LO] = (u16)((__DSPRegs[DSP_ARAM_DMA_SIZE_LO] & ~0xffe0) | (u16)(length & 0xffff));

    __ARWaitForDMA();
    __ARClearInterrupt();
}

/**
 * @note Address: 0x800E01F8 (pikmin2 0x800D29C8)
 * @note Size: 0x17F4
 */
static void __ARChecksize(void) {
    u8 test_data_pad[0x20 + 31];
    u8 dummy_data_pad[0x20 + 31];
    u8 buffer_pad[0x20 + 31];

    u8 save_pad_1[0x20 + 31];
    u8 save_pad_2[0x20 + 31];
    u8 save_pad_3[0x20 + 31];
    u8 save_pad_4[0x20 + 31];
    u8 save_pad_5[0x20 + 31];

    u32* test_data;
    u32* dummy_data;
    u32* buffer;
    u32* save1;
    u32* save2;
    u32* save3;
    u32* save4;
    u32* save5;

    u16 ARAM_mode = 0;
    u32 ARAM_size = 0;

    u32 i;

    while (!(__DSPRegs[DSP_ARAM_MODE] & 1)) { }

    ARAM_mode = 3;
    ARAM_size = __AR_InternalSize = 0x1000000;
    __DSPRegs[DSP_ARAM_SIZE]      = (u16)((__DSPRegs[DSP_ARAM_SIZE] & ~(0x7 | 0x38)) | 0x20 | 2 | 1);

    test_data  = (u32*)(OSRoundUp32B((u32)(test_data_pad)));
    dummy_data = (u32*)(OSRoundUp32B((u32)(dummy_data_pad)));
    buffer     = (u32*)(OSRoundUp32B((u32)(buffer_pad)));

    save1 = (u32*)(OSRoundUp32B((u32)(save_pad_1)));
    save2 = (u32*)(OSRoundUp32B((u32)(save_pad_2)));
    save3 = (u32*)(OSRoundUp32B((u32)(save_pad_3)));
    save4 = (u32*)(OSRoundUp32B((u32)(save_pad_4)));
    save5 = (u32*)(OSRoundUp32B((u32)(save_pad_5)));

    for (i = 0; i < 8; i++) {
        *(test_data + i)  = 0xDEADBEEF;
        *(dummy_data + i) = 0xBAD0BAD0;
    }

    DCFlushRange((void*)test_data, 0x20);
    DCFlushRange((void*)dummy_data, 0x20);

    __AR_ExpansionSize = 0;

    DCInvalidateRange((void*)save1, 0x20);
    __ARReadDMA((u32)save1, ARAM_size + 0, 0x20);
    PPCSync();

    __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

    memset((void*)buffer, 0, 0x20);
    DCFlushRange((void*)buffer, 0x20);

    __ARReadDMA((u32)buffer, ARAM_size + 0x0000000, 0x20);
    PPCSync();

    if (buffer[0] == test_data[0]) {

        DCInvalidateRange((void*)save2, 0x20);
        __ARReadDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
        PPCSync();

        DCInvalidateRange((void*)save3, 0x20);
        __ARReadDMA((u32)save3, ARAM_size + 0x1000000, 0x20);
        PPCSync();

        DCInvalidateRange((void*)save4, 0x20);
        __ARReadDMA((u32)save4, ARAM_size + 0x0000200, 0x20);
        PPCSync();

        DCInvalidateRange((void*)save5, 0x20);
        __ARReadDMA((u32)save5, ARAM_size + 0x0400000, 0x20);
        PPCSync();

        __ARWriteDMA((u32)dummy_data, ARAM_size + 0x0200000, 0x20);

        __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

        memset((void*)buffer, 0, 0x20);
        DCFlushRange((void*)buffer, 0x20);

        __ARReadDMA((u32)buffer, ARAM_size + 0x0200000, 0x20);
        PPCSync();

        if (buffer[0] == test_data[0]) {
            __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);

            ARAM_mode |= 0 << 1;
            ARAM_size += 0x0200000;
            __AR_ExpansionSize = 0x0200000;
        } else {
            __ARWriteDMA((u32)dummy_data, ARAM_size + 0x1000000, 0x20);

            __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

            memset((void*)buffer, 0, 0x20);
            DCFlushRange((void*)buffer, 0x20);

            __ARReadDMA((u32)buffer, ARAM_size + 0x1000000, 0x20);
            PPCSync();

            if (buffer[0] == test_data[0]) {
                __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);

                ARAM_mode |= 4 << 1;
                ARAM_size += 0x0400000;
                __AR_ExpansionSize = 0x0400000;
            } else {
                __ARWriteDMA((u32)dummy_data, ARAM_size + 0x0000200, 0x20);

                __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

                memset((void*)buffer, 0, 0x20);
                DCFlushRange((void*)buffer, 0x20);

                __ARReadDMA((u32)buffer, ARAM_size + 0x0000200, 0x20);
                PPCSync();

                if (buffer[0] == test_data[0]) {
                    __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                    __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
                    __ARWriteDMA((u32)save3, ARAM_size + 0x1000000, 0x20);

                    ARAM_mode |= 8 << 1;
                    ARAM_size += 0x0800000;
                    __AR_ExpansionSize = 0x0800000;
                } else {
                    __ARWriteDMA((u32)dummy_data, ARAM_size + 0x0400000, 0x20);

                    __ARWriteDMA((u32)test_data, ARAM_size + 0x0000000, 0x20);

                    memset((void*)buffer, 0, 0x20);
                    DCFlushRange((void*)buffer, 0x20);

                    __ARReadDMA((u32)buffer, ARAM_size + 0x0400000, 0x20);
                    PPCSync();

                    if (buffer[0] == test_data[0]) {
                        __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((u32)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((u32)save4, ARAM_size + 0x0000200, 0x20);

                        ARAM_mode |= 12 << 1;
                        ARAM_size += 0x1000000;
                        __AR_ExpansionSize = 0x1000000;
                    } else {
                        __ARWriteDMA((u32)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((u32)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((u32)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((u32)save4, ARAM_size + 0x0000200, 0x20);
                        __ARWriteDMA((u32)save5, ARAM_size + 0x0400000, 0x20);

                        ARAM_mode |= 16 << 1;
                        ARAM_size += 0x2000000;
                        __AR_ExpansionSize = 0x2000000;
                    }
                }
            }
        }
        __DSPRegs[DSP_ARAM_SIZE] = (u16)((__DSPRegs[DSP_ARAM_SIZE] & ~(0x7 | 0x38)) | ARAM_mode);
    }

    *(u32*)OSPhysicalToUncached(0x00D0) = ARAM_size;

    __AR_Size = ARAM_size;
}
